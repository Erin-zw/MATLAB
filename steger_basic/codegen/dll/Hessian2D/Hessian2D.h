//
// File: Hessian2D.h
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-16 09:43:01
//

#ifndef HESSIAN2D_H
#define HESSIAN2D_H

// Include Files
#include "Hessian2D_spec.h"
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
HESSIAN2D_DLL_EXPORT extern void
Hessian2D(const coder::array<double, 2U> &b_I, double Sigma,
          coder::array<double, 2U> &Dx, coder::array<double, 2U> &Dy,
          coder::array<double, 2U> &Dxx, coder::array<double, 2U> &Dxy,
          coder::array<double, 2U> &Dyy);

#endif
//
// File trailer for Hessian2D.h
//
// [EOF]
//
