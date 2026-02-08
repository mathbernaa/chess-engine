cmake_minimum_required(VERSION 3.15...3.31)

set(CMAKE_CXX_STANDARD 20)

project(ChessEngine)

include_directories(src)

add_executable(ChessEngine
    src/board.cpp
    src/piece.cpp
    src/player.cpp
    src/main.cpp
    src/eval.cpp
    src/search.cpp
    src/zobrist.cpp
    src/opening_moves.cpp
)

