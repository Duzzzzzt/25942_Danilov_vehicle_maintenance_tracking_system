#include "database/owner_repository.hpp"

#include <sqlite3.h>

#include <string>

#include "database/statement.hpp"

namespace auto_service {

OwnerRepository::OwnerRepository(Database& database) : db(database) {}

std::vector<Owner> OwnerRepository::find_all() const {
    std::vector<Owner> owners;
    Statement statement(this->db.get(),
                        "SELECT id, full_name, phone, email, address, "
                        "created_at FROM owners ORDER BY full_name");
    while (statement.step()) {
        Owner owner;
        owner.set_id(statement.column_int(0));
        owner.set_full_name(statement.column_text(1));
        owner.set_phone_number(statement.column_text(2));
        owner.set_email(statement.column_text(3));
        owner.set_address(statement.column_text(4));
        const std::string created_at = statement.column_text(5);
        if (!created_at.empty()) {
            owner.set_created_at(Date::from_string(created_at));
        }
        owners.push_back(owner);
    }
    return owners;
}

std::optional<Owner> OwnerRepository::find_by_id(int id) const {
    Statement statement(this->db.get(),
                        "SELECT id, full_name, phone, email, address, "
                        "created_at FROM owners WHERE id = ?");
    statement.bind(1, id);
    if (!statement.step()) {
        return std::nullopt;
    }

    Owner owner;
    owner.set_id(statement.column_int(0));
    owner.set_full_name(statement.column_text(1));
    owner.set_phone_number(statement.column_text(2));
    owner.set_email(statement.column_text(3));
    owner.set_address(statement.column_text(4));
    const std::string created_at = statement.column_text(5);
    if (!created_at.empty()) {
        owner.set_created_at(Date::from_string(created_at));
    }
    return owner;
}

int OwnerRepository::save(Owner& owner) {
    if (owner.get_id() == 0) {
        Statement statement(this->db.get(),
                            "INSERT INTO owners(full_name, phone, email, "
                            "address, created_at) VALUES (?, ?, ?, ?, ?)");
        statement.bind(1, owner.get_full_name());
        statement.bind(2, owner.get_phone_number());
        statement.bind(3, owner.get_email());
        statement.bind(4, owner.get_address());
        statement.bind(5, owner.get_created_at().to_string());
        statement.step();
        owner.set_id(static_cast<int>(sqlite3_last_insert_rowid(this->db.get())));
        return owner.get_id();
    }

    Statement statement(this->db.get(),
                        "UPDATE owners SET full_name = ?, phone = ?, email = ?, "
                        "address = ?, created_at = ? WHERE id = ?");
    statement.bind(1, owner.get_full_name());
    statement.bind(2, owner.get_phone_number());
    statement.bind(3, owner.get_email());
    statement.bind(4, owner.get_address());
    statement.bind(5, owner.get_created_at().to_string());
    statement.bind(6, owner.get_id());
    statement.step();
    return owner.get_id();
}

void OwnerRepository::remove(int id) {
    Statement statement(this->db.get(), "DELETE FROM owners WHERE id = ?");
    statement.bind(1, id);
    statement.step();
}

}
