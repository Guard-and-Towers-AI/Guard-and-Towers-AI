cmake_minimum_required(VERSION 3.10)
project(WorldAbstractGames LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# GoogleTest einbinden
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
# Für neuere CMake-Versionen sicher:
set(FETCHCONTENT_QUIET OFF)
set(BUILD_GMOCK OFF)
set(INSTALL_GTEST OFF)
FetchContent_MakeAvailable(googletest)


enable_testing()

# Core library
add_library(core
    src/Board.cpp
    src/MoveGenerator.cpp
)
target_include_directories(core PUBLIC src)

# Hauptprogramm
add_executable(wag
    src/main.cpp
)
target_link_libraries(wag PRIVATE core)

# GoogleTest Tests
add_executable(test_movegen tests/test_board.cpp)
target_link_libraries(test_movegen PRIVATE core gtest_main)

include(GoogleTest)
gtest_discover_tests(test_movegen)

# Benchmark bleibt wie gehabt
add_executable(bench_movegen bench/benchmark.cpp)
target_link_libraries(bench_movegen PRIVATE core)
add_custom_target(benchmark COMMAND bench_movegen DEPENDS bench_movegen WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
