
cmake_minimum_required(VERSION 3.20)

project(SmartMediaHub
    VERSION 0.1.0
    DESCRIPTION "Intelligent file manager and media processor"
    LANGUAGES CXX
)

# Используем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Включаем тестирование
include(CTest)

# Основная библиотека приложения
add_library(smh_core
    src/core/AppInfo.cpp
)

target_include_directories(smh_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

# Основное приложение
add_executable(SmartMediaHub
    src/main.cpp
)

target_link_libraries(SmartMediaHub
    PRIVATE smh_core
)

# Предупреждения компилятора
if(MSVC)
    target_compile_options(smh_core PRIVATE /W4)
    target_compile_options(SmartMediaHub PRIVATE /W4)
else()
    target_compile_options(smh_core PRIVATE
        -Wall -Wextra -Wpedantic
    )

    target_compile_options(SmartMediaHub PRIVATE
        -Wall -Wextra -Wpedantic
    )
endif()

# Google Test
if(BUILD_TESTING)
    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )

    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

    FetchContent_MakeAvailable(googletest)

    add_executable(SmartMediaHubTests
        tests/test_main.cpp
    )

    target_link_libraries(SmartMediaHubTests
        PRIVATE
            smh_core
            GTest::gtest_main
    )

    include(GoogleTest)

    gtest_discover_tests(SmartMediaHubTests)
endif()
