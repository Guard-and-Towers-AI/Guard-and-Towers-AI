# src/ai/CMakeLists.txt

cmake_minimum_required(VERSION 3.10)
project(ai_lib)

add_library(ai_lib
  AI.hpp
  RandomAI.cpp
  AlphaBetaAI.cpp    # ist jetzt dabei
)

target_include_directories(ai_lib PUBLIC 
  ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(ai_lib PUBLIC
  core                # Board, MoveGenerator
)
