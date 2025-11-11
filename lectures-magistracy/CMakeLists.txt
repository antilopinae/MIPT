cmake_minimum_required(VERSION 3.10)
project(lectures-magistarcy VERSION 1.0 LANGUAGES CXX)

set_property(GLOBAL PROPERTY RULE_MESSAGES OFF)

set(CMAKE_BINARY_DIR_MAGISTARCY ${CMAKE_BINARY_DIR}/bin/lectures-magistarcy)

add_subdirectory(lecture1-strings)
add_subdirectory(lecture13-smartptrs)
