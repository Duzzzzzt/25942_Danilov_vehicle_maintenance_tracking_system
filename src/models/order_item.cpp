#include "models/order_item.hpp"

#include <stdexcept>

namespace auto_service {

int OrderItem::get_id() const {
    return this->id;
}

void OrderItem::set_id(int value) {
    this->id = value;
}

int OrderItem::get_order_id() const {
    return this->order_id;
}

void OrderItem::set_order_id(int value) {
    this->order_id = value;
}

std::string OrderItem::get_title() const {
    return this->title;
}

void OrderItem::set_title(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("Строка заказа: название не может быть пустым");
    }
    this->title = value;
}

Money OrderItem::get_unit_price() const {
    return this->unit_price;
}

void OrderItem::set_unit_price(const Money& value) {
    this->unit_price = value;
}

double OrderItem::get_quantity() const {
    return this->quantity;
}

void OrderItem::set_quantity(double value) {
    if (value <= 0.0) {
        throw std::invalid_argument("Строка заказа: количество должно быть больше нуля");
    }
    this->quantity = value;
}

std::string WorkLine::get_kind() const {
    return "work";
}

std::string WorkLine::get_unit() const {
    return "нормо-ч";
}

Money WorkLine::get_total() const {
    return this->get_unit_price() * this->get_quantity();
}

std::string ConsumableLine::get_kind() const {
    return "consumable";
}

std::string ConsumableLine::get_unit() const {
    return "шт";
}

Money ConsumableLine::get_total() const {
    return this->get_unit_price() * this->get_quantity();
}

}
