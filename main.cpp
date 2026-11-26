
#include <iostream>
#include <stdexcept>

#include "Matrix.h"
#include "LinearSystem.h"

using namespace std;

// Creates a matrix by asking the user for its dimensions and elements

Matrix createMatrix() {

    int r, c;

    cout << "Number of rows: ";
    cin >> r;

    cout << "Number of columns: ";
    cin >> c;

    Matrix M(r, c);

    M.input();

    return M;
}

void matrixOperations() {

    cout << "\n1. Addition\n";
    cout << "2. Subtraction\n";
    cout << "3. Scalar multiplication\n";
    cout << "4. Matrix multiplication\n";
    cout << "5. Transpose\n";

    int choice;
    cout << "Choose: ";
    cin >> choice;

    Matrix A = createMatrix();

    if (choice == 1 || choice == 2 || choice == 4) {

        cout << "Enter second matrix:\n";
        Matrix B = createMatrix();

        Matrix result(1, 1);

        if (choice == 1)
            result = A.add(B);

        else if (choice == 2)
            result = A.subtract(B);

        else
            result = A.multiply(B);

        cout << "\nResult:\n";
        result.display();
    }

    else if (choice == 3) {

        double scalar;

        cout << "Enter scalar: ";
        cin >> scalar;

        Matrix result = A.scalarMultiply(scalar);

        result.display();
    }

    else if (choice == 5) {

        Matrix result = A.transpose();

        result.display();
    }

    else {
        cout << "Invalid choice.\n";
    }
}

void determinantOperation() {

    Matrix A = createMatrix();

    cout << "Determinant = "
         << A.determinant() << endl;
}

void inverseOperation() {

    Matrix A = createMatrix();

    Matrix result = A.inverse();

    cout << "Inverse:\n";
    result.display();
}

void solveSystemOperation() {

    cout << "Enter coefficient matrix A:\n";
    Matrix A = createMatrix();

    cout << "Enter constant matrix B (one column):\n";
    Matrix B = createMatrix();

    LinearSystem::solve(A, B);
}

void matrixAnalysis() {

    Matrix A = createMatrix();

    cout << "\nSquare: "
         << (A.isSquare() ? "Yes" : "No");

    cout << "\nSymmetric: "
         << (A.isSymmetric() ? "Yes" : "No");

    cout << "\nIdentity: "
         << (A.isIdentity() ? "Yes" : "No");

    if (A.isSquare()) {
        cout << "\nInvertible: "
             << (abs(A.determinant()) > 1e-9 ? "Yes" : "No");
    }

    cout << endl;
}

int main() {

    int choice;

    do {

        cout << "\n";
        cout << "====================================\n";
        cout << "       LINEAR ALGEBRA TOOLKIT       \n";
        cout << "====================================\n";

        cout << "1. Matrix Operations\n";
        cout << "2. Determinant Calculator\n";
        cout << "3. Matrix Inverse\n";
        cout << "4. Solve Linear Systems\n";
        cout << "5. Matrix Analysis\n";
        cout << "6. Exit\n";

        cout << "\nChoose an option: ";
        cin >> choice;

        try {

            switch (choice) {

                case 1:
                    matrixOperations();
                    break;

                case 2:
                    determinantOperation();
                    break;

                case 3:
                    inverseOperation();
                    break;

                case 4:
                    solveSystemOperation();
                    break;

                case 5:
                    matrixAnalysis();
                    break;

                case 6:
                    cout << "Thank you for using the toolkit!\n";
                    break;

                default:
                    cout << "Invalid option.\n";
            }

        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (choice != 6);

    return 0;
}
