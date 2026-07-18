#pragma once

#include <cstddef>

enum class Input {
    Forward,
    Back,
    Left,
    Right,

    StrafeLeft,
    StrafeRight,

    LeftForward,
    LeftBack,
    RightForward,
    RightBack,

    CycleModeNext,
    CycleModePrevious,

    CycleChassisNext,
    CycleChassisPrevious,

    Count
};

constexpr size_t to_index(Input input) {
    return static_cast<size_t>(input);
}

class InputManager {
private:
    bool inputs[to_index(Input::Count)];
    bool justPressed[to_index(Input::Count)];
    bool justReleased[to_index(Input::Count)];

public:
    void update_input(Input input, bool pressed);

    bool is_pressed(Input input);
    bool is_just_pressed(Input input);
    bool is_just_released(Input input);

    void reset_just_inputs();
};