cmake_minimum_required(VERSION 3.20)
project(boardgames)

set(CMAKE_CXX_STANDARD 17)

add_executable(boardgames
        main.cpp
        XO_Game.cpp
        infinite_XO.cpp
)
