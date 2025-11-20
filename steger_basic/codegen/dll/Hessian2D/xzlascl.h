//
// File: xzlascl.h
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-16 09:43:01
//

#ifndef XZLASCL_H
#define XZLASCL_H

// Include Files
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
namespace coder {
namespace internal {
namespace reflapack {
void xzlascl(double cfrom, double cto, int m, array<double, 1U> &A);

void xzlascl(double cfrom, double cto, int m, int n, array<double, 2U> &A,
             int lda);

} // namespace reflapack
} // namespace internal
} // namespace coder

#endif
//
// File trailer for xzlascl.h
//
// [EOF]
//
