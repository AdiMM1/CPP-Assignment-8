#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "TypeInfo.hpp"
#include "MySwap.hpp"
#include "Formatter.hpp"
#include "Derivative.hpp"
#include "PhysicsUnits.hpp"
#include "DecltypeUtils.hpp"

#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>

using namespace metaengine;

// Compile-time tests: these conditions must hold during compilation.
static_assert(TypeInfo<int>::size == sizeof(int));
static_assert(TypeInfo<double*>::is_pointer);
static_assert(std::is_same_v<Derivative<Const<7>>, Const<0>>);
static_assert(std::is_same_v<Derivative<Var>, Const<1>>);
static_assert(std::is_same_v<Derivative<Add<Var, Const<7>>>,
                             Add<Const<1>, Const<0>>>);
static_assert(std::is_same_v<Derivative<Mul<Var, Const<7>>>,
                             Add<Mul<Const<1>, Const<7>>,
                                 Mul<Var, Const<0>>>>);
static_assert(Derivative<Power<Var, 3>>::eval(2.0) == 12.0);
static_assert(power(2.0, -3) == 0.125);
static_assert(std::is_same_v<decltype(add(1, 2.0)), double>);

// TypeInfo: metadata beyond the instructor's public examples.
TEST_CASE("TypeInfo: boolean description includes its category") {
    CHECK(TypeInfo<bool>::describe().find("boolean type") != std::string::npos);
    CHECK(TypeInfo<bool>::size == sizeof(bool));
}

TEST_CASE("TypeInfo: string has platform-specific size") {
    CHECK(TypeInfo<std::string>::size == sizeof(std::string));
    CHECK(TypeInfo<std::string>::describe().find("text type") !=
          std::string::npos);
}

TEST_CASE("TypeInfo: pointer to const double") {
    CHECK(TypeInfo<const double*>::is_pointer);
    CHECK(TypeInfo<const double*>::describe().find("pointer to double") !=
          std::string::npos);
}

TEST_CASE("TypeInfo: pointer to pointer and void pointer") {
    CHECK(TypeInfo<int**>::size == sizeof(int**));
    CHECK(TypeInfo<int**>::describe().find("pointer to pointer") !=
          std::string::npos);
    CHECK(TypeInfo<void*>::describe().find("pointer to void") !=
          std::string::npos);
}

// Swap: aliasing, boundaries, and move-only types.
TEST_CASE("mySwap: swapping an integer with itself") {
    int value = 73;
    mySwap(value, value);
    CHECK(value == 73);
}

TEST_CASE("mySwap: minimum and maximum integers") {
    int lowest = std::numeric_limits<int>::min();
    int highest = std::numeric_limits<int>::max();
    mySwap(lowest, highest);
    CHECK(lowest == std::numeric_limits<int>::max());
    CHECK(highest == std::numeric_limits<int>::min());
}

TEST_CASE("mySwap: string self swap keeps all characters") {
    std::string text = "A longer string for the self-swap test";
    const std::string original = text;
    mySwap(text, text);
    CHECK(text == original);
}

TEST_CASE("mySwap: both false and self-swapped true") {
    bool a = false;
    bool b = false;
    mySwap(a, b);
    CHECK_FALSE(a);
    CHECK_FALSE(b);
    bool c = true;
    mySwap(c, c);
    CHECK(c);
}

TEST_CASE("mySwap: generic swap supports move-only objects") {
    auto first = std::make_unique<int>(13);
    auto second = std::make_unique<int>(99);
    mySwap(first, second);
    CHECK(*first == 99);
    CHECK(*second == 13);
}

// Formatter: formatting options and valid error handling.
TEST_CASE("Formatter: generic streamable character") {
    CHECK(Formatter<char>::format('A') == "A");
}

TEST_CASE("Formatter: multi-digit hexadecimal with uppercase letters") {
    CHECK(Formatter<int>::formatHex(4095) == "0xFFF");
}

TEST_CASE("Formatter: zero fractional digits and negative number") {
    CHECK(Formatter<double>::format(8.2, 0) == "8");
    CHECK(Formatter<double>::format(-1.25, 2) == "-1.25");
}

TEST_CASE("Formatter: invalid precision is rejected") {
    CHECK_THROWS_AS(Formatter<double>::format(1.0, -1), std::invalid_argument);
    CHECK_THROWS_AS(Formatter<double>::formatScientific(1.0, -1),
                    std::invalid_argument);
}

TEST_CASE("Formatter: scientific notation with a negative exponent") {
    CHECK(Formatter<double>::formatScientific(0.0012, 2) == "1.20e-03");
}

TEST_CASE("Formatter: case conversion preserves digits and punctuation") {
    CHECK(Formatter<std::string>::formatUpper("aB9!?") == "AB9!?");
    CHECK(Formatter<std::string>::formatLower("aB9!?") == "ab9!?");
}

TEST_CASE("Formatter: labeled empty string") {
    CHECK(Formatter<std::string>::formatWithLabel("empty", "") ==
          "empty: \"\" (length: 0)");
}

// Derivative: test actual symbolic differentiation, not just eval.
TEST_CASE("Derivative: a negative constant differentiates to zero") {
    using D = Derivative<Const<-8>>;
    CHECK(D::eval(23) == 0.0);
    CHECK(D::toString() == "0");
}

TEST_CASE("Derivative: variable differentiates to one") {
    using D = Derivative<Var>;
    CHECK(D::eval(-12) == 1.0);
    CHECK(D::toString() == "1");
}

TEST_CASE("Derivative: sum rule with nested expressions") {
    using E = Add<Add<Var, Const<9>>, Var>;
    using D = Derivative<E>;
    CHECK(D::eval(4) == 2.0);
    CHECK(D::toString() == "((1 + 0) + 1)");
}

TEST_CASE("Derivative: product rule for a polynomial") {
    using E = Mul<Var, Add<Var, Const<3>>>;
    using D = Derivative<E>;
    CHECK(D::eval(5) == 13.0);
    CHECK(D::eval(-2) == -1.0);
}

TEST_CASE("Derivative: second derivative of x multiplied by x") {
    using E = Mul<Var, Var>;
    using D2 = Derivative<Derivative<E>>;
    CHECK(D2::eval(11) == 2.0);
}

TEST_CASE("Derivative: power rule at a negative argument") {
    using D = Derivative<Power<Var, 4>>;
    CHECK(D::eval(-2) == -32.0);
}

TEST_CASE("Derivative: chain rule for a shifted square") {
    using E = Power<Add<Var, Const<3>>, 2>;
    using D = Derivative<E>;
    CHECK(D::eval(4) == 14.0);
    CHECK(D::eval(-3) == 0.0);
}

TEST_CASE("Derivative: zero power differentiates safely at zero") {
    using D = Derivative<Power<Var, 0>>;
    CHECK(D::eval(0) == 0.0);
}

TEST_CASE("Derivative: reciprocal expression and its derivative") {
    using E = Power<Var, -1>;
    using D = Derivative<E>;
    CHECK(E::eval(2) == doctest::Approx(0.5));
    CHECK(D::eval(2) == doctest::Approx(-0.25));
}

// Physics: inverse conversions, edge cases and extra exponent behavior.
TEST_CASE("Physics: temperature conversion round trip below freezing") {
    constexpr double original = -17.5;
    CHECK(fahrenheitToCelsius(celsiusToFahrenheit(original)) ==
          doctest::Approx(original));
}

TEST_CASE("Physics: distance conversion round trip") {
    constexpr double original = 135.75;
    CHECK(milesToKm(kmToMiles(original)) == doctest::Approx(original));
}

TEST_CASE("Physics: negative angle round trip") {
    constexpr double original = -135.0;
    CHECK(radiansToDegrees(degreesToRadians(original)) ==
          doctest::Approx(original));
}

TEST_CASE("Physics: reversing velocity does not change kinetic energy") {
    CHECK(kineticEnergy(3.0, -8.0) == kineticEnergy(3.0, 8.0));
}

TEST_CASE("Physics: power handles negative base and exponent") {
    CHECK(power(-2.0, -3) == doctest::Approx(-0.125));
    CHECK(power(-3.0, 4) == doctest::Approx(81.0));
    CHECK(power(1.0, std::numeric_limits<int>::min()) == 1.0);
}

TEST_CASE("Physics: negative power of zero is an error") {
    CHECK_THROWS_AS(power(0.0, -1), std::domain_error);
}

TEST_CASE("Physics: absolute value normalizes negative zero") {
    CHECK_FALSE(std::signbit(absVal(-0.0)));
}

// decltype: check both value and resulting type.
TEST_CASE("decltype: addition supports string concatenation") {
    const auto result = add(std::string("meta"), std::string("engine"));
    CHECK(result == "metaengine");
    CHECK((std::is_same_v<decltype(result), const std::string>));
}

TEST_CASE("decltype: multiplication promotes short to int") {
    const auto result = multiply(short{7}, short{8});
    CHECK(result == 56);
    CHECK((std::is_same_v<decltype(result), const int>));
}

TEST_CASE("decltype: mixed max and min return values instead of references") {
    CHECK((std::is_same_v<decltype(maxOf(1, 2)), int>));
    CHECK((std::is_same_v<decltype(minOf(1, 2.0)), double>));
    CHECK(maxOf(-7, -2.5) == doctest::Approx(-2.5));
    CHECK(minOf(-7, -2.5) == doctest::Approx(-7.0));
}

TEST_CASE("decltype: result traits follow integral promotions") {
    CHECK_FALSE((isAddResultFloating<char, char>()));
    CHECK((isMulResultIntegral<bool, short>()));
    CHECK_FALSE((isMulResultIntegral<long double, int>()));
}
