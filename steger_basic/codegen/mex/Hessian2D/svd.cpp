//
// svd.cpp
//
// Code generation for function 'svd'
//

// Include files
#include "svd.h"
#include "Hessian2D_data.h"
#include "eml_int_forloop_overflow_check.h"
#include "rt_nonfinite.h"
#include "svd1.h"
#include "coder_array.h"
#include "mwmathutil.h"

// Variable Definitions
static emlrtRSInfo lb_emlrtRSI{
    14,                                                    // lineNo
    "svd",                                                 // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\matfun\\svd.m" // pathName
};

static emlrtRSInfo mb_emlrtRSI{
    36,                                                    // lineNo
    "svd",                                                 // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\matfun\\svd.m" // pathName
};

static emlrtRSInfo nb_emlrtRSI{
    42,                                                    // lineNo
    "svd",                                                 // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\matfun\\svd.m" // pathName
};

static emlrtRSInfo ob_emlrtRSI{
    29,             // lineNo
    "anyNonFinite", // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\anyNonFinite.m" // pathName
};

static emlrtRSInfo pb_emlrtRSI{
    44,                                                             // lineNo
    "vAllOrAny",                                                    // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\vAllOrAny.m" // pathName
};

static emlrtRSInfo qb_emlrtRSI{
    103,                                                            // lineNo
    "flatVectorAllOrAny",                                           // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\vAllOrAny.m" // pathName
};

static emlrtRTEInfo kb_emlrtRTEI{
    41,                                                    // lineNo
    14,                                                    // colNo
    "svd",                                                 // fName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\matfun\\svd.m" // pName
};

static emlrtRTEInfo lb_emlrtRTEI{
    43,                                                    // lineNo
    9,                                                     // colNo
    "svd",                                                 // fName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\matfun\\svd.m" // pName
};

static emlrtRTEInfo mb_emlrtRTEI{
    44,                                                    // lineNo
    9,                                                     // colNo
    "svd",                                                 // fName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\matfun\\svd.m" // pName
};

static emlrtRTEInfo nb_emlrtRTEI{
    45,                                                    // lineNo
    9,                                                     // colNo
    "svd",                                                 // fName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\matfun\\svd.m" // pName
};

static emlrtRTEInfo ob_emlrtRTEI{
    49,                                                    // lineNo
    9,                                                     // colNo
    "svd",                                                 // fName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\matfun\\svd.m" // pName
};

// Function Definitions
namespace coder {
void svd(const emlrtStack &sp, const array<real_T, 2U> &A, array<real_T, 2U> &U,
         array<real_T, 2U> &S, array<real_T, 2U> &V)
{
  array<real_T, 2U> U1;
  array<real_T, 2U> V1;
  array<real_T, 2U> r;
  array<real_T, 1U> s;
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack d_st;
  emlrtStack e_st;
  emlrtStack st;
  int32_T i;
  int32_T nx;
  boolean_T p;
  st.prev = &sp;
  st.tls = sp.tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
  d_st.prev = &c_st;
  d_st.tls = c_st.tls;
  e_st.prev = &d_st;
  e_st.tls = d_st.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  st.site = &lb_emlrtRSI;
  b_st.site = &ob_emlrtRSI;
  c_st.site = &pb_emlrtRSI;
  nx = A.size(0) * A.size(1);
  p = true;
  d_st.site = &qb_emlrtRSI;
  if (nx > 2147483646) {
    e_st.site = &l_emlrtRSI;
    check_forloop_overflow_error(e_st);
  }
  for (int32_T k{0}; k < nx; k++) {
    if ((!p) || (muDoubleScalarIsInf(A[k]) || muDoubleScalarIsNaN(A[k]))) {
      p = false;
    }
  }
  if (p) {
    st.site = &mb_emlrtRSI;
    internal::b_svd(st, A, U, s, V);
  } else {
    r.set_size(&kb_emlrtRTEI, &sp, A.size(0), A.size(1));
    nx = A.size(0) * A.size(1);
    for (i = 0; i < nx; i++) {
      r[i] = 0.0;
    }
    st.site = &nb_emlrtRSI;
    internal::b_svd(st, r, U1, s, V1);
    U.set_size(&lb_emlrtRTEI, &sp, U1.size(0), U1.size(1));
    nx = U1.size(0) * U1.size(1);
    for (i = 0; i < nx; i++) {
      U[i] = rtNaN;
    }
    nx = s.size(0);
    s.set_size(&mb_emlrtRTEI, &sp, nx);
    for (i = 0; i < nx; i++) {
      s[i] = rtNaN;
    }
    V.set_size(&nb_emlrtRTEI, &sp, V1.size(0), V1.size(1));
    nx = V1.size(0) * V1.size(1);
    for (i = 0; i < nx; i++) {
      V[i] = rtNaN;
    }
  }
  S.set_size(&ob_emlrtRTEI, &sp, U.size(1), V.size(1));
  nx = U.size(1) * V.size(1);
  for (i = 0; i < nx; i++) {
    S[i] = 0.0;
  }
  i = s.size(0) - 1;
  for (int32_T k{0}; k <= i; k++) {
    S[k + S.size(0) * k] = s[k];
  }
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

} // namespace coder

// End of code generation (svd.cpp)
