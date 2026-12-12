#ifndef DATABASE_H
#define DATABASE_H

#include <pqxx/pqxx>
#include <memory>
#include <string>
#include <vector>

#include "student.h"

class Database {
public:
    Database();

    void connect();
    void create_schema();
    pqxx::connection& connection();

    void add_student(const Student& student);
    std::vector<Student> list_students();

private:
    std::string build_connection_string() const;
    static std::string get_env(const char* name, const char* fallback);

    std::unique_ptr<pqxx::connection> conn_;
};

#endif
