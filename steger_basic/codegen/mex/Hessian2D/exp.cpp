//
// exp.cpp
//
// Code generation for function 'exp'
//

// Include files
#include "exp.h"
#include "Hessian2D_data.h"
#include "eml_int_forloop_overflow_check.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include "mwmathutil.h"

// Variable Definitions
static emlrtRSInfo r_emlrtRSI{
    10,                                                   // lineNo
    "exp",                                                // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\elfun\\exp.m" // pathName
};

static emlrtRSInfo s_emlrtRSI{
    33,                           // lineNo
    "applyScalarFunctionInPlace", // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+"
    "internal\\applyScalarFunctionInPlace.m" // pathName
};

// Function Definitions
namespace coder {
void b_exp(const emlrtStack &sp, array<real_T, 2U> &x)
{
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack st;
  int32_T nx_tmp;
  st.prev = &sp;
  st.tls = sp.tls;
  st.site = &r_emlrtRSI;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
  nx_tmp = x.size(0) * x.size(1);
  b_st.site = &s_emlrtRSI;
  if (nx_tmp > 2147483646) {
    c_st.site = &l_emlrtRSI;
    check_forloop_overflow_error(c_st);
  }
  for (int32_T k{0}; k < nx_tmp; k++) {
    x[k] = muDoubleScalarExp(x[k]);
  }
}

} // namespace coder

// End of code generation (exp.cpp)
