# pragma once

#include <cstddef>
#include <unordered_map>

struct ActionState {
    bool previous = false;
    bool current = false;
};

template<typename ActionID, typename InputID>
struct InputManager {
    struct Input {
        ActionID action;

        bool previous = false;
        bool current = false;
    };

    void bindInput(InputID i, ActionID a){
        inputMapping[i].action = a;
    }

    void unbindInput(InputID i) {
        inputMapping.erase(i);
    }

    bool isBound(InputID i) {
        auto it = inputMapping.find(i);

        if (it == inputMapping.end())
            return false;

        return true;
    }

    ActionID getAction(InputID i) {
        auto it = inputMapping.find(i);

        if (it == inputMapping.end())
            throw std::out_of_range("Input not bound");

        return it->second.action;
    }

    void setInput(InputID i, bool state) {
        inputMapping[i].current = state;
    }

    void process() {
        // Roll previous inputs
        for (auto& [action, state] : actionStates)
        {
            state.previous = state.current;
            state.current = false;
        }

        // Determine new state space
        // This allows multiple inputs to simultaneously control one action
        // In this case, any input being pressed will result in the bound action also being pressed
        // Similarly, and action will only be released when all bound inputs are released
        // std::unordered_map<ActionID, bool> newStates;

        for (auto& [id, input]: inputMapping) {
            // Can't believe I got to use boolean algebra
            // newStates[input.action] = newStates[input.action] || input.current;
            actionStates[input.action].current |= input.current;
        }

        // for (int i = 0; i < Action::COUNT; ++i) {
        //     actionStates[i].current = newStates[i];
        // }
    }

    bool isPressed(ActionID a) {
        return actionStates[a].current;
    }

    bool isJustPressed(ActionID a) {
        auto& state = actionStates[a];

        bool current = state.current;
        bool previous = state.previous;

        return current && (!previous);

        // return actionStates[a].current && (!actionStates[a].previous);
    }

    bool isJustReleased(ActionID a) {
        auto& state = actionStates[a];

        bool current = state.current;
        bool previous = state.previous;

        return (!current) && previous;
        // return (!actionStates[a].current) && actionStates[a].previous;
    }

    std::unordered_map<InputID, Input> inputMapping;
    std::unordered_map<ActionID, ActionState> actionStates;
};