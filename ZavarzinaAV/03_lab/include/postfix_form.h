#pragma once

#include <string>
#include <vector>
#include <utility>
#include "Stack.h"
using namespace std;

class ArithmeticExpression
{
private:
    string expression;
     // перенести во внутрь методов
     // перенести во внутрь методов

    int Priority(char op) const;
    void ProcessOperator(char op, Stack<char>& operatorStack, Stack<char>& postfixStack) const;
    void ProcessClosingBracket(Stack<char>& operatorStack, Stack<char>& postfixStack) const;
    void MoveRemainingOperators(Stack<char>& operatorStack, Stack<char>& postfixStack) const;
    bool FindVariableValue(char name,const vector<pair<char, double>>& vars,double& value) const;
    double Calculate(char op, double a, double b) const;
    void CheckExpression() const;
    vector<char> GetUnique() const;

public:
    ArithmeticExpression(const string& ex);
    string GetPostfix() const; // const
    double Compute(const vector<pair<char, double>>& vars) const; // const
    vector<pair<char, double>> MakeVectorPair() const; // const
    //vector<char> GetUnique(); // const private
};