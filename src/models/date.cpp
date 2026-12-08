#include "models/date.hpp"

#include <chrono>
#include <ctime>
#include <stdexcept>
#include <string>

namespace auto_service {


static bool is_leap(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static int days_in_month(int year, int month) {
    static const int days[] = {31, 28, 31, 30, 31, 30,
                               31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap(year)) {
        return 29;
    }
    return days[month - 1];
}

static std::string two_digits(int value) {
    if (value < 10) {
        return "0" + std::to_string(value);
    }
    return std::to_string(value);
}

static int julian_day(int year, int month, int day) {
    const int a = (14 - month) / 12;
    const int y = year + 4800 - a;
    const int m = month + 12 * a - 3;
    return day + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 -
           32045;
}

Date::Date() : year(0), month(0), day(0) {}

Date::Date(int year, int month, int day)
    : year(year), month(month), day(day) {}

int Date::get_year() const {
    return this->year;
}

int Date::get_month() const {
    return this->month;
}

int Date::get_day() const {
    return this->day;
}

bool Date::is_valid() const {
    if (this->year < 1 || this->month < 1 || this->month > 12) {
        return false;
    }
    return this->day >= 1 && this->day <= days_in_month(this->year, this->month);
}

std::string Date::to_string() const {
    if (!this->is_valid()) {
        return std::string();
    }

    std::string year_text = std::to_string(this->year);
    while (year_text.size() < 4) {
        year_text = "0" + year_text;
    }
    return year_text + "-" + two_digits(this->month) + "-" +
           two_digits(this->day);
}

Date Date::from_string(const std::string& text) {
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        throw std::invalid_argument("Date: ожидается YYYY-MM-DD");
    }

    int parsed_year = 0;
    int parsed_month = 0;
    int parsed_day = 0;
    try {
        parsed_year = std::stoi(text.substr(0, 4));
        parsed_month = std::stoi(text.substr(5, 2));
        parsed_day = std::stoi(text.substr(8, 2));
    } catch (const std::exception&) {
        throw std::invalid_argument("Date: ожидается YYYY-MM-DD");
    }

    const Date date(parsed_year, parsed_month, parsed_day);
    if (!date.is_valid()) {
        throw std::invalid_argument("Date: неверная дата");
    }
    return date;
}

Date Date::today() {
    const std::time_t now = std::chrono::system_clock::to_time_t(
        std::chrono::system_clock::now());
    const std::tm local = *std::localtime(&now);
    return Date(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday);
}

Date Date::add_months(int months) const {
    if (!this->is_valid()) {
        throw std::invalid_argument("Date: неверная дата");
    }

    int total_months = this->year * 12 + (this->month - 1) + months;
    int new_year = total_months / 12;
    int new_month = total_months % 12;
    if (new_month < 0) {
        new_month += 12;
        --new_year;
    }
    ++new_month;

    int new_day = this->day;
    const int last_day = days_in_month(new_year, new_month);
    if (new_day > last_day) {
        new_day = last_day;
    }
    return Date(new_year, new_month, new_day);
}

int Date::days_to(const Date& other) const {
    if (!this->is_valid() || !other.is_valid()) {
        throw std::invalid_argument("Date: неверная дата");
    }
    return julian_day(other.year, other.month, other.day) -
           julian_day(this->year, this->month, this->day);
}

}
