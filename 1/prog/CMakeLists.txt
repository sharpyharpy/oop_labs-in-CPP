
add_executable(graph_program main.cpp functions.cpp)
target_compile_options(graph_program PRIVATE -Wall -Wextra -Wpedantic)

target_link_libraries(graph_program PRIVATE graph_lib)
target_include_directories(graph_program PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/graph_lib)

add_custom_target(run COMMAND ./graph_program WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/prog DEPENDS graph_program)
add_custom_target(valgrind COMMAND valgrind ./graph_program WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/prog DEPENDS graph_program)
add_custom_target(leak_check COMMAND valgrind --leak-check=full ./graph_program WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/prog DEPENDS graph_program)

install(TARGETS graph_program DESTINATION bin)

