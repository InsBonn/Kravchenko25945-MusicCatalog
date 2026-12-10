cmake_minimum_required(VERSION 3.14 FATAL_ERROR)

project(MusicCatalog VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(MUSIC_BUILD_TESTS "Build unit tests" ON)
option(MUSIC_BUILD_GUI "Build the window application" ON)
option(MUSIC_ENABLE_COVERAGE "Compile with gcov information" OFF)

if(MUSIC_ENABLE_COVERAGE)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(--coverage -O0 -g)
        add_link_options(--coverage)
    else()
        message(WARNING "gcov coverage is supported by GCC and Clang only")
    endif()
endif()

add_subdirectory(src)

if(MUSIC_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
