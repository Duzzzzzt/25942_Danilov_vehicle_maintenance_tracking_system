#include "database/mechanic_repository.hpp"

#include <sqlite3.h>

#include <stdexcept>

#include "database/statement.hpp"

namespace auto_service {

static Mechanic read_mechanic(Statement& statement) {
    Mechanic mechanic;
    mechanic.set_id(statement.column_int(0));
    mechanic.set_full_name(statement.column_text(1));
    mechanic.set_specialization(statement.column_text(2));
    mechanic.set_phone_number(statement.column_text(3));
    mechanic.set_is_active(statement.column_int(4) != 0);
    return mechanic;
}

MechanicRepository::MechanicRepository(Database& database) : db(database) {}

std::vector<Mechanic> MechanicRepository::find_all() const {
    std::vector<Mechanic> mechanics;
    Statement statement(this->db.get(),
                        "SELECT id, full_name, specialization, phone, is_active "
                        "FROM mechanics ORDER BY full_name");
    while (statement.step()) {
        mechanics.push_back(read_mechanic(statement));
    }
    return mechanics;
}

std::optional<Mechanic> MechanicRepository::find_by_id(int id) const {
    Statement statement(this->db.get(),
                        "SELECT id, full_name, specialization, phone, is_active "
                        "FROM mechanics WHERE id = ?");
    statement.bind(1, id);
    if (!statement.step()) {
        return std::nullopt;
    }
    return read_mechanic(statement);
}

int MechanicRepository::save(Mechanic& mechanic) {
    if (mechanic.get_id() == 0) {
        Statement statement(this->db.get(),
                            "INSERT INTO mechanics(full_name, specialization, "
                            "phone, is_active) VALUES (?, ?, ?, ?)");
        statement.bind(1, mechanic.get_full_name());
        statement.bind(2, mechanic.get_specialization());
        statement.bind(3, mechanic.get_phone_number());
        statement.bind(4, mechanic.get_is_active() ? 1 : 0);
        statement.step();
        mechanic.set_id(
            static_cast<int>(sqlite3_last_insert_rowid(this->db.get())));
        return mechanic.get_id();
    }

    Statement statement(this->db.get(),
                        "UPDATE mechanics SET full_name = ?, specialization = ?, "
                        "phone = ?, is_active = ? WHERE id = ?");
    statement.bind(1, mechanic.get_full_name());
    statement.bind(2, mechanic.get_specialization());
    statement.bind(3, mechanic.get_phone_number());
    statement.bind(4, mechanic.get_is_active() ? 1 : 0);
    statement.bind(5, mechanic.get_id());
    statement.step();
    return mechanic.get_id();
}

void MechanicRepository::remove(int id) {
    Statement check(this->db.get(),
                    "SELECT COUNT(*) FROM work_orders WHERE mechanic_id = ?");
    check.bind(1, id);
    check.step();
    if (check.column_int(0) > 0) {
        throw std::runtime_error("Механик назначен на заказ");
    }

    Statement statement(this->db.get(), "DELETE FROM mechanics WHERE id = ?");
    statement.bind(1, id);
    statement.step();
}

}
