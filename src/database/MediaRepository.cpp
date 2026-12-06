
#include "database/MediaRepository.h"

#include <pqxx/pqxx>
#include <stdexcept>
#include <utility>

// Конструктор
MediaRepository::MediaRepository(Database &database)
    : database_(database)
{
}

// Добавление медиафайла
std::int64_t MediaRepository::add(
    const MediaFile &mediaFile)
{
    pqxx::work transaction(database_.getConnection());

    const auto result = transaction.exec_params(
        "INSERT INTO media_files "
        "(name, path, extension, size) "
        "VALUES ($1, $2, $3, $4) "
        "RETURNING id",
        mediaFile.getName(),
        mediaFile.getPath(),
        mediaFile.getExtension(),
        static_cast<std::int64_t>(mediaFile.getSize()));

    const std::int64_t id =
        result[0]["id"].as<std::int64_t>();

    transaction.commit();

    return id;
}

// Преобразование строки PostgreSQL в MediaFile
MediaFile MediaRepository::rowToMediaFile(
    const pqxx::row &row)
{
    return MediaFile(
        row["name"].as<std::string>(),
        row["path"].as<std::string>(),
        row["size"].as<std::uintmax_t>());
}

// Получение медиафайла по ID
std::optional<MediaFile> MediaRepository::getById(
    std::int64_t id)
{
    pqxx::read_transaction transaction(
        database_.getConnection());

    const auto result = transaction.exec_params(
        "SELECT name, path, extension, size "
        "FROM media_files "
        "WHERE id = $1",
        id);

    if (result.empty())
    {
        return std::nullopt;
    }

    return rowToMediaFile(result[0]);
}

// Получение всех медиафайлов
std::vector<MediaFile> MediaRepository::getAll()
{
    pqxx::read_transaction transaction(
        database_.getConnection());

    const auto result = transaction.exec(
        "SELECT name, path, extension, size "
        "FROM media_files "
        "ORDER BY id");

    std::vector<MediaFile> mediaFiles;
    mediaFiles.reserve(result.size());

    for (const auto &row : result)
    {
        mediaFiles.push_back(rowToMediaFile(row));
    }

    return mediaFiles;
}

// Получение всех медиафайлов вместе с ID
std::vector<MediaRecord> MediaRepository::getAllRecords()
{
    pqxx::read_transaction transaction(
        database_.getConnection());

    const auto result = transaction.exec(
        "SELECT id, name, path, extension, size "
        "FROM media_files "
        "ORDER BY id");

    std::vector<MediaRecord> records;
    records.reserve(result.size());

    for (const auto &row : result)
    {
        MediaRecord record{
            row["id"].as<std::int64_t>(),
            rowToMediaFile(row)};

        records.push_back(std::move(record));
    }

    return records;
}

// Поиск медиафайлов по имени
std::vector<MediaFile> MediaRepository::searchByName(
    const std::string &name)
{
    pqxx::read_transaction transaction(
        database_.getConnection());

    const auto result = transaction.exec_params(
        "SELECT name, path, extension, size "
        "FROM media_files "
        "WHERE name ILIKE $1 "
        "ORDER BY id",
        "%" + name + "%");

    std::vector<MediaFile> mediaFiles;
    mediaFiles.reserve(result.size());

    for (const auto &row : result)
    {
        mediaFiles.push_back(rowToMediaFile(row));
    }

    return mediaFiles;
}

// Удаление медиафайла по ID
bool MediaRepository::removeById(
    std::int64_t id)
{
    pqxx::work transaction(database_.getConnection());

    const auto result = transaction.exec_params(
        "DELETE FROM media_files "
        "WHERE id = $1 "
        "RETURNING id",
        id);

    const bool removed = !result.empty();

    transaction.commit();

    return removed;
}
