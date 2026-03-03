cmake_minimum_required(VERSION 3.20)
project(sunfarm VERSION 0.1.0 LANGUAGES CXX)

# C++20 standard required
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for IDE support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Build type defaults to Release if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler warnings
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# Options for optional features
option(ENABLE_CUDA "Enable CUDA GPU acceleration" OFF)
option(ENABLE_OPENCL "Enable OpenCL GPU acceleration" OFF)
option(BUILD_TESTS "Build unit tests" ON)
option(BUILD_EXAMPLES "Build example programs" ON)

# Find required packages
find_package(nlohmann_json CONFIG REQUIRED)
find_package(CLI11 CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(OpenCV CONFIG REQUIRED)

# Optional CUDA support
if(ENABLE_CUDA)
    enable_language(CUDA)
    find_package(CUDAToolkit REQUIRED)
    add_compile_definitions(SUNFARM_CUDA_ENABLED)
endif()

# Optional OpenCL support
if(ENABLE_OPENCL)
    find_package(OpenCL REQUIRED)
    add_compile_definitions(SUNFARM_OPENCL_ENABLED)
endif()

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Source files
set(SUNFARM_SOURCES
    src/main.cpp
)

# Main executable
add_executable(sunfarm ${SUNFARM_SOURCES})

# Link libraries
target_link_libraries(sunfarm PRIVATE
    nlohmann_json::nlohmann_json
    CLI11::CLI11
    fmt::fmt
    opencv_core
    opencv_imgcodecs
    opencv_imgproc
)

# Link CUDA if enabled
if(ENABLE_CUDA)
    target_link_libraries(sunfarm PRIVATE CUDA::cudart)
endif()

# Link OpenCL if enabled
if(ENABLE_OPENCL)
    target_link_libraries(sunfarm PRIVATE OpenCL::OpenCL)
endif()

# Install target
install(TARGETS sunfarm DESTINATION bin)

# Testing
if(BUILD_TESTS)
    enable_testing()
    find_package(GTest CONFIG REQUIRED)
    add_subdirectory(tests)
endif()

# Examples
if(BUILD_EXAMPLES)
    # Future: add example programs
endif()
