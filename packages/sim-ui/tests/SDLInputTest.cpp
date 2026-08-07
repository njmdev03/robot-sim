#include "catch2/catch_test_macros.hpp"
#include <catch2/generators/catch_generators.hpp>
#include <catch2/generators/catch_generators_adapters.hpp>

#include "SDL3/SDL_events.h"

#include "SDLInput.hpp"

TEST_CASE("Keyboard events are converted correctly", "[input][keyboard]")
{
    auto [type, scancode, mods, expectedMods] =
        GENERATE(table<Uint32, SDL_Scancode, SDL_Keymod, uint16_t>({
            { SDL_EVENT_KEY_DOWN, SDL_SCANCODE_A,
              SDL_KMOD_CTRL,
              SDL_KMOD_CTRL },

            { SDL_EVENT_KEY_UP, SDL_SCANCODE_ESCAPE,
              SDL_KMOD_SHIFT,
              SDL_KMOD_SHIFT },

            { SDL_EVENT_KEY_DOWN, SDL_SCANCODE_SPACE,
              SDL_KMOD_ALT,
              SDL_KMOD_ALT },

            { SDL_EVENT_KEY_DOWN, SDL_SCANCODE_RETURN,
              SDL_KMOD_CTRL | SDL_KMOD_SHIFT,
              SDL_KMOD_CTRL | SDL_KMOD_SHIFT },

            // CAPS should be ignored
            { SDL_EVENT_KEY_DOWN, SDL_SCANCODE_B,
              SDL_KMOD_CTRL | SDL_KMOD_CAPS,
              SDL_KMOD_CTRL },

            // GUI should be ignored
            { SDL_EVENT_KEY_DOWN, SDL_SCANCODE_C,
              SDL_KMOD_GUI | SDL_KMOD_ALT,
              SDL_KMOD_ALT },

            // Everything ignored
            { SDL_EVENT_KEY_DOWN, SDL_SCANCODE_D,
              SDL_KMOD_NUM,
              0 },
        }));

    SDL_Event event{};
    event.type = type;
    event.key.scancode = scancode;
    event.key.mod = mods;

    Input input = sdlEventToInput(&event);

    REQUIRE(input.device == Device::Keyboard);
    REQUIRE(input.device_id == 0);
    REQUIRE(input.control == static_cast<uint32_t>(scancode));
    REQUIRE(input.modifiers == expectedMods);
}

TEST_CASE("Mouse button events are converted correctly", "[input][mouse]")
{
    auto [type, button] =
        GENERATE(table<Uint32, Uint8>({
            { SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_BUTTON_LEFT },
            { SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_BUTTON_RIGHT },
            { SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_BUTTON_MIDDLE },
            { SDL_EVENT_MOUSE_BUTTON_UP,   SDL_BUTTON_LEFT },
            { SDL_EVENT_MOUSE_BUTTON_UP,   SDL_BUTTON_X1 },
        }));

    SDL_Event event{};
    event.type = type;
    event.button.button = button;

    Input input = sdlEventToInput(&event);

    REQUIRE(input.device == Device::Mouse);
    REQUIRE(input.device_id == 0);
    REQUIRE(input.control == button);
    REQUIRE(input.modifiers == 0);
}

TEST_CASE("Gamepad button events are converted correctly", "[input][gamepad]")
{
    auto [type, which, button] =
        GENERATE(table<Uint32, SDL_JoystickID, Uint8>({
            { SDL_EVENT_GAMEPAD_BUTTON_DOWN, 0, SDL_GAMEPAD_BUTTON_SOUTH },
            { SDL_EVENT_GAMEPAD_BUTTON_DOWN, 1, SDL_GAMEPAD_BUTTON_EAST },
            { SDL_EVENT_GAMEPAD_BUTTON_UP,   2, SDL_GAMEPAD_BUTTON_NORTH },
            { SDL_EVENT_GAMEPAD_BUTTON_UP,   7, SDL_GAMEPAD_BUTTON_START },
        }));

    SDL_Event event{};
    event.type = type;
    event.gbutton.which = which;
    event.gbutton.button = button;

    Input input = sdlEventToInput(&event);

    REQUIRE(input.device == Device::GamepadButton);
    REQUIRE(input.device_id == static_cast<uint32_t>(which));
    REQUIRE(input.control == button);
    REQUIRE(input.modifiers == 0);
}

TEST_CASE("Gamepad axis events are converted correctly", "[input][gamepad]")
{
    auto [axis, value, expectedControl] =
        GENERATE(table<SDL_GamepadAxis, Sint16, uint32_t>({
            // Negative stick values
            { SDL_GAMEPAD_AXIS_LEFTX, -10000,
                static_cast<uint32_t>(SDL_GAMEPAD_AXIS_LEFTX + 1) },

            { SDL_GAMEPAD_AXIS_LEFTY, -20000,
                static_cast<uint32_t>(SDL_GAMEPAD_AXIS_LEFTY + 1) },

            { SDL_GAMEPAD_AXIS_RIGHTX, -32768,
                static_cast<uint32_t>(SDL_GAMEPAD_AXIS_RIGHTX + 1) },

            // Zero is treated as positive
            { SDL_GAMEPAD_AXIS_LEFTX, 0,
                static_cast<uint32_t>((SDL_GAMEPAD_AXIS_LEFTX << 2) + 1) },

            { SDL_GAMEPAD_AXIS_RIGHTY, 0,
                static_cast<uint32_t>((SDL_GAMEPAD_AXIS_RIGHTY << 2) + 1) },

            // Positive stick values
            { SDL_GAMEPAD_AXIS_LEFTX, 10000,
                static_cast<uint32_t>((SDL_GAMEPAD_AXIS_LEFTX << 2) + 1) },

            { SDL_GAMEPAD_AXIS_RIGHTY, 32767,
                static_cast<uint32_t>((SDL_GAMEPAD_AXIS_RIGHTY << 2) + 1) },

            // Triggers
            { SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 1000,
                static_cast<uint32_t>((SDL_GAMEPAD_AXIS_LEFT_TRIGGER << 3) + 1) },

            { SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 32767,
                static_cast<uint32_t>((SDL_GAMEPAD_AXIS_RIGHT_TRIGGER << 3) + 1) },

            { SDL_GAMEPAD_AXIS_LEFT_TRIGGER, -32768,
                static_cast<uint32_t>((SDL_GAMEPAD_AXIS_LEFT_TRIGGER << 3) + 1) },
        }));

    SDL_Event event{};
    event.type = SDL_EVENT_GAMEPAD_AXIS_MOTION;
    event.gaxis.which = 42;
    event.gaxis.axis = axis;
    event.gaxis.value = value;

    Input input = sdlEventToInput(&event);

    REQUIRE(input.device == Device::GamepadAxis);
    REQUIRE(input.device_id == 42);
    REQUIRE(input.control == expectedControl);
    REQUIRE(input.modifiers == 0);
}

TEST_CASE("Unhandled SDL events produce an unknown Input", "[input]")
{
    auto [eventType] = GENERATE(table<Uint32>({
        { SDL_EVENT_QUIT },
        { SDL_EVENT_WINDOW_RESIZED },
        { SDL_EVENT_MOUSE_MOTION },
        { SDL_EVENT_JOYSTICK_ADDED },
        { SDL_EVENT_FINGER_DOWN },
    }));

    SDL_Event event{};
    event.type = eventType;

    Input input = sdlEventToInput(&event);

    REQUIRE(input.device == Device::Unknown);
    REQUIRE(input.device_id == 0);
    REQUIRE(input.control == 0);
    REQUIRE(input.modifiers == 0);
}