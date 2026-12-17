cmake_minimum_required(VERSION 3.20)
project(boardgames)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(GAME_SOURCES
        infinite_XO.cpp
        Memory_Game.cpp
        SUS.cpp
        Diamond_Game.cpp
        FiveByFive_Game.cpp
        Misere_Game.cpp
        Numerical_Game.cpp
        WordBoard_Game.cpp
        Fourinarow.cpp
        FourByFour_Game.cpp
        Pyramid_Game.cpp
)

add_executable(boardgames
        A3_S5-S6_Part2_Esraa_20251004-20251092-20251190-20251326.cpp
        ${GAME_SOURCES}
)

find_package(QT NAMES Qt6 Qt5 QUIET COMPONENTS Widgets)
if(QT_FOUND)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTOUIC ON)
    set(CMAKE_AUTORCC ON)

    add_executable(boardgames_gui
            gui_main.cpp
            mainwindow.h
            mainwindow.cpp
            ${GAME_SOURCES}
    )

    target_link_libraries(boardgames_gui PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
endif()

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/dic.txt ${CMAKE_CURRENT_BINARY_DIR}/dic.txt COPYONLY)
