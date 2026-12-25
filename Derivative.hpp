#pragma once

#include <limits>
#include <string>
#include "PhysicsUnits.hpp"

namespace metaengine {

template <int N>
struct Const {
    static constexpr double eval(double /*x*/) {
        return N;
    }

    static std::string toString() {
        return std::to_string(N);
    }
};

struct Var {
    static constexpr double eval(double inputValue) {
        return inputValue;
    }

    static std::string toString() {
        return "x";
    }
};

template <typename L, typename R>
struct Add {
    static constexpr double eval(double inputValue) {
    return L::eval(inputValue) + R::eval(inputValue);
    }

    static std::string toString() {
        return "(" + L::toString() + " + " + R::toString() + ")";
    }
};

template <typename L, typename R>
struct Mul {
    static constexpr double eval(double inputValue) {
    return L::eval(inputValue) * R::eval(inputValue);
    }

    static std::string toString() {
        return "(" + L::toString() + " * " + R::toString() + ")";
    }
};

template <typename E, int N>
struct Power {
    static constexpr double eval(double inputValue) {
    if constexpr (N == 0) {
        return 1.0;
    } else {
        return power(E::eval(inputValue), N);
    }
    }

    static std::string toString() {
        return "(" + E::toString() + "^" + std::to_string(N) + ")";
    }
};

template <typename E>
struct Derive;

template <typename E>
using Derivative = typename Derive<E>::type;

template <int N>
struct Derive<Const<N>> {
    using type = Const<0>;
};

template <>
struct Derive<Var> {
    using type = Const<1>;
};

template <typename L, typename R>
struct Derive<Add<L, R>> {
    using type = Add<Derivative<L>, Derivative<R>>;
};

template <typename L, typename R>
struct Derive<Mul<L, R>> {
    using type = Add<Mul<Derivative<L>, R>, Mul<L, Derivative<R>>>;
};

template <typename E, int N>
struct Derive<Power<E, N>> {
    static_assert(N > std::numeric_limits<int>::min(),
                  "The derivative exponent must fit in int");
    using type = Mul<Mul<Const<N>, Power<E, N - 1>>, Derivative<E>>;
};

template <typename E>
struct Derive<Power<E, 0>> {
    using type = Const<0>;
};

} // namespace metaengine
