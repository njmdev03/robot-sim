cmake_minimum_required(VERSION 3.13)

project(RobotSim CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include(FetchContent)

# FetchContent_Declare(
#   Catch2
#   GIT_REPOSITORY https://github.com/catchorg/Catch2.git
#   GIT_TAG        v3.15.2 # or a later release
# )

# FetchContent_MakeAvailable(Catch2)

# list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/contrib)
# include(CTest)
# include(Catch)
# catch_discover_tests()

include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.17.0 # Always pin to a specific release tag!
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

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