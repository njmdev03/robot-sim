cmake_minimum_required(VERSION 3.14)

project(Simulator CXX)

add_library(Simulator
    src/holonomic.cpp
    src/differential.cpp
)

add_library(Simulator::Simulator ALIAS Simulator)

target_include_directories(Simulator
    PUBLIC include
)

find_package(Math REQUIRED)

target_link_libraries(
    Simulator
    PUBLIC Math::Math
)

copy_runtime_dependencies(Simulator)
