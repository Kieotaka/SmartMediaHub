
#include <gtest/gtest.h>

#include "core/AppInfo.h"

// Проверяем название приложения
TEST(AppInfoTest, ReturnsCorrectApplicationName)
{
    EXPECT_EQ(
        AppInfo::name(),
        "Smart Media Hub");
}

// Проверяем версию
TEST(AppInfoTest, ReturnsCorrectVersion)
{
    EXPECT_EQ(
        AppInfo::version(),
        "0.1.0");
}

// Проверяем статус приложения
TEST(AppInfoTest, ReturnsCorrectStatus)
{
    EXPECT_EQ(
        AppInfo::status(),
        "Development");
}
