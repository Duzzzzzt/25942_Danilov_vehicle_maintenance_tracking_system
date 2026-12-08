#pragma once

#include <memory>
#include <string>

namespace auto_service {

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
    virtual std::string get_kind_title() const = 0;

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

class PassengerCar : public Vehicle {
public:
    std::string get_kind() const override;
    std::string get_kind_title() const override;
};

class Truck : public Vehicle {
public:
    std::string get_kind() const override;
    std::string get_kind_title() const override;
};

class Motorcycle : public Vehicle {
public:
    std::string get_kind() const override;
    std::string get_kind_title() const override;
};

class VehicleFactory {
public:
    static std::unique_ptr<Vehicle> create(const std::string& kind);
};

}
