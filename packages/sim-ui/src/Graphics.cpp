#include "Graphics.hpp"
#include "SDL3/SDL_pixels.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_render.h"
#include "SDL3/SDL_stdinc.h"
#include "Utils.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>

bool RenderRoundedRect(SDL_Renderer *renderer, RoundedRect *rect) {
    return false;
}

bool RenderRoundedFillRect(SDL_Renderer *renderer, RoundedRect *rect, const int segments, SDL_FColor color) {
    int radius = rect->radius;

    // Cap radius at the smallest rect dimension
    if (radius * 2 > std::min(rect->w, rect->h)) {
        radius = std::min(rect->w, rect->h) / 2;

        // Circle if the rect is square and radius >= side length
        // if (rect->w == rect->h) {
        //     Circle circle = {
        //         rect->x + rect->radius,
        //         rect->y + rect->radius,
        //         static_cast<float>(radius)
        //     };

        //     return RenderFillCircle(renderer, &circle, segments * 4, color);
        // }
    }

    int iw = rect->w - radius * 2;
    int ih = rect->h - radius * 2;

    // Create rects
    SDL_FRect middleRect;

    SDL_FRect sideRect;
    SDL_FRect otherRect;

    if (rect->w >= rect->h) {
        // Middle rect
        middleRect.x = rect->x + radius;
        middleRect.y = rect->y;

        middleRect.w = rect->w - (radius * 2);
        middleRect.h = rect->h;

        // Left rect
        sideRect.x = rect->x;
        sideRect.y = rect->y + radius;

        sideRect.w = radius;
        sideRect.h = ih;

        // Right rect
        otherRect.x = rect->x + radius + iw;
        otherRect.y = rect->y + radius;

        otherRect.w = radius;
        otherRect.h = ih;
    }

    if (rect->h > rect->w) {
        middleRect.x = rect->x;
        middleRect.y = rect->y + radius;

        middleRect.w = rect->w;
        middleRect.h = rect->h - (radius * 2);

        // Top rect
        sideRect.x = rect->x + radius;
        sideRect.y = rect->y;

        sideRect.w = iw;
        sideRect.h = radius;

        // Bottom rect
        otherRect.x = rect->x + radius;
        otherRect.y = rect->y + ih;

        otherRect.w = iw;
        otherRect.h = radius;
    }

    // Create Arcs
    Position2 ul = {
        rect->x + radius,
        rect->y + radius
    };

    Position2 ur = {
        rect->x + radius + iw,
        rect->y + radius
    };

    Position2 ll = {
        rect->x + radius,
        rect->y + radius + ih
    };

    Position2 lr = {
        rect->x + radius + iw,
        rect->y + radius + ih
    };

    Arc ul_a = {
        ul.x,
        ul.y,
        static_cast<float>(radius),
        SDL_PI_F,
        ( 3 * SDL_PI_F ) / 2
    };

    Arc ur_a = {
        ur.x,
        ur.y,
        static_cast<float>(radius),
        ( 3 * SDL_PI_F ) / 2,
        2 * SDL_PI_F
    };

    Arc ll_a = {
        ll.x,
        ll.y,
        static_cast<float>(radius),
        SDL_PI_F / 2,
        SDL_PI_F
    };

    Arc lr_a = {
        lr.x,
        lr.y,
        static_cast<float>(radius),
        0,
        SDL_PI_F / 2
    };

    SDL_SetRenderDrawColorFloat(renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(renderer, &middleRect);
    SDL_RenderFillRect(renderer, &sideRect);
    SDL_RenderFillRect(renderer, &otherRect);

    RenderFillArc(renderer, &ul_a, segments, color);
    RenderFillArc(renderer, &ur_a, segments, color);
    RenderFillArc(renderer, &ll_a, segments, color);
    RenderFillArc(renderer, &lr_a, segments, color);

    // SDL_Rect left = {

    // };

    // SDL_Rect right = {

    // };

    return true;
}

bool RenderFillCircle(SDL_Renderer* renderer, const Circle* circle, const int segments, SDL_FColor color) {
    Arc arc = {
        circle->center,
        circle->radius,
        0,
        SDL_PI_F * 2
    };

    return RenderFillArc(renderer, &arc, segments, color);
}

bool RenderFillArc(SDL_Renderer* renderer, const Arc* arc, const int segments, SDL_FColor color) {
    SDL_Vertex vertices[segments + 1];
    int indices[segments * 3];

    vertices[0].position.x = arc->center.x;
    vertices[0].position.y = arc->center.y;
    vertices[0].color = color;

    float arcSize = arc->end - arc->start;

    for (int i = 0; i <= segments; ++i) {
        float angle = arc->start + ( ( (float) i / segments ) * arcSize );

        vertices[i + 1].position.x = arc->center.x + cosf(angle) * arc->radius;
        vertices[i + 1].position.y = arc->center.y + sinf(angle) * arc->radius;
        vertices[i + 1].color = color;
    }

    for (int i = 0; i < segments; i++) {
        indices[i * 3 + 0] = 0;
        indices[i * 3 + 1] = i + 1;
        indices[i * 3 + 2] = i + 2;
    }

    SDL_RenderGeometry(renderer,
                    NULL,
                    vertices,
                    segments + 2,
                    indices,
                    segments * 3);

    return true;
}
