#include <numbers>
#include "math_ex.hpp"

template<typename T>
T math_ex::to_rad(T deg) {
    return deg * ( std::numbers::pi / 180 );
}

template<typename T>
T math_ex::to_deg(T rad) {
    return rad * ( 180 / std::numbers::pi );
}
