
#ifndef LINEARSYSTEM_H
#define LINEARSYSTEM_H

#include "Matrix.h"

class LinearSystem {
public:
    // Solves a square system represented by AX = B.
    static void solve(const Matrix& A, const Matrix& B);
};

#endif
