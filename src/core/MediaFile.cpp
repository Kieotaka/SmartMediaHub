
#include "core/MediaFile.h"

#include <filesystem>
#include <stdexcept>

MediaFile::MediaFile(
    const std::string &fileName,
    const std::string &filePath,
    std::uintmax_t fileSize)
    : name(fileName),
      path(filePath),
      extension(std::filesystem::path(fileName).extension().string()),
      size(fileSize)
{
    if (name.empty())
    {
        throw std::invalid_argument("File name cannot be empty");
    }

    if (path.empty())
    {
        throw std::invalid_argument("File path cannot be empty");
    }
}

std::string MediaFile::getName() const
{
    return name;
}

std::string MediaFile::getPath() const
{
    return path;
}

std::string MediaFile::getExtension() const
{
    return extension;
}

std::uintmax_t MediaFile::getSize() const
{
    return size;
}

bool MediaFile::operator==(const MediaFile &other) const
{
    return path == other.path;
}

bool MediaFile::operator!=(const MediaFile &other) const
{
    return !(*this == other);
}
