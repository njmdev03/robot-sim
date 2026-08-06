#include "InputManagement.hpp"
#include <array>

void InputManager::bindInput(InputID i, Action a) {
    inputMapping[i].action = a;
}

void InputManager::unbindInput(InputID i) {
    inputMapping.erase(i);
}

Action InputManager::getAction(InputID i) {
    return inputMapping[i].action;
}

void InputManager::setInput(InputID i, bool state) {
    inputMapping[i].current = state;
}

void InputManager::process() {
    // Roll previous inputs
    for (auto& actionState: actionStates) {
        actionState.previous = actionState.current;
    }

    // Determine new state space
    // This allows multiple inputs to simultaneously control one action
    // In this case, any input being pressed will result in the bound action also being pressed
    // Similarly, and action will only be released when all bound inputs are released
    std::array<bool, Action::COUNT> newStates;

    for (auto& [id, input]: inputMapping) {
        // Can't believe I got to use boolean algebra
        newStates[input.action] = newStates[input.action] || input.current;
    }

    for (auto& actionState: actionStates) {
        
    }
}