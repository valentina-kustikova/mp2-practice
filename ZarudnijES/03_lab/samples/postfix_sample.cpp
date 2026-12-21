#include "postfix_form.h"
#include <iostream>
#include <string>
#include <vector>

int main() {
    try {
        std::cout << "Enter the expression: ";
        std::string input;
        std::getline(std::cin, input);

        TPostfixExpression expr(input);
        std::vector<Token*> values;
        expr.SetOperandValue(values);

        double result = expr.Calculate(values);
        std::cout << "\nPostfix form: " << expr.GetPostfix() << "\n";
        std::cout << "Result: " << result << "\n";

        for (Token* tok : values) {
            delete tok;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}