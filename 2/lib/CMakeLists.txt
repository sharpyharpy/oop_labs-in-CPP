set(DICE_SOURCE dice.cpp dice_bag.cpp)

add_library(dice_lib ${DICE_SOURCE})
target_compile_options(dice_lib PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(dice_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(dice_lib PRIVATE cxx_std_20)

install(TARGETS dice_lib ARCHIVE DESTINATION lib LIBRARY DESTINATION lib RUNTIME DESTINATION bin)
install(FILES dice.hpp dice_bag.hpp DESTINATION include)