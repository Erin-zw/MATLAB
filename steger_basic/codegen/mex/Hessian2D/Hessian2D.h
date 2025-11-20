/*
 * Hessian2D.h
 *
 * Code generation for function 'Hessian2D'
 *
 */

#pragma once

/* Include files */
#include "Hessian2D_types.h"
#include "rtwtypes.h"
#include "covrt.h"
#include "emlrt.h"
#include "mex.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Function Declarations */
void Hessian2D(const emlrtStack *sp, const emxArray_real_T *b_I, real_T Sigma,
               emxArray_real_T *Dx, emxArray_real_T *Dy, emxArray_real_T *Dxx,
               emxArray_real_T *Dxy, emxArray_real_T *Dyy);

/* End of code generation (Hessian2D.h) */
