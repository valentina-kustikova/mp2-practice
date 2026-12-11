// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
// Тестирование матриц

#include <iostream>
#include "tmatrix.h"
#include <locale>
#include <stdexcept>

using namespace std;

int main()
{
    cout << "TESTING VECTOR" << endl;

    TDynamicVector<int> v1(3);
    TDynamicVector<int> v2(3);

    for (size_t i = 0; i < 3; i++) {
        v1[i] = (i + 1);
        v2[i] = (i + 1) * 10;
    }

    cout << "Vector v1: " << v1 << endl;
    cout << "Vector v2: " << v2 << endl;

    cout << "v1 + 3 = " << v1 + 3 << endl;
    cout << "v1 - 3 = " << v1 - 3 << endl;

    cout << "v1 + v2 = " << (v1 + v2) << endl;
    cout << "v1 - v2 = " << v1 - v2 << endl;

    cout << "v1 * 4 = " << (v1 * 4) << endl;
    cout << "v1 * v2 = " << (v1 * v2) << endl;

    try {
        cout << "v1[5]: ";
        cout << v1[5] << endl;
    }
    catch (const std::out_of_range& e) {
        cout << "Error occurred: " << e.what() << endl;
    }

    cout << "\nTESTING MATRIX" << endl;

    TDynamicMatrix<int> tr1(3);
    TDynamicMatrix<int> tr2(3);

    int counter = 1;
    for (size_t i = 0; i < 3; i++) {
        for (size_t j = i; j < 3; j++) {
            tr1[i][j - i] = counter++;
            tr2[i][j - i] = 1;
        }
    };

    

    cout << "Matrix tr1:" << endl << tr1 << endl;
    cout << "Matrix tr2:" << endl << tr2 << endl;

        
    cout << "Matrix: tr1 + 4:" << endl << tr1 + 4 << endl;
    cout << "Matrix: tr1 - 4:" << endl << tr1 - 4 << endl;
    cout << "Matrix: tr1 * 10:" << endl << tr1 * 10 << endl;

    cout << "Matrix: tr1 * v1:" << endl << tr1 * v1 << endl;

    cout << "Matrix: tr1 + tr2:" << endl << tr1 + tr2 << endl;
    cout << "Matrix: tr1 - tr2:" << endl << tr1 - tr2 << endl;
    cout << "Matrix: tr1 * tr2:" << endl << tr1 * tr2 << endl;
 
    try {
        cout << "tr1[1][2]: ";
        cout << tr1.at(1).at(2) << endl;
    }
    catch (const std::out_of_range& e) {
        cout << "Error occurred: " << e.what() << endl;
    }
        
    return 0;
}
//---------------------------------------------------------------------------