
#include "database/Database.h"
#include "database/MediaRepository.h"
#include "core/MediaFile.h"

#include <gtest/gtest.h>
#include <cstdlib>
#include <memory>
#include <string>

class MediaRepositoryTest : public ::testing::Test
{
protected:
    std::unique_ptr<Database> database;
    std::unique_ptr<MediaRepository> repository;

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

            repository =
                std::make_unique<MediaRepository>(*database);

            auto &connection = database->getConnection();
            pqxx::work transaction(connection);

            transaction.exec(
                "DELETE FROM playlist_items");

            transaction.exec(
                "DELETE FROM media_files");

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
        if (repository && database)
        {
            try
            {
                pqxx::work transaction(
                    database->getConnection());

                transaction.exec(
                    "DELETE FROM playlist_items");

                transaction.exec(
                    "DELETE FROM media_files");

                transaction.commit();
            }
            catch (...)
            {
                // Не скрываем результат основного теста.
            }
        }
    }
};

TEST_F(MediaRepositoryTest, AddsAndRetrievesMediaFile)
{
    MediaFile file(
        "photo.jpg",
        "/media/photo.jpg",
        1024);

    const std::int64_t id = repository->add(file);

    ASSERT_GT(id, 0);

    const auto result = repository->getById(id);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->getName(), "photo.jpg");
    EXPECT_EQ(result->getPath(), "/media/photo.jpg");
    EXPECT_EQ(result->getSize(), 1024);
}

TEST_F(MediaRepositoryTest, ReturnsAllMediaFiles)
{
    repository->add(
        MediaFile("first.jpg", "/media/first.jpg", 100));

    repository->add(
        MediaFile("second.png", "/media/second.png", 200));

    const auto files = repository->getAll();

    ASSERT_EQ(files.size(), 2);
    EXPECT_EQ(files[0].getName(), "first.jpg");
    EXPECT_EQ(files[1].getName(), "second.png");
}

TEST_F(MediaRepositoryTest, SearchesMediaFilesByName)
{
    repository->add(
        MediaFile("summer_photo.jpg",
                  "/media/summer_photo.jpg", 100));

    repository->add(
        MediaFile("winter_photo.jpg",
                  "/media/winter_photo.jpg", 200));

    const auto files = repository->searchByName("summer");

    ASSERT_EQ(files.size(), 1);
    EXPECT_EQ(files[0].getName(), "summer_photo.jpg");
}

TEST_F(MediaRepositoryTest, ReturnsEmptyWhenFileDoesNotExist)
{
    EXPECT_FALSE(repository->getById(999999).has_value());
}

TEST_F(MediaRepositoryTest, RemovesMediaFile)
{
    const std::int64_t id = repository->add(
        MediaFile("delete.jpg", "/media/delete.jpg", 300));

    EXPECT_TRUE(repository->removeById(id));
    EXPECT_FALSE(repository->getById(id).has_value());
}

TEST_F(MediaRepositoryTest, ReturnsFalseWhenRemovingUnknownFile)
{
    EXPECT_FALSE(repository->removeById(999999));
}
