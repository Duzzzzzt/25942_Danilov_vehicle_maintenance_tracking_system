#pragma once

#include <string>

struct sqlite3;
struct sqlite3_stmt;

namespace auto_service {

/**
 * \brief RAII-обёртка над sqlite3_stmt.
 * \details Освобождает подготовленный запрос в деструкторе.
 */
class Statement {
    sqlite3_stmt* stmt = NULL;

public:
    Statement(sqlite3* db, const std::string& sql);
    ~Statement();

    Statement(const Statement&) = delete;
    Statement& operator=(const Statement&) = delete;

    void bind(int index, int value);
    void bind(int index, long long value);
    void bind(int index, double value);
    void bind(int index, const std::string& value);
    void bind_null(int index);

    bool step();
    int column_int(int index) const;
    long long column_int64(int index) const;
    double column_double(int index) const;
    std::string column_text(int index) const;
};

}
