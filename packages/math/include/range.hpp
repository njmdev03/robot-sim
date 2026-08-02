#pragma once

namespace range {
    template<typename T>
    T clip(T val, T min, T max) {
        if ( val < min ) {
            return min;
        } else if ( val > max ) {
            return max;
        } else{
            return val;
        }
    }
}
