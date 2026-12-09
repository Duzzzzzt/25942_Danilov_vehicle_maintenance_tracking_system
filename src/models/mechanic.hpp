#pragma once

#include <string>

namespace auto_service {

/**
 * \brief Механик автосервиса.
 */
class Mechanic {
    int id = 0;
    std::string full_name;
    std::string specialization;
    std::string phone_number;
    bool is_active;

public:
    Mechanic();

    int get_id() const;
    std::string get_full_name() const;
    std::string get_specialization() const;
    std::string get_phone_number() const;
    bool get_is_active() const;

    void set_id(int id);
    void set_full_name(const std::string& value);
    void set_specialization(const std::string& value);
    void set_phone_number(const std::string& value);
    void set_is_active(bool value);
};

}
