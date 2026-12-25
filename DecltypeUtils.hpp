#pragma once

#include <type_traits>
#include <utility>

namespace metaengine {

template <typename T, typename U>
constexpr auto add(T left, U right) -> decltype(left + right) {
    return left + right;
}

template <typename T, typename U>
constexpr auto multiply(T left, U right) -> decltype(left * right) {
    return left * right;
}


template <typename T, typename U>
constexpr auto maxOf(T left, U right)
    -> std::remove_cvref_t<decltype(left > right ? left : right)> {
    return left > right ? left : right;
}

template <typename T, typename U>
constexpr auto minOf(T left, U right)
    -> std::remove_cvref_t<decltype(left < right ? left : right)> {
    return left < right ? left : right;
}

template <typename T, typename U>
constexpr bool isAddResultFloating() {
    return std::is_floating_point_v<decltype(std::declval<T>() +
                                             std::declval<U>())>;
}

template <typename T, typename U>
constexpr bool isMulResultIntegral() {
    return std::is_integral_v<decltype(std::declval<T>() *
                                       std::declval<U>())>;
}

} // namespace metaengine
