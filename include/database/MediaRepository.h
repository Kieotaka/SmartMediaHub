
#pragma once

#include "core/MediaFile.h"
#include "database/Database.h"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

class MediaRepository
{
public:
    explicit MediaRepository(Database &database);

    // Добавляет медиафайл и возвращает его ID из PostgreSQL.
    std::int64_t add(const MediaFile &mediaFile);

    // Получает медиафайл по ID.
    std::optional<MediaFile> getById(std::int64_t id);

    // Получает все медиафайлы.
    std::vector<MediaFile> getAll();

    // Ищет медиафайлы по части имени (без учёта регистра).
    std::vector<MediaFile> searchByName(const std::string &name);

    // Удаляет медиафайл по ID.
    bool removeById(std::int64_t id);

private:
    Database &database_;

    static MediaFile rowToMediaFile(const pqxx::row &row);
};
