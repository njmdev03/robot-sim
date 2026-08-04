project(SimUI LANGUAGES CXX)

include(FetchContent)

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
    src/InputManager.cpp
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
include(CTest)

enable_testing()

# Catch2 version
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        8b08d4d79514f45f7e4ce2a607ac9c94e920d1bb
)

FetchContent_MakeAvailable(Catch2)

add_executable(catch2_tests tests/catch2_test.cpp)

target_link_libraries(catch2_tests PRIVATE Catch2::Catch2WithMain)

# Optionally statically link against libraries
# Used to avoid dependencies on clang std lib dlls
target_link_options(catch2_tests PRIVATE -static)

include(Catch)
catch_discover_tests(catch2_tests)

# Google Test version
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/52eb8108c5bdec04579160ae17225d66034bd723.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(INSTALL_GMOCK OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(google_tests tests/google_test.cpp)
target_link_libraries(google_tests GTest::gtest_main)

# Optionally statically link against libraries
# Used to avoid dependencies on clang std lib dlls
target_link_options(google_tests PRIVATE -static)

include(GoogleTest)
gtest_discover_tests(google_tests)

# Setup tests installation
install(
    TARGETS SimUI google_tests catch2_tests
    RUNTIME_DEPENDENCIES
        PRE_EXCLUDE_REGEXES
            "api-ms-.*"
            "ext-ms-.*"
        POST_EXCLUDE_REGEXES
            ".*system32/.*"
    RUNTIME DESTINATION bin
)
