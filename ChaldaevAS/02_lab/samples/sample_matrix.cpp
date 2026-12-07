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
  TDynamicMatrix<int> a(5), b(5), c(5);
  int i, j;

  setlocale(LC_ALL, "Russian");
  cout << "Тестирование класса работы с матрицами"
    << endl;
  for (i = 0; i < 5; i++)
    for (j = i; j < 5; j++ )
    {
      a[i][j - i] =  i * 10 + j;
      b[i][j - i] = (i * 10 + j) * 100;
    }
  c = a + b;
  cout << "Matrix a = " << endl << a << endl;
  cout << "Matrix b = " << endl << b << endl;
  cout << "Matrix c = a + b" << endl << c << endl;

  cout << "-----------[matrix x matrix]---------------------" << endl;

  TDynamicMatrix<int> m1(2);
  TDynamicMatrix<int> m2(2);

  m1[0][0] = 1;
  m1[0][1] = 2;
  m1[1][0] = 3;

  m2[0][0] = 2;
  m2[0][1] = 3;
  m2[1][0] = 4;

  TDynamicMatrix<int> result = m1 * m2;


  cout << "Matrix a = " << endl << m1 << endl;
  cout << "Matrix b = " << endl << m2 << endl;
  cout << "Matrix c = a * b" << endl << result << endl;

  cout << "---------------[matrix x scalar]-----------------" << endl;


  TDynamicMatrix<int> m3(2);

  m3[0][0] = 1;
  m3[0][1] = 2;
  m3[1][0] = 3;

  int s = 3;

  TDynamicMatrix<int> result2 = m3 * s;
  cout << "Matrix m = " << endl << m3 << endl;
  cout << "scalar s = " << endl << m3 << endl;
  cout << "Matrix c = m * s" << endl << result << endl;


  cout << "---------------[matrix x vector]-----------------" << endl;

  TDynamicMatrix<int> m4(2);
  TDynamicVector<int> v(2);

  m4[0][0] = 1;
  m4[0][1] = 2;
  m4[1][0] = 3;

  v[0] = 2;
  v[1] = 3;

  TDynamicVector<int> result3 = m4 * v;


  cout << "Matrix m4 = " << endl << m4 << endl;
  cout << "vector v = " << endl << v << endl;
  cout << "Vector r = m4 * s" << endl << result3 << endl;



}
//---------------------------------------------------------------------------


