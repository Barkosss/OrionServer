#include "validation.hpp"

ValidationResult validate(const nlohmann::json& data, const nlohmann::json& schema) {
    bool isValid = true;
    std::string message = "";

    // Here you would add your actual validation logic using the schema

    return ValidationResult(isValid, message);
}