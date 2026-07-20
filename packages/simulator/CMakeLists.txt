cmake_minimum_required(VERSION 3.13)

project(Simulator CXX)

add_library(Simulator
    src/holonomic.cpp
    src/differential.cpp
)

add_library(Simulator::Simulator ALIAS Simulator)

find_package(Math REQUIRED)

target_include_directories(Simulator
    PUBLIC include
)

target_link_libraries(
    Simulator
    PUBLIC Math::Math
)
