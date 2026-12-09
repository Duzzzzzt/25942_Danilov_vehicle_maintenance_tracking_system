#pragma once

#include <string>

#include "models/money.hpp"

namespace auto_service {

/**
 * \brief Расходник и его цена.
 */
class Consumable {
    int id = 0;
    std::string name;
    Money price;

public:
    int get_id() const;
    void set_id(int value);

    std::string get_name() const;
    void set_name(const std::string& value);

    Money get_price() const;
    void set_price(const Money& value);
};

}
