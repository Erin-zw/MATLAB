//
// combineVectorElements.cpp
//
// Code generation for function 'combineVectorElements'
//

// Include files
#include "combineVectorElements.h"
#include "Hessian2D_data.h"
#include "eml_int_forloop_overflow_check.h"
#include "rt_nonfinite.h"
#include "coder_array.h"

// Variable Definitions
static emlrtRSInfo pc_emlrtRSI{
    149,                     // lineNo
    "combineVectorElements", // fcnName
    "D:"
    "\\MATLAB\\toolbox\\eml\\lib\\matlab\\datafun\\private\\combineVectorElemen"
    "ts.m" // pathName
};

static emlrtRSInfo qc_emlrtRSI{
    209,                // lineNo
    "colMajorFlatIter", // fcnName
    "D:"
    "\\MATLAB\\toolbox\\eml\\lib\\matlab\\datafun\\private\\combineVectorElemen"
    "ts.m" // pathName
};

// Function Definitions
namespace coder {
int32_T combineVectorElements(const emlrtStack &sp,
                              const array<boolean_T, 1U> &x)
{
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack st;
  int32_T vlen;
  int32_T y;
  st.prev = &sp;
  st.tls = sp.tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
  vlen = x.size(0);
  if (x.size(0) == 0) {
    y = 0;
  } else {
    st.site = &pc_emlrtRSI;
    y = x[0];
    b_st.site = &qc_emlrtRSI;
    if (x.size(0) > 2147483646) {
      c_st.site = &l_emlrtRSI;
      check_forloop_overflow_error(c_st);
    }
    for (int32_T k{2}; k <= vlen; k++) {
      y += x[k - 1];
    }
  }
  return y;
}

} // namespace coder

// End of code generation (combineVectorElements.cpp)
