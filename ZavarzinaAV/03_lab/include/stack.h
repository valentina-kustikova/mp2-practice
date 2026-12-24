#pragma once

#include <iostream>
#include <stdexcept>
#include <cstddef>

template<typename T>
class Stack
{
private:
    size_t size;
    int top_idx;
    T* st;

public:
    Stack(size_t sz);
    Stack(const Stack<T>& s);
    Stack(Stack<T>&& s);
    ~Stack();

    void push(const T& x);
    void pop();
    T top() const;

    bool is_full() const;
    bool is_empty() const;

    bool operator==(const Stack<T>& s)const;
    Stack<T>& operator=(const Stack<T>& s);
    Stack<T>& operator=(Stack<T>&& s);
};


template<typename T>
Stack<T>::Stack(size_t sz) : size(sz), top_idx(-1)
{
    if (sz == 0 || sz > 1000000)
        throw std::length_error("Incorrect stack size");

    st = new T[size];
}

template<typename T>
Stack<T>::Stack(const Stack<T>& s)
    : size(s.size), top_idx(s.top_idx)
{
    st = new T[size];

    for (int i = 0; i <= top_idx; i++)
        st[i] = s.st[i];
}

template<typename T>
Stack<T>::Stack(Stack<T>&& s)
    : size(s.size), top_idx(s.top_idx), st(s.st)
{
    s.st = nullptr;
    s.size = 0;
    s.top_idx = -1;
}

template<typename T>
Stack<T>::~Stack()
{
    delete[] st;
}

template<typename T>
void Stack<T>::push(const T& x)
{
    if (is_full())
        throw std::runtime_error("Stack is full");

    st[++top_idx] = x;
}

template<typename T>
void Stack<T>::pop()
{
    if (is_empty())
        throw std::runtime_error("Stack is empty");

    top_idx--;
}

template<typename T>
T Stack<T>::top() const
{
    if (is_empty())
        throw std::runtime_error("Stack is empty");

    return st[top_idx];
}

template<typename T>
bool Stack<T>::operator==(const Stack<T>& s) const
{
    if (size != s.size || top_idx != s.top_idx)
        return false;

    for (int i = 0; i <= top_idx; i++)
    {
        if (st[i] != s.st[i])
            return false;
    }

    return true;
}

template<typename T>
bool Stack<T>::is_full() const
{
    return top_idx == static_cast<int>(size) - 1;
}

template<typename T>
bool Stack<T>::is_empty() const
{
    return top_idx == -1;
}

template<typename T>
Stack<T>& Stack<T>::operator=(const Stack<T>& s)
{
    if (this == &s)
        return *this;

    T* tmp = new T[s.size];

    for (int i = 0; i <= s.top_idx; i++)
        tmp[i] = s.st[i];

    delete[] st;

    st = tmp;
    size = s.size;
    top_idx = s.top_idx;

    return *this;
}

template<typename T>
Stack<T>& Stack<T>::operator=(Stack<T>&& s)
{
    if (this == &s)
        return *this;

    delete[] st;

    st = s.st;
    size = s.size;
    top_idx = s.top_idx;

    s.st = nullptr;
    s.size = 0;
    s.top_idx = -1;

    return *this;
}