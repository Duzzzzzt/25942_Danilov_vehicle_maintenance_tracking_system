#pragma once

#include <string>

#include "models/money.hpp"

namespace auto_service {

/**
 * \brief Строка заказа: работа или расходник.
 * \details Полиморфная иерархия WorkLine/ConsumableLine.
 */
class OrderItem {
    int id = 0;
    int order_id = 0;
    std::string title;
    Money unit_price;
    double quantity = 0.0;

public:
    virtual ~OrderItem() = default;

    virtual std::string get_kind() const = 0;
    virtual std::string get_unit() const = 0;
    virtual Money get_total() const = 0;

    int get_id() const;
    void set_id(int value);

    int get_order_id() const;
    void set_order_id(int value);

    std::string get_title() const;
    void set_title(const std::string& value);

    Money get_unit_price() const;
    void set_unit_price(const Money& value);

    double get_quantity() const;
    void set_quantity(double value);
};

/**
 * \brief Работа в заказе; единица измерения — нормо-час.
 */
class WorkLine : public OrderItem {
public:
    std::string get_kind() const override;
    std::string get_unit() const override;
    Money get_total() const override;
};

/**
 * \brief Расходник в заказе; единица измерения — штука.
 */
class ConsumableLine : public OrderItem {
public:
    std::string get_kind() const override;
    std::string get_unit() const override;
    Money get_total() const override;
};

}
