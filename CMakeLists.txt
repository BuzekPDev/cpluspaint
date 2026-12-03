cmake_minimum_required(VERSION 3.23)

project(CPlusPaint)

find_package(SDL2 REQUIRED)

add_executable(program WIN32 src/main.cpp)

target_sources(program
  PRIVATE
    src/main.cpp
)

target_link_options(program PRIVATE -static -static-libgcc -static-libstdc++)
# target_link_libraries(program PRIVATE SDL2::SDL2)
