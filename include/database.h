#ifndef DATABASE_H
#define DATABASE_H

#include <pqxx/pqxx>
#include <memory>
#include <string>

class Database {
public:
    Database();

    void connect();
    void create_schema();
    pqxx::connection& connection();

private:
    std::string build_connection_string() const;
    static std::string get_env(const char* name, const char* fallback);

    std::unique_ptr<pqxx::connection> conn_;
};

#endif
