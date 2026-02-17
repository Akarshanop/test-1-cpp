#include <iostream>
#include <string>
#include <cmath>
#include <variant>
#include "../calculator.h"
#include "../validator.h"
#include "../formatter.h"

using InputValue = std::variant<double, std::string>;

// Forward declaration — processExpression is in main.cpp but we redefine it here
// to avoid duplicate main(). We re-implement the integration function.
std::string processExpression(InputValue a, InputValue b, const std::string& operation) {
    if (!validateInput(a, b)) {
        return "Error: Invalid input";
    }
    double numA = std::get<double>(a);
    double numB = std::get<double>(b);
    Calculator calc;
    double result;
    bool valid = true;

    if (operation == "add") result = calc.add(numA, numB);
    else if (operation == "subtract") result = calc.subtract(numA, numB);
    else if (operation == "multiply") result = calc.multiply(numA, numB);
    else if (operation == "divide") {
        if (numB == 0) return formatResult(operation, numA, numB, 0, false);
        result = calc.divide(numA, numB);
    } else return "Error: Unknown operation";

    return formatResult(operation, numA, numB, result, valid);
}

int passed = 0;
int failed = 0;
int total = 0;

void check(const std::string& testName, const std::string& actual, const std::string& expected) {
    total++;
    if (actual == expected) {
        passed++;
    } else {
        failed++;
        std::cout << "FAIL: " << testName << std::endl;
        std::cout << "  Expected: " << expected << std::endl;
        std::cout << "  Got:      " << actual << std::endl;
    }
}

void checkDouble(const std::string& testName, double actual, double expected) {
    total++;
    if (std::abs(actual - expected) < 0.001) {
        passed++;
    } else {
        failed++;
        std::cout << "FAIL: " << testName << std::endl;
        std::cout << "  Expected: " << expected << std::endl;
        std::cout << "  Got:      " << actual << std::endl;
    }
}

void checkBool(const std::string& testName, bool actual, bool expected) {
    total++;
    if (actual == expected) {
        passed++;
    } else {
        failed++;
        std::cout << "FAIL: " << testName << std::endl;
        std::cout << "  Expected: " << (expected ? "true" : "false") << std::endl;
        std::cout << "  Got:      " << (actual ? "true" : "false") << std::endl;
    }
}

int main() {
    // --- Calculator tests ---
    Calculator calc;
    checkDouble("add(2, 3)", calc.add(2, 3), 5.0);
    checkDouble("add(-1, 1)", calc.add(-1, 1), 0.0);
    checkDouble("subtract(10, 4)", calc.subtract(10, 4), 6.0);
    checkDouble("multiply(3, 7)", calc.multiply(3, 7), 21.0);
    checkDouble("multiply(0, 5)", calc.multiply(0, 5), 0.0);
    checkDouble("divide(10, 2)", calc.divide(10, 2), 5.0);

    // --- Validator tests ---
    checkBool("validateInput(1, 2)", validateInput(1.0, 2.0), true);
    checkBool("validateInput(1.5, 2)", validateInput(1.5, 2.0), true);
    InputValue strA = std::string("a");
    InputValue numB = 2.0;
    checkBool("validateInput('a', 2)", validateInput(strA, numB), false);
    checkBool("validateOperation('add')", validateOperation("add"), true);
    checkBool("validateOperation('modulo')", validateOperation("modulo"), false);

    // --- Formatter tests ---
    check("formatResult add", formatResult("add", 2, 3, 5, true), "2 + 3 = 5");
    check("formatResult subtract", formatResult("subtract", 10, 4, 6, true), "10 - 4 = 6");
    check("formatResult divide by zero", formatResult("divide", 10, 0, 0, false), "Error: Division by zero");

    // --- Integration tests ---
    check("process add", processExpression(2.0, 3.0, "add"), "2 + 3 = 5");
    check("process subtract", processExpression(10.0, 4.0, "subtract"), "10 - 4 = 6");
    check("process multiply", processExpression(3.0, 7.0, "multiply"), "3 * 7 = 21");
    check("process divide", processExpression(10.0, 2.0, "divide"), "10 / 2 = 5");
    check("process invalid", processExpression(std::string("x"), 2.0, "add"), "Error: Invalid input");

    std::cout << "\nResults: " << passed << "/" << total << " passed, " << failed << " failed" << std::endl;
    return (failed > 0) ? 1 : 0;
}
