#pragma once

#include <optional>
#include <vector>

#include "database/database.hpp"
#include "models/mechanic.hpp"

namespace auto_service {

class MechanicRepository {
    Database& db;

public:
    explicit MechanicRepository(Database& database);

    std::vector<Mechanic> find_all() const;
    std::optional<Mechanic> find_by_id(int id) const;
    int save(Mechanic& mechanic);
    void remove(int id);
};

}
