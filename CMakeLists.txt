cmake_minimum_required(VERSION 3.10)
project(ultrafetch VERSION 1.0.0 LANGUAGES CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build options
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/target)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/target)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/target)

# Find required packages
find_package(Threads REQUIRED)

# Add executable
add_executable(ultrafetch
    src/main.cpp
)

# Include directories
target_include_directories(ultrafetch PRIVATE ${CMAKE_SOURCE_DIR}/src)

# Link libraries
target_link_libraries(ultrafetch Threads::Threads)

# Compiler options
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ultrafetch PRIVATE 
        -Wall 
        -Wextra 
        -Wpedantic
        -O2
    )
endif()

# Installation
install(TARGETS ultrafetch DESTINATION bin)

# Optional: Enable testing
option(BUILD_TESTS "Build tests" OFF)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()