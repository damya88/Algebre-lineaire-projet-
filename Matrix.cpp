
#include "Matrix.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <cmath>

using namespace std;

Matrix::Matrix(int r, int c) {
    //handle invalid inputs 
    if (r <= 0 || c <= 0) {
        throw invalid_argument("Invalid matrix dimensions.");
    }

    rows = r;
    cols = c;

    data.resize(rows, vector<double>(cols, 0.0));
}

int Matrix::getRows() const {
    return rows;
}

int Matrix::getCols() const {
    return cols;
}

double Matrix::getValue(int i, int j) const {
    return data[i][j];
}

void Matrix::setValue(int i, int j, double value) {
    data[i][j] = value;
}

//read matrix elements row by row 
void Matrix::input() {
    cout << "Enter matrix elements:\n";

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> data[i][j];
        }
    }
}

void Matrix::display() const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            //display elements with a fixed precision for better readability
            cout << setw(10) << fixed
                 << setprecision(3) << data[i][j];
        }
        cout << endl;
    }
}

Matrix Matrix::add(const Matrix& other) const {
    //check that the matrix dimensions are equal
    if (rows != other.rows || cols != other.cols) {
        throw invalid_argument("Matrix dimensions must match.");
    }

    Matrix result(rows, cols);
// perform matrix addition
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.data[i][j] =
                data[i][j] + other.data[i][j];
        }
    }

    return result;
}

Matrix Matrix::subtract(const Matrix& other) const {
    //check that the matrix dimensions are equal
    if (rows != other.rows || cols != other.cols) {
        throw invalid_argument("Matrix dimensions must match.");
    }

    Matrix result(rows, cols);
// perform matrix subtraction
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.data[i][j] =
                data[i][j] - other.data[i][j];
        }
    }

    return result;
}

Matrix Matrix::scalarMultiply(double scalar) const {
    Matrix result(rows, cols);
    //multiply each element by the scalar 
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.data[i][j] = data[i][j] * scalar;
        }
    }

    return result;
}

Matrix Matrix::multiply(const Matrix& other) const {
    if (cols != other.rows) {
        throw invalid_argument(
            "Columns of A must equal rows of B."
        );
    }

    Matrix result(rows, other.cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < other.cols; j++) {
            for (int k = 0; k < cols; k++) {
                result.data[i][j] +=
                    data[i][k] * other.data[k][j];
            }
        }
    }

    return result;
}

Matrix Matrix::transpose() const {
    Matrix result(cols, rows);
    //exchange rows and columns to obtain the transpose 
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result.data[j][i] = data[i][j];
        }
    }

    return result;
}

bool Matrix::isSquare() const {
    return rows == cols;
}

bool Matrix::isSymmetric() const {
    // we cannot talk about symmetry if a matrix is not a square matrix 
    if (!isSquare()) {
        return false;
    }
    // A matrix is symmetric when it equals its transpose
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (fabs(data[i][j] - data[j][i]) > 1e-9) {
                return false;
            }
        }
    }

    return true;
}
// Check whether diagonal elements are one and all other elements are zero
bool Matrix::isIdentity() const {
    // we cannot talk about symmetry if a matrix is not a square matrix 
    if (!isSquare()) {
        return false;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (fabs(data[i][j] - (i == j ? 1.0 : 0.0)) > 1e-9) {
                return false;
            }
        }
    }

    return true;
}
