cmake_minimum_required(VERSION 3.30.5)
project(aoc2026)

set(CMAKE_CXX_STANDARD 26)

file(GLOB_RECURSE SOURCE_FILES
        "cpp/*.cpp"
        "cpp/*.h"
)

add_executable(aoc2026 main.cpp ${SOURCE_FILES})

add_subdirectory(googletest)
