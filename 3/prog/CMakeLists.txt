add_executable(net_server_program
    main.cpp
)

target_link_libraries(net_server_program PRIVATE classlib_lib)
target_compile_features(net_server_program PRIVATE cxx_std_17)
target_compile_options(net_server_program PRIVATE -Wall -Wextra -Wpedantic)

target_include_directories(net_server_program PRIVATE
    ${CMAKE_SOURCE_DIR}/classlib
    ${CMAKE_SOURCE_DIR}/template
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_custom_target(run
    COMMAND ./net_server_program
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/prog
    DEPENDS net_server_program
)

add_custom_target(valgrind
    COMMAND valgrind ./net_server_program
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/prog
    DEPENDS net_server_program
)

add_custom_target(leak_check
    COMMAND valgrind --leak-check=full ./net_server_program
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/prog
    DEPENDS net_server_program
)

install(TARGETS net_server_program DESTINATION bin)