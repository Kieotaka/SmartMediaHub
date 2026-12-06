
#ifndef SMH_VIDEO_PLAYER_H
#define SMH_VIDEO_PLAYER_H

#include <SDL.h>

#include <atomic>
#include <mutex>
#include <string>
#include <vector>

extern "C"
{
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libavutil/avutil.h>
#include <libavutil/channel_layout.h>
#include <libavutil/samplefmt.h>
#include <libswscale/swscale.h>
#include <libswresample/swresample.h>
}

namespace smh
{

    class VideoPlayer
    {
    public:
        VideoPlayer();
        ~VideoPlayer();

        VideoPlayer(const VideoPlayer &) = delete;
        VideoPlayer &operator=(const VideoPlayer &) = delete;

        bool initialize();
        void shutdown();

        bool open(const std::string &filePath);
        bool play();

        void pause();
        void resume();
        void stop();

        void setVolume(int volume);
        int getVolume() const;

        bool isInitialized() const;
        bool isPlaying() const;
        bool isPaused() const;

        std::string getLoadedFile() const;
        std::string getLastError() const;

    private:
        bool openVideo();
        bool initializeAudio();

        bool decodeNextVideoFrame(Uint64 &playbackStartTicks);
        bool decodeAudioPacket(AVPacket *packet);

        void cleanupVideo();
        void cleanupAudio();

        SDL_Window *window_;
        SDL_Renderer *renderer_;
        SDL_Texture *texture_;

        SDL_AudioDeviceID audioDevice_;
        mutable std::mutex audioMutex_;

        AVFormatContext *formatContext_;

        AVCodecContext *videoCodecContext_;
        AVFrame *videoFrame_;
        AVFrame *convertedFrame_;
        AVPacket *videoPacket_;
        SwsContext *swsContext_;

        AVCodecContext *audioCodecContext_;
        AVFrame *audioFrame_;
        AVPacket *audioPacket_;
        SwrContext *swrContext_;

        int videoStreamIndex_;
        int audioStreamIndex_;

        std::vector<Uint8> audioBuffer_;

        std::atomic<bool> playing_;
        std::atomic<bool> paused_;
        std::atomic<bool> stopRequested_;

        bool initialized_;
        std::atomic<int> volume_;

        std::string loadedFile_;
        std::string lastError_;
    };

} // namespace smh

#endif // SMH_VIDEO_PLAYER_H
