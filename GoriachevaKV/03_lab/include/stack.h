#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <utility>
#include <algorithm>

const int MAX_STACK_SIZE = 100000000;

template <typename T>
class TStack {
private:
	size_t memSize;
	int topIdx;
	T* pMem;
public:
	TStack(size_t _memSize = 1) {
		if (_memSize > MAX_STACK_SIZE || _memSize <= 0) {
			throw std::exception();
		}
		memSize = _memSize;
		topIdx = -1;
		pMem = new T[memSize];
	}

	TStack(const TStack<T>& temp) {
		memSize = temp.memSize;
		topIdx = temp.topIdx;
		pMem = new T[temp.memSize];
		for (int i = 0; i <= temp.topIdx; i++) {
			pMem[i] = temp.pMem[i];
		}
	}

	TStack(TStack<T>&& temp) {
		memSize = temp.memSize;
		topIdx = temp.topIdx;
		pMem = temp.pMem;
		temp.pMem = nullptr;
		temp.memSize = 0;
		temp.topIdx = -1;
	}

	~TStack() { delete[] pMem; }

	void push(const T& elem) {
		if (IsFull()) throw std::exception();
		pMem[++topIdx] = elem;
	}

	void pop() {
		if (IsEmpty()) throw std::exception();
		topIdx--;
	}

	T top() const {
		if (IsEmpty()) throw std::exception();
		return pMem[topIdx];
	}

	bool IsFull() const { return topIdx == memSize - 1; }
	bool IsEmpty() const { return topIdx == -1; }

	const TStack<T>& operator=(const TStack<T>& s) {
		if (this == &s) return *this;

		T* newPMem = new T[s.memSize];

		try {
			std::copy(s.pMem, s.pMem + s.topIdx + 1, newPMem);
		}
		catch (...) {
			delete[] newPMem;
			throw;
		}
		
		delete[] pMem;
		pMem = newPMem;
		memSize = s.memSize;
		topIdx = s.topIdx;
		return *this;
	}

	bool operator==(const TStack& other) const {
		if (memSize != other.memSize || topIdx != other.topIdx) return false;
		for (int i = 0; i <= topIdx; i++) {
			if (!(pMem[i] == other.pMem[i])) return false;
		}
		return true;
	}

	bool operator!=(const TStack& other) const {
		return !(*this == other);
	}
};
#endif