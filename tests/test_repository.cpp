#include <gtest/gtest.h>

#include "repositories/Repository.h"
#include "core/MediaFile.h"

#include <string>
#include <stdexcept>

TEST(RepositoryTest, StartsEmpty)
{
    Repository<int> repository;

    EXPECT_TRUE(repository.isEmpty());
    EXPECT_EQ(repository.getCount(), 0);
}

TEST(RepositoryTest, AddsElements)
{
    Repository<int> repository;

    repository.add(10);
    repository.add(20);
    repository.add(30);

    EXPECT_EQ(repository.getCount(), 3);
    EXPECT_FALSE(repository.isEmpty());
}

TEST(RepositoryTest, GetsElementByIndex)
{
    Repository<int> repository;

    repository.add(100);
    repository.add(200);

    EXPECT_EQ(repository.get(0), 100);
    EXPECT_EQ(repository[1], 200);
}

TEST(RepositoryTest, RemovesElement)
{
    Repository<int> repository;

    repository.add(10);
    repository.add(20);

    EXPECT_TRUE(repository.remove(0));
    EXPECT_EQ(repository.getCount(), 1);
    EXPECT_EQ(repository[0], 20);
}

TEST(RepositoryTest, RejectsInvalidRemoval)
{
    Repository<int> repository;

    repository.add(10);

    EXPECT_FALSE(repository.remove(5));
}

TEST(RepositoryTest, ThrowsForInvalidIndex)
{
    Repository<int> repository;

    EXPECT_THROW(
        repository.get(0),
        std::out_of_range);

    EXPECT_THROW(
        repository[0],
        std::out_of_range);
}

TEST(RepositoryTest, FindsElement)
{
    Repository<int> repository;

    repository.add(10);
    repository.add(20);
    repository.add(30);

    int *result = repository.find(
        [](int value)
        {
            return value == 20;
        });

    ASSERT_NE(result, nullptr);
    EXPECT_EQ(*result, 20);
}

TEST(RepositoryTest, ReturnsNullWhenElementNotFound)
{
    Repository<int> repository;

    repository.add(10);

    int *result = repository.find(
        [](int value)
        {
            return value == 100;
        });

    EXPECT_EQ(result, nullptr);
}

TEST(RepositoryTest, SupportsStringType)
{
    Repository<std::string> repository;

    repository.add("photo");
    repository.add("video");

    EXPECT_EQ(repository[0], "photo");
    EXPECT_EQ(repository[1], "video");
}

TEST(RepositoryTest, SupportsMediaFileType)
{
    Repository<MediaFile> repository;

    repository.add(
        MediaFile("photo.jpg", "/media/photo.jpg", 1024));

    repository.add(
        MediaFile("video.mp4", "/media/video.mp4", 2048));

    EXPECT_EQ(repository.getCount(), 2);
    EXPECT_EQ(repository[0].getName(), "photo.jpg");
    EXPECT_EQ(repository[1].getExtension(), ".mp4");
}

TEST(RepositoryTest, ClearsAllElements)
{
    Repository<int> repository;

    repository.add(10);
    repository.add(20);

    repository.clear();

    EXPECT_TRUE(repository.isEmpty());
    EXPECT_EQ(repository.getCount(), 0);
}

TEST(RepositoryTest, ReturnsAllElements)
{
    Repository<int> repository;

    repository.add(1);
    repository.add(2);
    repository.add(3);

    const auto &elements = repository.getAll();

    ASSERT_EQ(elements.size(), 3);
    EXPECT_EQ(elements[0], 1);
    EXPECT_EQ(elements[1], 2);
    EXPECT_EQ(elements[2], 3);
}
