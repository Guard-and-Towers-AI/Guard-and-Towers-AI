# gui/CMakeLists.txt

# erst die kleinen Bibliotheken im ui und pages
add_subdirectory(ui)
add_subdirectory(pages)

# dann unser Executable
add_executable(guard_and_towers main.cpp)

target_include_directories(guard_and_towers PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${CMAKE_CURRENT_SOURCE_DIR}/ui
  ${CMAKE_CURRENT_SOURCE_DIR}/pages
  ${CMAKE_SOURCE_DIR}/src    # für die core‑Headers
)

# hier verlinken wir core, ui‑Widgets und pages‑Logik und SFML
target_link_libraries(guard_and_towers PRIVATE
  core
  gui_ui
  gui_pages
  sfml-graphics
  sfml-window
  sfml-system
)
