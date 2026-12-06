#tego też
cmake_minimum_required(VERSION 3.25)
project(minco LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 REQUIRED CONFIG)


add_executable(minco src/main.cpp)
target_link_libraries(minco PRIVATE SDL3::SDL3)

if(MSVC)
  target_compile_options(minco PRIVATE /W4)
else()
  target_compile_options(minco PRIVATE -Wall -Wextra -Wpedantic)
endif()

install(TARGETS minco RUNTIME DESTINATION bin)