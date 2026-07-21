cmake_minimum_required(VERSION 3.14)

project(Math CXX)

add_library(Math
    src/math.cpp
)

add_library(Math::Math ALIAS Math)

target_include_directories(Math
    PUBLIC include
)

copy_runtime_dependencies(Math)