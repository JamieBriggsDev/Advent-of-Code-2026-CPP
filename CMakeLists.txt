cmake_minimum_required(VERSION 3.30)
project(aoc2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# All solution and harness code, compiled once and shared by the app and the tests.
# OBJECT (not STATIC) so every Day's REGISTER_DAY object is linked in, even though
# nothing references it directly. CONFIGURE_DEPENDS picks up new files on the next build.
file(GLOB_RECURSE AOC_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/cpp/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/cpp/*.h"
)
add_library(aoc_lib OBJECT ${AOC_SOURCES})
target_include_directories(aoc_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/cpp")
target_compile_definitions(aoc_lib PUBLIC AOC_ROOT_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_options(aoc_lib PUBLIC $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra>)

add_executable(aoc2026 main.cpp)
target_link_libraries(aoc2026 PRIVATE aoc_lib)

enable_testing()
add_subdirectory(tests)
