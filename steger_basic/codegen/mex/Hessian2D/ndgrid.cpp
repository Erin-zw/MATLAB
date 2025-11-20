//
// ndgrid.cpp
//
// Code generation for function 'ndgrid'
//

// Include files
#include "ndgrid.h"
#include "Hessian2D_data.h"
#include "eml_int_forloop_overflow_check.h"
#include "rt_nonfinite.h"
#include "coder_array.h"

// Variable Definitions
static emlrtRSInfo m_emlrtRSI{
    43,                                                      // lineNo
    "ndgrid",                                                // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\elmat\\ndgrid.m" // pathName
};

static emlrtRSInfo n_emlrtRSI{
    59,                                                      // lineNo
    "looper",                                                // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\elmat\\ndgrid.m" // pathName
};

static emlrtRSInfo o_emlrtRSI{
    63,                                                      // lineNo
    "looper",                                                // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\elmat\\ndgrid.m" // pathName
};

static emlrtRTEInfo jb_emlrtRTEI{
    41,                                                      // lineNo
    35,                                                      // colNo
    "ndgrid",                                                // fName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\elmat\\ndgrid.m" // pName
};

// Function Definitions
namespace coder {
void ndgrid(const emlrtStack &sp, const array<real_T, 2U> &varargin_1,
            array<real_T, 2U> &varargout_1, array<real_T, 2U> &varargout_2)
{
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack d_st;
  emlrtStack st;
  int32_T b;
  st.prev = &sp;
  st.tls = sp.tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
  d_st.prev = &c_st;
  d_st.tls = c_st.tls;
  b = varargin_1.size(1);
  varargout_1.set_size(&jb_emlrtRTEI, &sp, varargin_1.size(1),
                       varargin_1.size(1));
  st.site = &m_emlrtRSI;
  b_st.site = &n_emlrtRSI;
  if (varargin_1.size(1) > 2147483646) {
    c_st.site = &l_emlrtRSI;
    check_forloop_overflow_error(c_st);
  }
  for (int32_T k{0}; k < b; k++) {
    b_st.site = &o_emlrtRSI;
    c_st.site = &n_emlrtRSI;
    if (varargout_1.size(0) > 2147483646) {
      d_st.site = &l_emlrtRSI;
      check_forloop_overflow_error(d_st);
    }
    for (int32_T b_k{0}; b_k < b; b_k++) {
      varargout_1[b_k + varargout_1.size(0) * k] = varargin_1[b_k];
    }
  }
  varargout_2.set_size(&jb_emlrtRTEI, &sp, varargin_1.size(1),
                       varargin_1.size(1));
  st.site = &m_emlrtRSI;
  b_st.site = &n_emlrtRSI;
  if (varargin_1.size(1) > 2147483646) {
    c_st.site = &l_emlrtRSI;
    check_forloop_overflow_error(c_st);
  }
  for (int32_T k{0}; k < b; k++) {
    b_st.site = &o_emlrtRSI;
    c_st.site = &n_emlrtRSI;
    if (varargout_2.size(0) > 2147483646) {
      d_st.site = &l_emlrtRSI;
      check_forloop_overflow_error(d_st);
    }
    for (int32_T b_k{0}; b_k < b; b_k++) {
      varargout_2[b_k + varargout_2.size(0) * k] = varargin_1[k];
    }
  }
}

} // namespace coder

// End of code generation (ndgrid.cpp)
