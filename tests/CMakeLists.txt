# Test configuration for Weather CLI (C)

# Dependencies
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../include)

# Get the location of the Unity framework
get_target_property(unity_include_dir unity INTERFACE_INCLUDE_DIRECTORIES)

# Define test executable
add_executable(weather_cli_tests
    test_main.c
)

# Link libraries
target_link_libraries(weather_cli_tests
    PRIVATE
        weather_core
        unity
        ${CURL_LIBRARIES}
        ${CJSON_LIBRARIES}
)

target_include_directories(weather_cli_tests
    PRIVATE
        ${unity_include_dir}
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
        ${CURL_INCLUDE_DIRS}
        ${CJSON_INCLUDE_DIRS}
)

# Register test
add_test(
    NAME weather_cli_tests
    COMMAND weather_cli_tests
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)
