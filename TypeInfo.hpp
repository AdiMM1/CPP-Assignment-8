#pragma once

#include <cstddef>
#include <limits>
#include <string>
#include <type_traits>

namespace metaengine {

template <typename T>
struct TypeInfo {
    inline static const std::string name = "Unknown";
    static constexpr bool is_numeric = false;
    static constexpr bool is_pointer = false;
    static constexpr std::size_t size = sizeof(T);

    static std::string describe() {
        return "Unknown type of size " +
               std::to_string(size) + " bytes";
    }
};

template <>
struct TypeInfo<int> {
    inline static const std::string name = "int";
    static constexpr bool is_numeric = true;
    static constexpr bool is_pointer = false;
    static constexpr std::size_t size = sizeof(int);

    static constexpr int min_value = 
        std::numeric_limits<int>::min();

    static constexpr int max_value = 
        std::numeric_limits<int>::max();

    static std::string describe() {
        return "int: numeric type, size " +
               std::to_string(size) +
               " bytes, range [" +
               std::to_string(min_value) + ", " +
               std::to_string(max_value) + "]";
    }
};

template <>
struct TypeInfo<double> {
    inline static const std::string name = "double";
    static constexpr bool is_numeric = true;
    static constexpr bool is_pointer = false;
    static constexpr std::size_t size = sizeof(double);
    static constexpr double epsilon = 1e-9;

    static std::string describe() {
        return "double: floating-point type, size " +
               std::to_string(size) +
               " bytes, epsilon 1e-9";
    }
};

template <>
struct TypeInfo<bool> {
    inline static const std::string name = "bool";
    static constexpr bool is_numeric = false;
    static constexpr bool is_pointer = false;
    static constexpr std::size_t size = sizeof(bool);

    static std::string describe() {
        return "bool: boolean type, size " +
               std::to_string(size) + " byte" +
               (size == 1 ? "" : "s");
    }
};

template <>
struct TypeInfo<std::string> {
    inline static const std::string name = "string";
    static constexpr bool is_numeric = false;
    static constexpr bool is_pointer = false;
    static constexpr std::size_t size = sizeof(std::string);

    static std::string describe() {
        return "string: text type, size " +
               std::to_string(size) + " bytes";
    }
};

template <typename T>
struct TypeInfo<T*> {
    inline static const std::string name = "pointer";
    static constexpr bool is_numeric = false;
    static constexpr bool is_pointer = true;
    static constexpr std::size_t size = sizeof(T*);

    static std::string describe() {
        using Pointee = std::remove_cv_t<T>;

        std::string pointeeName;

        if constexpr (std::is_void_v<Pointee>) {
            pointeeName = "void";
        } else {
            pointeeName = TypeInfo<Pointee>::name;
        }

        return "pointer to " + pointeeName +
               ", size " + std::to_string(size) +
               " bytes";
    }
};

} // namespace metaengine