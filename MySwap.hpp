#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace metaengine {

template <typename T>
void mySwap(T& first, T& second) {
    std::cout << "Generic swap\n";
    if (std::addressof(first) != std::addressof(second)) {
        std::swap(first, second);
    }
}

template <>
inline void mySwap<int>(int& first, int& second) {
    std::cout << "Int XOR swap\n";
    if (std::addressof(first) != std::addressof(second)) {
        first ^= second;
        second ^= first;
        first ^= second;
    }
}

template <>
inline void mySwap<std::string>(std::string& first, std::string& second) {
    std::cout << "String optimized swap\n";
    first.swap(second);
}

template <>
inline void mySwap<bool>(bool& first, bool& second) {
    std::cout << "Bool logical swap\n";
    if (first != second) {
        first = !first;
        second = !second;
    }
}

} // namespace metaengine
