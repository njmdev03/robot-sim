#include "Cycler.hpp"

template <typename T>
void Cycler<T>::addKey(T key) {
    this->keys.emplace_back(key);
}

template <typename T>
T Cycler<T>::getCurrent() {
    if (this->keys.empty()) {
        return nullptr;
    }

    return keys[currentIndex];
}

template <typename T>
void Cycler<T>::forward() {
    currentIndex++;

    if (currentIndex >= keys.size()) {
        currentIndex %= keys.size();
    }
}

template <typename T>
void Cycler<T>::back() {
    currentIndex--;

    if (currentIndex < 0) {
        currentIndex %= keys.size();
    }
}