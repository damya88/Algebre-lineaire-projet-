
#include "Matrix.h"

#include <cmath>
#include <algorithm>
#include <stdexcept>

using namespace std;

Matrix Matrix::inverse() const {

    if (!isSquare()) {
        throw invalid_argument(
            "Inverse requires a square matrix."
        );
    }

    int n = rows;

    // Build the augmented matrix [A | I]
    vector<vector<double>> augmented(
        n, vector<double>(2 * n, 0.0)
    );

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            augmented[i][j] = data[i][j];
        }

        augmented[i][i + n] = 1.0;
    }

    // Apply Gauss-Jordan elimination to transform
    // the left side into the identity matrix
    for (int i = 0; i < n; i++) {

        // Select the largest pivot to reduce numerical errors
        int pivot = i;

        for (int j = i + 1; j < n; j++) {
            if (fabs(augmented[j][i]) >
                fabs(augmented[pivot][i])) {
                pivot = j;
            }
        }

        // If no valid pivot exists, the matrix is not invertible
        if (fabs(augmented[pivot][i]) < 1e-9) {
            throw runtime_error("Matrix is singular.");
        }

        swap(augmented[pivot], augmented[i]);

        // Make the pivot equal to one
        double divisor = augmented[i][i];

        for (int j = 0; j < 2 * n; j++) {
            augmented[i][j] /= divisor;
        }

        // Eliminate the other elements in the pivot column
        for (int j = 0; j < n; j++) {

            if (j == i) {
                continue;
            }

            double factor = augmented[j][i];

            for (int k = 0; k < 2 * n; k++) {
                augmented[j][k] -=
                    factor * augmented[i][k];
            }
        }
    }

    // Extract the right side, which now contains A inverse.
    Matrix result(n, n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result.data[i][j] = augmented[i][j + n];
        }
    }

    return result;
}
