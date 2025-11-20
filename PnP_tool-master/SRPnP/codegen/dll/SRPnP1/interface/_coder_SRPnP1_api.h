//
// File: _coder_SRPnP1_api.h
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2025-08-13 15:26:07
//

#ifndef _CODER_SRPNP1_API_H
#define _CODER_SRPNP1_API_H

// Include Files
#include "SRPnP1_spec.h"
#include "emlrt.h"
#include "mex.h"
#include "tmwtypes.h"
#include <algorithm>
#include <cstring>

// Variable Declarations
extern emlrtCTX emlrtRootTLSGlobal;
extern emlrtContext emlrtContextGlobal;

// Function Declarations
void SRPnP1(real_T XX[12], real_T xx[8], real_T R[9], real_T t[3]);

void SRPnP1_api(const mxArray *const prhs[2], int32_T nlhs,
                const mxArray *plhs[2]);

void SRPnP1_atexit();

void SRPnP1_initialize();

void SRPnP1_terminate();

void SRPnP1_xil_shutdown();

void SRPnP1_xil_terminate();

#endif
//
// File trailer for _coder_SRPnP1_api.h
//
// [EOF]
//
