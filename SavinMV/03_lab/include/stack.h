#pragma once

#include <iostream>
#include <algorithm>
#include <stdexcept>
#include <cstddef>

const int MAX_SIZE = 100000000;

template <typename T>
class TStack {
private:
    size_t memSize;
    int topInd;
    T* pMem;

public:
    explicit TStack(size_t size = 1) : memSize(size) {
        if (memSize > MAX_SIZE || memSize <= 0) {
            throw std::out_of_range("ERR");
        }
        topInd = -1;
        pMem = new T[memSize]();
    }

    TStack(const TStack<T>& temp) : memSize(temp.memSize), topInd(temp.topInd) {
        T* newMem = new T[memSize]();
        try {
            std::copy(temp.pMem, temp.pMem + memSize, newMem);
        }
        catch (...) {
            delete[] newMem;
            throw;
        }
        pMem = newMem;
    }

    TStack(TStack<T>&& temp) noexcept
        : memSize(temp.memSize), topInd(temp.topInd), pMem(temp.pMem) {
        temp.memSize = 0;
        temp.topInd = -1;
        temp.pMem = nullptr;
    }

    ~TStack() {
        delete[] pMem;
    }

    const TStack<T>& operator=(const TStack<T>& temp) {
        if (this == &temp) {
            return *this;
        }
        T* newMem = new T[temp.memSize]();
        try {
            std::copy(temp.pMem, temp.pMem + temp.memSize, newMem);
        }
        catch (...) {
            delete[] newMem;
            throw;
        }
        memSize = temp.memSize;
        topInd = temp.topInd;
        delete[] pMem;
        pMem = newMem;
        return *this;
    }

    bool operator==(const TStack<T>& tmp) const {
        if (memSize != tmp.memSize || this->size() != tmp.size()) {
            return false;
        }
        for (size_t i = 0; i < this->size(); i++) {
            if (pMem[i] != tmp.pMem[i]) {
                return false;
            }
        }
        return true;
    }

    bool operator!=(const TStack<T>& tmp) const {
        return !((*this) == tmp);
    }

    size_t size() const { return static_cast<size_t>(topInd + 1); }
    bool isEmpty() const { return topInd == -1; }
    bool isFull() const { return topInd == static_cast<int>(memSize) - 1; }

    T Top() const {
        if (isEmpty()) {
            throw std::out_of_range("stack empty");
        }
        return pMem[topInd];
    }

    void push(const T& elem) {
        if (isFull()) {
            throw std::out_of_range("stack overflow");
        }
        pMem[++topInd] = elem;
    }

    void pop() {
        if (isEmpty()) {
            throw std::out_of_range("stack empty");
        }
        topInd--;
    }
};