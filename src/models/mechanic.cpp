#include "models/mechanic.hpp"

#include <stdexcept>

namespace auto_service {

Mechanic::Mechanic() : is_active(true) {}

int Mechanic::get_id() const {
    return this->id;
}

std::string Mechanic::get_full_name() const {
    return this->full_name;
}

std::string Mechanic::get_specialization() const {
    return this->specialization;
}

std::string Mechanic::get_phone_number() const {
    return this->phone_number;
}

bool Mechanic::get_is_active() const {
    return this->is_active;
}

void Mechanic::set_id(int id) {
    this->id = id;
}

void Mechanic::set_full_name(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("ФИО: не может быть пустым");
    }
    this->full_name = value;
}

void Mechanic::set_specialization(const std::string& value) {
    this->specialization = value;
}

void Mechanic::set_phone_number(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("Телефон: не может быть пустым");
    }
    this->phone_number = value;
}

void Mechanic::set_is_active(bool value) {
    this->is_active = value;
}

}
