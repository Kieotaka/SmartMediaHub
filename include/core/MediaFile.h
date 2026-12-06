
#ifndef SMART_MEDIA_HUB_MEDIA_FILE_H
#define SMART_MEDIA_HUB_MEDIA_FILE_H

#include <string>
#include <cstdint>

class MediaFile
{
private:
    std::string name;
    std::string path;
    std::string extension;
    std::uintmax_t size;

public:
    MediaFile(
        const std::string &fileName,
        const std::string &filePath,
        std::uintmax_t fileSize);

    std::string getName() const;
    std::string getPath() const;
    std::string getExtension() const;
    std::uintmax_t getSize() const;

    bool operator==(const MediaFile &other) const;
    bool operator!=(const MediaFile &other) const;
};

#endif
