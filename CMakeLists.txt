# set minimum cmake version
cmake_minimum_required(VERSION 3.11)

# project name and language
project(robot-sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Set modern cmake policies (May break listed minimum version)
cmake_policy(SET CMP0207 NEW)
cmake_policy(SET CMP0135 NEW)

include(FetchContent)

# Globally expose testing frameworks
include(CTest)

# enable_testing()

# Catch2
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        8b08d4d79514f45f7e4ce2a607ac9c94e920d1bb
)

FetchContent_MakeAvailable(Catch2)

include(Catch)

# Google test
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/52eb8108c5bdec04579160ae17225d66034bd723.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(INSTALL_GMOCK OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

include(GoogleTest)

# Add sub projects
add_subdirectory(packages/math)
add_subdirectory(packages/simulator)
add_subdirectory(packages/sim-ui)

# Tell CMake to output executables and binaries to the same dir
# set(
#     CMAKE_RUNTIME_OUTPUT_DIRECTORY
#     "${CMAKE_BINARY_DIR}/$<CONFIGURATION>"
# )

# set(
#     CMAKE_LIBRARY_OUTPUT_DIRECTORY
#     "${CMAKE_BINARY_DIR}/$<CONFIGURATION>"
# )
