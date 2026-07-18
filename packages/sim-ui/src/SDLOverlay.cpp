// #include "SDLOverlay.hpp"
// #include "Utils.hpp"

// DebugOverlay::DebugOverlay() {}

// SDL_FRect DebugOverlay::RenderText(
//                 SDL_Renderer* renderer,
//                 StyledText text,
//                 Position2 pos)
// {
//     SDL_Surface* surface = TTF_RenderText_Blended(
//         text.style.font, 
//         text.text.c_str(), 
//         0, 
//         text.style.color
//     );
//     SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

//     SDL_FRect dst;
//     dst.x = pos.x;
//     dst.y = pos.y;
//     dst.w = surface->w;
//     dst.h = surface->h;

//     SDL_RenderTexture(renderer, texture, nullptr, &dst);

//     SDL_DestroySurface(surface);
//     SDL_DestroyTexture(texture);

//     return dst;
// }

// void DebugOverlay::RenderDebugOverlay(SDL_Renderer* renderer,
//                     const std::vector<DebugRow>& rows)
// {
//     int x = 10; // offset
//     int y = 10; // offset
//     int lineSpacing = 4; // line spacing

//     for (const auto& row : rows)
//     {
//         int lineHeight = std::max(
//                 TTF_GetFontHeight(row.label.style.font),
//                 TTF_GetFontHeight(row.value.style.font)
//             );

//         // Render label
//         SDL_FRect lbl_dst = RenderText(
//             renderer, 
//             row.label,
//             Position2 {x, y}
//         );

//         // Render value next to label
//         RenderText(
//             renderer, 
//             row.value, 
//             Position2 { static_cast<int>(x + lbl_dst.w), y }
//         );

//         y += lineHeight;
//     }
// }