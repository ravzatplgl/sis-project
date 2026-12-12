#include "database.h"

#include <cstdlib>
#include <stdexcept>

Database::Database() = default;

std::string Database::get_env(const char* name, const char* fallback) {
    const char* value = std::getenv(name);
    return (value != nullptr && *value != '\0') ? value : fallback;
}

std::string Database::build_connection_string() const {
    return "host=" + get_env("POSTGRES_HOST", "localhost") +
           " port=" + get_env("POSTGRES_PORT", "5432") +
           " dbname=" + get_env("POSTGRES_DB", "sis_db") +
           " user=" + get_env("POSTGRES_USER", "sis_user") +
           " password=" + get_env("POSTGRES_PASSWORD", "change_me");
}

void Database::connect() {
    conn_ = std::make_unique<pqxx::connection>(build_connection_string());
}

void Database::create_schema() {
    pqxx::work txn(connection());
    txn.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "id INTEGER PRIMARY KEY, "
        "name VARCHAR(100) NOT NULL, "
        "surname VARCHAR(100) NOT NULL, "
        "department VARCHAR(100) NOT NULL, "
        "email VARCHAR(255) NOT NULL UNIQUE)");
    txn.commit();
}

pqxx::connection& Database::connection() {
    if (!conn_) {
        throw std::runtime_error("Database is not connected");
    }
    return *conn_;
}
