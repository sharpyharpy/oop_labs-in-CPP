add_executable(dice_program main.cpp functions.cpp)
target_compile_options(dice_program PRIVATE -Wall -Wextra -Wpedantic)

target_link_libraries(dice_program PRIVATE dice_lib)
target_include_directories(dice_program PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/dice_lib)

add_custom_target(run COMMAND ./dice_program WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/prog DEPENDS dice_program)
add_custom_target(valgrind COMMAND valgrind ./dice_program WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/prog DEPENDS dice_program)
add_custom_target(leak_check COMMAND valgrind --leak-check=full ./dice_program WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/prog DEPENDS dice_program)

install(TARGETS dice_program DESTINATION bin)