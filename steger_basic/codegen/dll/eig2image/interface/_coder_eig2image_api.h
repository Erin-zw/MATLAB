//
// File: _coder_eig2image_api.h
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-16 15:04:41
//

#ifndef _CODER_EIG2IMAGE_API_H
#define _CODER_EIG2IMAGE_API_H

// Include Files
#include "eig2image_spec.h"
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
void eig2image(coder::array<real_T, 2U> *Dxx, coder::array<real_T, 2U> *Dxy,
               coder::array<real_T, 2U> *Dyy, coder::array<real_T, 2U> *Lambda1,
               coder::array<real_T, 2U> *Lambda2, coder::array<real_T, 2U> *Ix,
               coder::array<real_T, 2U> *Iy);

void eig2image_api(const mxArray *const prhs[3], int32_T nlhs,
                   const mxArray *plhs[4]);

void eig2image_atexit();

void eig2image_initialize();

void eig2image_terminate();

void eig2image_xil_shutdown();

void eig2image_xil_terminate();

#endif
//
// File trailer for _coder_eig2image_api.h
//
// [EOF]
//
