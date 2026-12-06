
#include <gtest/gtest.h>

#include "core/MediaFile.h"
#include "core/Playlist.h"

#include <stdexcept>

TEST(MediaFileTest, CreatesMediaFile)
{
    MediaFile file("photo.jpg", "/media/photo.jpg", 1024);

    EXPECT_EQ(file.getName(), "photo.jpg");
    EXPECT_EQ(file.getPath(), "/media/photo.jpg");
    EXPECT_EQ(file.getExtension(), ".jpg");
    EXPECT_EQ(file.getSize(), 1024);
}

TEST(MediaFileTest, ComparesFilesByPath)
{
    MediaFile first("photo.jpg", "/media/photo.jpg", 1024);
    MediaFile second("copy.jpg", "/media/photo.jpg", 2048);
    MediaFile third("video.mp4", "/media/video.mp4", 4096);

    EXPECT_TRUE(first == second);
    EXPECT_TRUE(first != third);
}

TEST(MediaFileTest, RejectsEmptyName)
{
    EXPECT_THROW(
        MediaFile("", "/media/file.jpg", 1024),
        std::invalid_argument);
}

TEST(MediaFileTest, RejectsEmptyPath)
{
    EXPECT_THROW(
        MediaFile("photo.jpg", "", 1024),
        std::invalid_argument);
}

TEST(PlaylistTest, AddsFiles)
{
    Playlist playlist;

    playlist.add(
        MediaFile("photo.jpg", "/media/photo.jpg", 1024));

    playlist.add(
        MediaFile("video.mp4", "/media/video.mp4", 2048));

    EXPECT_EQ(playlist.getCount(), 2);
    EXPECT_FALSE(playlist.isEmpty());
}

TEST(PlaylistTest, RemovesFile)
{
    Playlist playlist;

    playlist.add(
        MediaFile("photo.jpg", "/media/photo.jpg", 1024));

    EXPECT_TRUE(playlist.remove("/media/photo.jpg"));
    EXPECT_EQ(playlist.getCount(), 0);
    EXPECT_TRUE(playlist.isEmpty());
}

TEST(PlaylistTest, ReturnsFileByIndex)
{
    Playlist playlist;

    playlist.add(
        MediaFile("photo.jpg", "/media/photo.jpg", 1024));

    EXPECT_EQ(playlist[0].getName(), "photo.jpg");
}

TEST(PlaylistTest, ThrowsForInvalidIndex)
{
    Playlist playlist;

    EXPECT_THROW(
        playlist[0],
        std::out_of_range);
}

TEST(PlaylistTest, ReturnsFalseWhenRemovingMissingFile)
{
    Playlist playlist;

    EXPECT_FALSE(
        playlist.remove("/media/missing.jpg"));
}
