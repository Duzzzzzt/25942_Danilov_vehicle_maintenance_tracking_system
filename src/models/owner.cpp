#include "models/owner.hpp"
#include <stdexcept>

namespace auto_service {

Owner::Owner() : created_at(Date::today()) {}

int Owner::get_id() const {
    return this->id;
}

std::string Owner::get_full_name() const {
    return this->full_name;
}

std::string Owner::get_phone_number() const {
    return this->phone_number;
}

std::string Owner::get_email() const {
    return this->email;
}

std::string Owner::get_address() const {
    return this->address;
}

Date Owner::get_created_at() const {
    return this->created_at;
}

void Owner::set_id(int id) {
    this->id = id;
}

void Owner::set_full_name(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("ФИО: не может быть пустым");
    }
    this->full_name = value;
}

void Owner::set_phone_number(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("Телефон: не может быть пустым");
    }
    this->phone_number = value;
}

void Owner::set_email(const std::string& value) {
    this->email = value;
}

void Owner::set_address(const std::string& value) {
    this->address = value;
}

void Owner::set_created_at(const Date& value) {
    this->created_at = value;
}

}
