#include "database/order_repository.hpp"

#include <sqlite3.h>

#include <memory>
#include <string>

#include "database/statement.hpp"
#include "models/order_item.hpp"

namespace auto_service {

static void load_items(Database& db, WorkOrder& order) {
    Statement statement(db.get(),
                        "SELECT id, kind, title, unit_price, quantity "
                        "FROM order_items WHERE order_id = ?");
    statement.bind(1, order.get_id());
    while (statement.step()) {
        const std::string kind = statement.column_text(1);
        std::unique_ptr<OrderItem> item;
        if (kind == "work") {
            item = std::make_unique<WorkLine>();
        } else {
            item = std::make_unique<ConsumableLine>();
        }

        item->set_id(statement.column_int(0));
        item->set_order_id(order.get_id());
        item->set_title(statement.column_text(2));
        item->set_unit_price(Money(statement.column_int64(3)));
        item->set_quantity(statement.column_double(4));
        order.add_item(std::move(item));
    }
}

static WorkOrder read_order(Statement& statement) {
    WorkOrder order;
    order.set_id(statement.column_int(0));
    order.set_vehicle_id(statement.column_int(1));
    order.set_mechanic_id(statement.column_int(2));

    const std::string opened_at = statement.column_text(4);
    if (!opened_at.empty()) {
        order.set_opened_at(Date::from_string(opened_at));
    }
    return order;
}

OrderRepository::OrderRepository(Database& database) : db(database) {}

std::vector<WorkOrder> OrderRepository::find_all() const {
    std::vector<WorkOrder> orders;
    Statement statement(this->db.get(),
                        "SELECT id, vehicle_id, mechanic_id, status, opened_at "
                        "FROM work_orders ORDER BY id");
    while (statement.step()) {
        WorkOrder order = read_order(statement);
        const std::string status = statement.column_text(3);
        load_items(this->db, order);
        order.set_status(status);
        orders.push_back(std::move(order));
    }
    return orders;
}

std::unique_ptr<WorkOrder> OrderRepository::find_by_id(int id) const {
    Statement statement(this->db.get(),
                        "SELECT id, vehicle_id, mechanic_id, status, opened_at "
                        "FROM work_orders WHERE id = ?");
    statement.bind(1, id);
    if (!statement.step()) {
        return std::unique_ptr<WorkOrder>();
    }

    std::unique_ptr<WorkOrder> order = std::make_unique<WorkOrder>();
    order->set_id(statement.column_int(0));
    order->set_vehicle_id(statement.column_int(1));
    order->set_mechanic_id(statement.column_int(2));
    const std::string status = statement.column_text(3);
    const std::string opened_at = statement.column_text(4);
    if (!opened_at.empty()) {
        order->set_opened_at(Date::from_string(opened_at));
    }
    load_items(this->db, *order);
    order->set_status(status);
    return order;
}

int OrderRepository::save(WorkOrder& order) {
    if (order.get_id() == 0) {
        Statement statement(this->db.get(),
                            "INSERT INTO work_orders(vehicle_id, mechanic_id, "
                            "status, opened_at) VALUES (?, ?, ?, ?)");
        statement.bind(1, order.get_vehicle_id());
        if (order.get_mechanic_id() == 0) {
            statement.bind_null(2);
        } else {
            statement.bind(2, order.get_mechanic_id());
        }
        statement.bind(3, order.get_status());
        statement.bind(4, order.get_opened_at().to_string());
        statement.step();
        order.set_id(static_cast<int>(sqlite3_last_insert_rowid(this->db.get())));
    } else {
        Statement statement(this->db.get(),
                            "UPDATE work_orders SET vehicle_id = ?, "
                            "mechanic_id = ?, status = ?, opened_at = ? "
                            "WHERE id = ?");
        statement.bind(1, order.get_vehicle_id());
        if (order.get_mechanic_id() == 0) {
            statement.bind_null(2);
        } else {
            statement.bind(2, order.get_mechanic_id());
        }
        statement.bind(3, order.get_status());
        statement.bind(4, order.get_opened_at().to_string());
        statement.bind(5, order.get_id());
        statement.step();

        Statement remove_items(this->db.get(),
                               "DELETE FROM order_items WHERE order_id = ?");
        remove_items.bind(1, order.get_id());
        remove_items.step();
    }

    for (const auto& item : order.get_items()) {
        Statement statement(this->db.get(),
                            "INSERT INTO order_items(order_id, kind, title, "
                            "unit_price, quantity) VALUES (?, ?, ?, ?, ?)");
        statement.bind(1, order.get_id());
        statement.bind(2, item->get_kind());
        statement.bind(3, item->get_title());
        statement.bind(4, item->get_unit_price().get_kopecks());
        statement.bind(5, item->get_quantity());
        statement.step();
        item->set_order_id(order.get_id());
    }
    return order.get_id();
}

void OrderRepository::remove(int id) {
    Statement order(this->db.get(), "DELETE FROM work_orders WHERE id = ?");
    order.bind(1, id);
    order.step();
}

}
