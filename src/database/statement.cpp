#include "database/statement.hpp"

#include <sqlite3.h>

#include <stdexcept>
#include <string>

namespace auto_service {

Statement::Statement(sqlite3* db, const std::string& sql) {
    const int result = sqlite3_prepare_v2(db, sql.c_str(), -1, &this->stmt,
                                          NULL);
    if (result != SQLITE_OK) {
        throw std::runtime_error(sqlite3_errmsg(db));
    }
}

Statement::~Statement() {
    if (this->stmt != NULL) {
        sqlite3_finalize(this->stmt);
    }
}

void Statement::bind(int index, int value) {
    sqlite3_bind_int(this->stmt, index, value);
}

void Statement::bind(int index, long long value) {
    sqlite3_bind_int64(this->stmt, index, value);
}

void Statement::bind(int index, double value) {
    sqlite3_bind_double(this->stmt, index, value);
}

void Statement::bind(int index, const std::string& value) {
    sqlite3_bind_text(this->stmt, index, value.c_str(), -1, SQLITE_TRANSIENT);
}

void Statement::bind_null(int index) {
    sqlite3_bind_null(this->stmt, index);
}

bool Statement::step() {
    const int result = sqlite3_step(this->stmt);
    if (result == SQLITE_ROW) {
        return true;
    }
    if (result == SQLITE_DONE) {
        return false;
    }
    throw std::runtime_error("Ошибка выполнения SQL");
}

int Statement::column_int(int index) const {
    return sqlite3_column_int(this->stmt, index);
}

long long Statement::column_int64(int index) const {
    return sqlite3_column_int64(this->stmt, index);
}

double Statement::column_double(int index) const {
    return sqlite3_column_double(this->stmt, index);
}

std::string Statement::column_text(int index) const {
    const unsigned char* text = sqlite3_column_text(this->stmt, index);
    if (text == NULL) {
        return std::string();
    }
    return std::string(reinterpret_cast<const char*>(text));
}

}
