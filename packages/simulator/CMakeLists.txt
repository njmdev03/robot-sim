project(Simulator LANGUAGES CXX)

add_library(
    Simulator
    # STATIC
    src/differential.cpp
    src/holonomic.cpp
    src/simulator.cpp
)

add_library(Simulator::Simulator ALIAS Simulator)

target_include_directories(
    Simulator
    PUBLIC
    include
)

target_link_libraries(
    Simulator
    PUBLIC
    Math::Math
)
