cmake_minimum_required(VERSION 3.23)

project(CPlusPaint)

find_package(SDL2 REQUIRED)

add_executable(program
  src/main.cpp
  src/graphics/renderer.cpp
  src/graphics/rect.cpp
  src/input/input.cpp
)

target_link_libraries(program PRIVATE SDL2::SDL2)
