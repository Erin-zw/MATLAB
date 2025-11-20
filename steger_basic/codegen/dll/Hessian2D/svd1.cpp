//
// File: svd1.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-16 09:43:01
//

// Include Files
#include "svd1.h"
#include "rt_nonfinite.h"
#include "xzsvdc.h"
#include "coder_array.h"

// Function Definitions
//
// Arguments    : const array<double, 2U> &A
//                array<double, 2U> &U
//                array<double, 1U> &s
//                array<double, 2U> &V
// Return Type  : void
//
namespace coder {
namespace internal {
void b_svd(const array<double, 2U> &A, array<double, 2U> &U,
           array<double, 1U> &s, array<double, 2U> &V)
{
  array<double, 2U> b_A;
  if ((A.size(0) == 0) || (A.size(1) == 0)) {
    int i;
    int loop_ub;
    int m_tmp;
    m_tmp = A.size(1);
    i = A.size(0);
    U.set_size(A.size(0), A.size(0));
    loop_ub = A.size(0) * A.size(0);
    for (int i1{0}; i1 < loop_ub; i1++) {
      U[i1] = 0.0;
    }
    for (loop_ub = 0; loop_ub < i; loop_ub++) {
      U[loop_ub + U.size(0) * loop_ub] = 1.0;
    }
    V.set_size(A.size(1), A.size(1));
    loop_ub = A.size(1) * A.size(1);
    for (i = 0; i < loop_ub; i++) {
      V[i] = 0.0;
    }
    if (A.size(1) > 0) {
      for (loop_ub = 0; loop_ub < m_tmp; loop_ub++) {
        V[loop_ub + V.size(0) * loop_ub] = 1.0;
      }
    }
    s.set_size(0);
  } else {
    int loop_ub;
    b_A.set_size(A.size(0), A.size(1));
    loop_ub = A.size(0) * A.size(1) - 1;
    for (int i{0}; i <= loop_ub; i++) {
      b_A[i] = A[i];
    }
    reflapack::xzsvdc(b_A, U, s, V);
  }
}

} // namespace internal
} // namespace coder

//
// File trailer for svd1.cpp
//
// [EOF]
//
