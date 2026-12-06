#include "grep/ParallelGrep.h"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace {

class ParallelGrepTest : public ::testing::Test {
protected:
    std::filesystem::path test_dir;

    void SetUp() override {
        test_dir = std::filesystem::temp_directory_path()
                   / "smh_parallel_grep_tests";

        std::filesystem::create_directories(test_dir);
    }

    void TearDown() override {
        std::error_code error;
        std::filesystem::remove_all(test_dir, error);
    }

    std::string create_file(
        const std::string& filename,
        const std::string& content
    ) {
        auto path = test_dir / filename;

        std::ofstream file(path);
        file << content;
        file.close();

        return path.string();
    }
};

TEST_F(ParallelGrepTest, FindsMatchingLines) {
    auto file = create_file(
        "first.txt",
        "hello world\n"
        "goodbye world\n"
        "hello again\n"
    );

    auto results = smh::ParallelGrep::search(
        {file},
        "hello",
        2
    );

    ASSERT_EQ(results.size(), 2u);

    EXPECT_EQ(results[0].line_number, 1u);
    EXPECT_EQ(results[0].line, "hello world");

    EXPECT_EQ(results[1].line_number, 3u);
    EXPECT_EQ(results[1].line, "hello again");
}

TEST_F(ParallelGrepTest, SearchesMultipleFiles) {
    auto file1 = create_file(
        "first.txt",
        "apple\nbanana\napple pie\n"
    );

    auto file2 = create_file(
        "second.txt",
        "orange\napple juice\n"
    );

    auto results = smh::ParallelGrep::search(
        {file1, file2},
        "apple",
        2
    );

    ASSERT_EQ(results.size(), 3u);

    EXPECT_EQ(results[0].file_path, file1);
    EXPECT_EQ(results[1].file_path, file1);
    EXPECT_EQ(results[2].file_path, file2);
}

TEST_F(ParallelGrepTest, ReturnsEmptyForNoMatches) {
    auto file = create_file(
        "empty_result.txt",
        "apple\nbanana\norange\n"
    );

    auto results = smh::ParallelGrep::search(
        {file},
        "grape",
        2
    );

    EXPECT_TRUE(results.empty());
}

TEST_F(ParallelGrepTest, ReturnsEmptyForEmptyPattern) {
    auto file = create_file(
        "pattern.txt",
        "hello\nworld\n"
    );

    auto results = smh::ParallelGrep::search(
        {file},
        "",
        2
    );

    EXPECT_TRUE(results.empty());
}

TEST_F(ParallelGrepTest, ReturnsEmptyForMissingFile) {
    auto missing_file = (test_dir / "missing.txt").string();

    auto results = smh::ParallelGrep::search(
        {missing_file},
        "hello",
        2
    );

    EXPECT_TRUE(results.empty());
}

TEST_F(ParallelGrepTest, HandlesZeroThreadCount) {
    auto file = create_file(
        "zero_threads.txt",
        "hello\nworld\nhello again\n"
    );

    auto results = smh::ParallelGrep::search(
        {file},
        "hello",
        0
    );

    EXPECT_EQ(results.size(), 2u);
}

TEST_F(ParallelGrepTest, HandlesMoreThreadsThanFiles) {
    auto file = create_file(
        "many_threads.txt",
        "test one\ntest two\n"
    );

    auto results = smh::ParallelGrep::search(
        {file},
        "test",
        16
    );

    EXPECT_EQ(results.size(), 2u);
}

TEST_F(ParallelGrepTest, HandlesEmptyFileList) {
    auto results = smh::ParallelGrep::search(
        {},
        "hello",
        4
    );

    EXPECT_TRUE(results.empty());
}

TEST_F(ParallelGrepTest, ResultsAreSortedByFileAndLine) {
    auto file_b = create_file(
        "b.txt",
        "match\nmatch\n"
    );

    auto file_a = create_file(
        "a.txt",
        "match\nother\nmatch\n"
    );

    auto results = smh::ParallelGrep::search(
        {file_b, file_a},
        "match",
        4
    );

    ASSERT_EQ(results.size(), 4u);

    EXPECT_EQ(results[0].file_path, file_a);
    EXPECT_EQ(results[0].line_number, 1u);

    EXPECT_EQ(results[1].file_path, file_a);
    EXPECT_EQ(results[1].line_number, 3u);

    EXPECT_EQ(results[2].file_path, file_b);
    EXPECT_EQ(results[2].line_number, 1u);

    EXPECT_EQ(results[3].file_path, file_b);
    EXPECT_EQ(results[3].line_number, 2u);
}

} // namespace
