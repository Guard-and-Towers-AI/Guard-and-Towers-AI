cmake_minimum_required(VERSION 3.10)
project(WorldAbstractGames LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_library(core
    src/Board.cpp
    src/MoveGenerator.cpp
)
target_include_directories(core PUBLIC src)

add_executable(wag
    src/main.cpp
)
target_link_libraries(wag PRIVATE core)

# Catch2‑Test
add_executable(test_movegen tests/test_board.cpp)
target_link_libraries(test_movegen PRIVATE core)
add_test(NAME MoveGenTests COMMAND test_movegen)


# Benchmark executable
add_executable(bench_movegen bench/benchmark.cpp)
target_link_libraries(bench_movegen PRIVATE core)
add_custom_target(benchmark COMMAND bench_movegen DEPENDS bench_movegen WORKING_DIRECTORY ${CMAKE_BINARY_DIR})