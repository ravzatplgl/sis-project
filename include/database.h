#ifndef DATABASE_H
#define DATABASE_H

#include <pqxx/pqxx>
#include <map>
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
    void update_student(int id, const std::map<std::string, std::string>& fields);
    void delete_student(int id);

private:
    std::string build_connection_string() const;
    static std::string get_env(const char* name, const char* fallback);

    std::unique_ptr<pqxx::connection> conn_;
};

#endif
