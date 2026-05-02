cmake_minimum_required(VERSION 3.10)
find_package(Catch2 3.4.0 REQUIRED)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fprofile-arcs -ftest-coverage")

set(CLASS_LIB_SOURCES
    ${CMAKE_SOURCE_DIR}/classlib/NetServer.cpp
    ${CMAKE_SOURCE_DIR}/classlib/Packages.cpp
    ${CMAKE_SOURCE_DIR}/classlib/TransmissionTable.cpp
    ${CMAKE_SOURCE_DIR}/classlib/ServerController.cpp
    ${CMAKE_SOURCE_DIR}/classlib/ServerService.cpp
    ${CMAKE_SOURCE_DIR}/classlib/ServerView.cpp
)

add_library(classlib_coverage STATIC ${CLASS_LIB_SOURCES})

target_compile_options(classlib_coverage PRIVATE -fprofile-arcs -ftest-coverage)

target_include_directories(classlib_coverage PRIVATE
    ${CMAKE_SOURCE_DIR}/classlib
    ${CMAKE_SOURCE_DIR}/template
)

add_executable(net_server_tests
    test_all.cpp
    template_testing.cpp
    packages_testing.cpp
    transmissiontable_testing.cpp
    netserver_testing.cpp
)

target_compile_options(net_server_tests PRIVATE -fprofile-arcs -ftest-coverage)
target_link_options(net_server_tests PRIVATE -fprofile-arcs -ftest-coverage)

target_link_libraries(net_server_tests PRIVATE
    classlib_coverage
    Catch2::Catch2WithMain
)

target_compile_features(net_server_tests PRIVATE cxx_std_20)
target_compile_options(net_server_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)

target_include_directories(net_server_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/classlib
    ${CMAKE_SOURCE_DIR}/template
    ${CMAKE_CURRENT_SOURCE_DIR}
)

find_program(GCOVR_PATH gcovr)
find_program(GCOV_PATH gcov)

if(GCOVR_PATH AND GCOV_PATH)
    add_custom_target(coverage
        COMMAND $<TARGET_FILE:net_server_tests> || echo "Tests completed"
        COMMAND ${GCOVR_PATH} 
            --root ${CMAKE_SOURCE_DIR}
            --exclude ".*/tests/.*"
            --exclude ".*/catch2/.*"
            --exclude ".*/_deps/.*"
            --gcov-executable ${GCOV_PATH}
            --html-details ${CMAKE_BINARY_DIR}/coverage.html
            --xml ${CMAKE_BINARY_DIR}/coverage.xml
            --print-summary
            --sort-uncovered
            --sort-percentage
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        DEPENDS net_server_tests
        COMMENT "Running tests and generating coverage report"
        VERBATIM
    )
endif()

add_custom_target(test
    COMMAND $<TARGET_FILE:net_server_tests>
    DEPENDS net_server_tests
    COMMENT "Running tests"
)