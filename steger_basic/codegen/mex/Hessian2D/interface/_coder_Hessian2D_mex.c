/*
 * _coder_Hessian2D_mex.c
 *
 * Code generation for function '_coder_Hessian2D_mex'
 *
 */

/* Include files */
#include "_coder_Hessian2D_mex.h"
#include "Hessian2D_data.h"
#include "Hessian2D_initialize.h"
#include "Hessian2D_terminate.h"
#include "_coder_Hessian2D_api.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void Hessian2D_mexFunction(int32_T nlhs, mxArray *plhs[5], int32_T nrhs,
                           const mxArray *prhs[2])
{
  emlrtStack st = {
      NULL, /* site */
      NULL, /* tls */
      NULL  /* prev */
  };
  const mxArray *outputs[5];
  int32_T i;
  st.tls = emlrtRootTLSGlobal;
  /* Check for proper number of arguments. */
  if (nrhs != 2) {
    emlrtErrMsgIdAndTxt(&st, "EMLRT:runTime:WrongNumberOfInputs", 5, 12, 2, 4,
                        9, "Hessian2D");
  }
  if (nlhs > 5) {
    emlrtErrMsgIdAndTxt(&st, "EMLRT:runTime:TooManyOutputArguments", 3, 4, 9,
                        "Hessian2D");
  }
  /* Call the function. */
  Hessian2D_api(prhs, nlhs, outputs);
  /* Copy over outputs to the caller. */
  if (nlhs < 1) {
    i = 1;
  } else {
    i = nlhs;
  }
  emlrtReturnArrays(i, &plhs[0], &outputs[0]);
}

void mexFunction(int32_T nlhs, mxArray *plhs[], int32_T nrhs,
                 const mxArray *prhs[])
{
  mexAtExit(&Hessian2D_atexit);
  /* Module initialization. */
  Hessian2D_initialize();
  /* Dispatch the entry-point. */
  Hessian2D_mexFunction(nlhs, plhs, nrhs, prhs);
  /* Module termination. */
  Hessian2D_terminate();
}

emlrtCTX mexFunctionCreateRootTLS(void)
{
  emlrtCreateRootTLSR2022a(&emlrtRootTLSGlobal, &emlrtContextGlobal, NULL, 1,
                           NULL, "GBK", true);
  return emlrtRootTLSGlobal;
}

/* End of code generation (_coder_Hessian2D_mex.c) */
