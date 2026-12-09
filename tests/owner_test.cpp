#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "models/mechanic.hpp"
#include "models/owner.hpp"

using namespace auto_service;

class OwnerTest : public ::testing::Test {
protected:
    Owner owner;
};

class MechanicTest : public ::testing::Test {
protected:
    Mechanic mechanic;
};

TEST_F(OwnerTest, stores_owner_fields) {
    owner.set_full_name("Иванов Иван Иванович");
    owner.set_phone_number("+7 913 000-00-00");
    owner.set_email("ivanov@example.com");
    owner.set_address("Новосибирск, ул. Ленина, 1");

    ASSERT_EQ(owner.get_full_name(), std::string("Иванов Иван Иванович"));
    EXPECT_EQ(owner.get_phone_number(), std::string("+7 913 000-00-00"));
    EXPECT_EQ(owner.get_email(), std::string("ivanov@example.com"));
}

TEST_F(OwnerTest, rejects_empty_full_name) {
    EXPECT_THROW(owner.set_full_name(""), std::invalid_argument);
}

TEST_F(OwnerTest, rejects_empty_phone) {
    EXPECT_THROW(owner.set_phone_number(""), std::invalid_argument);
}

TEST_F(OwnerTest, allows_empty_email) {
    owner.set_email("");

    EXPECT_EQ(owner.get_email(), std::string(""));
}

TEST_F(MechanicTest, defaults_to_active) {
    mechanic.set_full_name("Сидоров Сергей");
    mechanic.set_phone_number("+7 913 111-11-11");

    EXPECT_TRUE(mechanic.get_is_active());
}

TEST_F(MechanicTest, rejects_empty_phone) {
    EXPECT_THROW(mechanic.set_phone_number(""), std::invalid_argument);
}
