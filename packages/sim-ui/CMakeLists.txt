# URL_HASH SHA256=
    # GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
    # GIT_TAG a1ce3670aec736ecbf0936c43f2f0cc53aa61e5b

# URL_HASH SHA256=141276f311682d33dbf1e24479230ad84e29ad9a9fa6db96c67ccff9951f22e3
    # GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    # GIT_TAG f87239e71e42da91ca317a12eefb82cfbf3393eb

include(FetchContent)

FetchContent_Declare(
    SDL3_ttf
    URL https://github.com/libsdl-org/SDL_ttf/releases/download/release-3.2.2/SDL3_ttf-devel-3.2.2-mingw.zip
)

FetchContent_Declare(
    SDL3
    URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.12/SDL3-devel-3.4.12-mingw.zip
)

FetchContent_Populate(SDL3)
FetchContent_Populate(SDL3_ttf)

set(SDL3_DIR "${sdl3_SOURCE_DIR}/cmake")
set(SDL3_ttf_DIR "${sdl3_ttf_SOURCE_DIR}/cmake")

find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_ttf CONFIG REQUIRED)

project(SimUI LANGUAGES CXX)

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

# Copy dlls to executable dir
add_custom_command(
    TARGET SimUI POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:SimUI>
        $<TARGET_FILE_DIR:SimUI>
    COMMAND_EXPAND_LISTS
)
