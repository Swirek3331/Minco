#tego też
cmake_minimum_required(VERSION 3.25)
project(minco LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 REQUIRED CONFIG)
find_package(SDL3_image REQUIRED CONFIG)
find_package(SDL3_ttf REQUIRED CONFIG)

add_executable(minco
  src/main.cpp
  src/Game.cpp
  src/AssetManager.cpp
)

set_target_properties(minco PROPERTIES
  CXX_STANDARD 20
  CXX_STANDARD_REQUIRED ON
  CXX_EXTENSIONS OFF
)

target_link_libraries(minco PRIVATE
  SDL3::SDL3
  SDL3_image::SDL3_image
  SDL3_ttf::SDL3_ttf
)

if(MSVC)
  target_compile_options(minco PRIVATE /W4)
else()
  target_compile_options(minco PRIVATE -Wall -Wextra -Wpedantic)
endif()

install(TARGETS minco RUNTIME DESTINATION bin)