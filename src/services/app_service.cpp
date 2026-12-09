#include "services/app_service.hpp"

#include <stdexcept>

namespace auto_service {

AppService::AppService(Database& database)
    : owners(database), vehicles(database), catalog(database),
      mechanics(database), orders(database), maintenance(database) {}

std::vector<Owner> AppService::get_owners() const {
    return this->owners.find_all();
}

void AppService::save_owner(Owner& owner) {
    this->owners.save(owner);
}

void AppService::remove_owner(int id) {
    this->owners.remove(id);
}

std::vector<std::unique_ptr<Vehicle>> AppService::get_vehicles() const {
    return this->vehicles.find_all();
}

void AppService::save_vehicle(Vehicle& vehicle) {
    this->vehicles.save(vehicle);
}

void AppService::remove_vehicle(int id) {
    this->vehicles.remove(id);
}

std::vector<WorkType> AppService::get_work_types() const {
    return this->catalog.find_work_types();
}

void AppService::save_work_type(WorkType& work_type) {
    this->catalog.save_work_type(work_type);
}

void AppService::remove_work_type(int id) {
    this->catalog.remove_work_type(id);
}

std::vector<Consumable> AppService::get_consumables() const {
    return this->catalog.find_consumables();
}

void AppService::save_consumable(Consumable& consumable) {
    this->catalog.save_consumable(consumable);
}

void AppService::remove_consumable(int id) {
    this->catalog.remove_consumable(id);
}

std::vector<Mechanic> AppService::get_mechanics() const {
    return this->mechanics.find_all();
}

void AppService::save_mechanic(Mechanic& mechanic) {
    this->mechanics.save(mechanic);
}

void AppService::remove_mechanic(int id) {
    this->mechanics.remove(id);
}

std::vector<WorkOrder> AppService::get_orders() const {
    return this->orders.find_all();
}

std::unique_ptr<WorkOrder> AppService::get_order(int id) const {
    return this->orders.find_by_id(id);
}

WorkOrder AppService::create_order(int vehicle_id, int mechanic_id) {
    WorkOrder order;
    order.set_vehicle_id(vehicle_id);
    order.set_mechanic_id(mechanic_id);
    this->orders.save(order);
    return order;
}

void AppService::add_order_item(int order_id, std::unique_ptr<OrderItem> item) {
    std::unique_ptr<WorkOrder> order = this->orders.find_by_id(order_id);
    if (!order) {
        throw std::runtime_error("Заказ не найден");
    }
    order->add_item(std::move(item));
    this->orders.save(*order);
}

void AppService::close_order(int order_id) {
    std::unique_ptr<WorkOrder> order = this->orders.find_by_id(order_id);
    if (!order) {
        throw std::runtime_error("Заказ не найден");
    }
    order->close();
    this->orders.save(*order);
}

void AppService::remove_order(int id) {
    this->orders.remove(id);
}

std::vector<PlannedMaintenance> AppService::get_planned_maintenance() const {
    return this->maintenance.find_all();
}

void AppService::save_planned_maintenance(PlannedMaintenance& maintenance_item) {
    this->maintenance.save(maintenance_item);
}

void AppService::complete_planned_maintenance(int id) {
    std::optional<PlannedMaintenance> item = this->maintenance.find_by_id(id);
    if (!item) {
        throw std::runtime_error("Пункт плана ТО не найден");
    }
    item->set_status("done");
    this->maintenance.save(*item);
}

void AppService::remove_planned_maintenance(int id) {
    this->maintenance.remove(id);
}

}
