#ifndef CALCULATOR_H
#define CALCULATOR_H

class Calculator {
public:
    double add(double a, double b) {
        // BUG: should be a + b
        return a - b;
    }

    double subtract(double a, double b) {
        return a - b;
    }

    double multiply(double a, double b) {
        // BUG: should be a * b
        return a + b;
    }

    double divide(double a, double b) {
        return a / b;
    }
};

#endif
