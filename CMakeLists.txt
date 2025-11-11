cmake_minimum_required(VERSION 3.10)
project(MyApp VERSION 1.0 LANGUAGES CXX)

set_property(GLOBAL PROPERTY RULE_MESSAGES OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_executable(my_app main.cpp)

add_subdirectory(lectures-baccalaureate)
add_subdirectory(lectures-magistracy)
