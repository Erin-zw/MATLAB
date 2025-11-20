//
// File: xaxpy.h
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-16 09:43:01
//

#ifndef XAXPY_H
#define XAXPY_H

// Include Files
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
namespace coder {
namespace internal {
namespace blas {
void xaxpy(int n, double a, const array<double, 2U> &x, int ix0,
           array<double, 1U> &y, int iy0);

void xaxpy(int n, double a, const array<double, 1U> &x, int ix0,
           array<double, 2U> &y, int iy0);

void xaxpy(int n, double a, int ix0, array<double, 2U> &y, int iy0);

} // namespace blas
} // namespace internal
} // namespace coder

#endif
//
// File trailer for xaxpy.h
//
// [EOF]
//
