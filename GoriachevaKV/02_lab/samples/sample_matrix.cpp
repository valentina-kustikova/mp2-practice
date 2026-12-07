// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
// Тестирование матриц

#include <iostream>
#include "tmatrix.h"
//---------------------------------------------------------------------------

void main()
{
  TDynamicMatrix<int> a(5), b(5), c(5), d(5);
  int i, j;
  int arr[] = { 1, 2, 3, 4, 5 };
  TDynamicVector<int> e(arr, 5), f(5);

  setlocale(LC_ALL, "Russian");
  cout << "Тестирование класса работы с матрицами"
    << endl;
  for (i = 0; i < 5; i++)
    for (j = 0; j < 5 - i; j++ )
    {
      a[i][j] =  i * 10 + j;
      b[i][j] = (i * 10 + j) * 100;
    }
  c = a + b;
  
  cout << "Matrix a = " << endl << a << endl;
  cout << "Matrix b = " << endl << b << endl;
  cout << "Vector e = " << endl << e << endl << endl;
  cout << "Matrix c = a + b" << endl << c << endl;

  d = a * b;
  cout << "Matrix d = a * b" << endl << d << endl;
  f = a * e;
  cout << "Vector f = a * e" << endl << f << endl;
}
//---------------------------------------------------------------------------
