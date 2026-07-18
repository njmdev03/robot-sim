cmake_minimum_required(VERSION 3.13)

project(Simulator CXX)

# # Other modules can reference me as A::A
# add_library(Math math.h)
# add_library(Math::Math ALIAS Math) # this alias is explained later

# target_include_directories(
#   Math PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
#            $<INSTALL_INTERFACE:include>)


# find_package(D REQUIRED)

add_library(Simulator
    src/holonomic.cpp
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
