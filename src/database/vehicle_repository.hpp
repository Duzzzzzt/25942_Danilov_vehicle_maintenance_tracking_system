#pragma once

#include <memory>
#include <vector>

#include "database/database.hpp"
#include "models/vehicle.hpp"

namespace auto_service {

class VehicleRepository {
    Database& db;

public:
    explicit VehicleRepository(Database& database);

    std::vector<std::unique_ptr<Vehicle>> find_all() const;
    std::unique_ptr<Vehicle> find_by_id(int id) const;
    int save(Vehicle& vehicle);
    void remove(int id);
};

}
