#include <exception>
#include <iostream>
#include <map>
#include <string>

#include "database.h"
#include "logger.h"
#include "validation.h"

namespace {

void print_usage() {
    std::cout << "Usage:\n"
              << "  sis add --id <id> --name <name> --surname <surname> "
                 "--dept <department> --email <email>\n"
              << "  sis list\n"
              << "  sis update --id <id> [--name <name>] [--surname <surname>] "
                 "[--dept <department>] [--email <email>]\n"
              << "  sis delete --id <id>\n";
}

std::map<std::string, std::string> parse_options(int argc, char* argv[]) {
    std::map<std::string, std::string> options;
    for (int i = 2; i + 1 < argc; i += 2) {
        options[argv[i]] = argv[i + 1];
    }
    return options;
}

bool read_id(const std::map<std::string, std::string>& options, int& id) {
    auto it = options.find("--id");
    if (it == options.end()) {
        std::cerr << "Error: missing option --id\n";
        return false;
    }
    try {
        id = std::stoi(it->second);
    } catch (const std::exception&) {
        std::cerr << "Error: --id must be a number\n";
        return false;
    }
    return true;
}

int run_add(Database& db, int argc, char* argv[]) {
    auto options = parse_options(argc, argv);
    for (const char* key : {"--id", "--name", "--surname", "--dept", "--email"}) {
        if (options.find(key) == options.end()) {
            std::cerr << "Error: missing option " << key << "\n";
            return 1;
        }
    }

    Student student;
    if (!read_id(options, student.id)) {
        return 1;
    }
    student.name = options["--name"];
    student.surname = options["--surname"];
    student.department = options["--dept"];
    student.email = options["--email"];

    validation::validate_student(student);
    db.add_student(student);
    logger::info("Added student " + std::to_string(student.id));
    std::cout << "Student " << student.id << " added.\n";
    return 0;
}

int run_list(Database& db) {
    auto students = db.list_students();
    if (students.empty()) {
        std::cout << "No students found.\n";
        return 0;
    }
    for (const auto& s : students) {
        std::cout << s.id << " | " << s.name << " " << s.surname << " | "
                  << s.department << " | " << s.email << "\n";
    }
    return 0;
}

int run_update(Database& db, int argc, char* argv[]) {
    auto options = parse_options(argc, argv);
    int id = 0;
    if (!read_id(options, id)) {
        return 1;
    }

    std::map<std::string, std::string> fields;
    const std::map<std::string, std::string> columns = {
        {"--name", "name"},
        {"--surname", "surname"},
        {"--dept", "department"},
        {"--email", "email"}};
    for (const auto& column : columns) {
        auto it = options.find(column.first);
        if (it != options.end()) {
            fields[column.second] = it->second;
        }
    }

    validation::validate_update(id, fields);
    db.update_student(id, fields);
    logger::info("Updated student " + std::to_string(id));
    std::cout << "Student " << id << " updated.\n";
    return 0;
}

int run_delete(Database& db, int argc, char* argv[]) {
    auto options = parse_options(argc, argv);
    int id = 0;
    if (!read_id(options, id)) {
        return 1;
    }

    db.delete_student(id);
    logger::info("Deleted student " + std::to_string(id));
    std::cout << "Student " << id << " deleted.\n";
    return 0;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage();
        return 1;
    }

    const std::string command = argv[1];
    try {
        Database db;
        db.connect();
        db.create_schema();

        if (command == "add") {
            return run_add(db, argc, argv);
        }
        if (command == "list") {
            return run_list(db);
        }
        if (command == "update") {
            return run_update(db, argc, argv);
        }
        if (command == "delete") {
            return run_delete(db, argc, argv);
        }
        std::cerr << "Error: unknown command '" << command << "'\n";
        print_usage();
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        logger::error(e.what());
        return 1;
    }
}
