
#pragma once

#include <cstdint>
#include <string>

struct PlaylistRecord
{
    std::int64_t id;
    std::string name;
    std::string description;
    std::int64_t itemCount;
};
