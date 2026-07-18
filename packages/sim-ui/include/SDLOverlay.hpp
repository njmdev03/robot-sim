// #include "SDL3/SDL_pixels.h"
// #include "SDL3/SDL_rect.h"
// #include "SDL3/SDL_render.h"
// #include <SDL3_ttf/SDL_ttf.h>
// #include <string>
// #include <vector>

// #include "Utils.hpp"

// struct TextStyle {
//     TTF_Font* font;
//     SDL_Color color = {255, 255, 255, SDL_ALPHA_OPAQUE};
// };

// struct StyledText {
//     std::string text;
//     TextStyle style;
// };

// struct DebugRow {
//     StyledText label;
//     StyledText separator;
//     StyledText value;
// };

// class DebugOverlay {
// private:
    

// public:
//     DebugOverlay();

//     /**
//      * @brief Render SDL text, return the text position and dimensions
//      * 
//      * @param renderer 
//      * @param font 
//      * @param text 
//      * @param color 
//      * @param x 
//      * @param y 
//      * @return SDL_FRect 
//      */
//     SDL_FRect RenderText(
//         SDL_Renderer* renderer,
//         StyledText text,
//         Position2 offset
//     );

//     void RenderDebugOverlay(
//         SDL_Renderer* renderer,
//         const std::vector<DebugRow>& rows
//     );
// };