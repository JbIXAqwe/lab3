#include "TArithmetic.h"

#include <algorithm>
#include <cctype>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <utility>

#include "Stack.h"

namespace {
int Priority(char symbol) {
    switch (symbol) {
    case '+':
    case '-':
        return 1;
    case '*':
    case '/':
        return 2;
    default:
        return 0;
    }
}

bool IsVariable(char symbol) {
    return (symbol >= 'A' && symbol <= 'Z') ||
           (symbol >= 'a' && symbol <= 'z');
}

bool IsDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

double ReadNumber(const std::string& token) {
    std::istringstream input(token);
    input.imbue(std::locale::classic());

    double number;
    if (!(input >> number) || !input.eof()) {
        throw std::invalid_argument("Invalid number: " + token);
    }
    return number;
}
}

TArithmeticExpression::TArithmeticExpression(std::string expression)
    : infix(std::move(expression)) {
    ToPostfix();
}

void TArithmeticExpression::ToPostfix() {
    Stack<char> operators(infix.size());
    bool expectOperand = true;

    const auto writeOperator = [&operators, this]() {
        postfix.emplace_back(1, operators.Top());
        operators.Pop();
    };

    for (std::size_t pos = 0; pos < infix.size();) {
        const char symbol = infix[pos++];
        if (std::isspace(static_cast<unsigned char>(symbol))) {
            continue;
        }

        if (IsVariable(symbol) || IsDigit(symbol) || symbol == '.') {
            if (!expectOperand) {
                throw std::invalid_argument("Expected an operator");
            }

            if (IsVariable(symbol)) {
                operands.insert(symbol);
                postfix.emplace_back(1, symbol);
            } else {
                const std::size_t start = pos - 1;
                while (pos < infix.size() &&
                       (IsDigit(infix[pos]) || infix[pos] == '.')) {
                    ++pos;
                }
                std::string number = infix.substr(start, pos - start);
                ReadNumber(number);
                postfix.push_back(std::move(number));
            }
            expectOperand = false;
            continue;
        }

        if (symbol == '(') {
            if (!expectOperand) {
                throw std::invalid_argument("Expected an operator before '('");
            }
            operators.Push(symbol);
            continue;
        }

        if (symbol == ')') {
            if (expectOperand) {
                throw std::invalid_argument("Expected an operand before ')'");
            }
            while (!operators.IsEmpty() && operators.Top() != '(') {
                writeOperator();
            }
            if (operators.IsEmpty()) {
                throw std::invalid_argument("Unmatched ')'");
            }
            operators.Pop();
            continue;
        }

        const int priority = Priority(symbol);
        if (priority == 0) {
            throw std::invalid_argument("Unexpected character: " + std::string(1, symbol));
        }
        if (expectOperand) {
            throw std::invalid_argument("Expected an operand before the operator");
        }

        // При равном приоритете сначала выполняется операция слева.
        while (!operators.IsEmpty() && Priority(operators.Top()) >= priority) {
            writeOperator();
        }
        operators.Push(symbol);
        expectOperand = true;
    }

    if (expectOperand) {
        throw std::invalid_argument("Expected an operand");
    }
    while (!operators.IsEmpty()) {
        if (operators.Top() == '(') {
            throw std::invalid_argument("Unmatched '('");
        }
        writeOperator();
    }
}

std::vector<char> TArithmeticExpression::GetOperands() const {
    return {operands.begin(), operands.end()};
}

std::string TArithmeticExpression::GetInfix() const {
    return infix;
}

std::string TArithmeticExpression::GetPostfix() const {
    const bool separateTokens = std::any_of(postfix.begin(), postfix.end(),
        [](const std::string& token) { return token.size() > 1; });

    std::string result;
    for (const auto& token : postfix) {
        if (separateTokens && !result.empty()) {
            result += ' ';
        }
        result += token;
    }
    return result;
}

double TArithmeticExpression::Calculate(const std::map<char, double>& values) {
    Stack<double> numbers(postfix.size());
    for (const auto& token : postfix) {
        const char symbol = token.front();
        if (IsVariable(symbol)) {
            const auto value = values.find(symbol);
            if (value == values.end()) {
                throw std::invalid_argument("Missing value for variable " + token);
            }
            numbers.Push(value->second);
            continue;
        }

        if (Priority(symbol) == 0) {
            numbers.Push(ReadNumber(token));
            continue;
        }

        // Сверху правый операнд. Для деления и вычитания порядок важен.
        const double right = numbers.Top();
        numbers.Pop();
        const double left = numbers.Top();
        numbers.Pop();

        switch (symbol) {
        case '+':
            numbers.Push(left + right);
            break;
        case '-':
            numbers.Push(left - right);
            break;
        case '*':
            numbers.Push(left * right);
            break;
        case '/':
            if (right == 0.0) {
                throw std::domain_error("Division by zero");
            }
            numbers.Push(left / right);
            break;
        }
    }

    return numbers.Top();
}
