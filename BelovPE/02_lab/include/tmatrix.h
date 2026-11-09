// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
//

#ifndef TDynamicMatrix_H
#define TDynamicMatrix_H

#include <iostream>
#include <cassert>

using namespace std;

const int MAX_VECTOR_SIZE = 100000000;
const int MAX_MATRIX_SIZE = 10000;

// Динамический вектор - 
// шаблонный вектор на динамической памяти
template<typename T>
class TDynamicVector
{
protected:
    size_t sz_vec;
    T* pMem_vec;

public:
    TDynamicVector(size_t size_arg = 1) : sz_vec(size_arg)
    {
        if (sz_vec > MAX_VECTOR_SIZE) throw "The vector size is too large";
        if (sz_vec == 0) throw "Vector size should be greater than zero";
        pMem_vec = new T[sz_vec](); // {}; // У типа T д.б. констуктор по умолчанию
    }

    TDynamicVector(T* arr_arg, size_t size_arg) : sz_vec(size_arg)
    {
        assert(arr_arg != nullptr && "TDynamicVector ctor requires non-nullptr arg");
        pMem_vec = new T[sz_vec];
        std::copy(arr_arg, arr_arg + sz_vec, pMem_vec);
    }

    TDynamicVector(const TDynamicVector& vec_rhs) : sz_vec(vec_rhs.sz_vec)
    {
        pMem_vec = new T[this->sz_vec];
        for (size_t i_idx = 0; i_idx < this->sz_vec; i_idx++) {
            pMem_vec[i_idx] = vec_rhs.pMem_vec[i_idx];
        }
    }

    TDynamicVector(TDynamicVector&& vec_rhs) noexcept : sz_vec(vec_rhs.sz_vec), pMem_vec(vec_rhs.pMem_vec)
    {
        vec_rhs.pMem_vec = nullptr;
        vec_rhs.sz_vec = 0;
    }

    ~TDynamicVector()
    {
        delete[] this->pMem_vec;
    }

    TDynamicVector& operator=(const TDynamicVector& vec_rhs)
    {
        if (this == &vec_rhs) return *this;
        if (this->sz_vec != vec_rhs.sz_vec) {
            delete[] this->pMem_vec;
            this->pMem_vec = new T[vec_rhs.sz_vec];
        }
        this->sz_vec = vec_rhs.sz_vec;
        for (size_t i_idx = 0; i_idx < this->sz_vec; i_idx++) {
            pMem_vec[i_idx] = vec_rhs.pMem_vec[i_idx];
        }
        return *this;
    }

    TDynamicVector& operator=(TDynamicVector&& vec_rhs) noexcept
    {
        if (this == &vec_rhs) return *this;
        delete[] this->pMem_vec;
        this->sz_vec = vec_rhs.sz_vec;
        this->pMem_vec = vec_rhs.pMem_vec;
        vec_rhs.pMem_vec = nullptr;
        vec_rhs.sz_vec = 0;
        return *this;
    }

    size_t size() const noexcept { return sz_vec; }

    // индексация
    T& operator[](size_t ind_elem)
    {
        return pMem_vec[ind_elem];
    }

    const T& operator[](size_t ind_elem) const
    {
        return pMem_vec[ind_elem];
    }

    // индексация с контролем
    T& at(size_t ind_elem)
    {
        if (ind_elem >= this->sz_vec) throw "Invalid vector element index";
        return pMem_vec[ind_elem];
    }

    const T& at(size_t ind_elem) const
    {
        if (ind_elem >= this->sz_vec) throw "Invalid vector element index";
        return pMem_vec[ind_elem];
    }

    // сравнение
    bool operator==(const TDynamicVector& vec_rhs) const noexcept
    {
        if (this->sz_vec != vec_rhs.sz_vec) return false;
        for (size_t i_idx = 0; i_idx < this->sz_vec; i_idx++) {
            if (pMem_vec[i_idx] != vec_rhs.pMem_vec[i_idx]) return false;
        }
        return true;
    }

    bool operator!=(const TDynamicVector& vec_rhs) const noexcept
    {
        return !(*this == vec_rhs);
    }

    // скалярные операции
    TDynamicVector operator+(T val_scalar) const
    {
        TDynamicVector<T> res_vec(*this);
        for (size_t i_idx = 0; i_idx < res_vec.sz_vec; i_idx++) {
            res_vec.pMem_vec[i_idx] += val_scalar;
        }
        return res_vec;
    }

    TDynamicVector operator-(T val_scalar) const
    {
        TDynamicVector<T> res_vec(*this);
        for (size_t i_idx = 0; i_idx < res_vec.sz_vec; i_idx++) {
            res_vec.pMem_vec[i_idx] -= val_scalar;
        }
        return res_vec;
    }

    TDynamicVector operator*(T val_scalar) const
    {
        TDynamicVector<T> res_vec(*this);
        for (size_t i_idx = 0; i_idx < res_vec.sz_vec; i_idx++) {
            res_vec.pMem_vec[i_idx] *= val_scalar;
        }
        return res_vec;
    }

    // векторные операции
    TDynamicVector operator+(const TDynamicVector& vec_rhs) const
    {
        if (this->sz_vec != vec_rhs.sz_vec) throw "Addition of vectors of different lengths";
        TDynamicVector<T> res_vec(*this);
        for (size_t i_idx = 0; i_idx < res_vec.sz_vec; i_idx++) {
            res_vec.pMem_vec[i_idx] += vec_rhs.pMem_vec[i_idx];
        }
        return res_vec;
    }

    TDynamicVector operator-(const TDynamicVector& vec_rhs) const
    {
        if (this->sz_vec != vec_rhs.sz_vec) throw "Subtraction of vectors of different lengths";
        TDynamicVector<T> res_vec(*this);
        for (size_t i_idx = 0; i_idx < res_vec.sz_vec; i_idx++) {
            res_vec.pMem_vec[i_idx] -= vec_rhs.pMem_vec[i_idx];
        }
        return res_vec;
    }

    T operator*(const TDynamicVector& vec_rhs) const
    {
        if (this->sz_vec != vec_rhs.sz_vec) throw "The dot product for vectors of different lengths";
        T res_scalar{};
        for (size_t i_idx = 0; i_idx < this->sz_vec; i_idx++) {
            res_scalar += pMem_vec[i_idx] * vec_rhs.pMem_vec[i_idx];
        }
        return res_scalar;
    }

    friend void swap(TDynamicVector& vec_lhs, TDynamicVector& vec_rhs) noexcept
    {
        size_t tmp_sz = vec_lhs.sz_vec;
        vec_lhs.sz_vec = vec_rhs.sz_vec;
        vec_rhs.sz_vec = tmp_sz;

        T* tmp_mem = vec_lhs.pMem_vec;
        vec_lhs.pMem_vec = vec_rhs.pMem_vec;
        vec_rhs.pMem_vec = tmp_mem;
    }

    // ввод/вывод
    friend istream& operator>>(istream& istr_in, TDynamicVector& vec_out)
    {
        for (size_t i_idx = 0; i_idx < vec_out.sz_vec; i_idx++)
            istr_in >> vec_out.pMem_vec[i_idx]; // требуется оператор>> для типа T
        return istr_in;
    }

    friend ostream& operator<<(ostream& ostr_out, const TDynamicVector& vec_out)
    {
        for (size_t i_idx = 0; i_idx < vec_out.sz_vec; i_idx++)
            ostr_out << vec_out.pMem_vec[i_idx] << ' '; // требуется оператор<< для типа T
        return ostr_out;
    }
};

//==========================================================================================
// Динамическая матрица - 
// шаблонная матрица на динамической памяти
template<typename T>
class TDynamicMatrix : private TDynamicVector<TDynamicVector<T>>
{
    using TDynamicVector<TDynamicVector<T>>::pMem_vec;
    using TDynamicVector<TDynamicVector<T>>::sz_vec;

public:
    TDynamicMatrix(size_t size_arg = 1) : TDynamicVector<TDynamicVector<T>>(size_arg)
    {
        if (size_arg > MAX_MATRIX_SIZE) throw "The matrix size is too large";
        for (size_t i_row = 0; i_row < sz_vec; i_row++)
            pMem_vec[i_row] = TDynamicVector<T>(sz_vec - i_row);
    }

    using TDynamicVector<TDynamicVector<T>>::operator[];
    using TDynamicVector<TDynamicVector<T>>::size;

    // сравнение
    bool operator==(const TDynamicMatrix& mat_rhs) const noexcept
    {
        if (this->sz_vec != mat_rhs.sz_vec) return false;
        for (size_t i_row = 0; i_row < sz_vec; i_row++) {
            if (pMem_vec[i_row] != mat_rhs.pMem_vec[i_row]) return false;
        }
        return true;
    }

    bool operator!=(const TDynamicMatrix& mat_rhs) const noexcept
    {
        return !(*this == mat_rhs);
    }

    // матрично-скалярные операции
    TDynamicMatrix operator*(const T& val_scalar) const
    {
        TDynamicMatrix<T> res_mat(*this);
        for (size_t i_row = 0; i_row < sz_vec; i_row++) {
            res_mat.pMem_vec[i_row] = res_mat.pMem_vec[i_row] * val_scalar;
        }
        return res_mat;
    }

    // матрично-векторные операции
    TDynamicVector<T> operator*(const TDynamicVector<T>& vec_rhs) const
    {
        if (sz_vec != vec_rhs.size()) throw "Multiplying matrix by vector of different size";
        TDynamicVector<T> res_vec(sz_vec);
        for (size_t i_row = 0; i_row < sz_vec; i_row++) {
            T sum_elem{};
            for (size_t j_col = i_row; j_col < sz_vec; j_col++) {
                sum_elem += pMem_vec[i_row][j_col - i_row] * vec_rhs[j_col];
            }
            res_vec[i_row] = sum_elem;
        }
        return res_vec;
    }

    // матрично-матричные операции
    TDynamicMatrix operator+(const TDynamicMatrix& mat_rhs) const
    {
        if (sz_vec != mat_rhs.sz_vec) throw "Addition of matrices of different sizes";
        TDynamicMatrix<T> res_mat(*this);
        for (size_t i_row = 0; i_row < sz_vec; i_row++) {
            res_mat.pMem_vec[i_row] = res_mat.pMem_vec[i_row] + mat_rhs.pMem_vec[i_row];
        }
        return res_mat;
    }

    TDynamicMatrix operator-(const TDynamicMatrix& mat_rhs) const
    {
        if (sz_vec != mat_rhs.sz_vec) throw "Subtraction of matrices of different sizes";
        TDynamicMatrix<T> res_mat(*this);
        for (size_t i_row = 0; i_row < sz_vec; i_row++) {
            res_mat.pMem_vec[i_row] = res_mat.pMem_vec[i_row] - mat_rhs.pMem_vec[i_row];
        }
        return res_mat;
    }

    TDynamicMatrix operator*(const TDynamicMatrix& mat_rhs) const
    {
        if (sz_vec != mat_rhs.sz_vec) throw "Multiply of matrices of different sizes";
        TDynamicMatrix<T> res_mat(sz_vec);
        for (size_t i_row = 0; i_row < sz_vec; i_row++) {
            for (size_t j_col = i_row; j_col < sz_vec; j_col++) {
                T sum_elem{};
                for (size_t k_idx = i_row; k_idx <= j_col; k_idx++) {
                    sum_elem += pMem_vec[i_row][k_idx - i_row] * mat_rhs.pMem_vec[k_idx][j_col - k_idx];
                }
                res_mat[i_row][j_col - i_row] = sum_elem;
            }
        }
        return res_mat;
    }

    // ввод/вывод
    friend istream& operator>>(istream& istr_in, TDynamicMatrix& mat_out)
    {
        for (size_t i_row = 0; i_row < mat_out.sz_vec; i_row++)
            istr_in >> mat_out.pMem_vec[i_row];
        return istr_in;
    }

    friend ostream& operator<<(ostream& ostr_out, const TDynamicMatrix& mat_out)
    {
        for (size_t i_row = 0; i_row < mat_out.sz_vec; i_row++) {
            for (size_t j_col = 0; j_col < i_row; j_col++) {
                ostr_out << "0 ";
            }
            for (size_t j_col = 0; j_col < mat_out.pMem_vec[i_row].size(); j_col++) {
                ostr_out << mat_out.pMem_vec[i_row][j_col] << " ";
            }
            ostr_out << "\n";
        }
        return ostr_out;
    }

    T det() const noexcept
    {
        T res_det = pMem_vec[0][0];
        for (size_t i_row = 1; i_row < sz_vec; i_row++) {
            res_det *= pMem_vec[i_row][0];
        }
        return res_det;
    }

    T trace() const noexcept
    {
        T res_tr = pMem_vec[0][0];
        for (size_t i_row = 1; i_row < sz_vec; i_row++) {
            res_tr += pMem_vec[i_row][0];
        }
        return res_tr;
    }

    TDynamicVector<T> eigen_values() const
    {
        TDynamicVector<T> res_ev(sz_vec);
        for (size_t i_row = 0; i_row < sz_vec; i_row++) {
            res_ev[i_row] = pMem_vec[i_row][0];
        }
        return res_ev;
    }
};

#endif // TDynamicMatrix_H