cmake_minimum_required(VERSION 3.10)
project(lectures-magistarcy VERSION 1.0 LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR_MAGISTARCY}/lecture1-strings)

add_library(cstring cstring.cpp)

add_executable(app main.cpp)
target_include_directories(app PRIVATE hw)
target_link_libraries(app PRIVATE cstring)
