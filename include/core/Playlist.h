
#ifndef SMART_MEDIA_HUB_PLAYLIST_H
#define SMART_MEDIA_HUB_PLAYLIST_H

#include "core/MediaFile.h"

#include <vector>
#include <cstddef>

class Playlist
{
private:
    std::vector<MediaFile> files;

public:
    void add(const MediaFile &file);
    bool remove(const std::string &filePath);

    std::size_t getCount() const;
    bool isEmpty() const;

    MediaFile &operator[](std::size_t index);
    const MediaFile &operator[](std::size_t index) const;
};

#endif
