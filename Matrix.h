
#ifndef MATRIX_H
#define MATRIX_H

#include <vector>
using namespace std;

class Matrix {
private:
    int rows;
    int cols;
    vector<vector<double>> data;

public:
    //create a matrix with the given dimensions 
    Matrix(int r, int c);

    //methods to return the matrix dimensions
    int getRows() const;
    int getCols() const;

    //methods to access individual matrix elements 
    double getValue(int i, int j) const;
    void setValue(int i, int j, double value);

    void input();
    void display() const;

    Matrix add(const Matrix& other) const;
    Matrix subtract(const Matrix& other) const;
    Matrix scalarMultiply(double scalar) const;
    Matrix multiply(const Matrix& other) const;
    Matrix transpose() const;

    bool isSquare() const;
    bool isSymmetric() const;
    bool isIdentity() const;

    double determinant() const;
    Matrix inverse() const;
};

#endif
