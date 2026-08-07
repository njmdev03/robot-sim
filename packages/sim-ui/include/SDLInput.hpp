#pragma once

#include "InputManager.hpp"
#include "SDL3/SDL_events.h"
#include <cstddef>
#include <cstdint>

enum struct Device {
    Unknown = 0,
    Keyboard,
    Mouse,
    // MouseWheel,
    GamepadButton,
    GamepadAxis,
};

enum struct GamepadAxis: uint16_t {
    Unkown = 0,

    LeftStickNegativeX,
    LeftStickNegativeY,
    RightStickNegativeX,
    RightStickNegativeY,

    LeftStickPositiveX,
    LeftStickPositiveY,
    RightStickPositiveX,
    RightStickPositiveY,

    LeftTrigger,
    RightTrigger,
};

/**
 * @brief Input identifier constructed from SDL events
 *
 * device is the device type and should always be used
 * device id is the id of the device that emitted the event
 * for keyboards and mice this is always set to 0, for controllers it is set to the controller id
 * modifiers is a bitmask of the modifiers held when the event emitted. This is only processed for keyboard events
 *   Only the ctrl, shift, and alt keys are used. left and right version are differentiated.
 */
struct Input {
    Device device;
    uint32_t device_id;
    uint32_t control;
    uint16_t modifiers;
};

Input sdlEventToInput(SDL_Event *event);

template<typename ActionID>
struct SDLEventManager {
    InputManager<ActionID, Input> *im;
    uint16_t deadzone = 3276; // Roughly 10% of axis travel

    SDLEventManager(InputManager<ActionID, Input> *im) {
        this->im = im;
    }

    SDLEventManager(InputManager<ActionID, Input> *im, uint16_t deadzone) {
        this->im = im;
        this->deadzone = deadzone;
    }

    void processEvent(SDL_Event *event) {
        Input input = sdlEventToInput(event);

        if (input.device == Device::Unknown) {
            return;
        }

        // If the key isn't bound, don't do anything
        if (!im->isBound(input)) {
            return;
        }

        bool state;

        switch (input.device) {
        case Device::Keyboard:
            state = event->key.down;
            break;
        case Device::Mouse:
            state = event->button.down;
            break;
        case Device::GamepadButton:
            state = event->gbutton.down;
            break;
        case Device::GamepadAxis: {
            auto value = event->gaxis.value;

            if (value > -deadzone && value < deadzone) {
                state = false;
            } else {
                state = true;
            }
            break;
        }
        default:
            return;
        }

        im->setInput(event->key.key, state);
    }
};