#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "models/date.hpp"

using namespace auto_service;

TEST(DateTest, stores_parts_and_prints_iso) {
    Date date(2026, 1, 15);

    EXPECT_TRUE(date.is_valid());
    EXPECT_EQ(date.get_year(), 2026);
    EXPECT_EQ(date.get_month(), 1);
    EXPECT_EQ(date.get_day(), 15);
    EXPECT_EQ(date.to_string(), std::string("2026-01-15"));
}

TEST(DateTest, parses_iso_string) {
    const Date date = Date::from_string("2026-01-15");

    EXPECT_EQ(date.get_year(), 2026);
    EXPECT_EQ(date.get_month(), 1);
    EXPECT_EQ(date.get_day(), 15);
}

TEST(DateTest, rejects_bad_iso_string) {
    EXPECT_THROW(Date::from_string("2026-13-01"), std::invalid_argument);
    EXPECT_THROW(Date::from_string("15.01.2026"), std::invalid_argument);
}

TEST(DateTest, adds_months_and_clamps_day) {
    EXPECT_EQ(Date(2026, 1, 15).add_months(1).to_string(),
              std::string("2026-02-15"));
    EXPECT_EQ(Date(2026, 1, 31).add_months(1).to_string(),
              std::string("2026-02-28"));
    EXPECT_EQ(Date(2026, 12, 15).add_months(1).to_string(),
              std::string("2027-01-15"));
}

TEST(DateTest, counts_days_between) {
    const Date first(2026, 1, 1);
    const Date second(2026, 1, 6);

    EXPECT_EQ(first.days_to(second), 5);
    EXPECT_EQ(second.days_to(first), -5);
}
