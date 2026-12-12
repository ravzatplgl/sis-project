#include <exception>
#include <iostream>
#include <map>
#include <string>

#include "database.h"

namespace {

void print_usage() {
    std::cout << "Usage:\n"
              << "  sis add --id <id> --name <name> --surname <surname> "
                 "--dept <department> --email <email>\n"
              << "  sis list\n";
}

std::map<std::string, std::string> parse_options(int argc, char* argv[]) {
    std::map<std::string, std::string> options;
    for (int i = 2; i + 1 < argc; i += 2) {
        options[argv[i]] = argv[i + 1];
    }
    return options;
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
    try {
        student.id = std::stoi(options["--id"]);
    } catch (const std::exception&) {
        std::cerr << "Error: --id must be a number\n";
        return 1;
    }
    student.name = options["--name"];
    student.surname = options["--surname"];
    student.department = options["--dept"];
    student.email = options["--email"];

    db.add_student(student);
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
        std::cerr << "Error: unknown command '" << command << "'\n";
        print_usage();
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
