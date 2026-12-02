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

TArithmeticExpression::TArithmeticExpression(std::string str_infix)
    : infix(std::move(str_infix)) {
    ToPostfix();
}

void TArithmeticExpression::ToPostfix() {
    Stack<char> operators(infix.size());
    // После начала строки, открывающей скобки и операции ждём операнд.
    bool needsOperand = true;

    const auto emitOperator = [&]() {
        postfix.emplace_back(1, operators.Top());
        operators.Pop();
    };

    for (std::size_t index = 0; index < infix.size();) {
        const char symbol = infix[index++];
        if (std::isspace(static_cast<unsigned char>(symbol))) {
            continue;
        }

        if (IsVariable(symbol) || IsDigit(symbol) || symbol == '.') {
            if (!needsOperand) {
                throw std::invalid_argument("Expected an operator");
            }

            if (IsVariable(symbol)) {
                operands.insert(symbol);
                postfix.emplace_back(1, symbol);
            }
            else {
                const std::size_t start = index - 1;
                while (index < infix.size() &&
                       (IsDigit(infix[index]) || infix[index] == '.')) {
                    ++index;
                }
                std::string token = infix.substr(start, index - start);
                ReadNumber(token);
                postfix.push_back(std::move(token));
            }
            needsOperand = false;
        }
        else if (symbol == '(') {
            if (!needsOperand) {
                throw std::invalid_argument("Expected an operator before '('");
            }
            operators.Push(symbol);
        }
        else if (symbol == ')') {
            if (needsOperand) {
                throw std::invalid_argument("Expected an operand before ')'");
            }
            // Открывающая скобка ограничивает операции внутри этой пары.
            while (!operators.IsEmpty() && operators.Top() != '(') {
                emitOperator();
            }
            if (operators.IsEmpty()) {
                throw std::invalid_argument("Unmatched ')'");
            }
            operators.Pop();
        }
        else if (Priority(symbol) > 0) {
            if (needsOperand) {
                throw std::invalid_argument("Expected an operand before the operator");
            }
            // Равный приоритет означает вычисление слева направо.
            while (!operators.IsEmpty() &&
                   Priority(operators.Top()) >= Priority(symbol)) {
                emitOperator();
            }
            operators.Push(symbol);
            needsOperand = true;
        }
        else {
            throw std::invalid_argument("Unexpected character: " + std::string(1, symbol));
        }
    }

    if (needsOperand) {
        throw std::invalid_argument("Expected an operand");
    }
    while (!operators.IsEmpty()) {
        if (operators.Top() == '(') {
            throw std::invalid_argument("Unmatched '('");
        }
        emitOperator();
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
    Stack<double> result(postfix.size());
    for (const auto& token : postfix) {
        const char symbol = token.front();
        if (IsVariable(symbol)) {
            const auto value = values.find(symbol);
            if (value == values.end()) {
                throw std::invalid_argument("Missing value for variable " + token);
            }
            result.Push(value->second);
        }
        else if (token.size() == 1 && Priority(symbol) > 0) {
            // Правый операнд попал в стек позже левого и лежит сверху.
            const double right = result.Top();
            result.Pop();
            const double left = result.Top();
            result.Pop();

            switch (symbol) {
            case '+':
                result.Push(left + right);
                break;
            case '-':
                result.Push(left - right);
                break;
            case '*':
                result.Push(left * right);
                break;
            case '/':
                if (right == 0.0) {
                    throw std::domain_error("Division by zero");
                }
                result.Push(left / right);
                break;
            }
        }
        else {
            result.Push(ReadNumber(token));
        }
    }

    return result.Top();
}
