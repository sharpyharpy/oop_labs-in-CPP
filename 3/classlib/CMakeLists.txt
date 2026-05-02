add_library(classlib_lib
    NetServer.cpp
    Packages.cpp
    TransmissionTable.cpp
    ServerController.cpp
    ServerService.cpp
    ServerView.cpp
)

target_include_directories(classlib_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/template
)

target_compile_features(classlib_lib PUBLIC cxx_std_20)
target_compile_options(classlib_lib PUBLIC -Wall -Wextra -Wpedantic)
target_link_libraries(classlib_lib PUBLIC template_lib)

install(TARGETS classlib_lib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    DESTINATION include/classlib
    FILES_MATCHING PATTERN "*.hpp"
    PATTERN "CMakeLists.txt" EXCLUDE
    PATTERN "*.cpp" EXCLUDE
)