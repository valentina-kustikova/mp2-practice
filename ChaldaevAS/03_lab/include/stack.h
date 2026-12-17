#include <iostream>
#include <utility>
#include <stdexcept>

using namespace std;

const int MAX_SIZE = 100000000;

template <typename T>
class TStack {
private:
    size_t memSize;
    int topInd;
    T* pMem;
public:
    TStack() : TStack(1) {}

    TStack(size_t size) {
        if (size == 0 || size > MAX_SIZE) throw out_of_range("Invalid stack size");

        memSize = size;
        topInd = -1;
        pMem = new T[memSize]();
    }

    TStack(const TStack<T>& other) {
        memSize = other.memSize;
        topInd = other.topInd;

        pMem = new T[memSize]();

        for (int i = 0; i <= topInd; i++) {
            pMem[i] = other.pMem[i];
        }
    }

    TStack(TStack<T>&& other) noexcept :
        memSize(other.memSize), topInd(other.topInd), pMem(other.pMem)
    {
        other.memSize = 0;
        other.topInd = -1;
        other.pMem = nullptr;
    }

    ~TStack() {
        delete[] pMem;
    }

    TStack<T>& operator=(const TStack<T>& other) {
        if (this == &other) return *this;

        T* newMem = new T[other.memSize]();

        try {
            for (int i = 0; i <= other.topInd; ++i) {
                newMem[i] = other.pMem[i];
            }
        }
        catch (...) {
            delete[] newMem;
            throw;
        }

        delete[] pMem;

        memSize = other.memSize;
        topInd = other.topInd;
        pMem = newMem;

        return *this;
    }

    bool operator==(const TStack<T>& other) const {
        if (memSize != other.memSize || topInd != other.topInd)
            return false;

        for (int i = 0; i <= topInd; ++i) {
            if (pMem[i] != other.pMem[i])
                return false;
        }

        return true;
    }

    bool operator!=(const TStack<T>& other) const {
        return !(*this == other);
    }

    size_t size() const {
        return topInd + 1;
    }

    bool isEmpty() const {
        return topInd == -1;
    }

    bool isFull() const {
        return size() == memSize;
    }

    T top() const {
        if (isEmpty())
            throw out_of_range("Stack is empty");

        return pMem[topInd];
    }

    void push(const T& elem) {
        if (isFull())
            throw out_of_range("Stack is full");

        pMem[topInd + 1] = elem;
        ++topInd;
    }

    void pop() {
        if (isEmpty())
            throw out_of_range("Stack is empty");

        --topInd;
    }
};

