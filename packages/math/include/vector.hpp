#ifndef VECTOR_HPP_
#define VECTOR_HPP_

template <typename T>
struct Vector2 {
    T x;
    T y;

    Vector2 (T x, T y) : x(x), y(y) {}
};

#endif