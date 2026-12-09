#include "models/work_type.hpp"

#include <stdexcept>

namespace auto_service {

int WorkType::get_id() const {
    return this->id;
}

void WorkType::set_id(int value) {
    this->id = value;
}

std::string WorkType::get_name() const {
    return this->name;
}

void WorkType::set_name(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("Название работы: не может быть пустым");
    }
    this->name = value;
}

Money WorkType::get_price_per_hour() const {
    return this->price_per_hour;
}

void WorkType::set_price_per_hour(const Money& value) {
    this->price_per_hour = value;
}

}
