# pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <unordered_map>

enum Action {
    Forward = 0,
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

    COUNT
};

struct ActionState {
    bool previous = false;
    bool current = false;
};

typedef uint32_t InputID;

struct Input {
    Action action;

    bool previous = false;
    bool current = false;
};

struct InputManager {
    void bindInput(InputID i, Action a);
    void unbindInput(InputID i);
    Action getAction(InputID i);

    void setInput(InputID i, bool state);

    void process();

    bool isPressed(Action a);
    bool isJustPressed(Action a);
    bool isJustReleased(Action a);

    std::unordered_map<InputID, Input> inputMapping;
    std::array<ActionState, Action::COUNT> actionStates;
};