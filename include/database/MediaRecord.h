
#pragma once

#include "core/MediaFile.h"

#include <cstdint>

struct MediaRecord
{
    std::int64_t id;
    MediaFile file;
};
