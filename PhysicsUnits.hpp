#pragma once

#include <numbers>
#include <stdexcept>

namespace metaengine {


inline constexpr double PI = std::numbers::pi_v<double>; // NOLINT(readability-identifier-length)
inline constexpr double GRAVITY = 9.80665;
inline constexpr double SPEED_OF_LIGHT = 299792458.0;
inline constexpr double HALF = 0.5;

inline constexpr double FAHRENHEIT_OFFSET = 32.0;
inline constexpr double FAHRENHEIT_SCALE = 9.0 / 5.0;
inline constexpr double KM_PER_MILE = 1.609344;
inline constexpr double DEGREES_PER_HALF_TURN = 180.0;

constexpr double power(double base, int exponent) {
    if (exponent < 0) {
        if (base == 0.0) {
            throw std::domain_error("Zero cannot have a negative exponent");
        }
        base = 1.0 / base;
    }

    double result = 1.0;
    while (exponent != 0) {
        if (exponent % 2 != 0) {
            result *= base;
        }
        exponent /= 2;
        if (exponent != 0) {
            base *= base;
        }
    }
    return result;
}

constexpr double absVal(double value) {
    if (value == 0.0) {
        return 0.0;
    }
    return value < 0.0 ? -value : value;
}

constexpr double celsiusToFahrenheit(double celsius) {
    return celsius * FAHRENHEIT_SCALE + FAHRENHEIT_OFFSET;
}

constexpr double fahrenheitToCelsius(double fahrenheit) {
    return (fahrenheit - FAHRENHEIT_OFFSET) / FAHRENHEIT_SCALE;
}

constexpr double kmToMiles(double kilometers) {
    return kilometers / KM_PER_MILE;
}

constexpr double milesToKm(double miles) {
    return miles * KM_PER_MILE;
}

constexpr double degreesToRadians(double degrees) {
    return degrees * PI / DEGREES_PER_HALF_TURN;
}

constexpr double radiansToDegrees(double radians) {
    return radians * DEGREES_PER_HALF_TURN / PI;
}

constexpr double kineticEnergy(double mass, double velocity) {
    return HALF * mass * velocity * velocity;
}

constexpr double potentialEnergy(double mass, double height) {
    return mass * GRAVITY * height;
}

constexpr double massEnergy(double mass) {
    return mass * SPEED_OF_LIGHT * SPEED_OF_LIGHT;
}

constexpr double freeFallDistance(double seconds) {
    return HALF * GRAVITY * seconds * seconds;
}

} // namespace metaengine
