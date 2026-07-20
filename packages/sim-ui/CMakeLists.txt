cmake_minimum_required(VERSION 3.20)

project(SimUI LANGUAGES CXX)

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

add_executable(SimUI::SimUI ALIAS SimUI)

find_package(Simulator REQUIRED)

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

# Copy DLLs to exe level
add_custom_command(TARGET SimUI POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:SimUI>
        $<TARGET_FILE_DIR:SimUI>
    COMMAND_EXPAND_LISTS
)

# Add tests
enable_testing()

find_package(Threads REQUIRED)

add_executable(tests tests/test.cpp)

target_link_libraries(
  tests
  PRIVATE
  GTest::gtest_main
  Threads::Threads
)

include(GoogleTest)

add_custom_command(TARGET tests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:tests>
        $<TARGET_FILE_DIR:tests>
    COMMAND_EXPAND_LISTS
)

gtest_discover_tests(tests)
