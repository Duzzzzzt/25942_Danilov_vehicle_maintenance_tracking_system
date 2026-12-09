#include "database.hpp"

#include <sqlite3.h>

#include <exception>
#include <stdexcept>
#include <string>

namespace auto_service {

Database::Database(const std::string& path) {
    const int result = sqlite3_open(path.c_str(), &this->db);
    if (result != SQLITE_OK) {
        std::string message = "Не удалось открыть базу данных";
        if (this->db != NULL) {
            message = sqlite3_errmsg(this->db);
            sqlite3_close(this->db);
            this->db = NULL;
        }
        throw std::runtime_error(message);
    }

    try {
        this->exec("PRAGMA foreign_keys = ON");
        this->create_schema();
    } catch (const std::exception&) {
        sqlite3_close(this->db);
        this->db = NULL;
        throw;
    }
}

Database::~Database() {
    if (this->db != NULL) {
        sqlite3_close(this->db);
    }
}

void Database::exec(const std::string& sql) {
    char* error = NULL;
    const int result = sqlite3_exec(this->db, sql.c_str(), NULL, NULL, &error);
    if (result != SQLITE_OK) {
        std::string message = "Ошибка SQL";
        if (error != NULL) {
            message = error;
            sqlite3_free(error);
        }
        throw std::runtime_error(message);
    }
}

sqlite3* Database::get() const {
    return this->db;
}

void Database::create_schema() {
    this->exec(
        "CREATE TABLE IF NOT EXISTS owners ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "full_name TEXT NOT NULL,"
            "phone TEXT NOT NULL,"
            "email TEXT,"
            "address TEXT,"
        "created_at TEXT NOT NULL);"

        "CREATE TABLE IF NOT EXISTS vehicles ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "owner_id INTEGER NOT NULL REFERENCES owners(id),"
            "kind TEXT NOT NULL,"
            "make TEXT NOT NULL,"
            "model TEXT NOT NULL,"
            "year INTEGER NOT NULL,"
            "vin TEXT NOT NULL,"
            "plate TEXT NOT NULL,"
            "mileage INTEGER NOT NULL);"

        "CREATE TABLE IF NOT EXISTS mechanics ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "full_name TEXT NOT NULL,"
            "specialization TEXT,"
            "phone TEXT NOT NULL,"
            "is_active INTEGER NOT NULL);"

        "CREATE TABLE IF NOT EXISTS work_types ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "name TEXT NOT NULL,"
            "price_per_hour INTEGER NOT NULL);"

        "CREATE TABLE IF NOT EXISTS consumables ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "name TEXT NOT NULL,"
            "price INTEGER NOT NULL);"

        "CREATE TABLE IF NOT EXISTS work_orders ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "vehicle_id INTEGER NOT NULL REFERENCES vehicles(id),"
            "mechanic_id INTEGER REFERENCES mechanics(id),"
            "status TEXT NOT NULL,"
            "opened_at TEXT NOT NULL);"

        "CREATE TABLE IF NOT EXISTS order_items ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "order_id INTEGER NOT NULL REFERENCES work_orders(id) ON DELETE CASCADE,"
            "kind TEXT NOT NULL,"
            "title TEXT NOT NULL,"
            "unit_price INTEGER NOT NULL,"
            "quantity REAL NOT NULL);"

        "CREATE TABLE IF NOT EXISTS planned_maintenance ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "vehicle_id INTEGER NOT NULL,"
            "title TEXT NOT NULL,"
            "due_date TEXT NOT NULL,"
            "status TEXT NOT NULL);");
}

} 