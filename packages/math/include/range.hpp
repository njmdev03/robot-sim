#ifndef RANGE_HPP_
#define RANGE_HPP_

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

#endif