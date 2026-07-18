cmake_minimum_required(VERSION 3.20)

project(SimUI LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SDL3_DIR "${CMAKE_SOURCE_DIR}/external/SDL3/cmake")
find_package(SDL3 REQUIRED)

set(SDL3_ttf_DIR "${CMAKE_SOURCE_DIR}/external/SDL3_ttf/cmake")
find_package(SDL3_ttf REQUIRED)

add_executable(
    SimUI
    src/main.cpp
    src/Inputmanager.cpp
    src/Graphics.cpp
    src/SDLInput.cpp
    # src/desktop/SDLOverlay.cpp
)

target_include_directories(
    SimUI
    PRIVATE
    include
)

target_link_libraries(
    SimUI
    PRIVATE
    SDL3::SDL3
    SDL3_ttf::SDL3_ttf
    Simulator::Simulator
    Math::Math
)

add_custom_command(TARGET SimUI POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:SimUI>
        $<TARGET_FILE_DIR:SimUI>
    COMMAND_EXPAND_LISTS
)