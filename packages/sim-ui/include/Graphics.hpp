#pragma once

#include "SDL3/SDL_render.h"
#include "Utils.hpp"

/**
 * @brief Represents a partial circle
 * 
 */
struct Arc {
    Position2 center;
    float radius;
    float start;
    float end;
};

bool RenderFillArc(SDL_Renderer* renderer, const Arc* arc, const int segments, SDL_FColor color);

struct Circle {
    Position2 center;
    float radius;
};

bool RenderFillCircle(SDL_Renderer* renderer, const Circle* circle, const int segments, SDL_FColor color);

struct RoundedRect {
    int x;
    int y;
    int w;
    int h;
    int radius;
};

bool RenderRoundedRect(SDL_Renderer* renderer, RoundedRect* rect);
bool RenderRoundedFillRect(SDL_Renderer *renderer, RoundedRect *rect, const int segments, SDL_FColor color);
