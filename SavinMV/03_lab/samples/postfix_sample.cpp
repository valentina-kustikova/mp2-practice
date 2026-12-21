#include "postfix_form.h"

#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <exception>
using namespace std;


int main() {


    try {
        cout << "Enter expression: ";
        string expr;
        getline(cin, expr);

        TPostfixExpression postfix(expr);

        std::vector<std::pair<char, double>> operands;
        postfix.SetOperandValue(operands);

        double result = postfix.Calculate(operands);

        cout << "\nPostfix form: " << postfix.GetPostfix() << std::endl;
        cout << "Result: " << result << std::endl;
    }
    catch (const std::exception& e) {
        cout << "Error: " << e.what() << std::endl;
    }

    return 0;
}
