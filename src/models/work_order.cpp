#include "models/work_order.hpp"

#include <stdexcept>

namespace auto_service {

WorkOrder::WorkOrder() : opened_at(Date::today()) {}

int WorkOrder::get_id() const {
    return this->id;
}

void WorkOrder::set_id(int value) {
    this->id = value;
}

int WorkOrder::get_vehicle_id() const {
    return this->vehicle_id;
}

void WorkOrder::set_vehicle_id(int value) {
    if (value <= 0) {
        throw std::invalid_argument("Заказ: id машины должен быть больше нуля");
    }
    this->vehicle_id = value;
}

int WorkOrder::get_mechanic_id() const {
    return this->mechanic_id;
}

void WorkOrder::set_mechanic_id(int value) {
    if (value < 0) {
        throw std::invalid_argument("Заказ: id механика не может быть отрицательным");
    }
    this->mechanic_id = value;
}

std::string WorkOrder::get_status() const {
    return this->status;
}

void WorkOrder::set_status(const std::string& value) {
    if (value != "open" && value != "completed" && value != "cancelled") {
        throw std::invalid_argument("Заказ: неизвестный статус");
    }
    this->status = value;
}

Date WorkOrder::get_opened_at() const {
    return this->opened_at;
}

void WorkOrder::set_opened_at(const Date& value) {
    this->opened_at = value;
}

const std::vector<std::unique_ptr<OrderItem>>& WorkOrder::get_items() const {
    return this->items;
}

void WorkOrder::add_item(std::unique_ptr<OrderItem> item) {
    if (this->status != "open") {
        throw std::runtime_error("Заказ: нельзя менять закрытый заказ");
    }
    if (!item) {
        throw std::invalid_argument("Заказ: пустая строка");
    }
    this->items.push_back(std::move(item));
}

Money WorkOrder::get_total() const {
    Money total;
    for (const auto& item : this->items) {
        total = total + item->get_total();
    }
    return total;
}

void WorkOrder::close() {
    if (this->status != "open") {
        throw std::runtime_error("Заказ: уже закрыт или отменён");
    }
    if (this->items.empty()) {
        throw std::runtime_error("Заказ: нельзя закрыть пустой заказ");
    }
    this->status = "completed";
}

}