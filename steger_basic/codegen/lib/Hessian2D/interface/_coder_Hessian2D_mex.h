//
// File: _coder_Hessian2D_mex.h
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-15 16:57:54
//

#ifndef _CODER_HESSIAN2D_MEX_H
#define _CODER_HESSIAN2D_MEX_H

// Include Files
#include "emlrt.h"
#include "mex.h"
#include "tmwtypes.h"

// Function Declarations
MEXFUNCTION_LINKAGE void mexFunction(int32_T nlhs, mxArray *plhs[],
                                     int32_T nrhs, const mxArray *prhs[]);

emlrtCTX mexFunctionCreateRootTLS();

void unsafe_Hessian2D_mexFunction(int32_T nlhs, mxArray *plhs[5], int32_T nrhs,
                                  const mxArray *prhs[2]);

#endif
//
// File trailer for _coder_Hessian2D_mex.h
//
// [EOF]
//
