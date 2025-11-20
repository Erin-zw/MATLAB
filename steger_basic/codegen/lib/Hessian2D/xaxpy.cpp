//
// File: xaxpy.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-15 16:57:54
//

// Include Files
#include "xaxpy.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include <emmintrin.h>

// Function Definitions
//
// Arguments    : int n
//                double a
//                const array<double, 2U> &x
//                int ix0
//                array<double, 1U> &y
//                int iy0
// Return Type  : void
//
namespace coder {
namespace internal {
namespace blas {
void xaxpy(int n, double a, const array<double, 2U> &x, int ix0,
           array<double, 1U> &y, int iy0)
{
  if ((n >= 1) && (!(a == 0.0))) {
    int i;
    int i1;
    int scalarLB;
    int vectorUB;
    i = n - 1;
    scalarLB = (n / 2) << 1;
    vectorUB = scalarLB - 2;
    for (int k{0}; k <= vectorUB; k += 2) {
      __m128d r;
      i1 = (iy0 + k) - 1;
      r = _mm_loadu_pd(&y[i1]);
      _mm_storeu_pd(&y[i1],
                    _mm_add_pd(r, _mm_mul_pd(_mm_set1_pd(a),
                                             _mm_loadu_pd(&x[(ix0 + k) - 1]))));
    }
    for (int k{scalarLB}; k <= i; k++) {
      i1 = (iy0 + k) - 1;
      y[i1] = y[i1] + a * x[(ix0 + k) - 1];
    }
  }
}

//
// Arguments    : int n
//                double a
//                const array<double, 1U> &x
//                int ix0
//                array<double, 2U> &y
//                int iy0
// Return Type  : void
//
void xaxpy(int n, double a, const array<double, 1U> &x, int ix0,
           array<double, 2U> &y, int iy0)
{
  if ((n >= 1) && (!(a == 0.0))) {
    int i;
    int i1;
    int scalarLB;
    int vectorUB;
    i = n - 1;
    scalarLB = (n / 2) << 1;
    vectorUB = scalarLB - 2;
    for (int k{0}; k <= vectorUB; k += 2) {
      __m128d r;
      i1 = (iy0 + k) - 1;
      r = _mm_loadu_pd(&y[i1]);
      _mm_storeu_pd(&y[i1],
                    _mm_add_pd(r, _mm_mul_pd(_mm_set1_pd(a),
                                             _mm_loadu_pd(&x[(ix0 + k) - 1]))));
    }
    for (int k{scalarLB}; k <= i; k++) {
      i1 = (iy0 + k) - 1;
      y[i1] = y[i1] + a * x[(ix0 + k) - 1];
    }
  }
}

//
// Arguments    : int n
//                double a
//                int ix0
//                array<double, 2U> &y
//                int iy0
// Return Type  : void
//
void xaxpy(int n, double a, int ix0, array<double, 2U> &y, int iy0)
{
  if ((n >= 1) && (!(a == 0.0))) {
    int i;
    i = n - 1;
    for (int k{0}; k <= i; k++) {
      int i1;
      i1 = (iy0 + k) - 1;
      y[i1] = y[i1] + a * y[(ix0 + k) - 1];
    }
  }
}

} // namespace blas
} // namespace internal
} // namespace coder

//
// File trailer for xaxpy.cpp
//
// [EOF]
//
