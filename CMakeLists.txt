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
