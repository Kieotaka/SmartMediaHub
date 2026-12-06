
#ifndef SMART_MEDIA_HUB_APP_INFO_H
#define SMART_MEDIA_HUB_APP_INFO_H

#include <string>

class AppInfo
{
public:
    static std::string name()
    {
        return "Smart Media Hub";
    }

    static std::string version()
    {
        return "0.1.0";
    }

    static std::string status()
    {
        return "Development";
    }
};

#endif
