#include <iostream>
#include <cmath> 
#include "Utilities.h"
#pragma once

class Matrix{
    public:
        int* arr;
        int m;
        int n;
        Matrix();
        Matrix(int n, int m, int initialValue);
        Matrix(const Matrix& matrix);
        ~Matrix();
        Matrix operator=(const Matrix& matrix);
        Matrix operator+(const Matrix& matrix1) const;
        bool operator==(const Matrix& matrix) const;
        bool operator!=(const Matrix& matrix) const;
        Matrix operator-(const Matrix& matrix) const;
        Matrix operator*(int num) const;
        Matrix& operator+=(const Matrix& matrix);
        Matrix& operator-=(const Matrix& matrix);
        Matrix operator*(const Matrix& matrix) const;
        Matrix& operator*=(int j);
        Matrix& operator*=(const Matrix& matrix);
        Matrix rotateClockwise() const;
        Matrix rotateCounterClockwise() const;
        Matrix transpose();
        int& operator()(int i, int j);
        int operator()(int i, int j) const;
        //const void operator<<() const;
        int CalcFrobeniusNorm() const;
        int CalcDet() const;

};
std::ostream& operator<<(std::ostream& os, const Matrix& matrix);
Matrix operator*(int num, const Matrix& matrix);

