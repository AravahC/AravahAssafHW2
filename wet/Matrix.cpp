#include <iostream>
#include <cmath> 
#include "Matrix.h"
//n is height, m is width


Matrix::Matrix(){
    this->n = 1;
    this->m = 1;
    this->arr = new int[1];
   for(int i = 0; i < n*m; i++){
        arr[i] = 0;
    }
}

Matrix::Matrix(int n, int m, int initialValue){
    this->n = n;
    this->m = m;
    this->arr = new int[m*n];
    for(int i = 0; i < m*n; i++){
        this->arr[i] = initialValue;
    }
}

Matrix::Matrix(const Matrix& matrix){
    this->n = matrix.n;
    this->m = matrix.m;
    this->arr = new int[this->n * this->m];
    for(int i = 0; i < this->n*this->m; i++){
        this->arr[i] = matrix.arr[i];
    }
}
Matrix::~Matrix(){
    delete[] arr;
}
Matrix Matrix::operator=(const Matrix& matrix){
    if (this == &matrix){
        return *this;
    }
    delete[] this->arr;
    this->arr = new int[matrix.n*matrix.m];
    for(int i = 0; i < matrix.n*matrix.m; i++){
        this->arr[i] = matrix.arr[i];
    }
    this->n = matrix.n;
    this->m = matrix.m;
    return *this;
}
Matrix Matrix::operator+(const Matrix& matrix1) const{
    if(matrix1.n != this->n || matrix1.m !=this->m){
        exitWithError(MatamErrorType::UnmatchedSizes);
    }
    Matrix matrixNew = *this;
    for(int i = 0; i < this->m*this->n; i++){
        matrixNew.arr[i] += matrix1.arr[i];
    }
    return matrixNew;
}
bool Matrix::operator==(const Matrix& matrix) const{
    if(matrix.n != this->n || matrix.m != this->m){
        return false;
    }
    for(int i = 0; i < this->m*this->n; i++){
        if(matrix.arr[i] != this->arr[i]){
            return false;
        }
    }
    return true;
}
bool Matrix::operator!=(const Matrix& matrix) const{
    return !(matrix==*this);
}
Matrix Matrix::operator-(const Matrix& matrix) const{
    if(matrix.n != this->n || matrix.m !=this->m){
        exitWithError(MatamErrorType::UnmatchedSizes);

    }
    Matrix matrixNew = *this;
    for(int i = 0; i < this->m*this->n; i++){
        matrixNew.arr[i] -= matrix.arr[i];
    }
    return matrixNew;
}
Matrix Matrix::operator*(int num) const{
    Matrix matrixNew = *this;    
    for(int i = 0; i < this->m*this->n; i++){
        matrixNew.arr[i] *= num;
    }
    return matrixNew;
}
Matrix& Matrix::operator+=(const Matrix& matrix){
    if(matrix.m != this->m || this->n!=matrix.n){
        exitWithError(MatamErrorType::UnmatchedSizes);

    }
    for(int i = 0; i < this->m*this->n; i++){
        this->arr[i] += matrix.arr[i];
    }
    return *this;
}
Matrix& Matrix::operator-=(const Matrix& matrix){
    if(matrix.m != this->m || this->n!=matrix.n){
        exitWithError(MatamErrorType::UnmatchedSizes);

    }
    for(int i = 0; i < this->m*this->n; i++){
        this->arr[i] -= matrix.arr[i];
    }
    return *this;
}
Matrix Matrix::operator*(const Matrix& matrix) const{
    if(this->m != matrix.n){
        exitWithError(MatamErrorType::UnmatchedSizes);

    }
    Matrix newMatrix(this->n, matrix.m, 0);
    for(int k = 0; k <this->n; k++){
        for(int w = 0; w < matrix.m; w++){
            int sum  = 0;
            for(int i = 0; i < this->m; i++){
                sum += (*this)(k, i) * matrix(i, w);
            }
            newMatrix(k,w) = sum;
    }
    }
    return newMatrix;
}
Matrix& Matrix::operator*=(int j){
    for(int i = 0; i < this->m*this->n; i++){
        this->arr[i] *= j;
    }
    return *this;
}
void switch_coords(int origin_i, int origin_j, int new_i, int new_j, Matrix& matrix){
    int temp = matrix(origin_i,origin_j);
    matrix(origin_i,origin_j) = matrix(new_i, new_j);
    matrix(new_i, new_j) = temp;
}
Matrix& Matrix::operator*=(const Matrix& matrix)
{
    *this = *this*matrix;
    return *this;
}

Matrix Matrix::transpose(){
    Matrix newMatrix = *this;
    for(int i = 0; i< this->m; i++){
        for(int j = 0; j < this->n; j++){
            newMatrix.arr[i*newMatrix.n+j] = this->arr[j*this->n+i];
        }
    }
    return newMatrix;
}

Matrix Matrix::rotateClockwise() const{
    Matrix newMatrix =  *this;
    newMatrix = newMatrix.transpose();
   // newMatrix.transpose();
    for(int i = 0; i < newMatrix.n; i++){
        for(int j = 0; j < newMatrix.m/2; j++){
            switch_coords(i,j, i, newMatrix.m - 1 - j, newMatrix);
        }
    }
    return newMatrix;
}



Matrix Matrix::rotateCounterClockwise() const{
    Matrix newMatrix =  *this;
    newMatrix = newMatrix.transpose();
    for(int i = 0; i < newMatrix.n/2; i++){
        for(int j = 0; j < newMatrix.m; j++){
            switch_coords(i, j, newMatrix.n - 1 - i, j, newMatrix);
        }
    }
    return newMatrix;
}

int& Matrix::operator()(int i, int j){
    return arr[i*this->n + j];
}
int Matrix::operator()(int i, int j) const{
    return arr[i*this->n + j];
}

int Matrix::CalcFrobeniusNorm() const{
    int sum = 0;
    for(int i = 0; i < this->m; i++){
        for(int j = 0; j < this->n; j++){
            int w = (*this)(i,j);
            sum+= abs(w)*abs(w);
        }
    }
    return sqrt(sum);
}
int Matrix::CalcDet() const{
    //DO NOT HAVE TO WRITE BUT WOULD BE REALLY FUN TO
    return 0;
}

std::ostream& operator<<(std::ostream& os, const Matrix& matrix){
    for(int i = 0; i < matrix.n; i++){
        for(int j = 0; j < matrix.m; j++){
            os << "|" << matrix(i,j);
        }
        os << "|" << std::endl;
    }
    return os;
}
Matrix operator*(int num, const Matrix& matrix){
    return matrix*num;
}

