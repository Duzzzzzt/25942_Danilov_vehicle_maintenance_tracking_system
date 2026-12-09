#include <gtest/gtest.h>

#include <cstddef>
#include <memory>

#include "database/database.hpp"
#include "models/owner.hpp"
#include "models/vehicle.hpp"
#include "services/app_service.hpp"
#include "services/seed_service.hpp"

using namespace auto_service;

TEST(SeedServiceTest, backfills_mechanics_when_owners_exist) {
    Database db(":memory:");
    AppService service(db);

    Owner owner;
    owner.set_full_name("Тестовый Владелец");
    owner.set_phone_number("+7 913 000-00-99");
    service.save_owner(owner);

    SeedService seed(service);
    seed.seed_if_empty();

    EXPECT_EQ(service.get_mechanics().size(), std::size_t(2));
    EXPECT_TRUE(service.get_planned_maintenance().empty());
}

TEST(SeedServiceTest, backfills_plans_when_vehicles_exist) {
    Database db(":memory:");
    AppService service(db);

    Owner owner;
    owner.set_full_name("Тестовый Владелец");
    owner.set_phone_number("+7 913 000-00-99");
    service.save_owner(owner);

    std::unique_ptr<Vehicle> car = VehicleFactory::create("passenger");
    car->set_owner_id(owner.get_id());
    car->set_make("Lada");
    car->set_model("Vesta");
    car->set_vin("XTA210990Y2765432");
    car->set_plate("А123ВС77");
    car->set_year(2020);
    car->set_mileage(1000);
    service.save_vehicle(*car);

    SeedService seed(service);
    seed.seed_if_empty();

    EXPECT_EQ(service.get_mechanics().size(), std::size_t(2));
    EXPECT_EQ(service.get_planned_maintenance().size(), std::size_t(1));
}
