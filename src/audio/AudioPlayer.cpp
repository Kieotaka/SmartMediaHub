#include "audio/AudioPlayer.h"

#include <SDL.h>

#include <iostream>
namespace smh
{

    AudioPlayer::AudioPlayer()
        : music_(nullptr),
          initialized_(false)
    {
    }

    AudioPlayer::~AudioPlayer()
    {
        shutdown();
    }

    bool AudioPlayer::initialize()
    {
        if (initialized_)
        {
            return true;
        }

        if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0)
        {
            lastError_ = SDL_GetError();
            std::cerr << "SDL audio initialization failed: "
                      << lastError_ << '\n';
            return false;
        }

        if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) != 0)
        {
            lastError_ = Mix_GetError();

            std::cerr << "SDL_mixer initialization failed: "
                      << lastError_ << '\n';

            SDL_QuitSubSystem(SDL_INIT_AUDIO);
            return false;
        }

        initialized_ = true;
        lastError_.clear();

        std::cout << "AudioPlayer initialized successfully.\n";

        return true;
    }

    void AudioPlayer::shutdown()
    {
        if (!initialized_)
        {
            return;
        }

        stop();

        if (music_ != nullptr)
        {
            Mix_FreeMusic(music_);
            music_ = nullptr;
        }

        loadedFile_.clear();

        Mix_CloseAudio();
        Mix_Quit();
        SDL_QuitSubSystem(SDL_INIT_AUDIO);

        initialized_ = false;
    }

    bool AudioPlayer::load(const std::string &filePath)
    {
        if (!initialized_)
        {
            lastError_ = "AudioPlayer is not initialized.";
            return false;
        }

        if (filePath.empty())
        {
            lastError_ = "File path is empty.";
            return false;
        }

        stop();

        if (music_ != nullptr)
        {
            Mix_FreeMusic(music_);
            music_ = nullptr;
        }

        music_ = Mix_LoadMUS(filePath.c_str());

        if (music_ == nullptr)
        {
            lastError_ = Mix_GetError();

            std::cerr << "Failed to load music: "
                      << lastError_ << '\n';

            return false;
        }

        loadedFile_ = filePath;
        lastError_.clear();

        std::cout << "Loaded music: " << loadedFile_ << '\n';

        return true;
    }

    bool AudioPlayer::play()
    {
        if (!initialized_ || music_ == nullptr)
        {
            lastError_ = "No music loaded or AudioPlayer not initialized.";
            return false;
        }

        if (Mix_PlayMusic(music_, 0) != 0)
        {
            lastError_ = Mix_GetError();
            return false;
        }

        lastError_.clear();
        return true;
    }

    void AudioPlayer::pause()
    {
        if (initialized_ && Mix_PlayingMusic() && !Mix_PausedMusic())
        {
            Mix_PauseMusic();
        }
    }

    void AudioPlayer::resume()
    {
        if (initialized_ && Mix_PausedMusic())
        {
            Mix_ResumeMusic();
        }
    }

    void AudioPlayer::stop()
    {
        if (initialized_ && Mix_PlayingMusic())
        {
            Mix_HaltMusic();
        }
    }

    bool AudioPlayer::isPlaying() const
    {
        return initialized_ &&
               Mix_PlayingMusic() &&
               !Mix_PausedMusic();
    }

    bool AudioPlayer::isPaused() const
    {
        return initialized_ && Mix_PausedMusic();
    }

    bool AudioPlayer::isInitialized() const
    {
        return initialized_;
    }

    std::string AudioPlayer::getLoadedFile() const
    {
        return loadedFile_;
    }

    std::string AudioPlayer::getLastError() const
    {
        return lastError_;
    }

} // namespace smh
