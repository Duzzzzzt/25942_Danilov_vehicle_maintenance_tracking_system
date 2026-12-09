#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "models/date.hpp"
#include "models/planned_maintenance.hpp"

using namespace auto_service;

TEST(PlannedMaintenanceTest, stores_fields) {
    PlannedMaintenance plan;
    plan.set_vehicle_id(1);
    plan.set_title("Замена масла");
    plan.set_due_date(Date(2026, 1, 15));

    EXPECT_EQ(plan.get_vehicle_id(), 1);
    EXPECT_EQ(plan.get_title(), std::string("Замена масла"));
    EXPECT_EQ(plan.get_due_date().to_string(), std::string("2026-01-15"));
    EXPECT_EQ(plan.get_status(), std::string("planned"));
}

TEST(PlannedMaintenanceTest, rejects_empty_title) {
    PlannedMaintenance plan;

    EXPECT_THROW(plan.set_title(""), std::invalid_argument);
}

TEST(PlannedMaintenanceTest, rejects_unknown_status) {
    PlannedMaintenance plan;

    EXPECT_THROW(plan.set_status("unknown"), std::invalid_argument);
}

TEST(PlannedMaintenanceTest, is_overdue_by_date) {
    PlannedMaintenance plan;
    plan.set_vehicle_id(1);
    plan.set_title("Замена масла");
    plan.set_due_date(Date(2026, 1, 1));

    EXPECT_FALSE(plan.is_overdue(Date(2026, 1, 1)));
    EXPECT_TRUE(plan.is_overdue(Date(2026, 1, 6)));

    plan.set_status("done");
    EXPECT_FALSE(plan.is_overdue(Date(2026, 1, 6)));
}
