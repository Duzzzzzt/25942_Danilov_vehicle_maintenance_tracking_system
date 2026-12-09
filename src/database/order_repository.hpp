#pragma once

#include <memory>
#include <vector>

#include "database/database.hpp"
#include "models/work_order.hpp"

namespace auto_service {

class OrderRepository {
    Database& db;

public:
    explicit OrderRepository(Database& database);

    std::vector<WorkOrder> find_all() const;
    std::unique_ptr<WorkOrder> find_by_id(int id) const;
    int save(WorkOrder& order);
    void remove(int id);
};

}
