#include "validation.h"

#include <cctype>
#include <stdexcept>

namespace validation {

namespace {

const std::size_t kMaxLength = 100;
const std::size_t kMaxEmailLength = 255;

bool is_blank(const std::string& value) {
    for (unsigned char c : value) {
        if (!std::isspace(c)) {
            return false;
        }
    }
    return true;
}

bool has_control_chars(const std::string& value) {
    for (unsigned char c : value) {
        if (std::iscntrl(c)) {
            return true;
        }
    }
    return false;
}

}  // namespace

bool is_valid_id(int id) {
    return id > 0;
}

bool is_valid_name(const std::string& value) {
    if (is_blank(value) || value.size() > kMaxLength ||
        has_control_chars(value)) {
        return false;
    }
    for (unsigned char c : value) {
        if (std::isdigit(c)) {
            return false;
        }
    }
    return true;
}

bool is_valid_department(const std::string& value) {
    return !is_blank(value) && value.size() <= kMaxLength &&
           !has_control_chars(value);
}

bool is_valid_email(const std::string& value) {
    if (value.empty() || value.size() > kMaxEmailLength) {
        return false;
    }
    for (unsigned char c : value) {
        if (std::isspace(c) || std::iscntrl(c)) {
            return false;
        }
    }
    const auto at = value.find('@');
    if (at == std::string::npos || at == 0) {
        return false;
    }
    if (value.find('@', at + 1) != std::string::npos) {
        return false;
    }
    const std::string domain = value.substr(at + 1);
    const auto dot = domain.find('.');
    if (dot == std::string::npos || dot == 0) {
        return false;
    }
    return domain.back() != '.';
}

void validate_student(const Student& student) {
    if (!is_valid_id(student.id)) {
        throw std::invalid_argument("ID must be a positive number");
    }
    if (!is_valid_name(student.name)) {
        throw std::invalid_argument(
            "Name must not be empty, contain digits or exceed 100 characters");
    }
    if (!is_valid_name(student.surname)) {
        throw std::invalid_argument(
            "Surname must not be empty, contain digits or exceed 100 characters");
    }
    if (!is_valid_department(student.department)) {
        throw std::invalid_argument(
            "Department must not be empty or exceed 100 characters");
    }
    if (!is_valid_email(student.email)) {
        throw std::invalid_argument("Email address is not valid");
    }
}

}  // namespace validation

void validation::validate_update(
    int id, const std::map<std::string, std::string>& fields) {
    if (!is_valid_id(id)) {
        throw std::invalid_argument("ID must be a positive number");
    }
    for (const auto& field : fields) {
        bool ok = true;
        if (field.first == "name" || field.first == "surname") {
            ok = is_valid_name(field.second);
        } else if (field.first == "department") {
            ok = is_valid_department(field.second);
        } else if (field.first == "email") {
            ok = is_valid_email(field.second);
        }
        if (!ok) {
            throw std::invalid_argument("Invalid value for " + field.first);
        }
    }
}
