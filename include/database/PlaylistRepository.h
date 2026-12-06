
#pragma once

#include "database/Database.h"
#include "database/MediaRecord.h"
#include "database/PlaylistRecord.h"

#include <cstdint>
#include <string>
#include <vector>

class PlaylistRepository
{
public:
    explicit PlaylistRepository(Database &database);

    std::int64_t create(
        const std::string &name,
        const std::string &description = "");

    bool rename(
        std::int64_t playlistId,
        const std::string &newName);

    std::vector<PlaylistRecord> getAll();

    std::vector<MediaRecord> getItems(
        std::int64_t playlistId);

    bool addMedia(
        std::int64_t playlistId,
        std::int64_t mediaId);

    bool removeMedia(
        std::int64_t playlistId,
        std::int64_t mediaId);

    bool removePlaylist(std::int64_t playlistId);

private:
    Database &database_;
};
