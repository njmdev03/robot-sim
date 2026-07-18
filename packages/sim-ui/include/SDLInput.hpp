#pragma once

#include "InputManager.hpp"

#include "SDL3/SDL_events.h"
#include "SDL3/SDL_keycode.h"
#include "SDL3/SDL_stdinc.h"

constexpr Uint32 mapping[to_index(Input::Count)] = {
    SDLK_W,
    SDLK_S,
    SDLK_A,
    SDLK_D,

    SDLK_Q,
    SDLK_E,

    SDLK_Q,
    SDLK_A,
    SDLK_E,
    SDLK_D,

    SDLK_L,
    SDLK_J,

    SDLK_O,
    SDLK_U
};

class SDLInputManager {
private:
    bool inputs[to_index(Input::Count)];

public:
    void process_event(SDL_Event *event);

    bool is_pressed(Input input);
};