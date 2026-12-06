
#include <iostream>

#include "core/AppInfo.h"
#include "core/MediaFile.h"
#include "repositories/Repository.h"

int main()
{
    std::cout << "=================================\n";
    std::cout << "       SMART MEDIA HUB\n";
    std::cout << "=================================\n";

    std::cout << "Application: "
              << AppInfo::name() << '\n';

    std::cout << "Version: "
              << AppInfo::version() << '\n';

    std::cout << "Status: "
              << AppInfo::status() << '\n';

    Repository<MediaFile> mediaRepository;

    mediaRepository.add(
        MediaFile("photo.jpg", "/media/photo.jpg", 1024));

    mediaRepository.add(
        MediaFile("video.mp4", "/media/video.mp4", 2048));

    std::cout << "\nTotal files: "
              << mediaRepository.getCount() << '\n';

    std::cout << "First file: "
              << mediaRepository[0].getName() << '\n';

    std::cout << "\nApplication started successfully!\n";

    return 0;
}
