//
// File: eig2image.h
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-16 15:04:41
//

#ifndef EIG2IMAGE_H
#define EIG2IMAGE_H

// Include Files
#include "eig2image_spec.h"
#include "rtwtypes.h"
#include "coder_array.h"
#include <cstddef>
#include <cstdlib>

// Function Declarations
EIG2IMAGE_DLL_EXPORT extern void eig2image(const coder::array<double, 2U> &Dxx,
                                           const coder::array<double, 2U> &Dxy,
                                           const coder::array<double, 2U> &Dyy,
                                           coder::array<double, 2U> &Lambda1,
                                           coder::array<double, 2U> &Lambda2,
                                           coder::array<double, 2U> &Ix,
                                           coder::array<double, 2U> &Iy);

#endif
//
// File trailer for eig2image.h
//
// [EOF]
//
