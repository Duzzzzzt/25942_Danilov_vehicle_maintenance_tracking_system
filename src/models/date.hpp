#pragma once

#include <string>

namespace auto_service {

/**
 * \brief Дата в формате год-месяц-день.
 * \details В базе данных хранится ISO-строкой YYYY-MM-DD.
 */
class Date {
    int year;
    int month;
    int day;

public:
    Date();
    Date(int year, int month, int day);

    int get_year() const;
    int get_month() const;
    int get_day() const;

    bool is_valid() const;
    std::string to_string() const;

    static Date from_string(const std::string& text);
    static Date today();

    Date add_months(int months) const;
    int days_to(const Date& other) const;
};

}
