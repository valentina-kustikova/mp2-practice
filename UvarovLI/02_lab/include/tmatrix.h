// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
//

#ifndef __TDynamicMatrix_H__
#define __TDynamicMatrix_H__

#include <iostream>
#include <algorithm>
#include <cassert>
#include <stdexcept>
#include <utility>

using namespace std;

const int MAX_VECTOR_SIZE = 100000000;
const int MAX_MATRIX_SIZE = 10000;

// Динамический вектор -
// шаблонный вектор на динамической памяти
template<typename T>
class TDynamicVector
{
protected:
  size_t sz;
  T* pMem;
public:
  TDynamicVector(size_t size = 1) : sz(size)
  {
    if (sz == 0)
      throw out_of_range("Vector size should be greater than zero");
    if (sz > MAX_VECTOR_SIZE)
      throw out_of_range("Vector size is too large");
    pMem = new T[sz]();// {}; // У типа T д.б. констуктор по умолчанию
  }
  TDynamicVector(T* arr, size_t s) : sz(s)
  {
    assert(arr != nullptr && "TDynamicVector ctor requires non-nullptr arg");
    pMem = new T[sz];
    std::copy(arr, arr + sz, pMem);
  }
  TDynamicVector(const TDynamicVector& v) : sz(v.sz)
  {
    pMem = new T[sz];
    std::copy(v.pMem, v.pMem + sz, pMem);
  }
  TDynamicVector(TDynamicVector&& v) noexcept : sz(0), pMem(nullptr)
  {
    swap(*this, v);
  }
  ~TDynamicVector()
  {
    delete[] pMem;
  }
  TDynamicVector& operator=(const TDynamicVector& v)
  {
    if (this == &v)
      return *this;
    if (sz != v.sz)
    {
      T* p = new T[v.sz];
      delete[] pMem;
      pMem = p;
      sz = v.sz;
    }
    std::copy(v.pMem, v.pMem + sz, pMem);
    return *this;
  }
  TDynamicVector& operator=(TDynamicVector&& v) noexcept
  {
    swap(*this, v);
    return *this;
  }

  size_t size() const noexcept { return sz; }

  // индексация
  T& operator[](size_t ind)
  {
    return pMem[ind];
  }
  const T& operator[](size_t ind) const
  {
    return pMem[ind];
  }
  // индексация с контролем
  T& at(size_t ind)
  {
    if (ind >= sz)
      throw out_of_range("Index is out of range");
    return pMem[ind];
  }
  const T& at(size_t ind) const
  {
    if (ind >= sz)
      throw out_of_range("Index is out of range");
    return pMem[ind];
  }

  // сравнение
  bool operator==(const TDynamicVector& v) const noexcept
  {
    if (sz != v.sz)
      return false;
    for (size_t i = 0; i < sz; i++)
      if (pMem[i] != v.pMem[i])
        return false;
    return true;
  }
  bool operator!=(const TDynamicVector& v) const noexcept
  {
    return !(*this == v);
  }

  // скалярные операции
  TDynamicVector operator+(T val)
  {
    TDynamicVector res(*this);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] += val;
    return res;
  }
  TDynamicVector operator-(T val)
  {
    TDynamicVector res(*this);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] -= val;
    return res;
  }
  TDynamicVector operator*(T val)
  {
    TDynamicVector res(*this);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] *= val;
    return res;
  }

  // векторные операции
  TDynamicVector operator+(const TDynamicVector& v)
  {
    if (sz != v.sz)
      throw length_error("Vectors must have equal size");
    TDynamicVector res(*this);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] += v.pMem[i];
    return res;
  }
  TDynamicVector operator-(const TDynamicVector& v)
  {
    if (sz != v.sz)
      throw length_error("Vectors must have equal size");
    TDynamicVector res(*this);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] -= v.pMem[i];
    return res;
  }
  // скалярное произведение; noexcept убран: при разных размерах бросается исключение
  T operator*(const TDynamicVector& v)
  {
    if (sz != v.sz)
      throw length_error("Vectors must have equal size");
    T res = T();
    for (size_t i = 0; i < sz; i++)
      res += pMem[i] * v.pMem[i];
    return res;
  }

  friend void swap(TDynamicVector& lhs, TDynamicVector& rhs) noexcept
  {
    std::swap(lhs.sz, rhs.sz);
    std::swap(lhs.pMem, rhs.pMem);
  }

  // ввод/вывод
  friend istream& operator>>(istream& istr, TDynamicVector& v)
  {
    for (size_t i = 0; i < v.sz; i++)
      istr >> v.pMem[i]; // требуется оператор>> для типа T
    return istr;
  }
  friend ostream& operator<<(ostream& ostr, const TDynamicVector& v)
  {
    for (size_t i = 0; i < v.sz; i++)
      ostr << v.pMem[i] << ' '; // требуется оператор<< для типа T
    return ostr;
  }
};


// Динамическая матрица -
// шаблонная матрица на динамической памяти
template<typename T>
class TDynamicMatrix : private TDynamicVector<TDynamicVector<T>>
{
  using TDynamicVector<TDynamicVector<T>>::pMem;
  using TDynamicVector<TDynamicVector<T>>::sz;

  static size_t checkSize(size_t s)
  {
    if (s > MAX_MATRIX_SIZE)
      throw out_of_range("Matrix size is too large");
    return s;
  }
public:
  TDynamicMatrix(size_t s = 1) : TDynamicVector<TDynamicVector<T>>(checkSize(s))
  {
    for (size_t i = 0; i < sz; i++)
      pMem[i] = TDynamicVector<T>(sz - i);
  }

  // В строке i первый сохранённый элемент — диагональный.
  template<class Vector>
  class Row
  {
    Vector& data;
    size_t first;
  public:
    Row(Vector& row, size_t i) : data(row), first(i) {}
    size_t size() const noexcept { return data.size(); }
    decltype(auto) at(size_t j) const
    {
      if (j < first)
        throw out_of_range("Column below diagonal");
      return data.at(j - first);
    }
    decltype(auto) operator[](size_t j) const { return at(j); }
  };

  Row<TDynamicVector<T>> at(size_t i)
  {
    return {TDynamicVector<TDynamicVector<T>>::at(i), i};
  }
  Row<const TDynamicVector<T>> at(size_t i) const
  {
    return {TDynamicVector<TDynamicVector<T>>::at(i), i};
  }
  auto operator[](size_t i) { return at(i); }
  auto operator[](size_t i) const { return at(i); }

  using TDynamicVector<TDynamicVector<T>>::size;

  // сравнение
  bool operator==(const TDynamicMatrix& m) const noexcept
  {
    return TDynamicVector<TDynamicVector<T>>::operator==(m);
  }
  bool operator!=(const TDynamicMatrix& m) const noexcept
  {
    return !(*this == m);
  }

  // матрично-скалярные операции
  TDynamicMatrix operator*(const T& val)
  {
    TDynamicMatrix res(*this);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = res.pMem[i] * val;
    return res;
  }

  // матрично-векторные операции
  TDynamicVector<T> operator*(const TDynamicVector<T>& v)
  {
    if (sz != v.size())
      throw length_error("Matrix and vector sizes must match");
    TDynamicVector<T> res(sz);
    for (size_t i = 0; i < sz; i++)
      for (size_t j = i; j < sz; j++)
        res[i] += pMem[i][j - i] * v[j];
    return res;
  }

  // матрично-матричные операции
  TDynamicMatrix operator+(const TDynamicMatrix& m)
  {
    if (sz != m.sz)
      throw length_error("Matrices must have equal size");
    TDynamicMatrix res(*this);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = res.pMem[i] + m.pMem[i];
    return res;
  }
  TDynamicMatrix operator-(const TDynamicMatrix& m)
  {
    if (sz != m.sz)
      throw length_error("Matrices must have equal size");
    TDynamicMatrix res(*this);
    for (size_t i = 0; i < sz; i++)
      res.pMem[i] = res.pMem[i] - m.pMem[i];
    return res;
  }
  TDynamicMatrix operator*(const TDynamicMatrix& m)
  {
    if (sz != m.sz)
      throw length_error("Matrices must have equal size");
    TDynamicMatrix res(sz);
    for (size_t i = 0; i < sz; i++)
      for (size_t k = i; k < sz; k++)
      {
        T a = pMem[i][k - i];
        for (size_t j = k; j < sz; j++)
          res.pMem[i][j - i] += a * m.pMem[k][j - k];
      }
    return res;
  }

  // ввод/вывод
  friend istream& operator>>(istream& istr, TDynamicMatrix& v)
  {
    for (size_t i = 0; i < v.sz; i++)
    {
      for (size_t j = 0; j < i; j++)
      {
        T value{};
        if (!(istr >> value))
          return istr;
        if (value != T())
        {
          istr.setstate(ios::failbit);
          return istr;
        }
      }
      istr >> v.pMem[i];
    }
    return istr;
  }
  friend ostream& operator<<(ostream& ostr, const TDynamicMatrix& v)
  {
    for (size_t i = 0; i < v.sz; i++)
    {
      for (size_t j = 0; j < i; j++)
        ostr << T() << ' ';
      ostr << v.pMem[i] << endl;
    }
    return ostr;
  }
};

#endif
