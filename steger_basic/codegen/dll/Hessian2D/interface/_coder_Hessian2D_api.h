//
// File: _coder_Hessian2D_api.h
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-16 09:43:01
//

#ifndef _CODER_HESSIAN2D_API_H
#define _CODER_HESSIAN2D_API_H

// Include Files
#include "Hessian2D_spec.h"
#include "coder_array_mex.h"
#include "emlrt.h"
#include "mex.h"
#include "tmwtypes.h"
#include <algorithm>
#include <cstring>

// Variable Declarations
extern emlrtCTX emlrtRootTLSGlobal;
extern emlrtContext emlrtContextGlobal;

// Function Declarations
void Hessian2D(coder::array<real_T, 2U> *b_I, real_T Sigma,
               coder::array<real_T, 2U> *Dx, coder::array<real_T, 2U> *Dy,
               coder::array<real_T, 2U> *Dxx, coder::array<real_T, 2U> *Dxy,
               coder::array<real_T, 2U> *Dyy);

void Hessian2D_api(const mxArray *const prhs[2], int32_T nlhs,
                   const mxArray *plhs[5]);

void Hessian2D_atexit();

void Hessian2D_initialize();

void Hessian2D_terminate();

void Hessian2D_xil_shutdown();

void Hessian2D_xil_terminate();

#endif
//
// File trailer for _coder_Hessian2D_api.h
//
// [EOF]
//
