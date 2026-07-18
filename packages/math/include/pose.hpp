#ifndef POSE_HPP_
#define POSE_HPP_

template <typename T>
struct Pose2D {
    T x;
    T y;
    T h;

    Pose2D (T x, T y, T h) : x(x), y(y), h(h) {}
};

#endif