cmake_minimum_required(VERSION 3.13)

project(Math CXX)

add_library(Math
    src/math.cpp
)

add_library(Math::Math ALIAS Math)

target_include_directories(Math
    PUBLIC include
)
