#include "database.h"

#include <cstdlib>
#include <set>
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

void Database::add_student(const Student& student) {
    try {
        pqxx::work txn(connection());
        txn.exec_params(
            "INSERT INTO students (id, name, surname, department, email) "
            "VALUES ($1, $2, $3, $4, $5)",
            student.id, student.name, student.surname,
            student.department, student.email);
        txn.commit();
    } catch (const pqxx::unique_violation&) {
        throw std::runtime_error(
            "A student with this ID or email already exists");
    }
}

std::vector<Student> Database::list_students() {
    pqxx::work txn(connection());
    pqxx::result rows = txn.exec(
        "SELECT id, name, surname, department, email "
        "FROM students ORDER BY id");

    std::vector<Student> students;
    for (const auto& row : rows) {
        students.push_back({row["id"].as<int>(),
                            row["name"].as<std::string>(),
                            row["surname"].as<std::string>(),
                            row["department"].as<std::string>(),
                            row["email"].as<std::string>()});
    }
    return students;
}

void Database::update_student(
    int id, const std::map<std::string, std::string>& fields) {
    static const std::set<std::string> allowed = {"name", "surname",
                                                  "department", "email"};
    if (fields.empty()) {
        throw std::runtime_error("Nothing to update");
    }

    try {
        pqxx::work txn(connection());
        for (const auto& field : fields) {
            if (allowed.count(field.first) == 0) {
                throw std::runtime_error("Unknown field: " + field.first);
            }
            pqxx::result result = txn.exec_params(
                "UPDATE students SET " + field.first +
                    " = $1 WHERE id = $2",
                field.second, id);
            if (result.affected_rows() == 0) {
                throw std::runtime_error("Student not found");
            }
        }
        txn.commit();
    } catch (const pqxx::unique_violation&) {
        throw std::runtime_error("This email is already used by another student");
    }
}

void Database::delete_student(int id) {
    pqxx::work txn(connection());
    pqxx::result result =
        txn.exec_params("DELETE FROM students WHERE id = $1", id);
    if (result.affected_rows() == 0) {
        throw std::runtime_error("Student not found");
    }
    txn.commit();
}
