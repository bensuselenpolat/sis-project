#pragma once

#include <string>
#include <stdexcept>
#include <algorithm>
#include <cctype>
#include <regex>

namespace validation {

inline void validateId(const std::string& id) {
    if (id.empty() || id.size() > 20) {
        throw std::invalid_argument(
            "Student ID must contain 1-20 digits.");
    }

    if (!std::all_of(id.begin(), id.end(),
        [](unsigned char c) {
            return c >= '0' && c <= '9';
        })) {
        throw std::invalid_argument(
            "Student ID must contain only digits.");
    }
}

inline void validateField(const std::string& value,
                          const std::string& field,
                          std::size_t maxLength) {
    if (value.empty() ||
        std::all_of(value.begin(), value.end(),
            [](unsigned char c) {
                return std::isspace(c);
            })) {
        throw std::invalid_argument(
            field + " cannot be empty.");
    }

    if (value.size() > maxLength) {
        throw std::invalid_argument(
            field + " exceeds maximum length.");
    }

    if (std::any_of(value.begin(), value.end(),
        [](unsigned char c) {
            return std::iscntrl(c);
        })) {
        throw std::invalid_argument(
            field + " contains invalid control characters.");
    }
}

inline void validateEmail(const std::string& email) {
    validateField(email, "Email", 255);

    static const std::regex pattern(
        R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9-]+(\.[A-Za-z0-9-]+)+$)"
    );

    if (!std::regex_match(email, pattern)) {
        throw std::invalid_argument(
            "Invalid email format.");
    }
}

inline void validateStudent(
    const std::string& id,
    const std::string& name,
    const std::string& surname,
    const std::string& department,
    const std::string& email) {

    validateId(id);
    validateField(name, "Name", 100);
    validateField(surname, "Surname", 100);
    validateField(department, "Department", 150);
    validateEmail(email);
}

}
