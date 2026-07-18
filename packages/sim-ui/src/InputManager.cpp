#include "InputManager.hpp"

void InputManager::update_input(Input input, bool pressed) {
    size_t i = to_index(input);

    bool* arr_input = &inputs[i];

    if (*arr_input != pressed) {
        if (pressed) {
            justPressed[i] = true;
        } else {
            justReleased[i] = true;
        }
    }
    
    *arr_input = pressed;
}

bool InputManager::is_pressed(Input input) {
    return inputs[to_index(input)];
}

bool InputManager::is_just_pressed(Input input) {
    return justPressed[to_index(input)];
}

bool InputManager::is_just_released(Input input) {
    return justReleased[to_index(input)];
}

void InputManager::reset_just_inputs() {
    for (int i = 0; i < to_index(Input::Count); ++i) {
        justPressed[i] = false;
        justReleased[i] = false;
    }
}