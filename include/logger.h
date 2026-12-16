#ifndef LOGGER_H
#define LOGGER_H

#include <string>

namespace logger {

void info(const std::string& message);
void error(const std::string& message);

}  // namespace logger

#endif
