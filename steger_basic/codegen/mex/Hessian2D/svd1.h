/*
 * svd1.h
 *
 * Code generation for function 'svd1'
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
void b_svd(const emlrtStack *sp, const emxArray_real_T *A, emxArray_real_T *U,
           emxArray_real_T *s, emxArray_real_T *V);

/* End of code generation (svd1.h) */
