#pragma once

#include <compare>
#include <cstdlib>
#include <istream>
#include <numeric>
#include <ostream>
#include <stdexcept>

class Rational {
public:
    Rational() = default;

    Rational(int numerator, int denominator = 1)
        : numerator_(numerator), denominator_(denominator) {
        if (denominator_ == 0) {
            throw std::invalid_argument("Zero denominator");
        }
        const auto divisor = std::gcd(static_cast<long long>(numerator_),
                                      static_cast<long long>(denominator_));
        numerator_ /= divisor;
        denominator_ /= divisor;
        if (denominator_ < 0) {
            numerator_ = -numerator_;
            denominator_ = -denominator_;
        }
    }

    int GetNumerator() const { return numerator_; }
    int GetDenominator() const { return denominator_; }

    Rational& operator+=(const Rational& other) {
        return *this = {numerator_ * other.denominator_ + other.numerator_ * denominator_,
                        denominator_ * other.denominator_};
    }

    Rational& operator-=(const Rational& other) {
        return *this += -other;
    }

    Rational& operator*=(const Rational& other) {
        return *this = {numerator_ * other.numerator_, denominator_ * other.denominator_};
    }

    Rational& operator/=(const Rational& other) {
        return *this = {numerator_ * other.denominator_, denominator_ * other.numerator_};
    }

    Rational operator-() const { return {-numerator_, denominator_}; }

    friend Rational operator+(Rational lhs, const Rational& rhs) { return lhs += rhs; }
    friend Rational operator-(Rational lhs, const Rational& rhs) { return lhs -= rhs; }
    friend Rational operator*(Rational lhs, const Rational& rhs) { return lhs *= rhs; }
    friend Rational operator/(Rational lhs, const Rational& rhs) { return lhs /= rhs; }

    bool operator==(const Rational&) const = default;

    std::strong_ordering operator<=>(const Rational& other) const {
        return static_cast<long long>(numerator_) * other.denominator_
            <=> static_cast<long long>(other.numerator_) * denominator_;
    }

    friend std::ostream& operator<<(std::ostream& output, const Rational& value) {
        output << value.numerator_;
        if (value.denominator_ != 1) {
            output << " / " << value.denominator_;
        }
        return output;
    }

    friend std::istream& operator>>(std::istream& input, Rational& value) {
        int numerator{};
        if (!(input >> numerator)) {
            return input;
        }

        int denominator = 1;
        if (!input.eof()) {
            input >> std::ws;
        }
        if (!input.eof() && input.peek() == '/') {
            input.get();
            if (!(input >> denominator) || denominator == 0) {
                input.setstate(std::ios::failbit);
                return input;
            }
        }
        value = Rational(numerator, denominator);
        return input;
    }

private:
    int numerator_{};
    int denominator_{1};
};
