#ifndef CYCLER_HPP_
#define CYCLER_HPP_

#include <vector>

template <typename T>
struct Cycler {
    std::vector<T> keys;
    int currentIndex = 0;

    void forward();
    void back();
    T getCurrent();

    void addKey(T key);
    void pop();
};

#endif