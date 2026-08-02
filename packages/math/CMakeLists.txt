project(Math LANGUAGES CXX)

add_library(
    Math
    # STATIC
    src/math_ex.cpp
)

add_library(Math::Math ALIAS Math)

target_include_directories(
    Math
    PUBLIC
    include
)
