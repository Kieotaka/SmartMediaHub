
#include "database/MediaRepository.h"

#include <limits>
#include <stdexcept>
#include <utility>

MediaRepository::MediaRepository(Database &database)
    : database_(database)
{
}

std::int64_t MediaRepository::add(const MediaFile &mediaFile)
{
    if (mediaFile.getSize() >
        static_cast<std::uintmax_t>(
            std::numeric_limits<std::int64_t>::max()))
    {
        throw std::overflow_error(
            "Media file size exceeds PostgreSQL BIGINT range.");
    }

    pqxx::work transaction(database_.getConnection());

    const auto result = transaction.exec_params(
        "INSERT INTO media_files (name, path, extension, size) "
        "VALUES ($1, $2, $3, $4) RETURNING id",
        mediaFile.getName(),
        mediaFile.getPath(),
        mediaFile.getExtension(),
        static_cast<std::int64_t>(mediaFile.getSize()));

    const std::int64_t id = result[0]["id"].as<std::int64_t>();

    transaction.commit();

    return id;
}

MediaFile MediaRepository::rowToMediaFile(const pqxx::row &row)
{
    const std::string name = row["name"].as<std::string>();
    const std::string path = row["path"].as<std::string>();

    const std::int64_t size = row["size"].as<std::int64_t>();

    if (size < 0)
    {
        throw std::runtime_error(
            "Database contains an invalid media file size.");
    }

    return MediaFile(
        name,
        path,
        static_cast<std::uintmax_t>(size));
}

std::optional<MediaFile> MediaRepository::getById(std::int64_t id)
{
    pqxx::read_transaction transaction(database_.getConnection());

    const auto result = transaction.exec_params(
        "SELECT name, path, extension, size "
        "FROM media_files WHERE id = $1",
        id);

    if (result.empty())
    {
        return std::nullopt;
    }

    return rowToMediaFile(result[0]);
}

std::vector<MediaFile> MediaRepository::getAll()
{
    pqxx::read_transaction transaction(database_.getConnection());

    const auto result = transaction.exec(
        "SELECT name, path, extension, size "
        "FROM media_files ORDER BY id");

    std::vector<MediaFile> mediaFiles;
    mediaFiles.reserve(result.size());

    for (const auto &row : result)
    {
        mediaFiles.push_back(rowToMediaFile(row));
    }

    return mediaFiles;
}

std::vector<MediaRecord> MediaRepository::getAllRecords()
{
    pqxx::read_transaction transaction(database_.getConnection());

    const auto result = transaction.exec(
        "SELECT id, name, path, extension, size "
        "FROM media_files ORDER BY id");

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

std::vector<MediaFile> MediaRepository::searchByName(
    const std::string &name)
{
    pqxx::read_transaction transaction(database_.getConnection());

    const auto result = transaction.exec_params(
        "SELECT name, path, extension, size "
        "FROM media_files "
        "WHERE name ILIKE $1 ORDER BY id",
        "%" + name + "%");

    std::vector<MediaFile> mediaFiles;
    mediaFiles.reserve(result.size());

    for (const auto &row : result)
    {
        mediaFiles.push_back(rowToMediaFile(row));
    }

    return mediaFiles;
}

bool MediaRepository::removeById(std::int64_t id)
{
    pqxx::work transaction(database_.getConnection());

    const auto result = transaction.exec_params(
        "DELETE FROM media_files WHERE id = $1",
        id);

    const bool removed = result.affected_rows() > 0;

    transaction.commit();

    return removed;
}
