cmake_minimum_required(VERSION 3.13)

project(RobotSim CXX)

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