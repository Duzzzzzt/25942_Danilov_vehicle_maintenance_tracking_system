#include "models/money.hpp"

#include <stdexcept>
#include <string>

namespace auto_service {


static std::string group_thousands(std::string digits) {
    std::string result;
    int counter = 0;
    for (int index = static_cast<int>(digits.size()) - 1; index >= 0; --index) {
        result = digits[index] + result;
        ++counter;
        if (counter == 3 && index > 0) {
            result = ' ' + result;
            counter = 0;
        }
    }
    return result;
}

static std::string two_digits(long long value) {
    if (value < 10) {
        return "0" + std::to_string(value);
    }
    return std::to_string(value);
}


Money::Money() : kopecks(0) {}

Money::Money(long long kopecks) : kopecks(kopecks) {
    if (this->kopecks < 0) {
        throw std::invalid_argument("Money: сумма не может быть отрицательной");
    }
}

Money Money::from_rubles(double rubles) {
    return Money(static_cast<long long>(rubles * 100.0 + 0.5));
}

long long Money::get_kopecks() const {
    return this->kopecks;
}

double Money::get_rubles() const {
    return static_cast<double>(this->kopecks) / 100.0;
}

std::string Money::to_string() const {
    const long long rubles = this->kopecks / 100;
    const long long cents = this->kopecks % 100;

    return group_thousands(std::to_string(rubles)) + "," + two_digits(cents) +
           " ₽";
}

Money Money::operator+(const Money& other) const {
    return Money(this->kopecks + other.kopecks);
}

Money Money::operator*(double factor) const {
    return Money(static_cast<long long>(
        static_cast<double>(this->kopecks) * factor + 0.5));
}

bool Money::operator==(const Money& other) const {
    return this->kopecks == other.kopecks;
}

bool Money::operator<(const Money& other) const {
    return this->kopecks < other.kopecks;
}

}
