cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

project(MusicCatalog VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(MUSIC_BUILD_TESTS "Build unit tests" ON)
option(MUSIC_BUILD_GUI "Build the window application" ON)

add_subdirectory(src)

if(MUSIC_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
