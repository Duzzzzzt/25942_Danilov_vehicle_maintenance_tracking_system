#pragma once

#include <cstddef>
#include <string>

struct sqlite3;

namespace auto_service {

/**
 * \brief Соединение с SQLite и схема базы данных.
 */
class Database {
    sqlite3* db = NULL;

public:
    explicit Database(const std::string& path);
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    void exec(const std::string& sql);

    sqlite3* get() const;

private:
    void create_schema();
};

}
