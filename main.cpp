#include <iostream>
#include <string>
#include <variant>
#include "calculator.h"
#include "validator.h"
#include "formatter.h"

using InputValue = std::variant<double, std::string>;

std::string processExpression(InputValue a, InputValue b, const std::string& operation) {
    if (!validateInput(a, b)) {
        return "Error: Invalid input";
    }

    double numA = std::get<double>(a);
    double numB = std::get<double>(b);
    Calculator calc;
    double result;
    bool valid = true;

    if (operation == "add") {
        result = calc.add(numA, numB);
    } else if (operation == "subtract") {
        result = calc.subtract(numA, numB);
    } else if (operation == "multiply") {
        result = calc.multiply(numA, numB);
    } else if (operation == "divide") {
        if (numB == 0) {
            return formatResult(operation, numA, numB, 0, false);
        }
        result = calc.divide(numA, numB);
    } else {
        return "Error: Unknown operation";
    }

    return formatResult(operation, numA, numB, result, valid);
}

int main() {
    std::cout << processExpression(10.0, 5.0, "add") << std::endl;
    std::cout << processExpression(10.0, 5.0, "subtract") << std::endl;
    std::cout << processExpression(10.0, 5.0, "multiply") << std::endl;
    std::cout << processExpression(10.0, 0.0, "divide") << std::endl;
    return 0;
}
