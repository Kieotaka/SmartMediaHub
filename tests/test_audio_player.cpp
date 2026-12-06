
#include "audio/AudioPlayer.h"

#include <chrono>
#include <iostream>
#include <string>
#include <thread>

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cerr << "Usage: smh_audio_test <audio_file>\n";
        return 1;
    }

    const std::string filePath = argv[1];

    smh::AudioPlayer player;

    std::cout << "Initializing AudioPlayer...\n";

    if (!player.initialize())
    {
        std::cerr << "Initialization failed: "
                  << player.getLastError() << '\n';
        return 1;
    }

    std::cout << "Loading: " << filePath << '\n';

    if (!player.load(filePath))
    {
        std::cerr << "Loading failed: "
                  << player.getLastError() << '\n';
        return 1;
    }

    std::cout << "Starting playback...\n";

    if (!player.play())
    {
        std::cerr << "Playback failed: "
                  << player.getLastError() << '\n';
        return 1;
    }

    std::this_thread::sleep_for(std::chrono::seconds(3));

    std::cout << "Pausing...\n";
    player.pause();

    std::this_thread::sleep_for(std::chrono::seconds(2));

    std::cout << "Resuming...\n";
    player.resume();

    std::this_thread::sleep_for(std::chrono::seconds(3));

    std::cout << "Stopping...\n";
    player.stop();

    std::cout << "AudioPlayer test completed.\n";

    return 0;
}
