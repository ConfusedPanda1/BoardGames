cmake_minimum_required(VERSION 3.20)
project(boardgames)

set(CMAKE_CXX_STANDARD 17)

add_executable(boardgames
        main.cpp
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
