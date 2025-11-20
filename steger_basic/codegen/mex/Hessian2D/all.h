/*
 * all.h
 *
 * Code generation for function 'all'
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
boolean_T all(const boolean_T x[2]);

boolean_T b_all(const emlrtStack *sp, const emxArray_boolean_T *x);

/* End of code generation (all.h) */
