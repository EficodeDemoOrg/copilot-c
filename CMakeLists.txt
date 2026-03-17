cmake_minimum_required(VERSION 3.15)
project(weather_cli_c VERSION 1.0.0 LANGUAGES C)

# Set C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Compiler flags
set(CMAKE_C_FLAGS_DEBUG "-g -O0 -Wall -Wextra -Wpedantic -Werror")
set(CMAKE_C_FLAGS_RELEASE "-O3 -DNDEBUG")

# Project options
option(BUILD_TESTS "Build test suite" ON)
option(ENABLE_COVERAGE "Enable coverage reporting" OFF)

# Find required packages
find_package(PkgConfig REQUIRED)

# Find libcurl
pkg_check_modules(CURL REQUIRED libcurl)

# Find cJSON
pkg_check_modules(CJSON REQUIRED libcjson)

# Create library for weather CLI core functionality
add_library(weather_core STATIC
    src/weather_data.c
    src/weather_client.c
    src/weather_service.c
    src/config_util.c
    src/exceptions.c
)

target_include_directories(weather_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        src
)

target_link_libraries(weather_core
    PUBLIC
        ${CURL_LIBRARIES}
        cjson
        curl
)

target_include_directories(weather_core
    PRIVATE
        ${CURL_INCLUDE_DIRS}
        ${CJSON_INCLUDE_DIRS}
)

# Add cjson library path for linking
link_directories(${CJSON_LIBRARY_DIRS})

# Create main executable
add_executable(weather_cli
    src/main.c
)

target_link_libraries(weather_cli
    PRIVATE
        weather_core
)

# Install targets
install(TARGETS weather_cli
    RUNTIME DESTINATION bin
)

install(TARGETS weather_core
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

install(DIRECTORY include/
    DESTINATION include
)

# Testing configuration
if(BUILD_TESTS)
    enable_testing()
    
    # Unity testing framework
    include(FetchContent)
    FetchContent_Declare(
        unity
        GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
        GIT_TAG v2.5.2
    )
    FetchContent_MakeAvailable(unity)
    
    add_subdirectory(tests)
endif()

# Coverage configuration
if(ENABLE_COVERAGE)
    if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
        target_compile_options(weather_core PRIVATE --coverage)
        target_link_libraries(weather_core PRIVATE --coverage)
    endif()
endif()

# Package configuration
set(CPACK_PACKAGE_NAME "weather-cli-c")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION "Weather CLI application written in C")
set(CPACK_PACKAGE_CONTACT "developer@example.com")

include(CPack)