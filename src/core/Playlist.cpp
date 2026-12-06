
#include "core/Playlist.h"

#include <algorithm>
#include <stdexcept>

void Playlist::add(const MediaFile &file)
{
    files.push_back(file);
}

bool Playlist::remove(const std::string &filePath)
{
    auto it = std::find_if(
        files.begin(),
        files.end(),
        [&filePath](const MediaFile &file)
        {
            return file.getPath() == filePath;
        });

    if (it == files.end())
    {
        return false;
    }

    files.erase(it);
    return true;
}

std::size_t Playlist::getCount() const
{
    return files.size();
}

bool Playlist::isEmpty() const
{
    return files.empty();
}

MediaFile &Playlist::operator[](std::size_t index)
{
    return files.at(index);
}

const MediaFile &Playlist::operator[](std::size_t index) const
{
    return files.at(index);
}
