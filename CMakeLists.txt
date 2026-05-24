cmake_minimum_required(VERSION 4.0)
project(untitled)

set(CMAKE_CXX_STANDARD 20)

# CLI calculator (original — untouched)
add_executable(untitled main.cpp)

# HTTP server that powers the GUI
add_executable(server server.cpp)
target_link_libraries(server ws2_32)
