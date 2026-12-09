#pragma once

#include <memory>
#include <vector>

#include "database/catalog_repository.hpp"
#include "database/maintenance_repository.hpp"
#include "database/mechanic_repository.hpp"
#include "database/order_repository.hpp"
#include "database/owner_repository.hpp"
#include "database/vehicle_repository.hpp"

namespace auto_service {

/**
 * \brief Фасад сценариев работы с базой данных.
 * \details UI не знает про SQL и репозитории.
 */
class AppService {
    OwnerRepository owners;
    VehicleRepository vehicles;
    CatalogRepository catalog;
    MechanicRepository mechanics;
    OrderRepository orders;
    MaintenanceRepository maintenance;

public:
    explicit AppService(Database& database);

    std::vector<Owner> get_owners() const;
    void save_owner(Owner& owner);
    void remove_owner(int id);

    std::vector<std::unique_ptr<Vehicle>> get_vehicles() const;
    void save_vehicle(Vehicle& vehicle);
    void remove_vehicle(int id);

    std::vector<WorkType> get_work_types() const;
    void save_work_type(WorkType& work_type);
    void remove_work_type(int id);
    std::vector<Consumable> get_consumables() const;
    void save_consumable(Consumable& consumable);
    void remove_consumable(int id);

    std::vector<Mechanic> get_mechanics() const;
    void save_mechanic(Mechanic& mechanic);
    void remove_mechanic(int id);

    std::vector<WorkOrder> get_orders() const;
    std::unique_ptr<WorkOrder> get_order(int id) const;
    WorkOrder create_order(int vehicle_id, int mechanic_id);
    void add_order_item(int order_id, std::unique_ptr<OrderItem> item);
    void close_order(int order_id);
    void remove_order(int id);

    std::vector<PlannedMaintenance> get_planned_maintenance() const;
    void save_planned_maintenance(PlannedMaintenance& maintenance);
    void complete_planned_maintenance(int id);
    void remove_planned_maintenance(int id);
};

}
