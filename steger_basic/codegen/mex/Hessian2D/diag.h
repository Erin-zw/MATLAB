/*
 * diag.h
 *
 * Code generation for function 'diag'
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
void diag(const emlrtStack *sp, const emxArray_real_T *v, emxArray_real_T *d);

/* End of code generation (diag.h) */
