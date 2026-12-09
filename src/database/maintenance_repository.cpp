#include "database/maintenance_repository.hpp"

#include <sqlite3.h>

#include <string>

#include "database/statement.hpp"

namespace auto_service {

MaintenanceRepository::MaintenanceRepository(Database& database) : db(database) {}

std::vector<PlannedMaintenance> MaintenanceRepository::find_all() const {
    std::vector<PlannedMaintenance> items;
    Statement statement(this->db.get(),
                        "SELECT id, vehicle_id, title, due_date, status "
                        "FROM planned_maintenance ORDER BY due_date");
    while (statement.step()) {
        PlannedMaintenance maintenance;
        maintenance.set_id(statement.column_int(0));
        maintenance.set_vehicle_id(statement.column_int(1));
        maintenance.set_title(statement.column_text(2));
        maintenance.set_due_date(Date::from_string(statement.column_text(3)));
        maintenance.set_status(statement.column_text(4));
        items.push_back(maintenance);
    }
    return items;
}

std::optional<PlannedMaintenance> MaintenanceRepository::find_by_id(int id) const {
    Statement statement(this->db.get(),
                        "SELECT id, vehicle_id, title, due_date, status "
                        "FROM planned_maintenance WHERE id = ?");
    statement.bind(1, id);
    if (!statement.step()) {
        return std::nullopt;
    }

    PlannedMaintenance maintenance;
    maintenance.set_id(statement.column_int(0));
    maintenance.set_vehicle_id(statement.column_int(1));
    maintenance.set_title(statement.column_text(2));
    maintenance.set_due_date(Date::from_string(statement.column_text(3)));
    maintenance.set_status(statement.column_text(4));
    return maintenance;
}

int MaintenanceRepository::save(PlannedMaintenance& maintenance) {
    if (maintenance.get_id() == 0) {
        Statement statement(this->db.get(),
                            "INSERT INTO planned_maintenance(vehicle_id, title, "
                            "due_date, status) VALUES (?, ?, ?, ?)");
        statement.bind(1, maintenance.get_vehicle_id());
        statement.bind(2, maintenance.get_title());
        statement.bind(3, maintenance.get_due_date().to_string());
        statement.bind(4, maintenance.get_status());
        statement.step();
        maintenance.set_id(
            static_cast<int>(sqlite3_last_insert_rowid(this->db.get())));
        return maintenance.get_id();
    }

    Statement statement(this->db.get(),
                        "UPDATE planned_maintenance SET vehicle_id = ?, "
                        "title = ?, due_date = ?, status = ? WHERE id = ?");
    statement.bind(1, maintenance.get_vehicle_id());
    statement.bind(2, maintenance.get_title());
    statement.bind(3, maintenance.get_due_date().to_string());
    statement.bind(4, maintenance.get_status());
    statement.bind(5, maintenance.get_id());
    statement.step();
    return maintenance.get_id();
}

void MaintenanceRepository::remove(int id) {
    Statement statement(this->db.get(),
                        "DELETE FROM planned_maintenance WHERE id = ?");
    statement.bind(1, id);
    statement.step();
}

}
