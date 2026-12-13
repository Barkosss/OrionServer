#pragma once

#include <nlohmann/json.hpp>

struct ValidationResult {
    bool isValid;
    std::string message;

    ValidationResult(bool valid, const std::string& msg) : isValid(valid), message(msg) {}
};

ValidationResult validate(const nlohmann::json& data, const nlohmann::json& schema) {
    // Implement validation logic here
    // For example, you can use a JSON schema validation library
    // Return ValidationResult(true, "") if valid, or ValidationResult(false, "error message") if invalid

    return ValidationResult(true, ""); // Placeholder
};