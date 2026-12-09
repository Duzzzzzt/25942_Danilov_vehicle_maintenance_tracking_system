#pragma once

#include <optional>
#include <vector>

#include "database/database.hpp"
#include "models/planned_maintenance.hpp"

namespace auto_service {

class MaintenanceRepository {
    Database& db;

public:
    explicit MaintenanceRepository(Database& database);

    std::vector<PlannedMaintenance> find_all() const;
    std::optional<PlannedMaintenance> find_by_id(int id) const;
    int save(PlannedMaintenance& maintenance);
    void remove(int id);
};

}
