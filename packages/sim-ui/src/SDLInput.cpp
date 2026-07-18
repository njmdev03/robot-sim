#include "SDLInput.hpp"

void SDLInputManager::process_event(SDL_Event *event) {
    for (int i = 0; i < sizeof(mapping); ++i) {
        if (event -> type == SDL_EVENT_KEY_DOWN) {
            if (mapping[i] == event -> key.key) {
                inputs[i] = true;
            }
        }

        if (event -> type == SDL_EVENT_KEY_UP) {
            if (mapping[i] == event -> key.key) {
                inputs[i] = false;
            }
        }
    }
}

bool SDLInputManager::is_pressed(Input input) {
    return inputs[to_index(input)];
}