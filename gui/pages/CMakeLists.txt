# gui/pages/CMakeLists.txt

set(PAGES_SRCS
  StartPage.cpp
  GamePage_ctor.cpp
  GamePage_events.cpp
  GamePage_render.cpp
)

add_library(gui_pages ${PAGES_SRCS})
target_include_directories(gui_pages PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(gui_pages PUBLIC core gui_ui)
