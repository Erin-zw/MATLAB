//
// Hessian2D.cpp
//
// Code generation for function 'Hessian2D'
//

// Include files
#include "Hessian2D.h"
#include "Hessian2D_data.h"
#include "eml_mtimes_helper.h"
#include "exp.h"
#include "imfilter.h"
#include "ndgrid.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include "mwmathutil.h"
#include <emmintrin.h>

// Variable Definitions
static emlrtRSInfo emlrtRSI{
    5,           // lineNo
    "Hessian2D", // fcnName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pathName
};

static emlrtRSInfo b_emlrtRSI{
    6,           // lineNo
    "Hessian2D", // fcnName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pathName
};

static emlrtRSInfo c_emlrtRSI{
    7,           // lineNo
    "Hessian2D", // fcnName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pathName
};

static emlrtRSInfo d_emlrtRSI{
    8,           // lineNo
    "Hessian2D", // fcnName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pathName
};

static emlrtRSInfo e_emlrtRSI{
    9,           // lineNo
    "Hessian2D", // fcnName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pathName
};

static emlrtRSInfo f_emlrtRSI{
    12,          // lineNo
    "Hessian2D", // fcnName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pathName
};

static emlrtRSInfo g_emlrtRSI{
    13,          // lineNo
    "Hessian2D", // fcnName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pathName
};

static emlrtRSInfo h_emlrtRSI{
    14,          // lineNo
    "Hessian2D", // fcnName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pathName
};

static emlrtRSInfo i_emlrtRSI{
    15,          // lineNo
    "Hessian2D", // fcnName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pathName
};

static emlrtRSInfo j_emlrtRSI{
    16,          // lineNo
    "Hessian2D", // fcnName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pathName
};

static emlrtRSInfo k_emlrtRSI{
    28,                                                   // lineNo
    "colon",                                              // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\ops\\colon.m" // pathName
};

static emlrtRSInfo q_emlrtRSI{
    71,                                                   // lineNo
    "power",                                              // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\ops\\power.m" // pathName
};

static emlrtECInfo emlrtECI{
    2,           // nDims
    9,           // lineNo
    12,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtECInfo b_emlrtECI{
    1,           // nDims
    9,           // lineNo
    12,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtECInfo c_emlrtECI{
    2,           // nDims
    9,           // lineNo
    48,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtECInfo d_emlrtECI{
    2,           // nDims
    9,           // lineNo
    32,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtECInfo e_emlrtECI{
    2,           // nDims
    8,           // lineNo
    12,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtECInfo f_emlrtECI{
    1,           // nDims
    8,           // lineNo
    12,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtECInfo g_emlrtECI{
    2,           // nDims
    8,           // lineNo
    59,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtECInfo h_emlrtECI{
    2,           // nDims
    7,           // lineNo
    12,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtECInfo i_emlrtECI{
    1,           // nDims
    7,           // lineNo
    12,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtECInfo j_emlrtECI{
    2,           // nDims
    7,           // lineNo
    42,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtECInfo k_emlrtECI{
    2,           // nDims
    6,           // lineNo
    12,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtECInfo l_emlrtECI{
    1,           // nDims
    6,           // lineNo
    12,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtECInfo m_emlrtECI{
    2,           // nDims
    6,           // lineNo
    42,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtECInfo n_emlrtECI{
    1,           // nDims
    6,           // lineNo
    42,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo p_emlrtRTEI{
    28,                                                   // lineNo
    9,                                                    // colNo
    "colon",                                              // fName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\ops\\colon.m" // pName
};

static emlrtRTEInfo q_emlrtRTEI{
    6,           // lineNo
    42,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo r_emlrtRTEI{
    6,           // lineNo
    49,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo s_emlrtRTEI{
    6,           // lineNo
    12,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo t_emlrtRTEI{
    7,           // lineNo
    42,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo u_emlrtRTEI{
    7,           // lineNo
    49,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo v_emlrtRTEI{
    7,           // lineNo
    12,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo w_emlrtRTEI{
    8,           // lineNo
    59,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo x_emlrtRTEI{
    8,           // lineNo
    66,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo y_emlrtRTEI{
    8,           // lineNo
    12,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo ab_emlrtRTEI{
    9,           // lineNo
    48,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo bb_emlrtRTEI{
    9,           // lineNo
    55,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo cb_emlrtRTEI{
    12,          // lineNo
    1,           // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo db_emlrtRTEI{
    13,          // lineNo
    1,           // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo eb_emlrtRTEI{
    14,          // lineNo
    1,           // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo fb_emlrtRTEI{
    15,          // lineNo
    1,           // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo gb_emlrtRTEI{
    9,           // lineNo
    12,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo hb_emlrtRTEI{
    16,          // lineNo
    1,           // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo ib_emlrtRTEI{
    10,          // lineNo
    12,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRTEInfo rc_emlrtRTEI{
    9,           // lineNo
    46,          // colNo
    "Hessian2D", // fName
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" // pName
};

static emlrtRSInfo hd_emlrtRSI{
    76,                                                               // lineNo
    "eml_mtimes_helper",                                              // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\ops\\eml_mtimes_helper.m" // pathName
};

// Function Declarations
static void binary_expand_op(const emlrtStack &sp, const emlrtRSInfo in1,
                             coder::array<real_T, 2U> &in2,
                             const coder::array<real_T, 2U> &in3,
                             const coder::array<real_T, 2U> &in4);

static void binary_expand_op_3(const emlrtStack *sp,
                               coder::array<real_T, 2U> &in1,
                               const coder::array<real_T, 2U> &in2, real_T in3);

static void times(const emlrtStack &sp, coder::array<real_T, 2U> &in1,
                  const coder::array<real_T, 2U> &in2);

// Function Definitions
static void binary_expand_op(const emlrtStack &sp, const emlrtRSInfo in1,
                             coder::array<real_T, 2U> &in2,
                             const coder::array<real_T, 2U> &in3,
                             const coder::array<real_T, 2U> &in4)
{
  coder::array<real_T, 2U> b_in3;
  emlrtStack st;
  int32_T aux_0_1;
  int32_T aux_1_1;
  int32_T b_loop_ub;
  int32_T loop_ub;
  int32_T stride_0_0;
  int32_T stride_0_1;
  int32_T stride_1_0;
  int32_T stride_1_1;
  st.prev = &sp;
  st.tls = sp.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (in4.size(0) == 1) {
    loop_ub = in3.size(0);
  } else {
    loop_ub = in4.size(0);
  }
  if (in4.size(1) == 1) {
    b_loop_ub = in3.size(1);
  } else {
    b_loop_ub = in4.size(1);
  }
  b_in3.set_size(&gb_emlrtRTEI, &sp, loop_ub, b_loop_ub);
  stride_0_0 = (in3.size(0) != 1);
  stride_0_1 = (in3.size(1) != 1);
  stride_1_0 = (in4.size(0) != 1);
  stride_1_1 = (in4.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (int32_T i{0}; i < b_loop_ub; i++) {
    for (int32_T i1{0}; i1 < loop_ub; i1++) {
      b_in3[i1 + b_in3.size(0) * i] =
          in3[i1 * stride_0_0 + in3.size(0) * aux_0_1] *
          in4[i1 * stride_1_0 + in4.size(0) * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  st.site = const_cast<emlrtRSInfo *>(&in1);
  coder::imfilter(st, in2, b_in3);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

static void binary_expand_op_3(const emlrtStack *sp,
                               coder::array<real_T, 2U> &in1,
                               const coder::array<real_T, 2U> &in2, real_T in3)
{
  coder::array<real_T, 2U> b_in1;
  real_T d;
  int32_T aux_0_1;
  int32_T aux_1_1;
  int32_T b_loop_ub;
  int32_T loop_ub;
  int32_T stride_0_0;
  int32_T stride_0_1;
  int32_T stride_1_0;
  int32_T stride_1_1;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)sp);
  d = 2.0 * in3;
  if (in2.size(0) == 1) {
    loop_ub = in1.size(0);
  } else {
    loop_ub = in2.size(0);
  }
  if (in2.size(1) == 1) {
    b_loop_ub = in1.size(1);
  } else {
    b_loop_ub = in2.size(1);
  }
  b_in1.set_size(&rc_emlrtRTEI, sp, loop_ub, b_loop_ub);
  stride_0_0 = (in1.size(0) != 1);
  stride_0_1 = (in1.size(1) != 1);
  stride_1_0 = (in2.size(0) != 1);
  stride_1_1 = (in2.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (int32_T i{0}; i < b_loop_ub; i++) {
    for (int32_T i1{0}; i1 < loop_ub; i1++) {
      b_in1[i1 + b_in1.size(0) * i] =
          -(in1[i1 * stride_0_0 + in1.size(0) * aux_0_1] +
            in2[i1 * stride_1_0 + in2.size(0) * aux_1_1]) /
          d;
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  in1.set_size(&rc_emlrtRTEI, sp, loop_ub, b_loop_ub);
  for (int32_T i{0}; i < b_loop_ub; i++) {
    for (int32_T i1{0}; i1 < loop_ub; i1++) {
      in1[i1 + in1.size(0) * i] = b_in1[i1 + b_in1.size(0) * i];
    }
  }
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)sp);
}

static void times(const emlrtStack &sp, coder::array<real_T, 2U> &in1,
                  const coder::array<real_T, 2U> &in2)
{
  coder::array<real_T, 2U> b_in1;
  int32_T aux_0_1;
  int32_T aux_1_1;
  int32_T b_loop_ub;
  int32_T loop_ub;
  int32_T stride_0_0;
  int32_T stride_0_1;
  int32_T stride_1_0;
  int32_T stride_1_1;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  if (in2.size(0) == 1) {
    loop_ub = in1.size(0);
  } else {
    loop_ub = in2.size(0);
  }
  if (in2.size(1) == 1) {
    b_loop_ub = in1.size(1);
  } else {
    b_loop_ub = in2.size(1);
  }
  b_in1.set_size(&y_emlrtRTEI, &sp, loop_ub, b_loop_ub);
  stride_0_0 = (in1.size(0) != 1);
  stride_0_1 = (in1.size(1) != 1);
  stride_1_0 = (in2.size(0) != 1);
  stride_1_1 = (in2.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (int32_T i{0}; i < b_loop_ub; i++) {
    for (int32_T i1{0}; i1 < loop_ub; i1++) {
      b_in1[i1 + b_in1.size(0) * i] =
          in1[i1 * stride_0_0 + in1.size(0) * aux_0_1] *
          in2[i1 * stride_1_0 + in2.size(0) * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  in1.set_size(&y_emlrtRTEI, &sp, loop_ub, b_loop_ub);
  for (int32_T i{0}; i < b_loop_ub; i++) {
    for (int32_T i1{0}; i1 < loop_ub; i1++) {
      in1[i1 + in1.size(0) * i] = b_in1[i1 + b_in1.size(0) * i];
    }
  }
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

void Hessian2D(const emlrtStack *sp, const coder::array<real_T, 2U> &b_I,
               real_T Sigma, coder::array<real_T, 2U> &Dx,
               coder::array<real_T, 2U> &Dy, coder::array<real_T, 2U> &Dxx,
               coder::array<real_T, 2U> &Dxy, coder::array<real_T, 2U> &Dyy)
{
  __m128d r3;
  __m128d r4;
  coder::array<real_T, 2U> DGaussxx;
  coder::array<real_T, 2U> X;
  coder::array<real_T, 2U> Y;
  coder::array<real_T, 2U> r;
  coder::array<real_T, 2U> r1;
  coder::array<real_T, 2U> r2;
  coder::array<real_T, 2U> r5;
  coder::array<real_T, 2U> r6;
  coder::array<real_T, 2U> r7;
  coder::array<real_T, 2U> y;
  emlrtStack b_st;
  emlrtStack st;
  real_T a_tmp;
  real_T c_tmp;
  real_T y_tmp;
  int32_T b_loop_ub_tmp;
  int32_T loop_ub;
  int32_T loop_ub_tmp;
  int32_T scalarLB;
  int32_T vectorUB;
  int32_T vectorUB_tmp;
  boolean_T b;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)sp);
  covrtLogFcn(&emlrtCoverageInstance, 0, 0);
  covrtLogBasicBlock(&emlrtCoverageInstance, 0, 0);
  // 构造高斯模板
  covrtLogIf(&emlrtCoverageInstance, 0, 0, 0, false);
  covrtLogBasicBlock(&emlrtCoverageInstance, 0, 2);
  st.site = &emlrtRSI;
  y_tmp = muDoubleScalarRound(3.0 * Sigma);
  b_st.site = &k_emlrtRSI;
  if (muDoubleScalarIsNaN(-y_tmp) || muDoubleScalarIsNaN(y_tmp)) {
    y.set_size(&p_emlrtRTEI, &b_st, 1, 1);
    y[0] = rtNaN;
  } else if (y_tmp < -y_tmp) {
    y.set_size(&p_emlrtRTEI, &b_st, 1, 0);
  } else if ((muDoubleScalarIsInf(-y_tmp) || muDoubleScalarIsInf(y_tmp)) &&
             (-y_tmp == y_tmp)) {
    y.set_size(&p_emlrtRTEI, &b_st, 1, 1);
    y[0] = rtNaN;
  } else {
    loop_ub = static_cast<int32_T>(y_tmp - (-y_tmp));
    y.set_size(&p_emlrtRTEI, &b_st, 1, loop_ub + 1);
    for (int32_T i{0}; i <= loop_ub; i++) {
      y[i] = -y_tmp + static_cast<real_T>(i);
    }
  }
  st.site = &emlrtRSI;
  coder::ndgrid(st, y, X, Y);
  st.site = &b_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  r.set_size(&q_emlrtRTEI, &b_st, X.size(0), X.size(1));
  loop_ub_tmp = X.size(0) * X.size(1);
  for (int32_T i{0}; i < loop_ub_tmp; i++) {
    y_tmp = X[i];
    r[i] = y_tmp * y_tmp;
  }
  st.site = &b_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  r1.set_size(&r_emlrtRTEI, &b_st, Y.size(0), Y.size(1));
  b_loop_ub_tmp = Y.size(0) * Y.size(1);
  for (int32_T i{0}; i < b_loop_ub_tmp; i++) {
    y_tmp = Y[i];
    r1[i] = y_tmp * y_tmp;
  }
  b = ((X.size(0) != Y.size(0)) && ((X.size(0) != 1) && (Y.size(0) != 1)));
  if (b) {
    emlrtDimSizeImpxCheckR2021b(X.size(0), Y.size(0), &n_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  if ((X.size(1) != Y.size(1)) && ((X.size(1) != 1) && (Y.size(1) != 1))) {
    emlrtDimSizeImpxCheckR2021b(X.size(1), Y.size(1), &m_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &b_emlrtRSI;
  a_tmp = 1.0 / (6.2832 * muDoubleScalarPower(Sigma, 4.0));
  r2.set_size(&s_emlrtRTEI, sp, X.size(0), X.size(1));
  loop_ub = (loop_ub_tmp / 2) << 1;
  vectorUB_tmp = loop_ub - 2;
  for (int32_T i{0}; i <= vectorUB_tmp; i += 2) {
    r3 = _mm_loadu_pd(&X[i]);
    _mm_storeu_pd(&r2[i], _mm_mul_pd(_mm_set1_pd(a_tmp),
                                     _mm_mul_pd(r3, _mm_set1_pd(-1.0))));
  }
  for (int32_T i{loop_ub}; i < loop_ub_tmp; i++) {
    r2[i] = a_tmp * -X[i];
  }
  st.site = &b_emlrtRSI;
  c_tmp = Sigma * Sigma;
  b = ((r.size(0) == r1.size(0)) && (r.size(1) == r1.size(1)));
  if (b) {
    y_tmp = 2.0 * c_tmp;
    for (int32_T i{0}; i <= vectorUB_tmp; i += 2) {
      r3 = _mm_loadu_pd(&r[i]);
      r4 = _mm_loadu_pd(&r1[i]);
      _mm_storeu_pd(
          &r[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r3, r4), _mm_set1_pd(-1.0)),
                            _mm_set1_pd(y_tmp)));
    }
    for (int32_T i{loop_ub}; i < loop_ub_tmp; i++) {
      r[i] = -(r[i] + r1[i]) / y_tmp;
    }
  } else {
    binary_expand_op_3(sp, r, r1, c_tmp);
  }
  st.site = &b_emlrtRSI;
  coder::b_exp(st, r);
  if ((r2.size(0) != r.size(0)) && ((r2.size(0) != 1) && (r.size(0) != 1))) {
    emlrtDimSizeImpxCheckR2021b(r2.size(0), r.size(0), &l_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  if ((r2.size(1) != r.size(1)) && ((r2.size(1) != 1) && (r.size(1) != 1))) {
    emlrtDimSizeImpxCheckR2021b(r2.size(1), r.size(1), &k_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &c_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  r1.set_size(&t_emlrtRTEI, &b_st, X.size(0), X.size(1));
  for (int32_T i{0}; i < loop_ub_tmp; i++) {
    y_tmp = X[i];
    r1[i] = y_tmp * y_tmp;
  }
  st.site = &c_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  r5.set_size(&u_emlrtRTEI, &b_st, Y.size(0), Y.size(1));
  for (int32_T i{0}; i < b_loop_ub_tmp; i++) {
    y_tmp = Y[i];
    r5[i] = y_tmp * y_tmp;
  }
  if ((X.size(1) != Y.size(1)) && ((X.size(1) != 1) && (Y.size(1) != 1))) {
    emlrtDimSizeImpxCheckR2021b(X.size(1), Y.size(1), &j_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &c_emlrtRSI;
  r6.set_size(&v_emlrtRTEI, sp, Y.size(0), Y.size(1));
  scalarLB = (b_loop_ub_tmp / 2) << 1;
  vectorUB = scalarLB - 2;
  for (int32_T i{0}; i <= vectorUB; i += 2) {
    r3 = _mm_loadu_pd(&Y[i]);
    _mm_storeu_pd(&r6[i], _mm_mul_pd(_mm_set1_pd(a_tmp),
                                     _mm_mul_pd(r3, _mm_set1_pd(-1.0))));
  }
  for (int32_T i{scalarLB}; i < b_loop_ub_tmp; i++) {
    r6[i] = a_tmp * -Y[i];
  }
  st.site = &c_emlrtRSI;
  if (b) {
    y_tmp = 2.0 * c_tmp;
    for (int32_T i{0}; i <= vectorUB_tmp; i += 2) {
      r3 = _mm_loadu_pd(&r1[i]);
      r4 = _mm_loadu_pd(&r5[i]);
      _mm_storeu_pd(
          &r1[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r3, r4), _mm_set1_pd(-1.0)),
                             _mm_set1_pd(y_tmp)));
    }
    for (int32_T i{loop_ub}; i < loop_ub_tmp; i++) {
      r1[i] = -(r1[i] + r5[i]) / y_tmp;
    }
  } else {
    binary_expand_op_3(sp, r1, r5, c_tmp);
  }
  st.site = &c_emlrtRSI;
  coder::b_exp(st, r1);
  if ((r6.size(0) != r1.size(0)) && ((r6.size(0) != 1) && (r1.size(0) != 1))) {
    emlrtDimSizeImpxCheckR2021b(r6.size(0), r1.size(0), &i_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  if ((r6.size(1) != r1.size(1)) && ((r6.size(1) != 1) && (r1.size(1) != 1))) {
    emlrtDimSizeImpxCheckR2021b(r6.size(1), r1.size(1), &h_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &d_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  r5.set_size(&w_emlrtRTEI, &b_st, X.size(0), X.size(1));
  for (int32_T i{0}; i < loop_ub_tmp; i++) {
    y_tmp = X[i];
    r5[i] = y_tmp * y_tmp;
  }
  st.site = &d_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  r7.set_size(&x_emlrtRTEI, &b_st, Y.size(0), Y.size(1));
  for (int32_T i{0}; i < b_loop_ub_tmp; i++) {
    y_tmp = Y[i];
    r7[i] = y_tmp * y_tmp;
  }
  if ((X.size(1) != Y.size(1)) && ((X.size(1) != 1) && (Y.size(1) != 1))) {
    emlrtDimSizeImpxCheckR2021b(X.size(1), Y.size(1), &g_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &d_emlrtRSI;
  st.site = &d_emlrtRSI;
  st.site = &d_emlrtRSI;
  DGaussxx.set_size(&y_emlrtRTEI, sp, X.size(0), X.size(1));
  for (int32_T i{0}; i < loop_ub_tmp; i++) {
    y_tmp = X[i];
    DGaussxx[i] = a_tmp * (y_tmp * y_tmp / c_tmp - 1.0);
  }
  st.site = &d_emlrtRSI;
  if (b) {
    y_tmp = 2.0 * c_tmp;
    for (int32_T i{0}; i <= vectorUB_tmp; i += 2) {
      r3 = _mm_loadu_pd(&r5[i]);
      r4 = _mm_loadu_pd(&r7[i]);
      _mm_storeu_pd(
          &r5[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r3, r4), _mm_set1_pd(-1.0)),
                             _mm_set1_pd(y_tmp)));
    }
    for (int32_T i{loop_ub}; i < loop_ub_tmp; i++) {
      r5[i] = -(r5[i] + r7[i]) / y_tmp;
    }
  } else {
    binary_expand_op_3(sp, r5, r7, c_tmp);
  }
  st.site = &d_emlrtRSI;
  coder::b_exp(st, r5);
  if ((X.size(0) != r5.size(0)) && ((X.size(0) != 1) && (r5.size(0) != 1))) {
    emlrtDimSizeImpxCheckR2021b(X.size(0), r5.size(0), &f_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  if ((X.size(1) != r5.size(1)) && ((X.size(1) != 1) && (r5.size(1) != 1))) {
    emlrtDimSizeImpxCheckR2021b(X.size(1), r5.size(1), &e_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  if ((DGaussxx.size(0) == r5.size(0)) && (DGaussxx.size(1) == r5.size(1))) {
    for (int32_T i{0}; i <= vectorUB_tmp; i += 2) {
      r3 = _mm_loadu_pd(&DGaussxx[i]);
      r4 = _mm_loadu_pd(&r5[i]);
      _mm_storeu_pd(&DGaussxx[i], _mm_mul_pd(r3, r4));
    }
    for (int32_T i{loop_ub}; i < loop_ub_tmp; i++) {
      DGaussxx[i] = DGaussxx[i] * r5[i];
    }
  } else {
    st.site = &d_emlrtRSI;
    times(st, DGaussxx, r5);
  }
  if ((X.size(1) != Y.size(1)) && ((X.size(1) != 1) && (Y.size(1) != 1))) {
    emlrtDimSizeImpxCheckR2021b(X.size(1), Y.size(1), &d_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &e_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  r5.set_size(&ab_emlrtRTEI, &b_st, X.size(0), X.size(1));
  for (int32_T i{0}; i < loop_ub_tmp; i++) {
    y_tmp = X[i];
    r5[i] = y_tmp * y_tmp;
  }
  st.site = &e_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  r7.set_size(&bb_emlrtRTEI, &b_st, Y.size(0), Y.size(1));
  for (int32_T i{0}; i < b_loop_ub_tmp; i++) {
    y_tmp = Y[i];
    r7[i] = y_tmp * y_tmp;
  }
  if ((X.size(1) != Y.size(1)) && ((X.size(1) != 1) && (Y.size(1) != 1))) {
    emlrtDimSizeImpxCheckR2021b(X.size(1), Y.size(1), &c_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &e_emlrtRSI;
  y_tmp = 1.0 / (6.2832 * muDoubleScalarPower(Sigma, 6.0));
  if (b) {
    for (int32_T i{0}; i <= vectorUB_tmp; i += 2) {
      r3 = _mm_loadu_pd(&X[i]);
      r4 = _mm_loadu_pd(&Y[i]);
      _mm_storeu_pd(&X[i], _mm_mul_pd(_mm_set1_pd(y_tmp), _mm_mul_pd(r3, r4)));
    }
    for (int32_T i{loop_ub}; i < loop_ub_tmp; i++) {
      X[i] = y_tmp * (X[i] * Y[i]);
    }
  } else {
    st.site = &hd_emlrtRSI;
    binary_expand_op_4(st, X, y_tmp, Y);
  }
  st.site = &e_emlrtRSI;
  if (b) {
    y_tmp = 2.0 * c_tmp;
    for (int32_T i{0}; i <= vectorUB_tmp; i += 2) {
      r3 = _mm_loadu_pd(&r5[i]);
      r4 = _mm_loadu_pd(&r7[i]);
      _mm_storeu_pd(
          &r5[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r3, r4), _mm_set1_pd(-1.0)),
                             _mm_set1_pd(y_tmp)));
    }
    for (int32_T i{loop_ub}; i < loop_ub_tmp; i++) {
      r5[i] = -(r5[i] + r7[i]) / y_tmp;
    }
  } else {
    binary_expand_op_3(sp, r5, r7, c_tmp);
  }
  st.site = &e_emlrtRSI;
  coder::b_exp(st, r5);
  if ((X.size(0) != r5.size(0)) && ((X.size(0) != 1) && (r5.size(0) != 1))) {
    emlrtDimSizeImpxCheckR2021b(X.size(0), r5.size(0), &b_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  if ((X.size(1) != r5.size(1)) && ((X.size(1) != 1) && (r5.size(1) != 1))) {
    emlrtDimSizeImpxCheckR2021b(X.size(1), r5.size(1), &emlrtECI,
                                (emlrtConstCTX)sp);
  }
  // 卷积
  Dx.set_size(&cb_emlrtRTEI, sp, b_I.size(0), b_I.size(1));
  loop_ub_tmp = b_I.size(0) * b_I.size(1);
  for (int32_T i{0}; i < loop_ub_tmp; i++) {
    Dx[i] = b_I[i];
  }
  if ((r2.size(0) == r.size(0)) && (r2.size(1) == r.size(1))) {
    r7.set_size(&s_emlrtRTEI, sp, r2.size(0), r2.size(1));
    loop_ub = r2.size(0) * r2.size(1);
    scalarLB = (loop_ub / 2) << 1;
    vectorUB = scalarLB - 2;
    for (int32_T i{0}; i <= vectorUB; i += 2) {
      r3 = _mm_loadu_pd(&r2[i]);
      r4 = _mm_loadu_pd(&r[i]);
      _mm_storeu_pd(&r7[i], _mm_mul_pd(r3, r4));
    }
    for (int32_T i{scalarLB}; i < loop_ub; i++) {
      r7[i] = r2[i] * r[i];
    }
    st.site = &f_emlrtRSI;
    coder::imfilter(st, Dx, r7);
  } else {
    st.site = &f_emlrtRSI;
    binary_expand_op(st, f_emlrtRSI, Dx, r2, r);
  }
  Dy.set_size(&db_emlrtRTEI, sp, b_I.size(0), b_I.size(1));
  for (int32_T i{0}; i < loop_ub_tmp; i++) {
    Dy[i] = b_I[i];
  }
  if ((r6.size(0) == r1.size(0)) && (r6.size(1) == r1.size(1))) {
    r.set_size(&v_emlrtRTEI, sp, r6.size(0), r6.size(1));
    loop_ub = r6.size(0) * r6.size(1);
    scalarLB = (loop_ub / 2) << 1;
    vectorUB = scalarLB - 2;
    for (int32_T i{0}; i <= vectorUB; i += 2) {
      r3 = _mm_loadu_pd(&r6[i]);
      r4 = _mm_loadu_pd(&r1[i]);
      _mm_storeu_pd(&r[i], _mm_mul_pd(r3, r4));
    }
    for (int32_T i{scalarLB}; i < loop_ub; i++) {
      r[i] = r6[i] * r1[i];
    }
    st.site = &g_emlrtRSI;
    coder::imfilter(st, Dy, r);
  } else {
    st.site = &g_emlrtRSI;
    binary_expand_op(st, g_emlrtRSI, Dy, r6, r1);
  }
  Dxx.set_size(&eb_emlrtRTEI, sp, b_I.size(0), b_I.size(1));
  for (int32_T i{0}; i < loop_ub_tmp; i++) {
    Dxx[i] = b_I[i];
  }
  st.site = &h_emlrtRSI;
  coder::imfilter(st, Dxx, DGaussxx);
  Dxy.set_size(&fb_emlrtRTEI, sp, b_I.size(0), b_I.size(1));
  for (int32_T i{0}; i < loop_ub_tmp; i++) {
    Dxy[i] = b_I[i];
  }
  if ((X.size(0) == r5.size(0)) && (X.size(1) == r5.size(1))) {
    Y.set_size(&gb_emlrtRTEI, sp, X.size(0), X.size(1));
    loop_ub = X.size(0) * X.size(1);
    scalarLB = (loop_ub / 2) << 1;
    vectorUB = scalarLB - 2;
    for (int32_T i{0}; i <= vectorUB; i += 2) {
      r3 = _mm_loadu_pd(&X[i]);
      r4 = _mm_loadu_pd(&r5[i]);
      _mm_storeu_pd(&Y[i], _mm_mul_pd(r3, r4));
    }
    for (int32_T i{scalarLB}; i < loop_ub; i++) {
      Y[i] = X[i] * r5[i];
    }
    st.site = &i_emlrtRSI;
    coder::imfilter(st, Dxy, Y);
  } else {
    st.site = &i_emlrtRSI;
    binary_expand_op(st, i_emlrtRSI, Dxy, X, r5);
  }
  Dyy.set_size(&hb_emlrtRTEI, sp, b_I.size(0), b_I.size(1));
  for (int32_T i{0}; i < loop_ub_tmp; i++) {
    Dyy[i] = b_I[i];
  }
  loop_ub = DGaussxx.size(1);
  b_loop_ub_tmp = DGaussxx.size(0);
  Y.set_size(&ib_emlrtRTEI, sp, DGaussxx.size(1), DGaussxx.size(0));
  for (int32_T i{0}; i < b_loop_ub_tmp; i++) {
    for (vectorUB_tmp = 0; vectorUB_tmp < loop_ub; vectorUB_tmp++) {
      Y[vectorUB_tmp + Y.size(0) * i] =
          DGaussxx[i + DGaussxx.size(0) * vectorUB_tmp];
    }
  }
  st.site = &j_emlrtRSI;
  coder::imfilter(st, Dyy, Y);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)sp);
}

// End of code generation (Hessian2D.cpp)
