#ifndef TARITHMETIC_H
#define TARITHMETIC_H

#include <map>
#include <set>
#include <string>
#include <vector>

class TArithmeticExpression {
public:
    TArithmeticExpression(std::string expression);

    std::vector<char> GetOperands() const;
    std::string GetInfix() const;
    std::string GetPostfix() const;
    double Calculate(const std::map<char, double>& values);

private:
    void ToPostfix();

    std::string infix;
    std::vector<std::string> postfix;
    std::set<char> operands;
};

#endif
