find_package(Catch2 3.4.0 REQUIRED)
add_executable(dice_testing testing.cpp)
target_link_libraries(dice_testing dice_lib Catch2::Catch2WithMain)
target_include_directories(dice_testing PRIVATE ${CMAKE_SOURCE_DIR}/lib)