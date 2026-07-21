cmake_minimum_required(VERSION 3.14)

project(RobotSim CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

list(APPEND CMAKE_MODULE_PATH
    "${CMAKE_SOURCE_DIR}/cmake")

include(CopyRuntimeDependencies)

Include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1 # or a later release
)

FetchContent_MakeAvailable(Catch2)

# Define which library symbols are local sub-projects
set(as_subproject Math Simulator)

# Make find_package a dummy function for these sub-projects.
macro(find_package)
  if(NOT "${ARGV0}" IN_LIST as_subproject)
    # This is a forward call to the *original* find_package function
    _find_package(${ARGV})
  endif()
endmacro()

add_subdirectory(packages/math)
add_subdirectory(packages/simulator)
add_subdirectory(packages/sim-ui)
# add_subdirectory(d)
# add_subdirectory(app)