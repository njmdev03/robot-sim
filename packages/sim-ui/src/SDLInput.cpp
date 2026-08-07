#include "SDLInput.hpp"

Input sdlEventToInput(SDL_Event *event) {
    Input i = {
        Device::Unknown,
        0,
        0,
        0,
    };

    switch (event->type) {
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP: {
            i.device = Device::Keyboard;
            i.device_id = 0;
            i.control = event->key.scancode;

            uint16_t mods = event->key.mod;

            // Ignore modifiers that aren't ctrl, shift, or alt
            mods &= (SDL_KMOD_CTRL | SDL_KMOD_SHIFT | SDL_KMOD_ALT);

            i.modifiers = mods;

            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP: {
            i.device = Device::Mouse;
            i.device_id = 0;
            i.control = event->button.button;
            i.modifiers = 0;

            break;
        }
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        case SDL_EVENT_GAMEPAD_BUTTON_UP: {
            i.device = Device::GamepadButton;
            i.device_id = event->gbutton.which;
            i.control = event->gbutton.button;
            i.modifiers = 0;

            break;
        }
        case SDL_EVENT_GAMEPAD_AXIS_MOTION: {
            auto value = event->gaxis.value;
            auto axis = event->gaxis.axis;

            i.device = Device::GamepadAxis;
            i.device_id = event->gaxis.which;
            i.modifiers = 0;

            if (axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) {
                i.control = (axis << 3) + 1;
            } else if (value < 0) {
                i.control = axis + 1;
            } else {
                i.control = (axis << 2) + 1;
            }

            break;
        }
    }

    return i;
}