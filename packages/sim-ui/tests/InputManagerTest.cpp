#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_template_test_macros.hpp>

#include <string>

#include "InputManager.hpp"

enum struct EnumeratedAction {
    Action1 = 0,
    Action2,
    Action3,
    Action4,
};

constexpr auto Action1 = "action1";
constexpr auto Action2 = "action2";
constexpr auto Action3 = "action3";
constexpr auto Action4 = "action4";

template<typename T>
struct TestData;

template<>
struct TestData<EnumeratedAction> {
    static EnumeratedAction getAction(int i) {
        switch (i) {
            case 1:
                return EnumeratedAction::Action1;
            case 2:
                return EnumeratedAction::Action2;
            case 3:
                return EnumeratedAction::Action3;
            case 4:
                return EnumeratedAction::Action4;
            default:
                throw std::out_of_range("EnumeratedAction out of bounds");
        }
    };
};

template<>
struct TestData<std::string> {
    static std::string getAction(int i) {
        switch (i) {
            case 1:
                return Action1;
            case 2:
                return Action2;
            case 3:
                return Action3;
            case 4:
                return Action4;
            default:
                throw std::out_of_range("String action out of bounds");
        }
    }
};

TEMPLATE_TEST_CASE(
    "Binding inputs",
    "[input][binding]",
    EnumeratedAction,
    std::string)
{
    using Action = TestType;
    InputManager<Action, uint32_t> input;

    auto action = TestData<Action>::getAction(1);

    SECTION("Can bind an input")
    {
        input.bindInput(1, action);

        REQUIRE(input.getAction(1) == action);
    }

    SECTION("Can unbind an input")
    {
        input.bindInput(1, action);
        input.unbindInput(1);

        REQUIRE_THROWS(input.getAction(1));
    }

    SECTION("Unbinding an unbound input is silent")
    {
        REQUIRE_NOTHROW(input.unbindInput(0));
    }

    SECTION("Getting an unbound input throws")
    {
        REQUIRE_THROWS(input.getAction(0));
    }

    SECTION("Input can be re-bound")
    {
        auto newAction = TestData<Action>::getAction(2);

        input.bindInput(1, action);
        input.bindInput(1, newAction);

        REQUIRE(input.getAction(1) == newAction);
    }
}

TEMPLATE_TEST_CASE(
    "Processing Inputs",
    "[input][processing]",
    EnumeratedAction,
    std::string)
{
    using Action = TestType;
    InputManager<Action, uint32_t> input;

    auto action = TestData<Action>::getAction(1);

    SECTION("Can set input state")
    {
        input.setInput(1, true);

        REQUIRE(input.inputMapping[1].current);

        input.setInput(1, false);

        REQUIRE_FALSE(input.inputMapping[1].current);
    }

    SECTION("With bound input") {

        input.bindInput(1, action);

        SECTION("Process updates actions")
        {
            input.setInput(1, true);
            input.process();

            REQUIRE(input.isPressed(action));

            input.setInput(1, false);
            input.process();

            REQUIRE_FALSE(input.isPressed(action));
        }

        SECTION("Actions do not update before process")
        {
            input.setInput(1, true);

            REQUIRE_FALSE(input.isPressed(action));

            input.process();

            input.setInput(1, false);

            REQUIRE(input.isPressed(action));
        }

        SECTION("Process detects rising edge")
        {
            input.setInput(1, true);
            input.process();

            REQUIRE(input.isJustPressed(action));
            REQUIRE_FALSE(input.isJustReleased(action));
        }

        SECTION("Process detects falling edge")
        {
            input.setInput(1, true);
            input.process();
            input.setInput(1, false);
            input.process();

            REQUIRE(input.isJustReleased(action));
            REQUIRE_FALSE(input.isJustPressed(action));
        }

        SECTION("Edge detection only lasts one frame")
        {
            REQUIRE_FALSE(input.isJustPressed(action));
            REQUIRE_FALSE(input.isJustReleased(action));

            input.setInput(1, true);
            input.process();

            REQUIRE(input.isJustPressed(action));
            REQUIRE_FALSE(input.isJustReleased(action));

            input.process();

            REQUIRE_FALSE(input.isJustPressed(action));
            REQUIRE_FALSE(input.isJustReleased(action));

            input.setInput(1, false);
            input.process();

            REQUIRE_FALSE(input.isJustPressed(action));
            REQUIRE(input.isJustReleased(action));

            input.process();

            REQUIRE_FALSE(input.isJustPressed(action));
            REQUIRE_FALSE(input.isJustReleased(action));
        }
    }

    SECTION("With multiple bound inputs") {

        input.bindInput(1, action);
        input.bindInput(2, action);

        SECTION("Either input fires action")
        {
            input.setInput(1, true);
            input.process();

            REQUIRE(input.isPressed(action));
            REQUIRE(input.isJustPressed(action));

            input.setInput(1, false);
            input.process();

            REQUIRE_FALSE(input.isPressed(action));
            REQUIRE(input.isJustReleased(action));

            input.setInput(2, true);
            input.process();

            REQUIRE(input.isPressed(action));
            REQUIRE(input.isJustPressed(action));

            input.setInput(2, false);
            input.process();

            REQUIRE_FALSE(input.isPressed(action));
            REQUIRE(input.isJustReleased(action));
        }

        SECTION("Rolling inputs holds action")
        {
            input.setInput(1, true);
            input.process();

            REQUIRE(input.isPressed(action));
            REQUIRE(input.isJustPressed(action));

            input.setInput(2, true);
            input.process();

            REQUIRE(input.isPressed(action));
            REQUIRE_FALSE(input.isJustPressed(action));

            input.setInput(1, false);
            input.process();

            REQUIRE(input.isPressed(action));
            REQUIRE_FALSE(input.isJustPressed(action));
            REQUIRE_FALSE(input.isJustReleased(action));

            input.setInput(2, false);
            input.process();

            REQUIRE_FALSE(input.isPressed(action));
            REQUIRE(input.isJustReleased(action));
        }
    }
}