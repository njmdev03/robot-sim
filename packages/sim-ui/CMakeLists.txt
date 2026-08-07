project(SimUI LANGUAGES CXX)

FetchContent_Declare(
    SDL3
    URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.12/SDL3-devel-3.4.12-mingw.zip
    URL_HASH SHA256=141276f311682d33dbf1e24479230ad84e29ad9a9fa6db96c67ccff9951f22e3
)

FetchContent_Declare(
    SDL3_ttf
    URL https://github.com/libsdl-org/SDL_ttf/releases/download/release-3.2.2/SDL3_ttf-devel-3.2.2-mingw.zip
)

FetchContent_MakeAvailable(SDL3)
FetchContent_MakeAvailable(SDL3_ttf)

set(SDL3_DIR "${sdl3_SOURCE_DIR}/cmake")
set(SDL3_ttf_DIR "${sdl3_ttf_SOURCE_DIR}/cmake")

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_ttf CONFIG REQUIRED)

add_executable(
    SimUI
    src/main.cpp
    src/SDLInput.cpp
    src/Graphics.cpp
)

target_include_directories(
    SimUI
    PUBLIC
    include
)

target_link_libraries(
    SimUI
    PUBLIC
        Simulator::Simulator
    PRIVATE
        SDL3::SDL3
        SDL3_ttf::SDL3_ttf
)

add_library(SimUILib
    src/SDLInput.cpp
    src/Graphics.cpp
)

target_include_directories(
    SimUILib
    PUBLIC
    include
)

target_link_libraries(
    SimUILib
    PUBLIC
        Simulator::Simulator
        SDL3::SDL3
        SDL3_ttf::SDL3_ttf
)

# Optionally statically link against libraries
# target_link_options(SimUI PRIVATE -static)

# Copy dlls to executable dir
add_custom_command(
    TARGET SimUI POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:SimUI>
        $<TARGET_FILE_DIR:SimUI>
    COMMAND_EXPAND_LISTS
)

# Setup tests
enable_testing()

# Catch2 version
add_executable(catch2_tests
    # tests/catch2_test.cpp
    tests/InputManagerTest.cpp
    tests/SDLInputTest.cpp
    # src/InputManager.cpp
)

# target_include_directories(catch2_tests PUBLIC include)

target_link_libraries(catch2_tests PRIVATE Catch2::Catch2WithMain SimUILib)

# Optionally statically link against libraries
# Used to avoid dependencies on clang std lib dlls
target_link_options(catch2_tests PRIVATE -static)

catch_discover_tests(catch2_tests)

# Google Test version
# add_executable(google_tests tests/google_test.cpp)
# target_link_libraries(google_tests GTest::gtest_main)

# # Optionally statically link against libraries
# # Used to avoid dependencies on clang std lib dlls
# target_link_options(google_tests PRIVATE -static)

# gtest_discover_tests(google_tests)

# Setup tests installation
install(
    TARGETS
        # google_tests
        catch2_tests
    RUNTIME_DEPENDENCIES
        PRE_EXCLUDE_REGEXES
            "api-ms-.*"
            "ext-ms-.*"
        POST_EXCLUDE_REGEXES
            ".*system32/.*"
    RUNTIME DESTINATION bin
)
