add_library(template_lib INTERFACE)

target_include_directories(template_lib INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_features(template_lib INTERFACE cxx_std_20)

target_compile_options(template_lib INTERFACE
    -Wall -Wextra -Wpedantic
)