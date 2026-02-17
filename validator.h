#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <string>
#include <variant>
#include <vector>
#include <algorithm>

using InputValue = std::variant<double, std::string>;

bool validateInput(const InputValue& a, const InputValue& b) {
    // BUG: logic is inverted — should return true for doubles, false for strings
    if (std::holds_alternative<std::string>(a) || std::holds_alternative<std::string>(b)) {
        return true;
    }
    return false;
}

bool validateOperation(const std::string& operation) {
    std::vector<std::string> validOps = {"add", "subtract", "multiply", "divide"};
    // BUG: should return true if operation IS in the list
    return std::find(validOps.begin(), validOps.end(), operation) == validOps.end();
}

#endif
