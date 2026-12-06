
#include "video/VideoPlayer.h"

#include <algorithm>
#include <cstdint>
#include <iostream>

namespace smh
{

    namespace
    {
        constexpr int AUDIO_SAMPLE_RATE = 44100;
        constexpr int AUDIO_CHANNELS = 2;
        constexpr int AUDIO_BYTES_PER_SAMPLE = 2;

        constexpr double AUDIO_BYTES_PER_SECOND =
            AUDIO_SAMPLE_RATE *
            AUDIO_CHANNELS *
            AUDIO_BYTES_PER_SAMPLE;
    }

    // --------------------------------------------------
    // Constructor / Destructor
    // --------------------------------------------------

    VideoPlayer::VideoPlayer()
        : window_(nullptr),
          renderer_(nullptr),
          texture_(nullptr),
          audioDevice_(0),
          formatContext_(nullptr),
          videoCodecContext_(nullptr),
          videoFrame_(nullptr),
          convertedFrame_(nullptr),
          videoPacket_(nullptr),
          swsContext_(nullptr),
          audioCodecContext_(nullptr),
          audioFrame_(nullptr),
          audioPacket_(nullptr),
          swrContext_(nullptr),
          videoStreamIndex_(-1),
          audioStreamIndex_(-1),
          playing_(false),
          paused_(false),
          stopRequested_(false),
          initialized_(false),
          volume_(128)
    {
    }

    VideoPlayer::~VideoPlayer()
    {
        shutdown();
    }

    // --------------------------------------------------
    // Initialization
    // --------------------------------------------------

    bool VideoPlayer::initialize()
    {
        if (initialized_)
        {
            return true;
        }

        if (SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
        {
            lastError_ = SDL_GetError();
            return false;
        }

        initialized_ = true;
        lastError_.clear();

        std::cout << "VideoPlayer initialized.\n";

        return true;
    }

    void VideoPlayer::shutdown()
    {
        stop();

        // shutdown() must be called after the playback thread
        // has finished using the player.
        cleanupVideo();

        if (initialized_)
        {
            SDL_QuitSubSystem(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
            initialized_ = false;
        }
    }

    // --------------------------------------------------
    // Open media file
    // --------------------------------------------------

    bool VideoPlayer::open(const std::string &filePath)
    {
        if (!initialized_)
        {
            lastError_ = "VideoPlayer is not initialized.";
            return false;
        }

        if (filePath.empty())
        {
            lastError_ = "Video file path is empty.";
            return false;
        }

        stop();
        cleanupVideo();

        stopRequested_ = false;
        playing_ = false;
        paused_ = false;

        loadedFile_ = filePath;

        if (!openVideo())
        {
            std::cerr << "Open error: "
                      << lastError_ << '\n';

            cleanupVideo();
            loadedFile_.clear();

            return false;
        }

        lastError_.clear();

        std::cout << "Opened media: "
                  << loadedFile_ << '\n';

        return true;
    }

    // --------------------------------------------------
    // Open video and audio streams
    // --------------------------------------------------

    bool VideoPlayer::openVideo()
    {
        if (avformat_open_input(
                &formatContext_,
                loadedFile_.c_str(),
                nullptr,
                nullptr) < 0)
        {
            lastError_ = "Failed to open media file.";
            return false;
        }

        if (avformat_find_stream_info(
                formatContext_,
                nullptr) < 0)
        {
            lastError_ = "Failed to read stream information.";
            return false;
        }

        // Find video stream.
        const AVCodec *videoCodec = nullptr;

        videoStreamIndex_ = av_find_best_stream(
            formatContext_,
            AVMEDIA_TYPE_VIDEO,
            -1,
            -1,
            &videoCodec,
            0);

        if (videoStreamIndex_ < 0 || !videoCodec)
        {
            lastError_ = "No video stream found.";
            return false;
        }

        videoCodecContext_ =
            avcodec_alloc_context3(videoCodec);

        if (!videoCodecContext_)
        {
            lastError_ = "Failed to allocate video codec.";
            return false;
        }

        if (avcodec_parameters_to_context(
                videoCodecContext_,
                formatContext_->streams[videoStreamIndex_]->codecpar) < 0)
        {
            lastError_ = "Failed to copy video parameters.";
            return false;
        }

        if (avcodec_open2(
                videoCodecContext_,
                videoCodec,
                nullptr) < 0)
        {
            lastError_ = "Failed to open video decoder.";
            return false;
        }

        const int width = videoCodecContext_->width;
        const int height = videoCodecContext_->height;

        if (width <= 0 || height <= 0)
        {
            lastError_ = "Invalid video dimensions.";
            return false;
        }

        videoFrame_ = av_frame_alloc();
        convertedFrame_ = av_frame_alloc();
        videoPacket_ = av_packet_alloc();

        if (!videoFrame_ ||
            !convertedFrame_ ||
            !videoPacket_)
        {
            lastError_ = "Failed to allocate video buffers.";
            return false;
        }

        swsContext_ = sws_getContext(
            width,
            height,
            videoCodecContext_->pix_fmt,
            width,
            height,
            AV_PIX_FMT_RGBA,
            SWS_BILINEAR,
            nullptr,
            nullptr,
            nullptr);

        if (!swsContext_)
        {
            lastError_ = "Failed to initialize video converter.";
            return false;
        }

        const int lineSize = width * 4;
        const int bufferSize = lineSize * height;

        convertedFrame_->data[0] =
            static_cast<uint8_t *>(av_malloc(bufferSize));

        if (!convertedFrame_->data[0])
        {
            lastError_ = "Failed to allocate RGBA buffer.";
            return false;
        }

        convertedFrame_->linesize[0] = lineSize;
        convertedFrame_->format = AV_PIX_FMT_RGBA;
        convertedFrame_->width = width;
        convertedFrame_->height = height;

        // Create SDL window.
        window_ = SDL_CreateWindow(
            "Smart Media Hub - Video Player",
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            width,
            height,
            SDL_WINDOW_RESIZABLE);

        if (!window_)
        {
            lastError_ = SDL_GetError();
            return false;
        }

        renderer_ = SDL_CreateRenderer(
            window_,
            -1,
            SDL_RENDERER_ACCELERATED);

        if (!renderer_)
        {
            renderer_ = SDL_CreateRenderer(
                window_,
                -1,
                SDL_RENDERER_SOFTWARE);
        }

        if (!renderer_)
        {
            lastError_ = SDL_GetError();
            return false;
        }

        texture_ = SDL_CreateTexture(
            renderer_,
            SDL_PIXELFORMAT_RGBA32,
            SDL_TEXTUREACCESS_STREAMING,
            width,
            height);

        if (!texture_)
        {
            lastError_ = SDL_GetError();
            return false;
        }

        // Find optional audio stream.
        const AVCodec *audioCodec = nullptr;

        audioStreamIndex_ = av_find_best_stream(
            formatContext_,
            AVMEDIA_TYPE_AUDIO,
            -1,
            -1,
            &audioCodec,
            0);

        if (audioStreamIndex_ >= 0 && audioCodec)
        {
            if (!initializeAudio())
            {
                std::cerr << "Audio warning: "
                          << lastError_ << '\n';

                cleanupAudio();
                lastError_.clear();
            }
        }

        return true;
    }

    // --------------------------------------------------
    // Initialize audio
    // --------------------------------------------------

    bool VideoPlayer::initializeAudio()
    {
        AVStream *stream =
            formatContext_->streams[audioStreamIndex_];

        const AVCodec *codec =
            avcodec_find_decoder(stream->codecpar->codec_id);

        if (!codec)
        {
            lastError_ = "Audio decoder not found.";
            return false;
        }

        audioCodecContext_ =
            avcodec_alloc_context3(codec);

        if (!audioCodecContext_)
        {
            lastError_ = "Failed to allocate audio decoder.";
            return false;
        }

        if (avcodec_parameters_to_context(
                audioCodecContext_,
                stream->codecpar) < 0)
        {
            lastError_ = "Failed to copy audio parameters.";
            return false;
        }

        if (avcodec_open2(
                audioCodecContext_,
                codec,
                nullptr) < 0)
        {
            lastError_ = "Failed to open audio decoder.";
            return false;
        }

        AVChannelLayout outputLayout{};
        AVChannelLayout inputLayout{};

        av_channel_layout_default(
            &outputLayout,
            AUDIO_CHANNELS);

        if (audioCodecContext_->ch_layout.nb_channels > 0)
        {
            if (av_channel_layout_copy(
                    &inputLayout,
                    &audioCodecContext_->ch_layout) < 0)
            {
                av_channel_layout_uninit(&outputLayout);

                lastError_ =
                    "Failed to copy audio channel layout.";

                return false;
            }
        }
        else
        {
            av_channel_layout_default(
                &inputLayout,
                AUDIO_CHANNELS);
        }

        const int result = swr_alloc_set_opts2(
            &swrContext_,
            &outputLayout,
            AV_SAMPLE_FMT_S16,
            AUDIO_SAMPLE_RATE,
            &inputLayout,
            audioCodecContext_->sample_fmt,
            audioCodecContext_->sample_rate,
            0,
            nullptr);

        av_channel_layout_uninit(&inputLayout);
        av_channel_layout_uninit(&outputLayout);

        if (result < 0 || !swrContext_)
        {
            lastError_ =
                "Failed to allocate audio resampler.";

            return false;
        }

        if (swr_init(swrContext_) < 0)
        {
            lastError_ =
                "Failed to initialize audio resampler.";

            return false;
        }

        audioFrame_ = av_frame_alloc();
        audioPacket_ = av_packet_alloc();

        if (!audioFrame_ || !audioPacket_)
        {
            lastError_ =
                "Failed to allocate audio buffers.";

            return false;
        }

        SDL_AudioSpec desired{};
        SDL_AudioSpec obtained{};

        desired.freq = AUDIO_SAMPLE_RATE;
        desired.format = AUDIO_S16SYS;
        desired.channels = AUDIO_CHANNELS;
        desired.samples = 2048;
        desired.callback = nullptr;

        const SDL_AudioDeviceID device =
            SDL_OpenAudioDevice(
                nullptr,
                0,
                &desired,
                &obtained,
                0);

        if (device == 0)
        {
            lastError_ = SDL_GetError();
            return false;
        }

        if (obtained.freq != AUDIO_SAMPLE_RATE ||
            obtained.format != AUDIO_S16SYS ||
            obtained.channels != AUDIO_CHANNELS)
        {
            SDL_CloseAudioDevice(device);

            lastError_ =
                "Unsupported audio device format.";

            return false;
        }

        {
            std::lock_guard<std::mutex> lock(audioMutex_);

            audioDevice_ = device;

            SDL_PauseAudioDevice(audioDevice_, 1);
        }

        return true;
    }

    // --------------------------------------------------
    // Playback
    // --------------------------------------------------

    bool VideoPlayer::play()
    {
        if (!initialized_ || !formatContext_)
        {
            lastError_ = "No video loaded.";
            return false;
        }

        if (playing_)
        {
            return true;
        }

        stopRequested_ = false;
        paused_ = false;
        playing_ = true;

        {
            std::lock_guard<std::mutex> lock(audioMutex_);

            if (audioDevice_ != 0)
            {
                SDL_ClearQueuedAudio(audioDevice_);
                SDL_PauseAudioDevice(audioDevice_, 0);
            }
        }

        Uint64 playbackStartTicks = SDL_GetTicks64();

        SDL_Event event;

        while (playing_ && !stopRequested_)
        {
            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_QUIT)
                {
                    stopRequested_ = true;
                    break;
                }

                if (event.type == SDL_WINDOWEVENT &&
                    event.window.event == SDL_WINDOWEVENT_CLOSE)
                {
                    stopRequested_ = true;
                    break;
                }

                if (event.type == SDL_KEYDOWN)
                {
                    if (event.key.keysym.sym == SDLK_ESCAPE)
                    {
                        stopRequested_ = true;
                    }

                    if (event.key.keysym.sym == SDLK_SPACE)
                    {
                        if (paused_)
                        {
                            resume();
                        }
                        else
                        {
                            pause();
                        }
                    }
                }
            }

            if (stopRequested_)
            {
                break;
            }

            if (paused_)
            {
                SDL_Delay(10);
                continue;
            }

            if (!decodeNextVideoFrame(playbackStartTicks))
            {
                playing_ = false;
                break;
            }
        }

        // Let remaining audio play at natural EOF.
        if (!stopRequested_)
        {
            while (playing_ && !stopRequested_)
            {
                Uint32 queuedBytes = 0;

                {
                    std::lock_guard<std::mutex> lock(audioMutex_);

                    if (audioDevice_ != 0)
                    {
                        queuedBytes =
                            SDL_GetQueuedAudioSize(audioDevice_);
                    }
                }

                if (queuedBytes == 0)
                {
                    break;
                }

                SDL_Delay(10);
            }
        }

        playing_ = false;
        paused_ = false;

        {
            std::lock_guard<std::mutex> lock(audioMutex_);

            if (audioDevice_ != 0)
            {
                SDL_PauseAudioDevice(audioDevice_, 1);
                SDL_ClearQueuedAudio(audioDevice_);
            }
        }

        return lastError_.empty();
    }

    // --------------------------------------------------
    // Decode and synchronize video frames
    // --------------------------------------------------

    bool VideoPlayer::decodeNextVideoFrame(
        Uint64 &playbackStartTicks)
    {
        while (!stopRequested_)
        {
            const int readResult = av_read_frame(
                formatContext_,
                videoPacket_);

            if (readResult < 0)
            {
                return false;
            }

            // Audio packet.
            if (videoPacket_->stream_index == audioStreamIndex_ &&
                audioStreamIndex_ >= 0)
            {
                decodeAudioPacket(videoPacket_);

                av_packet_unref(videoPacket_);

                continue;
            }

            // Ignore other streams.
            if (videoPacket_->stream_index != videoStreamIndex_)
            {
                av_packet_unref(videoPacket_);
                continue;
            }

            // Decode video packet.
            const int sendResult = avcodec_send_packet(
                videoCodecContext_,
                videoPacket_);

            av_packet_unref(videoPacket_);

            if (sendResult < 0)
            {
                lastError_ =
                    "Failed to send video packet.";

                return false;
            }

            const int receiveResult = avcodec_receive_frame(
                videoCodecContext_,
                videoFrame_);

            if (receiveResult == AVERROR(EAGAIN))
            {
                continue;
            }

            if (receiveResult == AVERROR_EOF)
            {
                return false;
            }

            if (receiveResult < 0)
            {
                lastError_ =
                    "Failed to decode video frame.";

                return false;
            }

            // Calculate video timestamp.
            const AVStream *videoStream =
                formatContext_->streams[videoStreamIndex_];

            const int64_t timestamp =
                videoFrame_->best_effort_timestamp;

            double frameTime = -1.0;

            if (timestamp != AV_NOPTS_VALUE)
            {
                const double frameSeconds =
                    timestamp *
                    av_q2d(videoStream->time_base);

                double mediaStartSeconds = 0.0;

                if (formatContext_->start_time != AV_NOPTS_VALUE)
                {
                    mediaStartSeconds =
                        static_cast<double>(
                            formatContext_->start_time) /
                        AV_TIME_BASE;
                }

                frameTime =
                    frameSeconds - mediaStartSeconds;
            }

            // Wait until playback clock reaches this frame.
            if (frameTime >= 0.0)
            {
                while (!stopRequested_)
                {
                    if (paused_)
                    {
                        const Uint64 pauseStart = SDL_GetTicks64();

                        while (paused_ && !stopRequested_)
                        {
                            SDL_Delay(10);
                        }

                        const Uint64 pauseEnd = SDL_GetTicks64();

                        playbackStartTicks +=
                            pauseEnd - pauseStart;

                        continue;
                    }

                    const Uint64 now = SDL_GetTicks64();

                    const double elapsedSeconds =
                        static_cast<double>(
                            now - playbackStartTicks) /
                        1000.0;

                    double playbackClock = elapsedSeconds;

                    {
                        std::lock_guard<std::mutex> lock(audioMutex_);

                        if (audioDevice_ != 0)
                        {
                            const Uint32 queuedBytes =
                                SDL_GetQueuedAudioSize(audioDevice_);

                            const double queuedSeconds =
                                queuedBytes /
                                AUDIO_BYTES_PER_SECOND;

                            playbackClock = std::max(
                                0.0,
                                elapsedSeconds - queuedSeconds);
                        }
                    }

                    if (playbackClock >= frameTime)
                    {
                        break;
                    }

                    SDL_Delay(1);
                }
            }

            if (stopRequested_)
            {
                av_frame_unref(videoFrame_);
                return false;
            }

            // Convert to RGBA.
            sws_scale(
                swsContext_,
                videoFrame_->data,
                videoFrame_->linesize,
                0,
                videoCodecContext_->height,
                convertedFrame_->data,
                convertedFrame_->linesize);

            // Display frame.
            SDL_UpdateTexture(
                texture_,
                nullptr,
                convertedFrame_->data[0],
                convertedFrame_->linesize[0]);

            SDL_RenderClear(renderer_);

            SDL_RenderCopy(
                renderer_,
                texture_,
                nullptr,
                nullptr);

            SDL_RenderPresent(renderer_);

            av_frame_unref(videoFrame_);

            return true;
        }

        return false;
    }

    // --------------------------------------------------
    // Decode audio
    // --------------------------------------------------

    bool VideoPlayer::decodeAudioPacket(AVPacket *packet)
    {
        if (!audioCodecContext_ || !swrContext_)
        {
            return false;
        }

        const int sendResult = avcodec_send_packet(
            audioCodecContext_,
            packet);

        if (sendResult < 0)
        {
            lastError_ =
                "Failed to send audio packet.";

            return false;
        }

        while (!stopRequested_)
        {
            const int receiveResult = avcodec_receive_frame(
                audioCodecContext_,
                audioFrame_);

            if (receiveResult == AVERROR(EAGAIN) ||
                receiveResult == AVERROR_EOF)
            {
                break;
            }

            if (receiveResult < 0)
            {
                lastError_ =
                    "Failed to decode audio frame.";

                return false;
            }

            const int maxSamples = swr_get_out_samples(
                swrContext_,
                audioFrame_->nb_samples);

            if (maxSamples <= 0)
            {
                av_frame_unref(audioFrame_);
                continue;
            }

            const int maxBytes =
                maxSamples *
                AUDIO_CHANNELS *
                AUDIO_BYTES_PER_SAMPLE;

            audioBuffer_.resize(maxBytes);

            uint8_t *outputData[1] = {
                audioBuffer_.data()};

            const int convertedSamples = swr_convert(
                swrContext_,
                outputData,
                maxSamples,
                const_cast<const uint8_t **>(
                    audioFrame_->extended_data),
                audioFrame_->nb_samples);

            if (convertedSamples < 0)
            {
                av_frame_unref(audioFrame_);

                lastError_ =
                    "Audio conversion failed.";

                return false;
            }

            const int outputBytes =
                convertedSamples *
                AUDIO_CHANNELS *
                AUDIO_BYTES_PER_SAMPLE;

            auto *samples =
                reinterpret_cast<int16_t *>(
                    audioBuffer_.data());

            const int sampleCount =
                outputBytes / AUDIO_BYTES_PER_SAMPLE;

            const int currentVolume = volume_.load();

            for (int i = 0; i < sampleCount; ++i)
            {
                samples[i] = static_cast<int16_t>(
                    static_cast<int>(samples[i]) *
                    currentVolume / 128);
            }

            if (outputBytes > 0)
            {
                std::lock_guard<std::mutex> lock(audioMutex_);

                if (audioDevice_ != 0 &&
                    !stopRequested_)
                {
                    if (SDL_QueueAudio(
                            audioDevice_,
                            audioBuffer_.data(),
                            static_cast<Uint32>(outputBytes)) != 0)
                    {
                        av_frame_unref(audioFrame_);

                        lastError_ = SDL_GetError();

                        return false;
                    }
                }
            }

            av_frame_unref(audioFrame_);
        }

        return true;
    }

    // --------------------------------------------------
    // Playback controls
    // --------------------------------------------------

    void VideoPlayer::pause()
    {
        if (!playing_)
        {
            return;
        }

        paused_ = true;

        std::lock_guard<std::mutex> lock(audioMutex_);

        if (audioDevice_ != 0)
        {
            SDL_PauseAudioDevice(audioDevice_, 1);
        }
    }

    void VideoPlayer::resume()
    {
        if (!playing_ || stopRequested_)
        {
            return;
        }

        paused_ = false;

        std::lock_guard<std::mutex> lock(audioMutex_);

        if (audioDevice_ != 0)
        {
            SDL_PauseAudioDevice(audioDevice_, 0);
        }
    }

    void VideoPlayer::stop()
    {
        stopRequested_ = true;
        playing_ = false;
        paused_ = false;

        std::lock_guard<std::mutex> lock(audioMutex_);

        if (audioDevice_ != 0)
        {
            SDL_PauseAudioDevice(audioDevice_, 1);
            SDL_ClearQueuedAudio(audioDevice_);
        }
    }

    // --------------------------------------------------
    // Volume
    // --------------------------------------------------

    void VideoPlayer::setVolume(int volume)
    {
        volume_.store(std::clamp(volume, 0, 128));
    }

    int VideoPlayer::getVolume() const
    {
        return volume_.load();
    }

    // --------------------------------------------------
    // State
    // --------------------------------------------------

    bool VideoPlayer::isInitialized() const
    {
        return initialized_;
    }

    bool VideoPlayer::isPlaying() const
    {
        return playing_ && !paused_;
    }

    bool VideoPlayer::isPaused() const
    {
        return paused_;
    }

    std::string VideoPlayer::getLoadedFile() const
    {
        return loadedFile_;
    }

    std::string VideoPlayer::getLastError() const
    {
        return lastError_;
    }

    // --------------------------------------------------
    // Cleanup audio
    // --------------------------------------------------

    void VideoPlayer::cleanupAudio()
    {
        {
            std::lock_guard<std::mutex> lock(audioMutex_);

            if (audioDevice_ != 0)
            {
                SDL_PauseAudioDevice(audioDevice_, 1);
                SDL_ClearQueuedAudio(audioDevice_);
                SDL_CloseAudioDevice(audioDevice_);

                audioDevice_ = 0;
            }
        }

        if (audioPacket_)
        {
            av_packet_free(&audioPacket_);
        }

        if (audioFrame_)
        {
            av_frame_free(&audioFrame_);
        }

        if (swrContext_)
        {
            swr_free(&swrContext_);
        }

        if (audioCodecContext_)
        {
            avcodec_free_context(&audioCodecContext_);
        }

        audioBuffer_.clear();
    }

    // --------------------------------------------------
    // Cleanup video
    // --------------------------------------------------

    void VideoPlayer::cleanupVideo()
    {
        cleanupAudio();

        if (texture_)
        {
            SDL_DestroyTexture(texture_);
            texture_ = nullptr;
        }

        if (renderer_)
        {
            SDL_DestroyRenderer(renderer_);
            renderer_ = nullptr;
        }

        if (window_)
        {
            SDL_DestroyWindow(window_);
            window_ = nullptr;
        }

        if (swsContext_)
        {
            sws_freeContext(swsContext_);
            swsContext_ = nullptr;
        }

        if (videoPacket_)
        {
            av_packet_free(&videoPacket_);
        }

        if (videoFrame_)
        {
            av_frame_free(&videoFrame_);
        }

        if (convertedFrame_)
        {
            av_freep(&convertedFrame_->data[0]);
            av_frame_free(&convertedFrame_);
        }

        if (videoCodecContext_)
        {
            avcodec_free_context(&videoCodecContext_);
        }

        if (formatContext_)
        {
            avformat_close_input(&formatContext_);
        }

        videoStreamIndex_ = -1;
        audioStreamIndex_ = -1;
    }

} // namespace smh
