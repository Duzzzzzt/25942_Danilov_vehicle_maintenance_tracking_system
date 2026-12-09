#pragma once

#include <optional>
#include <vector>

#include "database/database.hpp"
#include "models/owner.hpp"

namespace auto_service {

class OwnerRepository {
    Database& db;

public:
    explicit OwnerRepository(Database& database);

    std::vector<Owner> find_all() const;
    std::optional<Owner> find_by_id(int id) const;
    int save(Owner& owner);
    void remove(int id);
};

}
