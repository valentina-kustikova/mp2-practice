#include <iostream>

#include "stack.h"
#include "postfix_form.h"


int main()
{
    std::string expr;
    std::cout << "Input an expression >> ";
    std::getline(std::cin, expr);
    ArithmeticExpression test_expr(expr);
    std::cout << "Postfix: " << test_expr.getPostfix() << std::endl << std::endl;

    std::vector<char> variables = test_expr.getOperands();
    std::vector<std::pair<char, double>> values;
    values.reserve(variables.size());
    std::cout << "Input the values >> ";

    for (char oper : variables) {
        double value = 0.0;
        while (true) {
            std::cout << oper << " = ";
            if (std::cin >> value) {
                values.emplace_back(oper, value);
                break;
            }
        }
    }

    double result = test_expr.Calculate(values);
    std::cout << "Answer: " << result << std::endl;

    return 0;
}
