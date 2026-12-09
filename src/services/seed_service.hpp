#pragma once

#include <vector>

#include "models/mechanic.hpp"
#include "services/app_service.hpp"

namespace auto_service {

/**
 * \brief Заполнение пустой базы демонстрационными данными.
 */
class SeedService {
    AppService& service;

    std::vector<Mechanic> seed_mechanics();
    void seed_plans();

public:
    explicit SeedService(AppService& service);

    void seed_if_empty();
};

}
