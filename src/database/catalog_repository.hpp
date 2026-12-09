#pragma once

#include <vector>

#include "database/database.hpp"
#include "models/consumable.hpp"
#include "models/work_type.hpp"

namespace auto_service {

class CatalogRepository {
    Database& db;

public:
    explicit CatalogRepository(Database& database);

    std::vector<WorkType> find_work_types() const;
    int save_work_type(WorkType& work_type);
    void remove_work_type(int id);

    std::vector<Consumable> find_consumables() const;
    int save_consumable(Consumable& consumable);
    void remove_consumable(int id);
};

}
