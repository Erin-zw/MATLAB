//
// File: mldivide.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2025-08-13 15:26:07
//

// Include Files
#include "mldivide.h"
#include "rt_nonfinite.h"
#include <algorithm>
#include <cmath>

// Function Definitions
//
// Arguments    : const double A[9]
//                const double B[24]
//                double Y[24]
// Return Type  : void
//
namespace coder {
void mldivide(const double A[9], const double B[24], double Y[24])
{
  double b_A[9];
  double a21;
  double maxval;
  int r1;
  int r2;
  int r3;
  int rtemp;
  std::copy(&A[0], &A[9], &b_A[0]);
  r1 = 0;
  r2 = 1;
  r3 = 2;
  maxval = std::abs(A[0]);
  a21 = std::abs(A[1]);
  if (a21 > maxval) {
    maxval = a21;
    r1 = 1;
    r2 = 0;
  }
  if (std::abs(A[2]) > maxval) {
    r1 = 2;
    r2 = 1;
    r3 = 0;
  }
  b_A[r2] = A[r2] / A[r1];
  b_A[r3] /= b_A[r1];
  b_A[r2 + 3] -= b_A[r2] * b_A[r1 + 3];
  b_A[r3 + 3] -= b_A[r3] * b_A[r1 + 3];
  b_A[r2 + 6] -= b_A[r2] * b_A[r1 + 6];
  b_A[r3 + 6] -= b_A[r3] * b_A[r1 + 6];
  if (std::abs(b_A[r3 + 3]) > std::abs(b_A[r2 + 3])) {
    rtemp = r2;
    r2 = r3;
    r3 = rtemp;
  }
  b_A[r3 + 3] /= b_A[r2 + 3];
  b_A[r3 + 6] -= b_A[r3 + 3] * b_A[r2 + 6];
  for (rtemp = 0; rtemp < 8; rtemp++) {
    double d;
    maxval = B[r1 + 3 * rtemp];
    a21 = B[r2 + 3 * rtemp] - maxval * b_A[r2];
    d = ((B[r3 + 3 * rtemp] - maxval * b_A[r3]) - a21 * b_A[r3 + 3]) /
        b_A[r3 + 6];
    Y[3 * rtemp + 2] = d;
    maxval -= d * b_A[r1 + 6];
    a21 -= d * b_A[r2 + 6];
    a21 /= b_A[r2 + 3];
    Y[3 * rtemp + 1] = a21;
    maxval -= a21 * b_A[r1 + 3];
    maxval /= b_A[r1];
    Y[3 * rtemp] = maxval;
  }
}

} // namespace coder

//
// File trailer for mldivide.cpp
//
// [EOF]
//
