cmake_minimum_required(VERSION 3.10)
project(net_server_project)

option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

add_subdirectory(template)
add_subdirectory(classlib)
add_subdirectory(prog)
add_subdirectory(tests)