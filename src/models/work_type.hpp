#pragma once

#include <string>

#include "models/money.hpp"

namespace auto_service {

/**
 * \brief Вид работ и цена за нормо-час.
 */
class WorkType {
    int id = 0;
    std::string name;
    Money price_per_hour;

public:
    int get_id() const;
    void set_id(int value);

    std::string get_name() const;
    void set_name(const std::string& value);

    Money get_price_per_hour() const;
    void set_price_per_hour(const Money& value);
};

}
