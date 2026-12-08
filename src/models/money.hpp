#pragma once

#include <string>

namespace auto_service {

class Money {
    long long kopecks;

public:
    Money();
    explicit Money(long long kopecks);

    static Money from_rubles(double rubles);

    long long get_kopecks() const;
    double get_rubles() const;
    std::string to_string() const;

    Money operator+(const Money& other) const;
    Money operator*(double factor) const;
    bool operator==(const Money& other) const;
    bool operator<(const Money& other) const;
};

}
