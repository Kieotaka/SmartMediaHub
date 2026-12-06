#include "video/VideoPlayer.h"

#include <iostream>

int main()
{
    smh::VideoPlayer player;

    std::cout << "Initializing VideoPlayer...\n";

    if (!player.initialize())
    {
        std::cerr << "Initialization error: "
                  << player.getLastError() << '\n';
        return 1;
    }

    const std::string videoPath =
        "test_data/videos/crossing the walls of love.mp4";

    std::cout << "Opening video: " << videoPath << '\n';

    if (!player.open(videoPath))
    {
        std::cerr << "Open error: "
                  << player.getLastError() << '\n';
        player.shutdown();
        return 1;
    }

    std::cout << "Video opened successfully!\n";
    std::cout << "Press SPACE to pause/resume.\n";
    std::cout << "Press ESC to stop playback.\n";

    if (!player.play())
    {
        std::cerr << "Playback error: "
                  << player.getLastError() << '\n';
        player.shutdown();
        return 1;
    }

    std::cout << "Playback finished.\n";

    player.shutdown();

    return 0;
}