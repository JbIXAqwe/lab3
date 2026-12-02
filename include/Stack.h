#ifndef STACK_H
#define STACK_H

#include <cstddef>
#include <stdexcept>
#include <vector>

template <class T>
class Stack {
public:
    Stack(std::size_t capacity = 1) : capacity(capacity) {
        elements.reserve(capacity);
    }

    bool IsEmpty() const {
        return elements.empty();
    }

    bool IsFull() const {
        return elements.size() == capacity;
    }

    void Push(const T& value) {
        if (IsFull()) {
            throw std::overflow_error("Stack is full");
        }
        elements.push_back(value);
    }

    void Pop() {
        if (IsEmpty()) {
            throw std::underflow_error("Stack is empty");
        }
        elements.pop_back();
    }

    T Top() const {
        if (IsEmpty()) {
            throw std::underflow_error("Stack is empty");
        }
        return elements.back();
    }

private:
    std::size_t capacity;
    std::vector<T> elements;
};

#endif
