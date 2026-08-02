#pragma once

template <typename T>
struct Pose2D {
    T x;
    T y;
    T h;

    Pose2D (T x, T y, T h) : x(x), y(y), h(h) {}
};
