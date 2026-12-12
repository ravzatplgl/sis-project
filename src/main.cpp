#include <exception>
#include <iostream>

#include "database.h"

int main() {
    try {
        Database db;
        db.connect();
        db.create_schema();
        std::cout << "Connected to PostgreSQL, students table is ready." << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
