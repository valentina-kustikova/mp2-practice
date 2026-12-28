#include "postfix_form.h"
#include <iostream>
#include <string>

int main() {
    std::cout << "Advanced Arithmetic Calculator" << std::endl;
    std::cout << "Enter expression: ";

    std::string line;
    std::getline(std::cin, line);

    try {
        ArithmeticExpression expr(line);

        std::cout << "Postfix: " << expr.toPostfixString() << std::endl;

        std::vector<std::pair<std::string, double>> vars = expr.promptForValues();
        double result = expr.evaluate(vars);

        std::cout << "Result: " << result << std::endl;
    }
    catch (const std::string& e) {
        std::cout << "Error: " << e << std::endl;
    }

    return 0;
}