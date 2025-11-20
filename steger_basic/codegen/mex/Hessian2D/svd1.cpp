//
// svd1.cpp
//
// Code generation for function 'svd1'
//

// Include files
#include "svd1.h"
#include "Hessian2D_data.h"
#include "eml_int_forloop_overflow_check.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include "lapacke.h"
#include "mwmathutil.h"
#include <cstddef>

// Variable Definitions
static emlrtRSInfo rb_emlrtRSI{
    23,                                                       // lineNo
    "svd",                                                    // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\svd.m" // pathName
};

static emlrtRSInfo sb_emlrtRSI{
    52,                                                       // lineNo
    "svd",                                                    // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\svd.m" // pathName
};

static emlrtRSInfo tb_emlrtRSI{
    163,                                                      // lineNo
    "getUSVForEmpty",                                         // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\svd.m" // pathName
};

static emlrtRSInfo ub_emlrtRSI{
    171,                                                      // lineNo
    "getUSVForEmpty",                                         // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\svd.m" // pathName
};

static emlrtRSInfo vb_emlrtRSI{
    50,                                                   // lineNo
    "eye",                                                // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\elmat\\eye.m" // pathName
};

static emlrtRSInfo wb_emlrtRSI{
    96,                                                   // lineNo
    "eye",                                                // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\elmat\\eye.m" // pathName
};

static emlrtRSInfo yb_emlrtRSI{
    89,                                                       // lineNo
    "callLAPACK",                                             // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\svd.m" // pathName
};

static emlrtRSInfo ac_emlrtRSI{
    81,                                                       // lineNo
    "callLAPACK",                                             // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\svd.m" // pathName
};

static emlrtRSInfo bc_emlrtRSI{
    209,      // lineNo
    "xgesdd", // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\xgesdd.m" // pathName
};

static emlrtRSInfo cc_emlrtRSI{
    31,       // lineNo
    "xgesvd", // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\xgesvd.m" // pathName
};

static emlrtRSInfo dc_emlrtRSI{
    204,            // lineNo
    "ceval_xgesvd", // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\xgesvd.m" // pathName
};

static emlrtRTEInfo b_emlrtRTEI{
    111,                                                      // lineNo
    5,                                                        // colNo
    "callLAPACK",                                             // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\svd.m" // pName
};

static emlrtRTEInfo c_emlrtRTEI{
    45,          // lineNo
    13,          // colNo
    "infocheck", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\infocheck.m" // pName
};

static emlrtRTEInfo d_emlrtRTEI{
    48,          // lineNo
    13,          // colNo
    "infocheck", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\infocheck.m" // pName
};

static emlrtRTEInfo pb_emlrtRTEI{
    57,                                                       // lineNo
    33,                                                       // colNo
    "svd",                                                    // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\svd.m" // pName
};

static emlrtRTEInfo qb_emlrtRTEI{
    81,                                                       // lineNo
    63,                                                       // colNo
    "svd",                                                    // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\svd.m" // pName
};

static emlrtRTEInfo rb_emlrtRTEI{
    45,       // lineNo
    24,       // colNo
    "xgesdd", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\xgesdd.m" // pName
};

static emlrtRTEInfo sb_emlrtRTEI{
    47,       // lineNo
    25,       // colNo
    "xgesdd", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\xgesdd.m" // pName
};

static emlrtRTEInfo tb_emlrtRTEI{
    57,       // lineNo
    20,       // colNo
    "xgesdd", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\xgesdd.m" // pName
};

static emlrtRTEInfo ub_emlrtRTEI{
    225,      // lineNo
    5,        // colNo
    "xgesvd", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\xgesvd.m" // pName
};

static emlrtRTEInfo vb_emlrtRTEI{
    82,       // lineNo
    24,       // colNo
    "xgesvd", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\xgesvd.m" // pName
};

static emlrtRTEInfo wb_emlrtRTEI{
    89,       // lineNo
    25,       // colNo
    "xgesvd", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\xgesvd.m" // pName
};

static emlrtRTEInfo xb_emlrtRTEI{
    97,       // lineNo
    20,       // colNo
    "xgesvd", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\xgesvd.m" // pName
};

static emlrtRTEInfo yb_emlrtRTEI{
    130,      // lineNo
    9,        // colNo
    "xgesvd", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\xgesvd.m" // pName
};

static emlrtRTEInfo ac_emlrtRTEI{
    128,      // lineNo
    33,       // colNo
    "xgesvd", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+lapack\\xgesvd.m" // pName
};

static emlrtRTEInfo bc_emlrtRTEI{
    162,                                                      // lineNo
    1,                                                        // colNo
    "svd",                                                    // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\svd.m" // pName
};

static emlrtRTEInfo cc_emlrtRTEI{
    171,                                                      // lineNo
    9,                                                        // colNo
    "svd",                                                    // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\svd.m" // pName
};

static emlrtRTEInfo dc_emlrtRTEI{
    23,                                                       // lineNo
    12,                                                       // colNo
    "svd",                                                    // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\svd.m" // pName
};

// Function Definitions
namespace coder {
namespace internal {
void b_svd(const emlrtStack &sp, const array<real_T, 2U> &A,
           array<real_T, 2U> &U, array<real_T, 1U> &s, array<real_T, 2U> &V)
{
  static const char_T b_fname[14]{'L', 'A', 'P', 'A', 'C', 'K', 'E',
                                  '_', 'd', 'g', 'e', 's', 'v', 'd'};
  static const char_T fname[14]{'L', 'A', 'P', 'A', 'C', 'K', 'E',
                                '_', 'd', 'g', 'e', 's', 'd', 'd'};
  array<real_T, 2U> Vt;
  array<real_T, 2U> b_A;
  array<real_T, 2U> c_A;
  array<real_T, 1U> superb;
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack d_st;
  emlrtStack st;
  st.prev = &sp;
  st.tls = sp.tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
  d_st.prev = &c_st;
  d_st.tls = c_st.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if ((A.size(0) == 0) || (A.size(1) == 0)) {
    int32_T info;
    int32_T loop_ub;
    int32_T loop_ub_tmp;
    st.site = &rb_emlrtRSI;
    info = A.size(0);
    loop_ub_tmp = A.size(1);
    U.set_size(&bc_emlrtRTEI, &st, A.size(0), A.size(0));
    loop_ub = A.size(0) * A.size(0);
    for (int32_T i{0}; i < loop_ub; i++) {
      U[i] = 0.0;
    }
    info = muIntScalarMin_sint32(info, info);
    b_st.site = &tb_emlrtRSI;
    if (info > 2147483646) {
      c_st.site = &l_emlrtRSI;
      check_forloop_overflow_error(c_st);
    }
    for (loop_ub = 0; loop_ub < info; loop_ub++) {
      U[loop_ub + U.size(0) * loop_ub] = 1.0;
    }
    b_st.site = &ub_emlrtRSI;
    c_st.site = &vb_emlrtRSI;
    V.set_size(&cc_emlrtRTEI, &b_st, A.size(1), A.size(1));
    loop_ub = A.size(1) * A.size(1);
    for (int32_T i{0}; i < loop_ub; i++) {
      V[i] = 0.0;
    }
    if (A.size(1) > 0) {
      c_st.site = &wb_emlrtRSI;
      if (A.size(1) > 2147483646) {
        d_st.site = &l_emlrtRSI;
        check_forloop_overflow_error(d_st);
      }
      for (info = 0; info < loop_ub_tmp; info++) {
        V[info + V.size(0) * info] = 1.0;
      }
    }
    s.set_size(&dc_emlrtRTEI, &sp, 0);
  } else {
    ptrdiff_t info_t;
    int32_T i;
    int32_T info;
    int32_T loop_ub_tmp;
    st.site = &sb_emlrtRSI;
    i = A.size(0);
    info = A.size(1);
    b_A.set_size(&pb_emlrtRTEI, &st, A.size(0), A.size(1));
    loop_ub_tmp = A.size(0) * A.size(1);
    for (int32_T i1{0}; i1 < loop_ub_tmp; i1++) {
      b_A[i1] = A[i1];
    }
    b_st.site = &ac_emlrtRSI;
    c_A.set_size(&qb_emlrtRTEI, &b_st, A.size(0), A.size(1));
    for (int32_T i1{0}; i1 < loop_ub_tmp; i1++) {
      c_A[i1] = A[i1];
    }
    U.set_size(&rb_emlrtRTEI, &b_st, A.size(0), A.size(0));
    Vt.set_size(&sb_emlrtRTEI, &b_st, A.size(1), A.size(1));
    i = muIntScalarMin_sint32(info, i);
    s.set_size(&tb_emlrtRTEI, &b_st, i);
    info_t = LAPACKE_dgesdd(
        102, 'A', (ptrdiff_t)A.size(0), (ptrdiff_t)A.size(1), &(c_A.data())[0],
        (ptrdiff_t)A.size(0), &(s.data())[0], &(U.data())[0],
        (ptrdiff_t)A.size(0), &(Vt.data())[0], (ptrdiff_t)A.size(1));
    c_st.site = &bc_emlrtRSI;
    if ((int32_T)info_t < 0) {
      if ((int32_T)info_t == -1010) {
        emlrtErrorWithMessageIdR2018a(&c_st, &c_emlrtRTEI, "MATLAB:nomem",
                                      "MATLAB:nomem", 0);
      } else {
        emlrtErrorWithMessageIdR2018a(&c_st, &d_emlrtRTEI,
                                      "Coder:toolbox:LAPACKCallErrorInfo",
                                      "Coder:toolbox:LAPACKCallErrorInfo", 5, 4,
                                      14, &fname[0], 12, (int32_T)info_t);
      }
    }
    info = (int32_T)info_t;
    if ((int32_T)info_t > 0) {
      int32_T loop_ub;
      b_st.site = &yb_emlrtRSI;
      c_st.site = &cc_emlrtRSI;
      U.set_size(&vb_emlrtRTEI, &c_st, A.size(0), A.size(0));
      Vt.set_size(&wb_emlrtRTEI, &c_st, A.size(1), A.size(1));
      s.set_size(&xb_emlrtRTEI, &c_st, i);
      if (i > 1) {
        superb.set_size(&ac_emlrtRTEI, &c_st, i - 1);
      } else {
        superb.set_size(&yb_emlrtRTEI, &c_st, 1);
      }
      info_t = LAPACKE_dgesvd(
          102, 'A', 'A', (ptrdiff_t)A.size(0), (ptrdiff_t)A.size(1),
          &(b_A.data())[0], (ptrdiff_t)A.size(0), &(s.data())[0],
          &(U.data())[0], (ptrdiff_t)A.size(0), &(Vt.data())[0],
          (ptrdiff_t)A.size(1), &(superb.data())[0]);
      loop_ub = Vt.size(1);
      loop_ub_tmp = Vt.size(0);
      V.set_size(&ub_emlrtRTEI, &c_st, Vt.size(1), Vt.size(0));
      for (i = 0; i < loop_ub_tmp; i++) {
        for (int32_T i1{0}; i1 < loop_ub; i1++) {
          V[i1 + V.size(0) * i] = Vt[i + Vt.size(0) * i1];
        }
      }
      d_st.site = &dc_emlrtRSI;
      if ((int32_T)info_t < 0) {
        if ((int32_T)info_t == -1010) {
          emlrtErrorWithMessageIdR2018a(&d_st, &c_emlrtRTEI, "MATLAB:nomem",
                                        "MATLAB:nomem", 0);
        } else {
          emlrtErrorWithMessageIdR2018a(
              &d_st, &d_emlrtRTEI, "Coder:toolbox:LAPACKCallErrorInfo",
              "Coder:toolbox:LAPACKCallErrorInfo", 5, 4, 14, &b_fname[0], 12,
              (int32_T)info_t);
        }
      }
      info = (int32_T)info_t;
    } else {
      int32_T loop_ub;
      loop_ub = Vt.size(1);
      loop_ub_tmp = Vt.size(0);
      V.set_size(&ub_emlrtRTEI, &st, Vt.size(1), Vt.size(0));
      for (i = 0; i < loop_ub_tmp; i++) {
        for (int32_T i1{0}; i1 < loop_ub; i1++) {
          V[i1 + V.size(0) * i] = Vt[i + Vt.size(0) * i1];
        }
      }
    }
    if (info > 0) {
      emlrtErrorWithMessageIdR2018a(&st, &b_emlrtRTEI,
                                    "Coder:MATLAB:svd_NoConvergence",
                                    "Coder:MATLAB:svd_NoConvergence", 0);
    }
  }
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

} // namespace internal
} // namespace coder

// End of code generation (svd1.cpp)
