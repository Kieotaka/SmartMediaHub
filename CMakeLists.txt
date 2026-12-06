
cmake_minimum_required(VERSION 3.20)

project(SmartMediaHub
    VERSION 0.3.0
    DESCRIPTION "Intelligent file manager and media processor"
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

# FLTK
find_package(FLTK REQUIRED)

# Core library
add_library(smh_core
    src/core/AppInfo.cpp
    src/core/MediaFile.cpp
    src/core/Playlist.cpp
    src/tasks/Task.cpp
    src/tasks/TaskManager.cpp
)

target_include_directories(smh_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

# Main GUI application
add_executable(SmartMediaHub
    src/main.cpp
    src/gui/MainWindow.cpp
)

target_include_directories(SmartMediaHub
    PRIVATE
        ${FLTK_INCLUDE_DIR}
        ${FLTK_INCLUDE_DIRS}
)

target_link_libraries(SmartMediaHub
    PRIVATE
        smh_core
        ${FLTK_LIBRARIES}
)

# Compiler warnings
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

# Tests
if(BUILD_TESTING)
    include(FetchContent)

    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    )

    FetchContent_MakeAvailable(googletest)

    add_executable(SmartMediaHubTests
        tests/test_main.cpp
        tests/test_media.cpp
        tests/test_repository.cpp
        tests/test_task_manager.cpp
    )

    target_link_libraries(SmartMediaHubTests
        PRIVATE
            smh_core
            GTest::gtest_main
    )

    include(GoogleTest)

    gtest_discover_tests(SmartMediaHubTests)
endif()
