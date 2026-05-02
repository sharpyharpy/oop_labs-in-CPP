cmake_minimum_required(VERSION 3.10)
project(Graph_project)

option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

add_subdirectory(graph_lib)
add_subdirectory(prog)
