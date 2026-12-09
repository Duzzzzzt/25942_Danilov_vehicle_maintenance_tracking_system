#pragma once

#include <string>

#include "models/date.hpp"

namespace auto_service {

/**
 * \brief Владелец автомобиля.
 */
class Owner {
    int id = 0;
    std::string full_name;
    std::string phone_number;
    std::string email;
    std::string address;
    Date created_at;

public:
    Owner();

    int get_id() const;
    std::string get_full_name() const;
    std::string get_phone_number() const;
    std::string get_email() const;
    std::string get_address() const;
    Date get_created_at() const;

    void set_id(int id);
    void set_full_name(const std::string& value);
    void set_phone_number(const std::string& value);
    void set_email(const std::string& value);
    void set_address(const std::string& value);
    void set_created_at(const Date& value);
};

}
