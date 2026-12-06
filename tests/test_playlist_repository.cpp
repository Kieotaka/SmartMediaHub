
#include "database/Database.h"
#include "database/MediaRepository.h"
#include "database/PlaylistRepository.h"

#include <gtest/gtest.h>

#include <cstdlib>
#include <memory>
#include <stdexcept>

class PlaylistRepositoryTest : public ::testing::Test
{
protected:
    std::unique_ptr<Database> database;
    std::unique_ptr<MediaRepository> mediaRepository;
    std::unique_ptr<PlaylistRepository> playlistRepository;

    void SetUp() override
    {
        const char *connectionString =
            std::getenv("SMH_DB_CONNECTION");

        if (connectionString == nullptr)
        {
            GTEST_SKIP() << "SMH_DB_CONNECTION is not set.";
        }

        try
        {
            database = std::make_unique<Database>(
                connectionString);

            mediaRepository =
                std::make_unique<MediaRepository>(*database);

            playlistRepository =
                std::make_unique<PlaylistRepository>(*database);

            pqxx::work transaction(
                database->getConnection());

            transaction.exec("DELETE FROM playlists");
            transaction.exec("DELETE FROM media_files");

            transaction.commit();
        }
        catch (const std::exception &exception)
        {
            FAIL() << "Database setup failed: "
                   << exception.what();
        }
    }

    void TearDown() override
    {
        if (!database)
            return;

        try
        {
            pqxx::work transaction(
                database->getConnection());

            transaction.exec("DELETE FROM playlists");
            transaction.exec("DELETE FROM media_files");

            transaction.commit();
        }
        catch (...)
        {
            // Keep the original test result.
        }
    }
};

TEST_F(PlaylistRepositoryTest, CreatesPlaylist)
{
    const auto id = playlistRepository->create(
        "Favorites",
        "My favorite media");

    EXPECT_GT(id, 0);

    const auto playlists = playlistRepository->getAll();

    ASSERT_EQ(playlists.size(), 1);
    EXPECT_EQ(playlists[0].name, "Favorites");
    EXPECT_EQ(playlists[0].description, "My favorite media");
    EXPECT_EQ(playlists[0].itemCount, 0);
}

TEST_F(PlaylistRepositoryTest, RejectsEmptyPlaylistName)
{
    EXPECT_THROW(
        playlistRepository->create(""),
        std::invalid_argument);
}

TEST_F(PlaylistRepositoryTest, RenamesPlaylist)
{
    const auto id = playlistRepository->create("Old name");

    EXPECT_TRUE(
        playlistRepository->rename(id, "New name"));

    const auto playlists = playlistRepository->getAll();

    ASSERT_EQ(playlists.size(), 1);
    EXPECT_EQ(playlists[0].name, "New name");
}

TEST_F(PlaylistRepositoryTest, AddsMediaToPlaylist)
{
    const auto playlistId =
        playlistRepository->create("Music");

    const auto mediaId = mediaRepository->add(
        MediaFile(
            "song.mp3",
            "/test/song.mp3",
            2048));

    EXPECT_TRUE(
        playlistRepository->addMedia(
            playlistId, mediaId));

    const auto items =
        playlistRepository->getItems(playlistId);

    ASSERT_EQ(items.size(), 1);
    EXPECT_EQ(items[0].id, mediaId);
    EXPECT_EQ(items[0].file.getName(), "song.mp3");
}

TEST_F(PlaylistRepositoryTest, DoesNotAddDuplicateMedia)
{
    const auto playlistId =
        playlistRepository->create("Music");

    const auto mediaId = mediaRepository->add(
        MediaFile(
            "song.mp3",
            "/test/song.mp3",
            2048));

    EXPECT_TRUE(
        playlistRepository->addMedia(
            playlistId, mediaId));

    EXPECT_FALSE(
        playlistRepository->addMedia(
            playlistId, mediaId));

    EXPECT_EQ(
        playlistRepository->getItems(playlistId).size(),
        1);
}

TEST_F(PlaylistRepositoryTest, PreservesMediaOrder)
{
    const auto playlistId =
        playlistRepository->create("Music");

    const auto firstId = mediaRepository->add(
        MediaFile("first.mp3", "/test/first.mp3", 100));

    const auto secondId = mediaRepository->add(
        MediaFile("second.mp3", "/test/second.mp3", 200));

    playlistRepository->addMedia(playlistId, firstId);
    playlistRepository->addMedia(playlistId, secondId);

    const auto items =
        playlistRepository->getItems(playlistId);

    ASSERT_EQ(items.size(), 2);
    EXPECT_EQ(items[0].id, firstId);
    EXPECT_EQ(items[1].id, secondId);
}

TEST_F(PlaylistRepositoryTest, RemovesMediaFromPlaylist)
{
    const auto playlistId =
        playlistRepository->create("Music");

    const auto mediaId = mediaRepository->add(
        MediaFile("song.mp3", "/test/song.mp3", 100));

    playlistRepository->addMedia(playlistId, mediaId);

    EXPECT_TRUE(
        playlistRepository->removeMedia(
            playlistId, mediaId));

    EXPECT_TRUE(
        playlistRepository->getItems(playlistId).empty());
}

TEST_F(PlaylistRepositoryTest, DeletesPlaylist)
{
    const auto playlistId =
        playlistRepository->create("Temporary");

    EXPECT_TRUE(
        playlistRepository->removePlaylist(playlistId));

    EXPECT_TRUE(
        playlistRepository->getAll().empty());
}

TEST_F(PlaylistRepositoryTest, DeletingPlaylistRemovesItsItems)
{
    const auto playlistId =
        playlistRepository->create("Temporary");

    const auto mediaId = mediaRepository->add(
        MediaFile("song.mp3", "/test/song.mp3", 100));

    playlistRepository->addMedia(playlistId, mediaId);

    EXPECT_TRUE(
        playlistRepository->removePlaylist(playlistId));

    const auto result = playlistRepository->getItems(playlistId);

    EXPECT_TRUE(result.empty());
}
