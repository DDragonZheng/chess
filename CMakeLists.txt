cmake_minimum_required(VERSION 3.16)
project(TicTacToe LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(tictactoe
    src/main.cpp
    src/TicTacToe.cpp
    src/AIPlayer.cpp
)

target_include_directories(tictactoe PRIVATE include)
