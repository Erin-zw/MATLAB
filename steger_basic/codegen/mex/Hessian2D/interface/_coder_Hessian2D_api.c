/*
 * _coder_Hessian2D_api.c
 *
 * Code generation for function '_coder_Hessian2D_api'
 *
 */

/* Include files */
#include "_coder_Hessian2D_api.h"
#include "Hessian2D.h"
#include "Hessian2D_data.h"
#include "Hessian2D_emxutil.h"
#include "Hessian2D_types.h"
#include "rt_nonfinite.h"

/* Variable Definitions */
static emlrtRTEInfo oc_emlrtRTEI = {
    1,                      /* lineNo */
    1,                      /* colNo */
    "_coder_Hessian2D_api", /* fName */
    ""                      /* pName */
};

/* Function Declarations */
static void b_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
                               const emlrtMsgIdentifier *parentId,
                               emxArray_real_T *y);

static real_T c_emlrt_marshallIn(const emlrtStack *sp, const mxArray *nullptr,
                                 const char_T *identifier);

static real_T d_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
                                 const emlrtMsgIdentifier *parentId);

static void e_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
                               const emlrtMsgIdentifier *msgId,
                               emxArray_real_T *ret);

static void emlrt_marshallIn(const emlrtStack *sp, const mxArray *nullptr,
                             const char_T *identifier, emxArray_real_T *y);

static const mxArray *emlrt_marshallOut(const emxArray_real_T *u);

static real_T f_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
                                 const emlrtMsgIdentifier *msgId);

/* Function Definitions */
static void b_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
                               const emlrtMsgIdentifier *parentId,
                               emxArray_real_T *y)
{
  e_emlrt_marshallIn(sp, emlrtAlias(u), parentId, y);
  emlrtDestroyArray(&u);
}

static real_T c_emlrt_marshallIn(const emlrtStack *sp, const mxArray *nullptr,
                                 const char_T *identifier)
{
  emlrtMsgIdentifier thisId;
  real_T y;
  thisId.fIdentifier = (const char_T *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = d_emlrt_marshallIn(sp, emlrtAlias(nullptr), &thisId);
  emlrtDestroyArray(&nullptr);
  return y;
}

static real_T d_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
                                 const emlrtMsgIdentifier *parentId)
{
  real_T y;
  y = f_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

static void e_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
                               const emlrtMsgIdentifier *msgId,
                               emxArray_real_T *ret)
{
  static const int32_T dims[2] = {1000, 1000};
  int32_T iv[2];
  int32_T i;
  boolean_T bv[2] = {true, true};
  emlrtCheckVsBuiltInR2012b((emlrtConstCTX)sp, msgId, src, "double", false, 2U,
                            (const void *)&dims[0], &bv[0], &iv[0]);
  ret->allocatedSize = iv[0] * iv[1];
  i = ret->size[0] * ret->size[1];
  ret->size[0] = iv[0];
  ret->size[1] = iv[1];
  emxEnsureCapacity_real_T(sp, ret, i, (emlrtRTEInfo *)NULL);
  ret->data = (real_T *)emlrtMxGetData(src);
  ret->canFreeData = false;
  emlrtDestroyArray(&src);
}

static void emlrt_marshallIn(const emlrtStack *sp, const mxArray *nullptr,
                             const char_T *identifier, emxArray_real_T *y)
{
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char_T *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  b_emlrt_marshallIn(sp, emlrtAlias(nullptr), &thisId, y);
  emlrtDestroyArray(&nullptr);
}

static const mxArray *emlrt_marshallOut(const emxArray_real_T *u)
{
  static const int32_T iv[2] = {0, 0};
  const mxArray *m;
  const mxArray *y;
  const real_T *u_data;
  u_data = u->data;
  y = NULL;
  m = emlrtCreateNumericArray(2, (const void *)&iv[0], mxDOUBLE_CLASS, mxREAL);
  emlrtMxSetData((mxArray *)m, (void *)&u_data[0]);
  emlrtSetDimensions((mxArray *)m, &u->size[0], 2);
  emlrtAssign(&y, m);
  return y;
}

static real_T f_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
                                 const emlrtMsgIdentifier *msgId)
{
  static const int32_T dims = 0;
  real_T ret;
  emlrtCheckBuiltInR2012b((emlrtConstCTX)sp, msgId, src, "double", false, 0U,
                          (const void *)&dims);
  ret = *(real_T *)emlrtMxGetData(src);
  emlrtDestroyArray(&src);
  return ret;
}

void Hessian2D_api(const mxArray *const prhs[2], int32_T nlhs,
                   const mxArray *plhs[5])
{
  emlrtStack st = {
      NULL, /* site */
      NULL, /* tls */
      NULL  /* prev */
  };
  emxArray_real_T *Dx;
  emxArray_real_T *Dxx;
  emxArray_real_T *Dxy;
  emxArray_real_T *Dy;
  emxArray_real_T *Dyy;
  emxArray_real_T *b_I;
  real_T Sigma;
  st.tls = emlrtRootTLSGlobal;
  emlrtHeapReferenceStackEnterFcnR2012b(&st);
  /* Marshall function inputs */
  emxInit_real_T(&st, &b_I, 2, &oc_emlrtRTEI);
  b_I->canFreeData = false;
  emlrt_marshallIn(&st, emlrtAlias(prhs[0]), "I", b_I);
  Sigma = c_emlrt_marshallIn(&st, emlrtAliasP(prhs[1]), "Sigma");
  /* Invoke the target function */
  emxInit_real_T(&st, &Dx, 2, &oc_emlrtRTEI);
  emxInit_real_T(&st, &Dy, 2, &oc_emlrtRTEI);
  emxInit_real_T(&st, &Dxx, 2, &oc_emlrtRTEI);
  emxInit_real_T(&st, &Dxy, 2, &oc_emlrtRTEI);
  emxInit_real_T(&st, &Dyy, 2, &oc_emlrtRTEI);
  Hessian2D(&st, b_I, Sigma, Dx, Dy, Dxx, Dxy, Dyy);
  emxFree_real_T(&st, &b_I);
  /* Marshall function outputs */
  Dx->canFreeData = false;
  plhs[0] = emlrt_marshallOut(Dx);
  emxFree_real_T(&st, &Dx);
  if (nlhs > 1) {
    Dy->canFreeData = false;
    plhs[1] = emlrt_marshallOut(Dy);
  }
  emxFree_real_T(&st, &Dy);
  if (nlhs > 2) {
    Dxx->canFreeData = false;
    plhs[2] = emlrt_marshallOut(Dxx);
  }
  emxFree_real_T(&st, &Dxx);
  if (nlhs > 3) {
    Dxy->canFreeData = false;
    plhs[3] = emlrt_marshallOut(Dxy);
  }
  emxFree_real_T(&st, &Dxy);
  if (nlhs > 4) {
    Dyy->canFreeData = false;
    plhs[4] = emlrt_marshallOut(Dyy);
  }
  emxFree_real_T(&st, &Dyy);
  emlrtHeapReferenceStackLeaveFcnR2012b(&st);
}

/* End of code generation (_coder_Hessian2D_api.c) */
