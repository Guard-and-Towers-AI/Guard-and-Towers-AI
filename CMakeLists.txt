cmake_minimum_required(VERSION 3.10)
project(GuardAndTowersAI LANGUAGES CXX)

# 1) C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 2) SFML
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# 3) Core‐Library
add_library(core
  src/Board.cpp
  src/MoveGenerator.cpp
)
target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# 4) Benchmark
add_executable(bench_movegen bench/benchmark.cpp)
target_link_libraries(bench_movegen PRIVATE core)
add_custom_target(benchmark
  DEPENDS bench_movegen
  COMMAND bench_movegen
)

# 5) Unit‐Tests (GoogleTest)
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
set(FETCHCONTENT_QUIET OFF)
FetchContent_MakeAvailable(googletest)
enable_testing()

add_executable(test_movegen tests/test_board.cpp)
target_link_libraries(test_movegen PRIVATE core gtest_main)
include(GoogleTest)
gtest_discover_tests(test_movegen)

# 6) SFML-GUI
file(GLOB_RECURSE GUI_SOURCES
  ${CMAKE_CURRENT_SOURCE_DIR}/gui/*.cpp
)

# 7) Konsolen‐App „wag“
add_executable(wag
  src/console_main.cpp
)
target_link_libraries(wag PRIVATE core)



add_executable(guard_and_towers ${GUI_SOURCES})

target_include_directories(guard_and_towers PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/src         # für Board.hpp, MoveGenerator.hpp
  ${CMAKE_CURRENT_SOURCE_DIR}/gui         # optional, wenn du #include "main.hpp" etc.
  ${CMAKE_CURRENT_SOURCE_DIR}/gui/pages   # für GamePage.hpp
  ${CMAKE_CURRENT_SOURCE_DIR}/gui/ui      # für TextField.hpp
)
target_link_libraries(guard_and_towers PRIVATE
  core
  sfml-graphics
  sfml-window
  sfml-system
)
