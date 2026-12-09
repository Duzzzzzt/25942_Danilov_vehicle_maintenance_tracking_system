#include "models/planned_maintenance.hpp"

#include <stdexcept>

namespace auto_service {

int PlannedMaintenance::get_id() const {
    return this->id;
}

void PlannedMaintenance::set_id(int value) {
    this->id = value;
}

int PlannedMaintenance::get_vehicle_id() const {
    return this->vehicle_id;
}

void PlannedMaintenance::set_vehicle_id(int value) {
    if (value <= 0) {
        throw std::invalid_argument("План ТО: id машины должен быть больше нуля");
    }
    this->vehicle_id = value;
}

std::string PlannedMaintenance::get_title() const {
    return this->title;
}

void PlannedMaintenance::set_title(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("План ТО: название не может быть пустым");
    }
    this->title = value;
}

Date PlannedMaintenance::get_due_date() const {
    return this->due_date;
}

void PlannedMaintenance::set_due_date(const Date& value) {
    if (!value.is_valid()) {
        throw std::invalid_argument("План ТО: неверная дата");
    }
    this->due_date = value;
}

std::string PlannedMaintenance::get_status() const {
    return this->status;
}

void PlannedMaintenance::set_status(const std::string& value) {
    if (value != "planned" && value != "done") {
        throw std::invalid_argument("План ТО: неизвестный статус");
    }
    this->status = value;
}

bool PlannedMaintenance::is_overdue(const Date& today) const {
    // просрочка считается только для ещё не выполненных пунктов
    if (this->status != "planned" || !this->due_date.is_valid()) {
        return false;
    }
    return this->due_date.days_to(today) > 0;
}

} 
