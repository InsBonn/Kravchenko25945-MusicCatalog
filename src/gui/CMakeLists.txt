find_package(Qt5 COMPONENTS Widgets QUIET)

if(NOT Qt5Widgets_FOUND)
    message(WARNING "Qt5 Widgets not found, the window application is skipped")
    return()
endif()

set(CMAKE_AUTOMOC ON)

add_executable(music_gui
    main.cpp
    main_window.cpp
)

target_link_libraries(music_gui PRIVATE music_core Qt5::Widgets)
target_include_directories(music_gui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
