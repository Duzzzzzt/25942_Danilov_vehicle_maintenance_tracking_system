#include <gtest/gtest.h>

#include <cstdint>
#include <stdexcept>
#include <string>

#include "models/money.hpp"

using namespace auto_service;

TEST(MoneyTest, default_is_zero) {
    Money money;
    EXPECT_EQ(money.get_kopecks(), 0LL);
    EXPECT_EQ(money.to_string(), std::string("0,00 ₽"));
}

TEST(MoneyTest, rejects_negative_kopecks) {
    EXPECT_THROW(Money(-1), std::invalid_argument);
}

TEST(MoneyTest, from_rubles_rounds_to_kopecks) {
    EXPECT_EQ(Money::from_rubles(1500.5).get_kopecks(), 150050LL);
    EXPECT_EQ(Money::from_rubles(0.01).get_kopecks(), 1LL);
}

TEST(MoneyTest, adds_money) {
    Money total = Money(150050) + Money(49950);
    EXPECT_EQ(total.get_kopecks(), 200000LL);
}

TEST(MoneyTest, multiplies_by_quantity) {
    Money price(100000);
    EXPECT_EQ((price * 2.5).get_kopecks(), 250000LL);
    EXPECT_EQ((Money(333) * 1.5).get_kopecks(), 500LL);
}

TEST(MoneyTest, prints_readable) {
    EXPECT_EQ(Money(5).to_string(), std::string("0,05 ₽"));
    EXPECT_EQ(Money(123456).to_string(), std::string("1 234,56 ₽"));
}

TEST(MoneyTest, compares_money) {
    EXPECT_TRUE(Money(100) == Money(100));
    EXPECT_TRUE(Money(100) < Money(200));
    EXPECT_FALSE(Money(200) < Money(100));
}
