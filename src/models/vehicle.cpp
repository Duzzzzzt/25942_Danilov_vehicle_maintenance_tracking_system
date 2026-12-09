#include "vehicle.hpp"
#include <stdexcept>


namespace auto_service {

int Vehicle::get_id() const {
    return this->id;
}

void Vehicle::set_id(int value) {
    this->id = value;
}

int Vehicle::get_owner_id() const {
    return this->owner_id;
}

void Vehicle::set_owner_id(int value) {
    if (value <= 0) {
        throw std::invalid_argument("Владелец: id должен быть больше нуля");
    }
    this->owner_id = value;
}

std::string Vehicle::get_make() const {
    return this->make;
}

void Vehicle::set_make(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("Марка: не может быть пустой");
    }
    this->make = value;
}

std::string Vehicle::get_model() const {
    return this->model;
}

void Vehicle::set_model(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("Модель: не может быть пустой");
    }
    this->model = value;
}

std::string Vehicle::get_vin() const {
    return this->vin;
}

void Vehicle::set_vin(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("VIN: не может быть пустым");
    }
    this->vin = value;
}

std::string Vehicle::get_plate() const {
    return this->plate;
}

void Vehicle::set_plate(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("Госномер: не может быть пустым");
    }
    this->plate = value;
}

int Vehicle::get_year() const {
    return this->year;
}

void Vehicle::set_year(int value) {
    if (value <= 0) {
        throw std::invalid_argument("Год: должен быть больше нуля");
    }
    this->year = value;
}

int Vehicle::get_mileage() const {
    return this->mileage;
}

void Vehicle::set_mileage(int value) {
    if (value < 0) {
        throw std::invalid_argument("Пробег: не может быть отрицательным");
    }
    this->mileage = value;
}

std::string PassengerCar::get_kind() const {
    return "passenger";
}

Money PassengerCar::get_labor_rate() const {
    return Money(150000);
}

int PassengerCar::get_service_interval_km() const {
    return 15000;
}

std::string Truck::get_kind() const {
    return "truck";
}

Money Truck::get_labor_rate() const {
    return Money(250000);
}

int Truck::get_service_interval_km() const {
    return 20000;
}

std::string Motorcycle::get_kind() const {
    return "motorcycle";
}

Money Motorcycle::get_labor_rate() const {
    return Money(120000);
}

int Motorcycle::get_service_interval_km() const {
    return 10000;
}

std::unique_ptr<Vehicle> VehicleFactory::create(const std::string& kind) {
    if (kind == "passenger") {
        return std::make_unique<PassengerCar>();
    }
    if (kind == "truck") {
        return std::make_unique<Truck>();
    }
    if (kind == "motorcycle") {
        return std::make_unique<Motorcycle>();
    }
    throw std::invalid_argument("Неизвестный тип машины: " + kind);
}

}
