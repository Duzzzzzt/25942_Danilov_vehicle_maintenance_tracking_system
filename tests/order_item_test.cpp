#include <gtest/gtest.h>

#include <memory>
#include <string>

#include "models/money.hpp"
#include "models/order_item.hpp"

using namespace auto_service;

TEST(OrderItemTest, work_line_has_unit_and_total) {
    WorkLine line;
    line.set_unit_price(Money(150000));
    line.set_quantity(2.0);

    const OrderItem& item = line;
    EXPECT_EQ(item.get_kind(), std::string("work"));
    EXPECT_EQ(item.get_unit(), std::string("нормо-ч"));
    EXPECT_EQ(item.get_total().get_kopecks(), 300000LL);
}

TEST(OrderItemTest, consumable_line_has_unit_and_total) {
    ConsumableLine line;
    line.set_unit_price(Money(50000));
    line.set_quantity(3.0);

    const OrderItem& item = line;
    EXPECT_EQ(item.get_kind(), std::string("consumable"));
    EXPECT_EQ(item.get_unit(), std::string("шт"));
    EXPECT_EQ(item.get_total().get_kopecks(), 150000LL);
}

TEST(OrderItemTest, total_is_polymorphic) {
    std::unique_ptr<OrderItem> work = std::make_unique<WorkLine>();
    work->set_unit_price(Money(100000));
    work->set_quantity(1.5);

    std::unique_ptr<OrderItem> part = std::make_unique<ConsumableLine>();
    part->set_unit_price(Money(20000));
    part->set_quantity(4.0);

    EXPECT_EQ(work->get_total().get_kopecks(), 150000LL);
    EXPECT_EQ(part->get_total().get_kopecks(), 80000LL);
}
