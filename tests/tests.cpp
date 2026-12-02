#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

#include "Stack.h"
#include "TArithmetic.h"

TEST(StackTest, BasicOperationsAndExceptions) {
    Stack<int> stack(3);
    EXPECT_TRUE(stack.IsEmpty());

    stack.Push(10);
    stack.Push(20);
    EXPECT_EQ(stack.Top(), 20);
    stack.Pop();
    EXPECT_EQ(stack.Top(), 10);

    stack.Pop();
    EXPECT_TRUE(stack.IsEmpty());
    EXPECT_THROW(stack.Pop(), std::underflow_error);
    EXPECT_THROW(stack.Top(), std::underflow_error);

    stack.Push(1);
    stack.Push(2);
    stack.Push(3);
    EXPECT_TRUE(stack.IsFull());
    EXPECT_THROW(stack.Push(4), std::overflow_error);
    EXPECT_EQ(stack.Top(), 3);
    stack.Pop();
    EXPECT_FALSE(stack.IsFull());
    stack.Push(4);
    EXPECT_EQ(stack.Top(), 4);
}

TEST(StackTest, ZeroCapacityIsEmptyAndFull) {
    Stack<int> stack(0);
    EXPECT_TRUE(stack.IsEmpty());
    EXPECT_TRUE(stack.IsFull());
    EXPECT_THROW(stack.Push(1), std::overflow_error);
}

TEST(StackTest, CopiesHaveIndependentStorageAndRetainCapacity) {
    Stack<std::string> original(2);
    original.Push("first");

    Stack<std::string> copy(original);
    copy.Push("second");
    EXPECT_TRUE(copy.IsFull());
    EXPECT_EQ(original.Top(), "first");

    Stack<std::string> assigned;
    assigned = copy;
    copy.Pop();
    EXPECT_TRUE(assigned.IsFull());
    EXPECT_EQ(assigned.Top(), "second");
}

TEST(ArithmeticTest, ToPostfixConversion) {
    TArithmeticExpression expr1("a+b*c");
    EXPECT_EQ(expr1.GetPostfix(), "abc*+");

    TArithmeticExpression expr2("(a+b)*c");
    EXPECT_EQ(expr2.GetPostfix(), "ab+c*");
}

TEST(ArithmeticTest, PreservesInfixAndListsUniqueVariables) {
    TArithmeticExpression expr(" (b + a)\t* b + 2 ");
    EXPECT_EQ(expr.GetInfix(), " (b + a)\t* b + 2 ");
    EXPECT_EQ(expr.GetOperands(), (std::vector<char>{'a', 'b'}));
    EXPECT_EQ(expr.GetPostfix(), "ba+b*2+");
    EXPECT_DOUBLE_EQ(expr.Calculate({{'a', 3}, {'b', 2}}), 12);
}

TEST(ArithmeticTest, EvaluatesIntegersAndDecimals) {
    TArithmeticExpression expr("12.5 + (2 * .5) / 4");
    EXPECT_TRUE(expr.GetOperands().empty());
    EXPECT_EQ(expr.GetPostfix(), "12.5 2 .5 * 4 / +");
    EXPECT_DOUBLE_EQ(expr.Calculate({}), 12.75);
}

TEST(ArithmeticTest, AcceptsSingleOperand) {
    TArithmeticExpression expr("((3))");
    EXPECT_EQ(expr.GetPostfix(), "3");
    EXPECT_DOUBLE_EQ(expr.Calculate({}), 3);
}

TEST(ArithmeticTest, EvaluatesEqualPriorityOperatorsLeftToRight) {
    TArithmeticExpression expr("a/b/c-d+e");
    EXPECT_EQ(expr.GetPostfix(), "ab/c/d-e+");
    EXPECT_DOUBLE_EQ(expr.Calculate({{'a', 24}, {'b', 4}, {'c', 2}, {'d', 3}, {'e', 1}}), 1);
}

TEST(ArithmeticTest, UsesTheValuesFromEachCalculation) {
    TArithmeticExpression expr("a-b");
    EXPECT_DOUBLE_EQ(expr.Calculate({{'a', 9}, {'b', 4}}), 5);
    EXPECT_THROW(expr.Calculate({{'a', 2}}), std::invalid_argument);
    EXPECT_DOUBLE_EQ(expr.Calculate({{'a', 2}, {'b', 5}}), -3);
}

TEST(ArithmeticTest, RejectsDivisionByZero) {
    TArithmeticExpression expr("a/(b-b)");
    EXPECT_THROW(expr.Calculate({{'a', 2}, {'b', 3}}), std::domain_error);
}

TEST(ArithmeticTest, RejectsInvalidSyntax) {
    for (const char* text : {"", "  ", "a+", "a**b", "(a+b", "a+b)", "()", "a(b)",
                             "a b", "1 2", "1.2.3", ".", "a#b", "(a)(b)", "a+)"}) {
        EXPECT_THROW({ TArithmeticExpression expr(text); }, std::invalid_argument) << text;
    }
}
