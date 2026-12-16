#include "logger.h"

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>

namespace {

std::string timestamp() {
    std::time_t now = std::time(nullptr);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S",
                  std::localtime(&now));
    return buffer;
}

void write(const std::string& level, const std::string& message) {
    const std::string line = "[" + timestamp() + "] " + level + " " + message;
    std::cerr << line << "\n";

    const char* path = std::getenv("LOG_FILE");
    if (path != nullptr && *path != '\0') {
        std::ofstream file(path, std::ios::app);
        if (file) {
            file << line << "\n";
        }
    }
}

}  // namespace

namespace logger {

void info(const std::string& message) {
    write("INFO", message);
}

void error(const std::string& message) {
    write("ERROR", message);
}

}  // namespace logger
