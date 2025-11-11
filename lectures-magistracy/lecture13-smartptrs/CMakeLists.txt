cmake_minimum_required(VERSION 3.10)
project(lectures-magistarcy VERSION 1.0 LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR_MAGISTARCY}/lecture13-smartptrs)

# add_library(smartptrs smrtptrs.cpp)

add_executable(app13 main.cpp)
target_include_directories(app13 PRIVATE hw)
# target_link_libraries(app13 PRIVATE smartptrs)
