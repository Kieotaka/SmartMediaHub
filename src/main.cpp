
#include <iostream>
#include "core/AppInfo.h"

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

    std::cout << "\nApplication started successfully!\n";

    return 0;
}
