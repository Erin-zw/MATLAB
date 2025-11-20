//
// all.cpp
//
// Code generation for function 'all'
//

// Include files
#include "all.h"
#include "Hessian2D_data.h"
#include "eml_int_forloop_overflow_check.h"
#include "rt_nonfinite.h"
#include "coder_array.h"

// Variable Definitions
static emlrtRSInfo jb_emlrtRSI{
    13,                                                 // lineNo
    "all",                                              // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\ops\\all.m" // pathName
};

static emlrtRSInfo kb_emlrtRSI{
    143,                                                           // lineNo
    "allOrAny",                                                    // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\allOrAny.m" // pathName
};

// Function Definitions
namespace coder {
boolean_T all(const boolean_T x[2])
{
  int32_T k;
  boolean_T exitg1;
  boolean_T y;
  y = true;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 2)) {
    if (!x[k]) {
      y = false;
      exitg1 = true;
    } else {
      k++;
    }
  }
  return y;
}

boolean_T b_all(const emlrtStack &sp, const array<boolean_T, 1U> &x)
{
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack st;
  int32_T ix;
  boolean_T exitg1;
  boolean_T y;
  st.prev = &sp;
  st.tls = sp.tls;
  st.site = &jb_emlrtRSI;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
  y = true;
  b_st.site = &kb_emlrtRSI;
  if (x.size(0) > 2147483646) {
    c_st.site = &l_emlrtRSI;
    check_forloop_overflow_error(c_st);
  }
  ix = 1;
  exitg1 = false;
  while ((!exitg1) && (ix <= x.size(0))) {
    if (!x[ix - 1]) {
      y = false;
      exitg1 = true;
    } else {
      ix++;
    }
  }
  return y;
}

} // namespace coder

// End of code generation (all.cpp)
