#include <cmath>
#include "math.hpp"

template<typename T>
T math_ex::to_rad(T deg) {
    return deg * ( M_PI / 180 );
}

template<typename T>
T math_ex::to_deg(T rad) {
    return rad * ( 180 / M_PI );
}
