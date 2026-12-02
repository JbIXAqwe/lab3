#include <exception>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>

#include "TArithmetic.h"

int main() {
    std::cout << "Enter an expression: ";
    std::string line;
    if (!std::getline(std::cin, line)) {
        return 0;
    }

    try {
        TArithmeticExpression expression(line);
        std::cout << "Postfix: " << expression.GetPostfix() << '\n';

        std::map<char, double> values;
        for (char variable : expression.GetOperands()) {
            std::cout << variable << " = ";
            if (!std::getline(std::cin, line)) {
                throw std::invalid_argument("Missing variable value");
            }

            std::istringstream input(line);
            double value;
            char extra;
            if (!(input >> value) || input >> extra) {
                throw std::invalid_argument("Enter a number for the variable");
            }
            values.emplace(variable, value);
        }

        const double result = expression.Calculate(values);
        std::cout << "Result: " << result << '\n';
    }
    catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
