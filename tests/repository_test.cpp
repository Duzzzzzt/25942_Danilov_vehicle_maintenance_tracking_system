#include <gtest/gtest.h>

#include <optional>
#include <string>

#include "database/database.hpp"
#include "database/maintenance_repository.hpp"
#include "database/mechanic_repository.hpp"
#include "models/date.hpp"
#include "models/mechanic.hpp"
#include "models/planned_maintenance.hpp"

using namespace auto_service;

TEST(RepositoryTest, mechanic_crud) {
    Database db(":memory:");
    MechanicRepository repository(db);

    Mechanic mechanic;
    mechanic.set_full_name("Иванов Иван");
    mechanic.set_specialization("Двигатели");
    mechanic.set_phone_number("+7 913 000-00-00");
    ASSERT_GT(repository.save(mechanic), 0);

    std::optional<Mechanic> found = repository.find_by_id(mechanic.get_id());
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->get_full_name(), std::string("Иванов Иван"));
    EXPECT_EQ(found->get_specialization(), std::string("Двигатели"));
    EXPECT_TRUE(found->get_is_active());

    found->set_specialization("Ходовая часть");
    repository.save(*found);
    std::optional<Mechanic> updated = repository.find_by_id(mechanic.get_id());
    ASSERT_TRUE(updated.has_value());
    EXPECT_EQ(updated->get_specialization(), std::string("Ходовая часть"));

    repository.remove(mechanic.get_id());
    EXPECT_FALSE(repository.find_by_id(mechanic.get_id()).has_value());
}

TEST(RepositoryTest, planned_maintenance_crud) {
    Database db(":memory:");
    MaintenanceRepository repository(db);

    PlannedMaintenance plan;
    plan.set_vehicle_id(1);
    plan.set_title("Замена масла");
    plan.set_due_date(Date(2026, 1, 15));
    ASSERT_GT(repository.save(plan), 0);

    std::optional<PlannedMaintenance> found =
        repository.find_by_id(plan.get_id());
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->get_title(), std::string("Замена масла"));
    EXPECT_EQ(found->get_status(), std::string("planned"));

    found->set_status("done");
    repository.save(*found);
    std::optional<PlannedMaintenance> updated =
        repository.find_by_id(plan.get_id());
    ASSERT_TRUE(updated.has_value());
    EXPECT_EQ(updated->get_status(), std::string("done"));

    repository.remove(plan.get_id());
    EXPECT_FALSE(repository.find_by_id(plan.get_id()).has_value());
}
