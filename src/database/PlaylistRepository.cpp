
#include "database/PlaylistRepository.h"

#include <pqxx/pqxx>

#include <stdexcept>
#include <utility>

PlaylistRepository::PlaylistRepository(Database &database)
    : database_(database)
{
}

// --------------------------------------------------
// Create playlist
// --------------------------------------------------

std::int64_t PlaylistRepository::create(
    const std::string &name,
    const std::string &description)
{
    if (name.empty())
    {
        throw std::invalid_argument(
            "Playlist name cannot be empty.");
    }

    pqxx::work transaction(
        database_.getConnection());

    const auto result = transaction.exec_params(
        "INSERT INTO playlists (name, description) "
        "VALUES ($1, $2) "
        "RETURNING id",
        name,
        description);

    const std::int64_t id =
        result[0]["id"].as<std::int64_t>();

    transaction.commit();

    return id;
}

// --------------------------------------------------
// Rename playlist
// --------------------------------------------------

bool PlaylistRepository::rename(
    std::int64_t playlistId,
    const std::string &newName)
{
    if (newName.empty())
    {
        throw std::invalid_argument(
            "Playlist name cannot be empty.");
    }

    pqxx::work transaction(
        database_.getConnection());

    const auto result = transaction.exec_params(
        "UPDATE playlists "
        "SET name = $1 "
        "WHERE id = $2 "
        "RETURNING id",
        newName,
        playlistId);

    const bool renamed = !result.empty();

    transaction.commit();

    return renamed;
}

// --------------------------------------------------
// Get all playlists
// --------------------------------------------------

std::vector<PlaylistRecord> PlaylistRepository::getAll()
{
    pqxx::read_transaction transaction(
        database_.getConnection());

    const auto result = transaction.exec(
        "SELECT "
        "p.id, "
        "p.name, "
        "p.description, "
        "COUNT(pi.media_file_id) AS item_count "
        "FROM playlists p "
        "LEFT JOIN playlist_items pi "
        "ON p.id = pi.playlist_id "
        "GROUP BY p.id, p.name, p.description "
        "ORDER BY p.name");

    std::vector<PlaylistRecord> playlists;

    playlists.reserve(result.size());

    for (const auto &row : result)
    {
        PlaylistRecord record{
            row["id"].as<std::int64_t>(),
            row["name"].as<std::string>(),
            row["description"].as<std::string>(),
            row["item_count"].as<std::int64_t>()};

        playlists.push_back(std::move(record));
    }

    return playlists;
}

// --------------------------------------------------
// Get playlist contents
// --------------------------------------------------

std::vector<MediaRecord> PlaylistRepository::getItems(
    std::int64_t playlistId)
{
    pqxx::read_transaction transaction(
        database_.getConnection());

    const auto result = transaction.exec_params(
        "SELECT "
        "m.id, "
        "m.name, "
        "m.path, "
        "m.size "
        "FROM playlist_items pi "
        "JOIN media_files m "
        "ON m.id = pi.media_file_id "
        "WHERE pi.playlist_id = $1 "
        "ORDER BY pi.position",
        playlistId);

    std::vector<MediaRecord> records;

    records.reserve(result.size());

    for (const auto &row : result)
    {
        MediaFile file(
            row["name"].as<std::string>(),
            row["path"].as<std::string>(),
            row["size"].as<std::uintmax_t>());

        MediaRecord record{
            row["id"].as<std::int64_t>(),
            std::move(file)};

        records.push_back(std::move(record));
    }

    return records;
}

// --------------------------------------------------
// Add media to playlist
// --------------------------------------------------

bool PlaylistRepository::addMedia(
    std::int64_t playlistId,
    std::int64_t mediaId)
{
    pqxx::work transaction(
        database_.getConnection());

    // Lock the playlist row to safely calculate
    // the next position.
    const auto playlist = transaction.exec_params(
        "SELECT id FROM playlists "
        "WHERE id = $1 "
        "FOR UPDATE",
        playlistId);

    if (playlist.empty())
    {
        transaction.commit();
        return false;
    }

    const auto result = transaction.exec_params(
        "INSERT INTO playlist_items "
        "(playlist_id, media_file_id, position) "
        "SELECT $1, $2, "
        "COALESCE(MAX(position) + 1, 0) "
        "FROM playlist_items "
        "WHERE playlist_id = $1 "
        "ON CONFLICT (playlist_id, media_file_id) "
        "DO NOTHING "
        "RETURNING media_file_id",
        playlistId,
        mediaId);

    const bool added = !result.empty();

    transaction.commit();

    return added;
}

// --------------------------------------------------
// Remove media from playlist
// --------------------------------------------------

bool PlaylistRepository::removeMedia(
    std::int64_t playlistId,
    std::int64_t mediaId)
{
    pqxx::work transaction(
        database_.getConnection());

    const auto result = transaction.exec_params(
        "DELETE FROM playlist_items "
        "WHERE playlist_id = $1 "
        "AND media_file_id = $2 "
        "RETURNING media_file_id",
        playlistId,
        mediaId);

    const bool removed = !result.empty();

    transaction.commit();

    return removed;
}

// --------------------------------------------------
// Delete playlist
// --------------------------------------------------

bool PlaylistRepository::removePlaylist(
    std::int64_t playlistId)
{
    pqxx::work transaction(
        database_.getConnection());

    const auto result = transaction.exec_params(
        "DELETE FROM playlists "
        "WHERE id = $1 "
        "RETURNING id",
        playlistId);

    const bool removed = !result.empty();

    transaction.commit();

    return removed;
}
