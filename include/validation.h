#ifndef VALIDATION_H
#define VALIDATION_H

#include <map>
#include <string>

#include "student.h"

namespace validation {

bool is_valid_id(int id);
bool is_valid_name(const std::string& value);
bool is_valid_department(const std::string& value);
bool is_valid_email(const std::string& value);

// Throws std::invalid_argument with a clear message if a field is invalid.
void validate_student(const Student& student);

// Validates the fields given to the update command.
void validate_update(int id, const std::map<std::string, std::string>& fields);

}  // namespace validation

#endif
