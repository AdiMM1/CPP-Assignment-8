#pragma once

#include <cctype>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>

namespace metaengine {

template <typename T>    
struct Formatter {
    static std::string format(const T& value) {
        std::ostringstream output;
        output << value;
        return output.str();
    }
};

template <>
struct Formatter<int> {
    static std::string format(int value) {
        return std::to_string(value);
    }

    static std::string formatHex(int value) {
        std::ostringstream output;
        output << "0x" << std::uppercase << std::hex << value;
        return output.str();
    }
};

template <>
struct Formatter<double> {
    static constexpr int defaultPrecision = 2;

    static std::string format(double value, int precision = defaultPrecision) {
        checkPrecision(precision);
        std::ostringstream output;
        output << std::fixed << std::setprecision(precision) << value;
        return output.str();
    }

    static std::string formatScientific(double value,
                                        int precision = defaultPrecision) {
        checkPrecision(precision);
        std::ostringstream output;
        output << std::scientific << std::setprecision(precision) << value;
        return output.str();
    }

    static std::string formatWithLabel(const std::string& label, double value,
                                       int precision = defaultPrecision) {
        return label + ": " + format(value, precision);
    }

private:
    static void checkPrecision(int precision) {
        if (precision < 0) {
            throw std::invalid_argument("Precision must be non-negative");
        }
    }
};

template <>
struct Formatter<bool> {
    static std::string format(bool value) {
        return value ? "true" : "false";
    }

    static std::string formatYesNo(bool value) {
        return value ? "Yes" : "No";
    }

    static std::string formatOnOff(bool value) {
        return value ? "ON" : "OFF";
    }
};

template <>
struct Formatter<std::string> {
    static std::string format(const std::string& value) {
        return "\"" + value + "\"";
    }

    static std::string formatUpper(std::string value) {
        for (char& character : value) {
            character = static_cast<char>(
                std::toupper(static_cast<unsigned char>(character)));
        }
        return value;
    }

    static std::string formatLower(std::string value) {
        for (char& character : value) {
            character = static_cast<char>(
                std::tolower(static_cast<unsigned char>(character)));
        }
        return value;
    }

    static std::string formatWithLabel(const std::string& label,
                                       const std::string& value) {
        return label + ": " + format(value) +
               " (length: " + std::to_string(value.size()) + ")";
    }
};

} // namespace metaengine
