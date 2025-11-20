//
// File: svd.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-16 09:43:01
//

// Include Files
#include "svd.h"
#include "rt_nonfinite.h"
#include "svd1.h"
#include "coder_array.h"
#include <cmath>

// Function Definitions
//
// Arguments    : const array<double, 2U> &A
//                array<double, 2U> &U
//                array<double, 2U> &S
//                array<double, 2U> &V
// Return Type  : void
//
namespace coder {
void svd(const array<double, 2U> &A, array<double, 2U> &U, array<double, 2U> &S,
         array<double, 2U> &V)
{
  array<double, 2U> U1;
  array<double, 2U> V1;
  array<double, 2U> r;
  array<double, 1U> s;
  int i;
  int nx;
  boolean_T p;
  nx = A.size(0) * A.size(1);
  p = true;
  for (int k{0}; k < nx; k++) {
    if ((!p) || (std::isinf(A[k]) || std::isnan(A[k]))) {
      p = false;
    }
  }
  if (p) {
    internal::b_svd(A, U, s, V);
  } else {
    r.set_size(A.size(0), A.size(1));
    nx = A.size(0) * A.size(1);
    for (i = 0; i < nx; i++) {
      r[i] = 0.0;
    }
    internal::b_svd(r, U1, s, V1);
    U.set_size(U1.size(0), U1.size(1));
    nx = U1.size(0) * U1.size(1);
    for (i = 0; i < nx; i++) {
      U[i] = rtNaN;
    }
    nx = s.size(0);
    s.set_size(nx);
    for (i = 0; i < nx; i++) {
      s[i] = rtNaN;
    }
    V.set_size(V1.size(0), V1.size(1));
    nx = V1.size(0) * V1.size(1);
    for (i = 0; i < nx; i++) {
      V[i] = rtNaN;
    }
  }
  S.set_size(U.size(1), V.size(1));
  nx = U.size(1) * V.size(1);
  for (i = 0; i < nx; i++) {
    S[i] = 0.0;
  }
  i = s.size(0) - 1;
  for (int k{0}; k <= i; k++) {
    S[k + S.size(0) * k] = s[k];
  }
}

} // namespace coder

//
// File trailer for svd.cpp
//
// [EOF]
//
