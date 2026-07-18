cmake_minimum_required(VERSION 3.13)

project(Math CXX)

# # Other modules can reference me as A::A
# add_library(Math math.h)
# add_library(Math::Math ALIAS Math) # this alias is explained later

# target_include_directories(
#   Math PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
#            $<INSTALL_INTERFACE:include>)

add_library(Math
    src/math.cpp
    src/range.cpp
)

add_library(Math::Math ALIAS Math)

target_include_directories(Math
    PUBLIC include
)
