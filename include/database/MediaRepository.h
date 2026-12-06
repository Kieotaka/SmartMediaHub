#pragma once

#include "core/MediaFile.h"
#include "database/Database.h"
#include "database/MediaRecord.h"

#include <pqxx/pqxx>

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

class MediaRepository
{
public:
    explicit MediaRepository(Database &database);

    std::int64_t add(const MediaFile &mediaFile);

    std::optional<MediaFile> getById(std::int64_t id);

    std::vector<MediaFile> getAll();

    std::vector<MediaRecord> getAllRecords();

    std::vector<MediaFile> searchByName(const std::string &name);

    bool removeById(std::int64_t id);

private:
    Database &database_;

    static MediaFile rowToMediaFile(const pqxx::row &row);
};
