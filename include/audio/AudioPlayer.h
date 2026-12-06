
#ifndef SMH_AUDIO_PLAYER_H
#define SMH_AUDIO_PLAYER_H

#include <SDL2/SDL_mixer.h>

#include <string>

namespace smh
{

    class AudioPlayer
    {
    public:
        AudioPlayer();
        ~AudioPlayer();

        AudioPlayer(const AudioPlayer &) = delete;
        AudioPlayer &operator=(const AudioPlayer &) = delete;

        bool initialize();
        void shutdown();

        bool load(const std::string &filePath);

        bool play();
        void pause();
        void resume();
        void stop();

        bool isPlaying() const;
        bool isPaused() const;
        bool isInitialized() const;

        std::string getLoadedFile() const;
        std::string getLastError() const;

    private:
        Mix_Music *music_;
        bool initialized_;
        std::string loadedFile_;
        std::string lastError_;
    };

} // namespace smh

#endif // SMH_AUDIO_PLAYER_H
