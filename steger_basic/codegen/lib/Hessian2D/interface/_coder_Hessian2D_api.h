//
// File: _coder_Hessian2D_api.h
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-15 16:57:54
//

#ifndef _CODER_HESSIAN2D_API_H
#define _CODER_HESSIAN2D_API_H

// Include Files
#include "emlrt.h"
#include "mex.h"
#include "tmwtypes.h"
#include <algorithm>
#include <cstring>

// Variable Declarations
extern emlrtCTX emlrtRootTLSGlobal;
extern emlrtContext emlrtContextGlobal;

// Function Declarations
void Hessian2D(real_T b_I[2], real_T Sigma, real_T Dx_data[],
               int32_T Dx_size[2], real_T Dy_data[], int32_T Dy_size[2],
               real_T Dxx_data[], int32_T Dxx_size[2], real_T Dxy_data[],
               int32_T Dxy_size[2], real_T Dyy_data[], int32_T Dyy_size[2]);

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
