
cmake_minimum_required(VERSION 3.16)

project(SmartMediaHub
    VERSION 0.7.0
    DESCRIPTION "Smart Media Hub - Media Library Management System"
    LANGUAGES C CXX
)

# --------------------------------------------------
# C++ standard
# --------------------------------------------------

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --------------------------------------------------
# Dependencies
# --------------------------------------------------

find_package(FLTK REQUIRED)

find_package(PkgConfig REQUIRED)

find_package(Threads REQUIRED)

pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)

pkg_check_modules(SDL2_MIXER REQUIRED IMPORTED_TARGET SDL2_mixer)

find_package(GTest REQUIRED)

# --------------------------------------------------
# FFmpeg
# --------------------------------------------------

pkg_check_modules(AVFORMAT REQUIRED IMPORTED_TARGET libavformat)
pkg_check_modules(AVCODEC REQUIRED IMPORTED_TARGET libavcodec)
pkg_check_modules(AVUTIL REQUIRED IMPORTED_TARGET libavutil)
pkg_check_modules(SWSCALE REQUIRED IMPORTED_TARGET libswscale)
pkg_check_modules(SWRESAMPLE REQUIRED IMPORTED_TARGET libswresample)

# --------------------------------------------------
# ODB
# --------------------------------------------------

find_program(ODB_COMPILER odb)

if(NOT ODB_COMPILER)
    message(FATAL_ERROR "ODB compiler not found")
endif()

find_library(ODB_LIBRARY NAMES odb)
find_library(ODB_PGSQL_LIBRARY NAMES odb-pgsql)

if(NOT ODB_LIBRARY)
    message(FATAL_ERROR "ODB library not found")
endif()

if(NOT ODB_PGSQL_LIBRARY)
    message(FATAL_ERROR "ODB PostgreSQL library not found")
endif()

message(STATUS "ODB compiler: ${ODB_COMPILER}")
message(STATUS "ODB library: ${ODB_LIBRARY}")
message(STATUS "ODB PostgreSQL library: ${ODB_PGSQL_LIBRARY}")

# --------------------------------------------------
# ODB code generation
# --------------------------------------------------

set(ODB_GENERATED_DIR
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)

file(MAKE_DIRECTORY ${ODB_GENERATED_DIR})

set(ODB_GENERATED_HEADER
    ${ODB_GENERATED_DIR}/Equipment-odb.hxx
)

set(ODB_GENERATED_INLINE
    ${ODB_GENERATED_DIR}/Equipment-odb.ixx
)

set(ODB_GENERATED_SOURCE
    ${ODB_GENERATED_DIR}/Equipment-odb.cxx
)

add_custom_command(
    OUTPUT
        ${ODB_GENERATED_HEADER}
        ${ODB_GENERATED_INLINE}
        ${ODB_GENERATED_SOURCE}

    COMMAND
        ${ODB_COMPILER}
        -d pgsql
        --std c++11
        -I${PROJECT_SOURCE_DIR}/include
        -o ${ODB_GENERATED_DIR}
        ${PROJECT_SOURCE_DIR}/include/equipment/Equipment.h

    DEPENDS
        ${PROJECT_SOURCE_DIR}/include/equipment/Equipment.h

    COMMENT "Generating ODB mapping for Equipment"

    VERBATIM
)

# --------------------------------------------------
# Core library
# --------------------------------------------------

add_library(smh_core
    src/core/AppInfo.cpp
    src/core/MediaFile.cpp
    src/core/Playlist.cpp

    src/tasks/Task.cpp
    src/tasks/TaskManager.cpp

    src/database/Database.cpp
    src/database/MediaRepository.cpp
    src/database/PlaylistRepository.cpp

    src/equipment/Equipment.cpp

    ${ODB_GENERATED_SOURCE}
)

target_include_directories(smh_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include

    PRIVATE
        ${PROJECT_SOURCE_DIR}/include/equipment
        ${ODB_GENERATED_DIR}
)

target_link_libraries(smh_core
    PUBLIC
        PkgConfig::PQXX
        ${ODB_PGSQL_LIBRARY}
        ${ODB_LIBRARY}
)

# --------------------------------------------------
# Main application
# --------------------------------------------------

add_executable(SmartMediaHub
    src/main.cpp
    src/gui/MainWindow.cpp
    src/audio/AudioPlayer.cpp
    src/video/VideoPlayer.cpp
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
        PkgConfig::SDL2
        PkgConfig::SDL2_MIXER
        Threads::Threads

        # FFmpeg libraries
        PkgConfig::AVFORMAT
        PkgConfig::AVCODEC
        PkgConfig::AVUTIL
        PkgConfig::SWSCALE
        PkgConfig::SWRESAMPLE
)

# --------------------------------------------------
# Tests
# --------------------------------------------------

enable_testing()

add_executable(smh_tests
    tests/test_main.cpp
    tests/test_media.cpp
    tests/test_repository.cpp
    tests/test_task_manager.cpp
    tests/test_media_repository.cpp
    tests/test_playlist_repository.cpp
)

target_include_directories(smh_tests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(smh_tests
    PRIVATE
        smh_core
        GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(smh_tests)

# --------------------------------------------------
# Database connection test
# --------------------------------------------------

add_executable(smh_database_test
    tests/test_database_connection.cpp
)

target_link_libraries(smh_database_test
    PRIVATE
        smh_core
)

# --------------------------------------------------
# Audio player test
# --------------------------------------------------

add_executable(smh_audio_test
    tests/test_audio_player.cpp
    src/audio/AudioPlayer.cpp
)

target_include_directories(smh_audio_test
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(smh_audio_test
    PRIVATE
        PkgConfig::SDL2
        PkgConfig::SDL2_MIXER
)

# --------------------------------------------------
# Build information
# --------------------------------------------------

message(STATUS "----------------------------------------")
message(STATUS "Smart Media Hub version: ${PROJECT_VERSION}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "FLTK found")
message(STATUS "libpqxx found: ${PQXX_VERSION}")
message(STATUS "SDL2 found: ${SDL2_VERSION}")
message(STATUS "SDL2_mixer found: ${SDL2_MIXER_VERSION}")
message(STATUS "FFmpeg avformat: ${AVFORMAT_VERSION}")
message(STATUS "FFmpeg avcodec: ${AVCODEC_VERSION}")
message(STATUS "FFmpeg avutil: ${AVUTIL_VERSION}")
message(STATUS "FFmpeg swscale: ${SWSCALE_VERSION}")
message(STATUS "FFmpeg swresample: ${SWRESAMPLE_VERSION}")
message(STATUS "Google Test found")
message(STATUS "Threads found")
message(STATUS "ODB integration enabled")
message(STATUS "----------------------------------------")
