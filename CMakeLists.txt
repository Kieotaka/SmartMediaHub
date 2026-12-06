
cmake_minimum_required(VERSION 3.16)

project(SmartMediaHub
    VERSION 0.6.0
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
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

find_package(GTest REQUIRED)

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
)

target_include_directories(smh_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(smh_core
    PUBLIC
        PkgConfig::PQXX
)

# --------------------------------------------------
# Main application
# --------------------------------------------------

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
# Build information
# --------------------------------------------------

message(STATUS "Smart Media Hub version: ${PROJECT_VERSION}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "FLTK found")
message(STATUS "libpqxx found: ${PQXX_VERSION}")
message(STATUS "Google Test found")
add_executable(smh_database_test
    tests/test_database_connection.cpp
)

target_link_libraries(smh_database_test
    PRIVATE
        smh_core
)