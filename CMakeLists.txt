cmake_minimum_required(VERSION 3.10)
project(TerminalTetris CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -O2)
endif()

add_executable(tetris
    src/main.cpp
    src/Game.cpp
    src/Tetromino.cpp
    src/InputHandler.cpp
    src/Renderer.cpp
    src/ScoreManager.cpp
    src/Screens.cpp
)

target_include_directories(tetris PRIVATE include)
