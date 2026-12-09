#include "models/consumable.hpp"

#include <stdexcept>

namespace auto_service {

int Consumable::get_id() const {
    return this->id;
}

void Consumable::set_id(int value) {
    this->id = value;
}

std::string Consumable::get_name() const {
    return this->name;
}

void Consumable::set_name(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("Название расходника: не может быть пустым");
    }
    this->name = value;
}

Money Consumable::get_price() const {
    return this->price;
}

void Consumable::set_price(const Money& value) {
    this->price = value;
}

}
