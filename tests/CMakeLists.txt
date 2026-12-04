find_package(GTest CONFIG QUIET)

if(NOT GTest_FOUND)
    # no system package, for example on Windows: download GoogleTest once
    include(FetchContent)
    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(music_tests
    test_entity.cpp
    test_track.cpp
    test_person.cpp
    test_album.cpp
    test_playlist.cpp
    test_repository.cpp
    test_catalog.cpp
    test_loader.cpp
)

target_link_libraries(music_tests PRIVATE music_core GTest::gtest_main)
target_include_directories(music_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/include)

include(GoogleTest)
gtest_discover_tests(music_tests)
