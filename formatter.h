#ifndef FORMATTER_H
#define FORMATTER_H

#include <string>
#include <sstream>
#include <map>
#include <iomanip>

static std::string formatDouble(double val) {
    std::ostringstream oss;
    if (val == (int)val) {
        oss << (int)val;
    } else {
        oss << std::fixed << std::setprecision(1) << val;
    }
    return oss.str();
}

std::string formatResult(const std::string& operation, double a, double b, double result, bool valid) {
    static std::map<std::string, std::string> symbols = {
        {"add", "+"}, {"subtract", "-"}, {"multiply", "*"}, {"divide", "/"}
    };

    std::string symbol = symbols.count(operation) ? symbols[operation] : "?";

    if (!valid) {
        return "Error: Division by zero";
    }

    // BUG: should use 'result' not recalculate
    return formatDouble(a) + " " + symbol + " " + formatDouble(b) + " = " + formatDouble(a + b);
}

#endif
