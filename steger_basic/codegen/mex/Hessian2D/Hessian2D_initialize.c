/*
 * Hessian2D_initialize.c
 *
 * Code generation for function 'Hessian2D_initialize'
 *
 */

/* Include files */
#include "Hessian2D_initialize.h"
#include "Hessian2D_data.h"
#include "_coder_Hessian2D_mex.h"
#include "rt_nonfinite.h"

/* Function Declarations */
static void Hessian2D_once(void);

/* Function Definitions */
static void Hessian2D_once(void)
{
  mex_InitInfAndNan();
  /* Allocate instance data */
  covrtAllocateInstanceData(&emlrtCoverageInstance);
  /* Initialize Coverage Information */
  covrtScriptInit(
      &emlrtCoverageInstance,
      "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m", 0U,
      1U, 3U, 1U, 0U, 0U, 0U, 0U, 0U, 0U, 0U);
  /* Initialize Function Information */
  covrtFcnInit(&emlrtCoverageInstance, 0U, 0U, "Hessian2D", 0, -1, 646);
  /* Initialize Basic Block Information */
  covrtBasicBlockInit(&emlrtCoverageInstance, 0U, 2U, 101, -1, 642);
  covrtBasicBlockInit(&emlrtCoverageInstance, 0U, 1U, 84, -1, 96);
  covrtBasicBlockInit(&emlrtCoverageInstance, 0U, 0U, 50, -1, 62);
  /* Initialize If Information */
  covrtIfInit(&emlrtCoverageInstance, 0U, 0U, 71, 84, -1, 100);
  /* Initialize MCDC Information */
  /* Initialize For Information */
  /* Initialize While Information */
  /* Initialize Switch Information */
  /* Start callback for coverage engine */
  covrtScriptStart(&emlrtCoverageInstance, 0U);
}

void Hessian2D_initialize(void)
{
  static const volatile char_T *emlrtBreakCheckR2012bFlagVar = NULL;
  emlrtStack st = {
      NULL, /* site */
      NULL, /* tls */
      NULL  /* prev */
  };
  mexFunctionCreateRootTLS();
  st.tls = emlrtRootTLSGlobal;
  emlrtBreakCheckR2012bFlagVar = emlrtGetBreakCheckFlagAddressR2022b(&st);
  emlrtClearAllocCountR2012b(&st, false, 0U, NULL);
  emlrtEnterRtStackR2012b(&st);
  emlrtLicenseCheckR2022a(&st, "EMLRT:runTime:MexFunctionNeedsLicense",
                          "image_toolbox", 2);
  if (emlrtFirstTimeR2012b(emlrtRootTLSGlobal)) {
    Hessian2D_once();
  }
}

/* End of code generation (Hessian2D_initialize.c) */
