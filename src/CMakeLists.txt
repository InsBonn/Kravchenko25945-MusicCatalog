set(CORE_SOURCES
    common/types.cpp
    common/errors.cpp
    model/entity.cpp
    model/person.cpp
    model/track.cpp
    model/album.cpp
    model/playlist.cpp
    catalog/catalog.cpp
    factory/entity_factory.cpp
    factory/catalog_loader.cpp
)

add_library(music_core STATIC ${CORE_SOURCES})

target_include_directories(music_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# the course requires warnings as errors, the switch names differ per compiler
if(MSVC)
    target_compile_options(music_core PRIVATE /W4 /WX /utf-8)
else()
    target_compile_options(music_core PRIVATE -Wall -Wextra -Werror)
endif()

add_executable(music_app main.cpp)
target_link_libraries(music_app PRIVATE music_core)

if(MUSIC_BUILD_GUI)
    add_subdirectory(gui)
endif()
