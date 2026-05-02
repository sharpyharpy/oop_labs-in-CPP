
set(GRAPH_SOURCE graph_lib.cpp)

add_library(graph_lib ${GRAPH_SOURCE})
target_compile_options(graph_lib PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(graph_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

install(TARGETS graph_lib ARCHIVE DESTINATION lib LIBRARY DESTINATION lib RUNTIME DESTINATION bin)
install(FILES graph_lib.hpp DESTINATION include)
