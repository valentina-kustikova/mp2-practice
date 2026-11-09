// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
// Тестирование матриц

#include <iostream>
#include "tmatrix.h"
//---------------------------------------------------------------------------

int main()
{
    setlocale(LC_ALL, "Russian");

    TDynamicMatrix<int> mat_a(5), mat_b(5), mat_c(5), mat_d(5), mat_e(5), mat_t(5);
    int i_row, j_col;

    cout << "Тестирование класса работы с матрицами " << endl;

    for (i_row = 0; i_row < 5; i_row++)
        for (j_col = i_row; j_col < 5; j_col++) {
            mat_a[i_row][j_col - i_row] = i_row * 10 + j_col;
            mat_d[i_row][j_col - i_row] = (i_row * 10 + j_col) * 10;
            mat_b[i_row][j_col - i_row] = (i_row * 10 + j_col) * 100;
        }

    mat_c = mat_a + mat_b;
    mat_e = mat_b - mat_d;
    mat_t = mat_a * mat_b;

    cout << "Matrix a = " << endl << mat_a << endl;
    cout << "Matrix d = " << endl << mat_d << endl;
    cout << "Matrix b = " << endl << mat_b << endl;
    cout << "Matrix c = a + b" << endl << mat_c << endl;
    cout << "Matrix e = b - d" << endl << mat_e << endl;
    cout << "Matrix t = a * b" << endl << mat_t << endl;

    bool flag_eq = (mat_a == mat_b);
    cout << "a == b? --> " << boolalpha << flag_eq << endl << endl;

    TDynamicMatrix<int> mat_p(3);
    TDynamicVector<int> vec_v(3), vec_res(3);

    for (i_row = 0; i_row < 3; i_row++) {
        vec_v[i_row] = i_row + 1;
        for (j_col = i_row; j_col < 3; j_col++) {
            mat_p[i_row][j_col - i_row] = (i_row + 1) * 5 + j_col;
        }
    }

    vec_res = mat_p * vec_v;

    cout << "Matrix p = " << endl << mat_p;
    cout << "Vector v = " << vec_v << endl;
    cout << "Vector res = p * v = " << vec_res << endl;

    return 0;
}
//---------------------------------------------------------------------------