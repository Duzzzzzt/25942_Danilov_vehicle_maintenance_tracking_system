#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "models/vehicle.hpp"

using namespace auto_service;

TEST(VehicleTest, factory_creates_passenger_car) {
    std::unique_ptr<Vehicle> vehicle = VehicleFactory::create("passenger");

    ASSERT_NE(vehicle.get(), static_cast<Vehicle*>(NULL));
    EXPECT_EQ(vehicle->get_kind(), std::string("passenger"));
}

TEST(VehicleTest, stores_fields) {
    PassengerCar car;
    car.set_owner_id(1);
    car.set_make("Lada");
    car.set_model("Vesta");
    car.set_vin("XTA210990Y2765432");
    car.set_plate("А123ВС77");
    car.set_year(2020);
    car.set_mileage(50000);

    EXPECT_EQ(car.get_owner_id(), 1);
    EXPECT_EQ(car.get_make(), std::string("Lada"));
    EXPECT_EQ(car.get_model(), std::string("Vesta"));
    EXPECT_EQ(car.get_year(), 2020);
    EXPECT_EQ(car.get_mileage(), 50000);
}

TEST(VehicleTest, rejects_empty_make) {
    PassengerCar car;

    EXPECT_THROW(car.set_make(""), std::invalid_argument);
}

TEST(VehicleTest, rejects_zero_owner) {
    PassengerCar car;

    EXPECT_THROW(car.set_owner_id(0), std::invalid_argument);
}

TEST(VehicleTest, rejects_negative_mileage) {
    PassengerCar car;

    EXPECT_THROW(car.set_mileage(-1), std::invalid_argument);
}

TEST(VehicleTest, factory_rejects_unknown_kind) {
    EXPECT_THROW(VehicleFactory::create("bus"), std::invalid_argument);
}

TEST(VehicleTest, subclasses_have_rates) {
    PassengerCar car;
    Truck truck;
    Motorcycle motorcycle;

    EXPECT_EQ(car.get_labor_rate().get_kopecks(), 150000LL);
    EXPECT_EQ(car.get_service_interval_km(), 15000);
    EXPECT_EQ(truck.get_labor_rate().get_kopecks(), 250000LL);
    EXPECT_EQ(truck.get_service_interval_km(), 20000);
    EXPECT_EQ(motorcycle.get_labor_rate().get_kopecks(), 120000LL);
    EXPECT_EQ(motorcycle.get_service_interval_km(), 10000);
}
