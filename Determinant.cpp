
#include "Matrix.h"
#include <cmath>
#include <algorithm>
#include <stdexcept>

using namespace std;

double Matrix::determinant() const {
    if (!isSquare()) {
        throw invalid_argument(
            "Determinant requires a square matrix."
        );
    }
    // Work on a copy so the original matrix remains unchanged
    vector<vector<double>> temp = data;

    double det = 1.0;
    int n = rows;
    // Convert the matrix into upper triangular form
    for (int i = 0; i < n; i++) {
         // Find the largest available pivot in the current column
        int pivot = i;

        for (int j = i + 1; j < n; j++) {
            if (fabs(temp[j][i]) > fabs(temp[pivot][i])) {
                pivot = j;
            }
        }
         // A zero pivot means the matrix is singular
        if (fabs(temp[pivot][i]) < 1e-9) {
            return 0.0;
        }
        // Swapping two rows changes the sign of the determinant
        if (pivot != i) {
            swap(temp[pivot], temp[i]);
            det *= -1;
        }
        // The diagonal elements of the triangular matrix
        // determine the determinant
        det *= temp[i][i];

         // Eliminate the elements below the current pivot
        for (int j = i + 1; j < n; j++) {

            double factor = temp[j][i] / temp[i][i];

            for (int k = i; k < n; k++) {
                temp[j][k] -= factor * temp[i][k];
            }
        }
    }

    return det;
}
