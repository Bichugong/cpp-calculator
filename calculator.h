#pragma once

#include <cmath>
#include <cstdint>
#include <sstream>
#include <optional>
#include <string>
#include <type_traits>

#include "pow.h"
#include "rational.h"

using Error = std::string;

template <class Number>
class Calculator {
public:
    void Set(Number number) { number_ = number; }
    Number GetNumber() const { return number_; }
    std::string GetNumberRepr() const {
        std::ostringstream output;
        if constexpr (std::is_same_v<Number, std::uint8_t>) {
            output << +number_;
        } else {
            output << number_;
        }
        return output.str();
    }

    void Save() { mem_ = number_; }
    void Load() {
        if (mem_) {
            number_ = *mem_;
        }
    }
    bool HasMem() const { return mem_.has_value(); }
    bool GetHasMem() const { return HasMem(); }

    std::optional<Error> Add(Number value) {
        number_ += value;
        return std::nullopt;
    }

    std::optional<Error> Sub(Number value) {
        number_ -= value;
        return std::nullopt;
    }

    std::optional<Error> Mul(Number value) {
        number_ *= value;
        return std::nullopt;
    }

    std::optional<Error> Div(Number value) {
        if constexpr (!std::is_floating_point_v<Number>) {
            if (value == Number{}) {
                return "Division by zero";
            }
        }
        number_ /= value;
        return std::nullopt;
    }

    std::optional<Error> Pow(Number exponent) {
        if constexpr (std::is_floating_point_v<Number>) {
            number_ = std::pow(number_, exponent);
        } else {
            if (number_ == Number{} && exponent == Number{}) {
                return "Zero power to zero";
            }

            if constexpr (std::is_same_v<Number, Rational>) {
                if (exponent.GetDenominator() != 1) {
                    return "Fractional power is not supported";
                }
                if (number_ == Number{} && exponent.GetNumerator() < 0) {
                    return "Division by zero";
                }
                number_ = ::Pow(number_, exponent);
            } else {
                if constexpr (std::is_signed_v<Number>) {
                    if (exponent < 0) {
                        return "Integer negative power";
                    }
                }
                number_ = IntegerPow(number_, exponent);
            }
        }
        return std::nullopt;
    }

private:
    Number number_{};
    std::optional<Number> mem_{};
};
