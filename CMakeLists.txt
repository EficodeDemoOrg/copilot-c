cmake_minimum_required(VERSION 3.20)
project(weather_cli_c VERSION 1.0.0 LANGUAGES C)

# Set C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Compiler flags (platform-specific)
if(MSVC)
    set(CMAKE_C_FLAGS_DEBUG "/Zi /Od /W3")
    set(CMAKE_C_FLAGS_RELEASE "/O2 /DNDEBUG")
    add_compile_options(/D_CRT_SECURE_NO_WARNINGS)
else()
    set(CMAKE_C_FLAGS_DEBUG "-g -O0")
    set(CMAKE_C_FLAGS_RELEASE "-O3 -DNDEBUG")
endif()

# Project options
option(BUILD_TESTS "Build test suite" ON)
option(ENABLE_COVERAGE "Enable coverage reporting" OFF)

# Use FetchContent for cross-platform dependencies
include(FetchContent)

# CMake 4.x dropped compatibility with cmake_minimum_required < 3.5 in
# sub-projects. This allows older FetchContent-d deps (cJSON 1.x, Unity 2.x).
if(CMAKE_VERSION VERSION_GREATER_EQUAL "4.0")
    set(CMAKE_POLICY_VERSION_MINIMUM "3.5")
endif()

# cJSON for JSON parsing (replaces pkg-config; works on all platforms)
FetchContent_Declare(
    cjson
    GIT_REPOSITORY https://github.com/DaveGamble/cJSON.git
    GIT_TAG v1.7.18
)
set(ENABLE_CJSON_TEST OFF CACHE BOOL "Disable cJSON tests" FORCE)
set(CJSON_OVERRIDE_BUILD_SHARED_LIBS ON CACHE BOOL "Force cJSON static" FORCE)
set(CJSON_BUILD_SHARED_LIBS OFF CACHE BOOL "Build cJSON as static library" FORCE)
FetchContent_MakeAvailable(cjson)

# GCC 15 triggers -Wfloat-conversion inside cJSON 1.7.18 with -Werror.
# Suppress it for the third-party target only.
if(TARGET cjson)
    target_compile_options(cjson PRIVATE -Wno-conversion -Wno-float-conversion)
endif()

# libcurl for HTTP requests (platform-specific detection)
if(WIN32)
    # Try system curl first (e.g. vcpkg, system install)
    find_package(CURL QUIET)

    if(NOT CURL_FOUND)
        # Fall back to Chocolatey installation (mingw variant)
        file(GLOB _choco_curl_dirs
            "C:/ProgramData/chocolatey/lib/curl/tools/curl-*-win64-mingw"
        )

        if(_choco_curl_dirs)
            list(GET _choco_curl_dirs 0 CURL_ROOT)
        else()
            set(CURL_ROOT "C:/ProgramData/chocolatey/lib/curl/tools/curl-8.19.0_1-win64-mingw")
        endif()

        set(_curl_inc "${CURL_ROOT}/include")
        set(_curl_lib "${CURL_ROOT}/lib/libcurl.dll.a")

        if(EXISTS "${_curl_lib}" AND EXISTS "${_curl_inc}/curl/curl.h")
            message(STATUS "Found libcurl (Chocolatey): ${CURL_ROOT}")
            add_library(CURL::libcurl STATIC IMPORTED GLOBAL)
            set_target_properties(CURL::libcurl PROPERTIES
                IMPORTED_LOCATION "${_curl_lib}"
                INTERFACE_INCLUDE_DIRECTORIES "${_curl_inc}"
                IMPORTED_NO_SONAME TRUE
            )
            set(CURL_FOUND TRUE)
        else()
            message(FATAL_ERROR
                "libcurl not found. Install via: choco install curl\n"
                "Expected: ${_curl_lib}"
            )
        endif()
    endif()
else()
    find_package(CURL REQUIRED)
endif()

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
    ${cjson_SOURCE_DIR}
)

# Apply strict compiler warnings only to our own code (not third-party deps)
if(NOT MSVC)
    target_compile_options(weather_core PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

target_compile_definitions(weather_core PRIVATE CURL_STATICLIB)

target_link_libraries(weather_core
    PUBLIC
    CURL::libcurl
    cjson
)

# Create main executable
add_executable(weather_cli
    src/main.c
)

target_link_libraries(weather_cli
    PRIVATE
    weather_core
)

# Copy libcurl DLL to build directory on Windows (needed at runtime)
if(WIN32 AND DEFINED CURL_ROOT)
    set(_curl_dll "${CURL_ROOT}/bin/libcurl-x64.dll")

    if(EXISTS "${_curl_dll}")
        add_custom_command(TARGET weather_cli POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
            "${_curl_dll}"
            "$<TARGET_FILE_DIR:weather_cli>/libcurl-x64.dll"
            COMMENT "Copying libcurl DLL to build directory"
        )
    endif()
endif()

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

    # Unity testing framework (via FetchContent)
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