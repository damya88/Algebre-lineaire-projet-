
#include "LinearSystem.h"

#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

void LinearSystem::solve(const Matrix& A, const Matrix& B) {

    int n = A.getRows();

    if (A.getRows() != A.getCols() ||
        B.getRows() != n || B.getCols() != 1) {
        cout << "Invalid system dimensions.\n";
        return;
    }

    // Combine the coefficient matrix and constants into [A | B].
    vector<vector<double>> aug(
        n, vector<double>(n + 1)
    );

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            aug[i][j] = A.getValue(i, j);
        }

        aug[i][n] = B.getValue(i, 0);
    }

    int pivotRow = 0;
    vector<int> pivotColumns;

    // Reduce the augmented matrix using Gauss-Jordan elimination.
    for (int col = 0; col < n && pivotRow < n; col++) {

        // Find a suitable pivot in the current column.
        int pivot = pivotRow;

        for (int i = pivotRow + 1; i < n; i++) {
            if (fabs(aug[i][col]) > fabs(aug[pivot][col])) {
                pivot = i;
            }
        }

        // Skip columns without a valid pivot.
        if (fabs(aug[pivot][col]) < 1e-9) {
            continue;
        }

        swap(aug[pivot], aug[pivotRow]);

        // Normalize the pivot row.
        double divisor = aug[pivotRow][col];

        for (int j = 0; j <= n; j++) {
            aug[pivotRow][j] /= divisor;
        }

        // Eliminate the current variable from all other rows.
        for (int i = 0; i < n; i++) {

            if (i == pivotRow) {
                continue;
            }

            double factor = aug[i][col];

            for (int j = 0; j <= n; j++) {
                aug[i][j] -= factor * aug[pivotRow][j];
            }
        }

        pivotColumns.push_back(col);
        pivotRow++;
    }

    // Check for a row of the form [0 0 ... 0 | nonzero].
    // Such a row indicates an inconsistent system.
    for (int i = 0; i < n; i++) {

        bool allZero = true;

        for (int j = 0; j < n; j++) {
            if (fabs(aug[i][j]) > 1e-9) {
                allZero = false;
                break;
            }
        }

        if (allZero && fabs(aug[i][n]) > 1e-9) {
            cout << "The system has no solution.\n";
            return;
        }
    }

    // Fewer pivots than variables means at least one free variable.
    if (pivotRow < n) {
        cout << "The system has infinitely many solutions.\n";
        return;
    }

    cout << "Unique solution:\n";

    vector<double> solution(n, 0.0);

    // Match each pivot variable with its corresponding constant.
    for (int i = 0; i < n; i++) {
        solution[pivotColumns[i]] = aug[i][n];
    }

    for (int i = 0; i < n; i++) {
        cout << "x" << i + 1 << " = "
             << solution[i] << endl;
    }
}
