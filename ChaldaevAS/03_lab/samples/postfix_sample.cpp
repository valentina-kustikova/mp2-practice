#include <iostream>
#include "postfix_form.h"
#include <string>

using namespace std;

int main()
{
    string expression;

    cout << "Enter expression: ";
    getline(cin, expression);

    try {
        TPostfixExpression exp(expression);

        cout << "Postfix form: " << exp.getPostfix() << endl;

        vector<pair<char, double>> operands;

        exp.setOperandValue(operands);

        cout << "Result: " << exp.Calculate(operands) << endl;
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
