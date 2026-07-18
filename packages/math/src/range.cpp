#include "range.hpp"

template<typename T>
T range::clip(T val, T min, T max) {
    if ( val < min ) {
        return min;
    } else if ( val > max ) {
        return max;
    } else{
        return val;
    }
}
