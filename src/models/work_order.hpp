#pragma once

#include <memory>
#include <string>
#include <vector>

#include "models/date.hpp"
#include "models/order_item.hpp"

namespace auto_service {

/**
 * \brief Заказ-наряд.
 * \details Содержит машину, механика и строки работ/расходников.
 */
class WorkOrder {
    int id = 0;
    int vehicle_id = 0;
    int mechanic_id = 0;
    std::string status = "open";
    Date opened_at;
    std::vector<std::unique_ptr<OrderItem>> items;

public:
    WorkOrder();

    int get_id() const;
    void set_id(int value);

    int get_vehicle_id() const;
    void set_vehicle_id(int value);

    int get_mechanic_id() const;
    void set_mechanic_id(int value);

    std::string get_status() const;
    void set_status(const std::string& value);

    Date get_opened_at() const;
    void set_opened_at(const Date& value);

    const std::vector<std::unique_ptr<OrderItem>>& get_items() const;
    void add_item(std::unique_ptr<OrderItem> item);

    Money get_total() const;
    /**
     * \brief Закрывает заказ.
     * \throw std::runtime_error если заказ пуст или уже закрыт.
     */
    void close();
};

}