#include "database/catalog_repository.hpp"

#include <sqlite3.h>

#include "database/statement.hpp"

namespace auto_service {

CatalogRepository::CatalogRepository(Database& database) : db(database) {}

std::vector<WorkType> CatalogRepository::find_work_types() const {
    std::vector<WorkType> work_types;
    Statement statement(this->db.get(),
                        "SELECT id, name, price_per_hour FROM work_types "
                        "ORDER BY name");
    while (statement.step()) {
        WorkType work_type;
        work_type.set_id(statement.column_int(0));
        work_type.set_name(statement.column_text(1));
        work_type.set_price_per_hour(Money(statement.column_int64(2)));
        work_types.push_back(work_type);
    }
    return work_types;
}

int CatalogRepository::save_work_type(WorkType& work_type) {
    if (work_type.get_id() == 0) {
        Statement statement(this->db.get(),
                            "INSERT INTO work_types(name, price_per_hour) "
                            "VALUES (?, ?)");
        statement.bind(1, work_type.get_name());
        statement.bind(2, work_type.get_price_per_hour().get_kopecks());
        statement.step();
        work_type.set_id(
            static_cast<int>(sqlite3_last_insert_rowid(this->db.get())));
        return work_type.get_id();
    }

    Statement statement(this->db.get(),
                        "UPDATE work_types SET name = ?, price_per_hour = ? "
                        "WHERE id = ?");
    statement.bind(1, work_type.get_name());
    statement.bind(2, work_type.get_price_per_hour().get_kopecks());
    statement.bind(3, work_type.get_id());
    statement.step();
    return work_type.get_id();
}

void CatalogRepository::remove_work_type(int id) {
    Statement statement(this->db.get(), "DELETE FROM work_types WHERE id = ?");
    statement.bind(1, id);
    statement.step();
}

std::vector<Consumable> CatalogRepository::find_consumables() const {
    std::vector<Consumable> consumables;
    Statement statement(this->db.get(),
                        "SELECT id, name, price FROM consumables ORDER BY name");
    while (statement.step()) {
        Consumable consumable;
        consumable.set_id(statement.column_int(0));
        consumable.set_name(statement.column_text(1));
        consumable.set_price(Money(statement.column_int64(2)));
        consumables.push_back(consumable);
    }
    return consumables;
}

int CatalogRepository::save_consumable(Consumable& consumable) {
    if (consumable.get_id() == 0) {
        Statement statement(this->db.get(),
                            "INSERT INTO consumables(name, price) VALUES (?, ?)");
        statement.bind(1, consumable.get_name());
        statement.bind(2, consumable.get_price().get_kopecks());
        statement.step();
        consumable.set_id(
            static_cast<int>(sqlite3_last_insert_rowid(this->db.get())));
        return consumable.get_id();
    }

    Statement statement(this->db.get(),
                        "UPDATE consumables SET name = ?, price = ? WHERE id = ?");
    statement.bind(1, consumable.get_name());
    statement.bind(2, consumable.get_price().get_kopecks());
    statement.bind(3, consumable.get_id());
    statement.step();
    return consumable.get_id();
}

void CatalogRepository::remove_consumable(int id) {
    Statement statement(this->db.get(), "DELETE FROM consumables WHERE id = ?");
    statement.bind(1, id);
    statement.step();
}

}
