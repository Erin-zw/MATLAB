/*
 * ndgrid.c
 *
 * Code generation for function 'ndgrid'
 *
 */

/* Include files */
#include "ndgrid.h"
#include "Hessian2D_data.h"
#include "Hessian2D_emxutil.h"
#include "Hessian2D_types.h"
#include "eml_int_forloop_overflow_check.h"
#include "rt_nonfinite.h"

/* Variable Definitions */
static emlrtRSInfo m_emlrtRSI = {
    43,       /* lineNo */
    "ndgrid", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\elmat\\ndgrid.m" /* pathName
                                                                         */
};

static emlrtRSInfo n_emlrtRSI = {
    59,       /* lineNo */
    "looper", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\elmat\\ndgrid.m" /* pathName
                                                                         */
};

static emlrtRSInfo o_emlrtRSI = {
    63,       /* lineNo */
    "looper", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\elmat\\ndgrid.m" /* pathName
                                                                         */
};

static emlrtRTEInfo lb_emlrtRTEI = {
    41,       /* lineNo */
    35,       /* colNo */
    "ndgrid", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\elmat\\ndgrid.m" /* pName
                                                                         */
};

/* Function Definitions */
void ndgrid(const emlrtStack *sp, const emxArray_real_T *varargin_1,
            emxArray_real_T *varargout_1, emxArray_real_T *varargout_2)
{
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack d_st;
  emlrtStack st;
  const real_T *varargin_1_data;
  real_T *varargout_1_data;
  int32_T b;
  int32_T b_k;
  int32_T k;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
  d_st.prev = &c_st;
  d_st.tls = c_st.tls;
  varargin_1_data = varargin_1->data;
  b = varargin_1->size[1];
  k = varargout_1->size[0] * varargout_1->size[1];
  varargout_1->size[0] = varargin_1->size[1];
  varargout_1->size[1] = varargin_1->size[1];
  emxEnsureCapacity_real_T(sp, varargout_1, k, &lb_emlrtRTEI);
  varargout_1_data = varargout_1->data;
  st.site = &m_emlrtRSI;
  b_st.site = &n_emlrtRSI;
  if (varargin_1->size[1] > 2147483646) {
    c_st.site = &l_emlrtRSI;
    check_forloop_overflow_error(&c_st);
  }
  for (k = 0; k < b; k++) {
    b_st.site = &o_emlrtRSI;
    c_st.site = &n_emlrtRSI;
    if (varargout_1->size[0] > 2147483646) {
      d_st.site = &l_emlrtRSI;
      check_forloop_overflow_error(&d_st);
    }
    for (b_k = 0; b_k < b; b_k++) {
      varargout_1_data[b_k + varargout_1->size[0] * k] = varargin_1_data[b_k];
    }
  }
  k = varargout_2->size[0] * varargout_2->size[1];
  varargout_2->size[0] = varargin_1->size[1];
  varargout_2->size[1] = varargin_1->size[1];
  emxEnsureCapacity_real_T(sp, varargout_2, k, &lb_emlrtRTEI);
  varargout_1_data = varargout_2->data;
  st.site = &m_emlrtRSI;
  b_st.site = &n_emlrtRSI;
  if (varargin_1->size[1] > 2147483646) {
    c_st.site = &l_emlrtRSI;
    check_forloop_overflow_error(&c_st);
  }
  for (k = 0; k < b; k++) {
    b_st.site = &o_emlrtRSI;
    c_st.site = &n_emlrtRSI;
    if (varargout_2->size[0] > 2147483646) {
      d_st.site = &l_emlrtRSI;
      check_forloop_overflow_error(&d_st);
    }
    for (b_k = 0; b_k < b; b_k++) {
      varargout_1_data[b_k + varargout_2->size[0] * k] = varargin_1_data[k];
    }
  }
}

/* End of code generation (ndgrid.c) */
