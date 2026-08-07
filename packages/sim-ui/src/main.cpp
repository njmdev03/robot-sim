// #include "SDL3/SDL_events.h"
#include <SDL3/SDL_events.h>
// #include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_rect.h"
// #include "SDL3/SDL_stdinc.h"
#include "SDL3/SDL_timer.h"
// #include "differential.hpp"
#include "holonomic.hpp"
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3/SDL.h>

#include <InputManager.hpp>
#include <SDLInput.hpp>
#include <Graphics.hpp>
#include <Utils.hpp>
#include <iterator>

// enum Action {
    //     Forward = 0,
    //     Back,
    //     Left,
    //     Right,

    //     StrafeLeft,
    //     StrafeRight,

    //     LeftForward,
    //     LeftBack,
    //     RightForward,
    //     RightBack,

    //     CycleModeNext,
    //     CycleModePrevious,

    //     CycleChassisNext,
    //     CycleChassisPrevious,
    // };

int main() {
    // Setup SDL
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        SDL_Log("Couldn't create window and renderer: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!TTF_Init()) {
        SDL_Log("Couldn't initialize SDL_ttf: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    // Setup Window
    SDL_Window* window =
        SDL_CreateWindow(
            "Sim UI",
            640,
            480,
            0);

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

    // Setup Fonts
    TTF_Font *font = TTF_OpenFont("assets/fonts/NotoSans-Regular.ttf", 18.0f);

    if (!font) {
        SDL_Log("Couldn't open font: %s\n", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    // Create debug overlay
    // DebugOverlay db = DebugOverlay();

    // Setup input processing
    // InputManager im = InputManager();
    // SDLInputManager sdl_im = SDLInputManager();

    // Create Simulator
    HolonomicChassis hChassis = {};
    // DifferentialChassis dChassis = {10, {0, 0}};

    enum struct ChassisTypes {
        Holonomic,
        Differenetial
    };

    // std::string chassisNames[] = {"Holonomic", "Differential"};

    // ChassisTypes chassis[] = {ChassisTypes::Holonomic, ChassisTypes::Differenetial};

    int currentChassisIndex = 0;

    // Player data
    // SDL_FRect rect = { 100.0f, 100.0f, 50.0f, 50.0f };

    // int speed = 4;

    // Test geom
    // Circle test_circle = {
    //     Position2{ 200, 200 },
    //     100
    // };

    // Arc test_arc = {
    //     Position2{ 300, 300 },
    //     100,
    //     SDL_PI_F / 4,
    //     3 * SDL_PI_F / 4
    // };

    // RoundedRect test_round_rect = {
    //     10, 10,
    //     200, 100,
    //     30
    // };

    // Deltatime vars
    // Uint64 dt = 0;
    // Uint64 lastFrameStart = 0;

    // Control application runtime
    bool running = true;

    while (running)
    {
        // Calculate deltatime
        // Uint64 frameStart = SDL_GetPerformanceCounter();
        // dt = frameStart - lastFrameStart;

        // Process desktop inputs
        // Process SDL input events
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;

            // sdl_im.process_event(&event);
        }

        // // Push state from SDL inputs to input manager
        // for (int i = 0; i < to_index(Input::Count); ++i) {
        //     Input input = static_cast<Input>(i);
        //     im.update_input(input, sdl_im.is_pressed(input));
        // }

        // // Process inputs
        // if (im.is_just_pressed(Input::CycleChassisNext)) {
        //     currentChassisIndex++;
        // }

        // if (im.is_just_pressed(Input::CycleChassisPrevious)) {
        //     currentChassisIndex--;
        // }

        // if (currentChassisIndex < 0 || currentChassisIndex > std::size(chassis)) {
        //     currentChassisIndex %= std::size(chassis);
        // }

        // Process player movements
        // if (im.is_pressed(Input::Left)) {
        //     rect.x -= speed;
        // }

        // if (im.is_pressed(Input::Right)) {
        //     rect.x += speed;
        // }

        // if (im.is_pressed(Input::Forward)) {
        //     rect.y -= speed;
        // }

        // if (im.is_pressed(Input::Back)) {
        //     rect.y += speed;
        // }

        // Finish handleing inputs
        // im.reset_just_inputs();

        // Clear render buffer
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Draw player
        // SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        // SDL_RenderFillRect(renderer, &rect);

        // Draw test geom
        // RenderFillCircle(renderer, &test_circle, 64, SDL_FColor {1.0f, 1.0f, 1.0f, 1.0f});

        // RenderFillArc(renderer, &test_arc, 2, SDL_FColor {1.0f, 1.0f, 1.0f, 1.0f});

        // RenderRoundedFillRect(renderer, &test_round_rect, 4, SDL_FColor {1.0f, 1.0f, 1.0f, 1.0f});

        // Render text
        // SDL_GetTextureSize(renderedText, &textRect.w, &textRect.h);
        // SDL_RenderTexture(renderer, renderedText, NULL, &textRect);

        // Swap frame buffers
        SDL_RenderPresent(renderer);

        // Delay for ~60 fps
        SDL_Delay(16);

        // lastFrameStart = frameStart;
    }

    // Cleanup SDL
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}