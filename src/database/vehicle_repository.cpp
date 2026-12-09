#include "database/vehicle_repository.hpp"

#include <sqlite3.h>

#include <memory>
#include <string>

#include "database/statement.hpp"

namespace auto_service {

static std::unique_ptr<Vehicle> read_vehicle(Statement& statement) {
    std::unique_ptr<Vehicle> vehicle = VehicleFactory::create(statement.column_text(2));
    vehicle->set_id(statement.column_int(0));
    vehicle->set_owner_id(statement.column_int(1));
    vehicle->set_make(statement.column_text(3));
    vehicle->set_model(statement.column_text(4));
    vehicle->set_year(statement.column_int(5));
    vehicle->set_vin(statement.column_text(6));
    vehicle->set_plate(statement.column_text(7));
    vehicle->set_mileage(statement.column_int(8));
    return vehicle;
}

VehicleRepository::VehicleRepository(Database& database) : db(database) {}

std::vector<std::unique_ptr<Vehicle>> VehicleRepository::find_all() const {
    std::vector<std::unique_ptr<Vehicle>> vehicles;
    Statement statement(this->db.get(),
                        "SELECT id, owner_id, kind, make, model, year, vin, "
                        "plate, mileage FROM vehicles ORDER BY plate");
    while (statement.step()) {
        vehicles.push_back(read_vehicle(statement));
    }
    return vehicles;
}

std::unique_ptr<Vehicle> VehicleRepository::find_by_id(int id) const {
    Statement statement(this->db.get(),
                        "SELECT id, owner_id, kind, make, model, year, vin, "
                        "plate, mileage FROM vehicles WHERE id = ?");
    statement.bind(1, id);
    if (!statement.step()) {
        return std::unique_ptr<Vehicle>();
    }
    return read_vehicle(statement);
}

int VehicleRepository::save(Vehicle& vehicle) {
    if (vehicle.get_id() == 0) {
        Statement statement(this->db.get(),
                            "INSERT INTO vehicles(owner_id, kind, make, model, "
                            "year, vin, plate, mileage) VALUES (?, ?, ?, ?, ?, "
                            "?, ?, ?)");
        statement.bind(1, vehicle.get_owner_id());
        statement.bind(2, vehicle.get_kind());
        statement.bind(3, vehicle.get_make());
        statement.bind(4, vehicle.get_model());
        statement.bind(5, vehicle.get_year());
        statement.bind(6, vehicle.get_vin());
        statement.bind(7, vehicle.get_plate());
        statement.bind(8, vehicle.get_mileage());
        statement.step();
        vehicle.set_id(static_cast<int>(sqlite3_last_insert_rowid(this->db.get())));
        return vehicle.get_id();
    }

    Statement statement(this->db.get(),
                        "UPDATE vehicles SET owner_id = ?, kind = ?, make = ?, "
                        "model = ?, year = ?, vin = ?, plate = ?, mileage = ? "
                        "WHERE id = ?");
    statement.bind(1, vehicle.get_owner_id());
    statement.bind(2, vehicle.get_kind());
    statement.bind(3, vehicle.get_make());
    statement.bind(4, vehicle.get_model());
    statement.bind(5, vehicle.get_year());
    statement.bind(6, vehicle.get_vin());
    statement.bind(7, vehicle.get_plate());
    statement.bind(8, vehicle.get_mileage());
    statement.bind(9, vehicle.get_id());
    statement.step();
    return vehicle.get_id();
}

void VehicleRepository::remove(int id) {
    Statement statement(this->db.get(), "DELETE FROM vehicles WHERE id = ?");
    statement.bind(1, id);
    statement.step();
}

}
