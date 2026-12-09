#pragma once

#include <memory>
#include <string>

#include "models/money.hpp"

namespace auto_service {

/**
 * \brief Базовый класс автомобиля.
 * \details Полиморфная иерархия: легковой, грузовой, мотоцикл.
 */
class Vehicle {
    int id = 0;
    int owner_id = 0;
    std::string make;
    std::string model;
    std::string vin;
    std::string plate;
    int year = 0;
    int mileage = 0;

public:
    virtual ~Vehicle() = default;

    virtual std::string get_kind() const = 0;
    virtual Money get_labor_rate() const = 0;
    virtual int get_service_interval_km() const = 0;

    int get_id() const;
    void set_id(int value);

    int get_owner_id() const;
    void set_owner_id(int value);

    std::string get_make() const;
    void set_make(const std::string& value);

    std::string get_model() const;
    void set_model(const std::string& value);

    std::string get_vin() const;
    void set_vin(const std::string& value);

    std::string get_plate() const;
    void set_plate(const std::string& value);

    int get_year() const;
    void set_year(int value);

    int get_mileage() const;
    void set_mileage(int value);
};

/**
 * \brief Легковой автомобиль.
 */
class PassengerCar : public Vehicle {
public:
    std::string get_kind() const override;
    Money get_labor_rate() const override;
    int get_service_interval_km() const override;
};

/**
 * \brief Грузовой автомобиль.
 */
class Truck : public Vehicle {
public:
    std::string get_kind() const override;
    Money get_labor_rate() const override;
    int get_service_interval_km() const override;
};

/**
 * \brief Мотоцикл.
 */
class Motorcycle : public Vehicle {
public:
    std::string get_kind() const override;
    Money get_labor_rate() const override;
    int get_service_interval_km() const override;
};

/**
 * \brief Фабрика автомобилей по строковому типу.
 */
class VehicleFactory {
public:
    /**
     * \brief Создаёт автомобиль по строковому типу.
     * \param kind passenger, truck или motorcycle
     * \throw std::invalid_argument при неизвестном типе
     */
    static std::unique_ptr<Vehicle> create(const std::string& kind);
};

}
