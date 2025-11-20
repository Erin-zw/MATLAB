//
// imfilter.cpp
//
// Code generation for function 'imfilter'
//

// Include files
#include "imfilter.h"
#include "Hessian2D_data.h"
#include "all.h"
#include "combineVectorElements.h"
#include "diag.h"
#include "eml_int_forloop_overflow_check.h"
#include "indexShapeCheck.h"
#include "rt_nonfinite.h"
#include "svd.h"
#include "coder_array.h"
#include "libmwimfilter.h"
#include "libmwippfilter.h"
#include "mwmathutil.h"
#include <emmintrin.h>

// Variable Definitions
static emlrtRSInfo t_emlrtRSI{
    59,                                                    // lineNo
    "imfilter",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo u_emlrtRSI{
    63,                                                    // lineNo
    "imfilter",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo v_emlrtRSI{
    68,                                                    // lineNo
    "imfilter",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo w_emlrtRSI{
    70,                                                    // lineNo
    "imfilter",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo x_emlrtRSI{
    71,                                                    // lineNo
    "imfilter",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo y_emlrtRSI{
    72,                                                    // lineNo
    "imfilter",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo ab_emlrtRSI{
    88,                                                    // lineNo
    "imfilter",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo bb_emlrtRSI{
    92,                                                    // lineNo
    "imfilter",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo cb_emlrtRSI{
    109,                                                   // lineNo
    "imfilter",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo db_emlrtRSI{
    121,                                                   // lineNo
    "imfilter",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo eb_emlrtRSI{
    708,                                                   // lineNo
    "isSeparable",                                         // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo fb_emlrtRSI{
    711,                                                   // lineNo
    "isSeparable",                                         // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo gb_emlrtRSI{
    714,                                                   // lineNo
    "isSeparable",                                         // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo hb_emlrtRSI{
    715,                                                   // lineNo
    "isSeparable",                                         // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo ib_emlrtRSI{
    716,                                                   // lineNo
    "isSeparable",                                         // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo ec_emlrtRSI{
    15,                                                     // lineNo
    "max",                                                  // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\datafun\\max.m" // pathName
};

static emlrtRSInfo fc_emlrtRSI{
    44,                                                            // lineNo
    "minOrMax",                                                    // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\minOrMax.m" // pathName
};

static emlrtRSInfo gc_emlrtRSI{
    79,                                                            // lineNo
    "maximum",                                                     // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\minOrMax.m" // pathName
};

static emlrtRSInfo hc_emlrtRSI{
    190,             // lineNo
    "unaryMinOrMax", // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\unaryMinOrMax.m" // pathName
};

static emlrtRSInfo ic_emlrtRSI{
    901,                    // lineNo
    "maxRealVectorOmitNaN", // fcnName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\unaryMinOrMax.m" // pathName
};

static emlrtRSInfo
    jc_emlrtRSI{
        73,                      // lineNo
        "vectorMinOrMaxInPlace", // fcnName
        "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+"
        "internal\\vectorMinOrMaxInPlace.m" // pathName
    };

static emlrtRSInfo
    kc_emlrtRSI{
        65,                      // lineNo
        "vectorMinOrMaxInPlace", // fcnName
        "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+"
        "internal\\vectorMinOrMaxInPlace.m" // pathName
    };

static emlrtRSInfo
    lc_emlrtRSI{
        114,         // lineNo
        "findFirst", // fcnName
        "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+"
        "internal\\vectorMinOrMaxInPlace.m" // pathName
    };

static emlrtRSInfo
    mc_emlrtRSI{
        131,                        // lineNo
        "minOrMaxRealVectorKernel", // fcnName
        "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+"
        "internal\\vectorMinOrMaxInPlace.m" // pathName
    };

static emlrtRSInfo nc_emlrtRSI{
    15,                                                     // lineNo
    "sum",                                                  // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\datafun\\sum.m" // pathName
};

static emlrtRSInfo oc_emlrtRSI{
    99,        // lineNo
    "sumprod", // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\datafun\\private\\sumprod.m" // pathName
};

static emlrtRSInfo rc_emlrtRSI{
    881,                                                   // lineNo
    "padImage",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo sc_emlrtRSI{
    20,                                                    // lineNo
    "padarray",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m" // pathName
};

static emlrtRSInfo tc_emlrtRSI{
    77,                                                    // lineNo
    "padarray",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m" // pathName
};

static emlrtRSInfo uc_emlrtRSI{
    91,                                                    // lineNo
    "padarray",                                            // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m" // pathName
};

static emlrtRSInfo vc_emlrtRSI{
    93,                   // lineNo
    "validateattributes", // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\lang\\validateattributes.m" // pathName
};

static emlrtRSInfo wc_emlrtRSI{
    38,                                                      // lineNo
    "repmat",                                                // fcnName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\elmat\\repmat.m" // pathName
};

static emlrtRSInfo xc_emlrtRSI{
    685,                                                   // lineNo
    "ConstantPad",                                         // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m" // pathName
};

static emlrtRSInfo yc_emlrtRSI{
    700,                                                   // lineNo
    "ConstantPad",                                         // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m" // pathName
};

static emlrtRSInfo ad_emlrtRSI{
    950,                                                   // lineNo
    "filterPartOrWhole",                                   // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo bd_emlrtRSI{
    1021,                                                  // lineNo
    "imfiltercore",                                        // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo cd_emlrtRSI{
    1049,                                                  // lineNo
    "imfiltercoreAlgo",                                    // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo dd_emlrtRSI{
    1061,                                                  // lineNo
    "imfiltercoreAlgo",                                    // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRSInfo ed_emlrtRSI{
    931,                                                   // lineNo
    "filterPartOrWhole",                                   // fcnName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pathName
};

static emlrtRTEInfo f_emlrtRTEI{
    64,                   // lineNo
    15,                   // colNo
    "assertValidSizeArg", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\assertValidSizeArg.m" // pName
};

static emlrtRTEInfo g_emlrtRTEI{
    49,                   // lineNo
    19,                   // colNo
    "assertValidSizeArg", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\assertValidSizeArg.m" // pName
};

static emlrtRTEInfo h_emlrtRTEI{
    13,                // lineNo
    37,                // colNo
    "validateinteger", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+"
    "valattr\\validateinteger.m" // pName
};

static emlrtRTEInfo i_emlrtRTEI{
    14,                    // lineNo
    37,                    // colNo
    "validatenonnegative", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+"
    "valattr\\validatenonnegative.m" // pName
};

static emlrtRTEInfo j_emlrtRTEI{
    14,               // lineNo
    37,               // colNo
    "validatenonnan", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\+"
    "valattr\\validatenonnan.m" // pName
};

static emlrtBCInfo emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    680,                                                    // lineNo
    19,                                                     // colNo
    "",                                                     // aName
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo b_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    680,                                                    // lineNo
    21,                                                     // colNo
    "",                                                     // aName
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo c_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    687,                                                    // lineNo
    19,                                                     // colNo
    "",                                                     // aName
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo d_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    687,                                                    // lineNo
    21,                                                     // colNo
    "",                                                     // aName
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo e_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    694,                                                    // lineNo
    19,                                                     // colNo
    "",                                                     // aName
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo f_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    694,                                                    // lineNo
    21,                                                     // colNo
    "",                                                     // aName
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo g_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    724,                                                    // lineNo
    102,                                                    // colNo
    "",                                                     // aName
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo h_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    724,                                                    // lineNo
    104,                                                    // colNo
    "",                                                     // aName
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo i_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    724,                                                    // lineNo
    19,                                                     // colNo
    "",                                                     // aName
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo j_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    724,                                                    // lineNo
    58,                                                     // colNo
    "",                                                     // aName
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo k_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    701,                                                    // lineNo
    19,                                                     // colNo
    "",                                                     // aName
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo l_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    701,                                                    // lineNo
    21,                                                     // colNo
    "",                                                     // aName
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    0                                                       // checkKind
};

static emlrtDCInfo emlrtDCI{
    41,                                                       // lineNo
    14,                                                       // colNo
    "repmat",                                                 // fName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\elmat\\repmat.m", // pName
    4                                                         // checkKind
};

static emlrtDCInfo b_emlrtDCI{
    533,                                                    // lineNo
    35,                                                     // colNo
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    1                                                       // checkKind
};

static emlrtDCInfo c_emlrtDCI{
    533,                                                    // lineNo
    35,                                                     // colNo
    "ConstantPad",                                          // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m", // pName
    4                                                       // checkKind
};

static emlrtBCInfo m_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    928,                                                    // lineNo
    27,                                                     // colNo
    "",                                                     // aName
    "filterPartOrWhole",                                    // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo n_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    931,                                                    // lineNo
    23,                                                     // colNo
    "",                                                     // aName
    "filterPartOrWhole",                                    // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo o_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    71,                                                     // lineNo
    20,                                                     // colNo
    "",                                                     // aName
    "imfilter",                                             // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo p_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    71,                                                     // lineNo
    32,                                                     // colNo
    "",                                                     // aName
    "imfilter",                                             // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo q_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    72,                                                     // lineNo
    20,                                                     // colNo
    "",                                                     // aName
    "imfilter",                                             // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m", // pName
    0                                                       // checkKind
};

static emlrtBCInfo r_emlrtBCI{
    -1,                                                     // iFirst
    -1,                                                     // iLast
    72,                                                     // lineNo
    33,                                                     // colNo
    "",                                                     // aName
    "imfilter",                                             // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m", // pName
    0                                                       // checkKind
};

static emlrtRTEInfo n_emlrtRTEI{
    134,             // lineNo
    27,              // colNo
    "unaryMinOrMax", // fName
    "D:\\MATLAB\\toolbox\\eml\\eml\\+coder\\+internal\\unaryMinOrMax.m" // pName
};

static emlrtRTEInfo o_emlrtRTEI{
    13,                                                    // lineNo
    9,                                                     // colNo
    "sqrt",                                                // fName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\elfun\\sqrt.m" // pName
};

static emlrtRTEInfo gc_emlrtRTEI{
    533,                                                   // lineNo
    28,                                                    // colNo
    "padarray",                                            // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\padarray.m" // pName
};

static emlrtRTEInfo hc_emlrtRTEI{
    881,                                                   // lineNo
    5,                                                     // colNo
    "imfilter",                                            // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pName
};

static emlrtRTEInfo ic_emlrtRTEI{
    14,                                                        // lineNo
    5,                                                         // colNo
    "isfinite",                                                // fName
    "D:\\MATLAB\\toolbox\\eml\\lib\\matlab\\elmat\\isfinite.m" // pName
};

static emlrtRTEInfo jc_emlrtRTEI{
    716,                                                   // lineNo
    16,                                                    // colNo
    "imfilter",                                            // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pName
};

static emlrtRTEInfo kc_emlrtRTEI{
    922,                                                   // lineNo
    1,                                                     // colNo
    "imfilter",                                            // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pName
};

static emlrtRTEInfo lc_emlrtRTEI{
    1,                                                     // lineNo
    14,                                                    // colNo
    "imfilter",                                            // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pName
};

static emlrtRTEInfo mc_emlrtRTEI{
    1043,                                                  // lineNo
    26,                                                    // colNo
    "imfilter",                                            // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pName
};

static emlrtRTEInfo nc_emlrtRTEI{
    71,                                                    // lineNo
    9,                                                     // colNo
    "imfilter",                                            // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pName
};

static emlrtRTEInfo oc_emlrtRTEI{
    72,                                                    // lineNo
    9,                                                     // colNo
    "imfilter",                                            // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pName
};

static emlrtRTEInfo pc_emlrtRTEI{
    928,                                                   // lineNo
    9,                                                     // colNo
    "imfilter",                                            // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pName
};

static emlrtRTEInfo qc_emlrtRTEI{
    37,                                                    // lineNo
    5,                                                     // colNo
    "imfilter",                                            // fName
    "D:\\MATLAB\\toolbox\\images\\images\\eml\\imfilter.m" // pName
};

// Function Declarations
namespace coder {
static void padImage(const emlrtStack &sp, const array<real_T, 2U> &a_tmp,
                     const real_T pad[2], array<real_T, 2U> &a);

}

// Function Definitions
namespace coder {
static void padImage(const emlrtStack &sp, const array<real_T, 2U> &a_tmp,
                     const real_T pad[2], array<real_T, 2U> &a)
{
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack d_st;
  emlrtStack st;
  int32_T k;
  boolean_T exitg1;
  boolean_T p;
  st.prev = &sp;
  st.tls = sp.tls;
  st.site = &rc_emlrtRSI;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
  d_st.prev = &c_st;
  d_st.tls = c_st.tls;
  b_st.site = &sc_emlrtRSI;
  c_st.site = &vc_emlrtRSI;
  p = true;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 2)) {
    if (!muDoubleScalarIsNaN(pad[k])) {
      k++;
    } else {
      p = false;
      exitg1 = true;
    }
  }
  if (!p) {
    emlrtErrorWithMessageIdR2018a(
        &c_st, &j_emlrtRTEI, "Coder:toolbox:ValidateattributesexpectedNonNaN",
        "MATLAB:padarray:expectedNonNaN", 3, 4, 24, "input number 2, PADSIZE,");
  }
  c_st.site = &vc_emlrtRSI;
  p = true;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 2)) {
    if (!(pad[k] < 0.0)) {
      k++;
    } else {
      p = false;
      exitg1 = true;
    }
  }
  if (!p) {
    emlrtErrorWithMessageIdR2018a(
        &c_st, &i_emlrtRTEI,
        "Coder:toolbox:ValidateattributesexpectedNonnegative",
        "MATLAB:padarray:expectedNonnegative", 3, 4, 24,
        "input number 2, PADSIZE,");
  }
  c_st.site = &vc_emlrtRSI;
  p = true;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 2)) {
    if ((!muDoubleScalarIsInf(pad[k])) && (!muDoubleScalarIsNaN(pad[k])) &&
        (muDoubleScalarFloor(pad[k]) == pad[k])) {
      k++;
    } else {
      p = false;
      exitg1 = true;
    }
  }
  if (!p) {
    emlrtErrorWithMessageIdR2018a(
        &c_st, &h_emlrtRTEI, "Coder:toolbox:ValidateattributesexpectedInteger",
        "MATLAB:padarray:expectedInteger", 3, 4, 24,
        "input number 2, PADSIZE,");
  }
  if ((a_tmp.size(0) == 0) || (a_tmp.size(1) == 0)) {
    real_T varargin_1[2];
    real_T d;
    real_T sizeB_idx_0;
    real_T sizeB_idx_1;
    int32_T exitg2;
    boolean_T guard1;
    sizeB_idx_0 = static_cast<real_T>(a_tmp.size(0)) + 2.0 * pad[0];
    sizeB_idx_1 = static_cast<real_T>(a_tmp.size(1)) + 2.0 * pad[1];
    b_st.site = &tc_emlrtRSI;
    varargin_1[0] = sizeB_idx_0;
    varargin_1[1] = sizeB_idx_1;
    c_st.site = &wc_emlrtRSI;
    k = 0;
    guard1 = false;
    do {
      exitg2 = 0;
      if (k < 2) {
        if ((varargin_1[k] != varargin_1[k]) ||
            muDoubleScalarIsInf(varargin_1[k])) {
          guard1 = true;
          exitg2 = 1;
        } else {
          k++;
          guard1 = false;
        }
      } else {
        k = 0;
        exitg2 = 2;
      }
    } while (exitg2 == 0);
    if (exitg2 != 1) {
      exitg1 = false;
      while ((!exitg1) && (k < 2)) {
        if (varargin_1[k] > 2.147483647E+9) {
          guard1 = true;
          exitg1 = true;
        } else {
          k++;
        }
      }
    }
    if (guard1) {
      emlrtErrorWithMessageIdR2018a(
          &c_st, &g_emlrtRTEI,
          "Coder:toolbox:eml_assert_valid_size_arg_invalidSizeVector",
          "Coder:toolbox:eml_assert_valid_size_arg_invalidSizeVector", 4, 12,
          MIN_int32_T, 12, MAX_int32_T);
    }
    if (sizeB_idx_0 <= 0.0) {
      d = 0.0;
    } else {
      d = sizeB_idx_0;
    }
    if (sizeB_idx_1 <= 0.0) {
      d = 0.0;
    } else {
      d *= sizeB_idx_1;
    }
    if (!(d <= 2.147483647E+9)) {
      emlrtErrorWithMessageIdR2018a(&c_st, &f_emlrtRTEI,
                                    "Coder:MATLAB:pmaxsize",
                                    "Coder:MATLAB:pmaxsize", 0);
    }
    if (!(sizeB_idx_0 >= 0.0)) {
      emlrtNonNegativeCheckR2012b(sizeB_idx_0, &emlrtDCI, &b_st);
    }
    if (!(sizeB_idx_1 >= 0.0)) {
      emlrtNonNegativeCheckR2012b(sizeB_idx_1, &emlrtDCI, &b_st);
    }
    a.set_size(&hc_emlrtRTEI, &b_st, static_cast<int32_T>(sizeB_idx_0),
               static_cast<int32_T>(sizeB_idx_1));
    k = static_cast<int32_T>(sizeB_idx_0) * static_cast<int32_T>(sizeB_idx_1);
    for (int32_T i{0}; i < k; i++) {
      a[i] = 0.0;
    }
  } else {
    real_T sizeB_idx_0;
    real_T sizeB_idx_1;
    int32_T b;
    int32_T i;
    int32_T i1;
    int32_T i2;
    int32_T i3;
    b_st.site = &uc_emlrtRSI;
    sizeB_idx_0 = static_cast<real_T>(a_tmp.size(0)) + 2.0 * pad[0];
    if (!(sizeB_idx_0 >= 0.0)) {
      emlrtNonNegativeCheckR2012b(sizeB_idx_0, &c_emlrtDCI, &b_st);
    }
    if (sizeB_idx_0 != static_cast<int32_T>(muDoubleScalarFloor(sizeB_idx_0))) {
      emlrtIntegerCheckR2012b(sizeB_idx_0, &b_emlrtDCI, &b_st);
    }
    sizeB_idx_1 = static_cast<real_T>(a_tmp.size(1)) + 2.0 * pad[1];
    if (!(sizeB_idx_1 >= 0.0)) {
      emlrtNonNegativeCheckR2012b(sizeB_idx_1, &c_emlrtDCI, &b_st);
    }
    if (sizeB_idx_1 != static_cast<int32_T>(muDoubleScalarFloor(sizeB_idx_1))) {
      emlrtIntegerCheckR2012b(sizeB_idx_1, &b_emlrtDCI, &b_st);
    }
    a.set_size(&gc_emlrtRTEI, &b_st, static_cast<int32_T>(sizeB_idx_0),
               static_cast<int32_T>(sizeB_idx_1));
    i = static_cast<int32_T>(pad[1]);
    for (int32_T j{0}; j < i; j++) {
      i1 = a.size(0);
      for (int32_T b_i{0}; b_i < i1; b_i++) {
        if (b_i + 1 > a.size(0)) {
          emlrtDynamicBoundsCheckR2012b(b_i + 1, 1, a.size(0), &emlrtBCI,
                                        &b_st);
        }
        if ((static_cast<int32_T>(static_cast<uint32_T>(j) + 1U) < 1) ||
            (static_cast<int32_T>(static_cast<uint32_T>(j) + 1U) > a.size(1))) {
          emlrtDynamicBoundsCheckR2012b(
              static_cast<int32_T>(static_cast<uint32_T>(j) + 1U), 1, a.size(1),
              &b_emlrtBCI, &b_st);
        }
        a[b_i + a.size(0) * j] = 0.0;
      }
    }
    k = (a_tmp.size(1) + static_cast<int32_T>(pad[1])) + 1;
    b = a.size(1);
    c_st.site = &xc_emlrtRSI;
    if ((k <= a.size(1)) && (a.size(1) > 2147483646)) {
      d_st.site = &l_emlrtRSI;
      check_forloop_overflow_error(d_st);
    }
    for (int32_T j{k}; j <= b; j++) {
      i1 = a.size(0);
      for (int32_T b_i{0}; b_i < i1; b_i++) {
        if (b_i + 1 > a.size(0)) {
          emlrtDynamicBoundsCheckR2012b(b_i + 1, 1, a.size(0), &c_emlrtBCI,
                                        &b_st);
        }
        if ((j < 1) || (j > a.size(1))) {
          emlrtDynamicBoundsCheckR2012b(j, 1, a.size(1), &d_emlrtBCI, &b_st);
        }
        a[b_i + a.size(0) * (j - 1)] = 0.0;
      }
    }
    i1 = a_tmp.size(1);
    i2 = static_cast<int32_T>(pad[0]);
    for (int32_T j{0}; j < i1; j++) {
      for (int32_T b_i{0}; b_i < i2; b_i++) {
        if ((static_cast<int32_T>(static_cast<uint32_T>(b_i) + 1U) < 1) ||
            (static_cast<int32_T>(static_cast<uint32_T>(b_i) + 1U) >
             a.size(0))) {
          emlrtDynamicBoundsCheckR2012b(
              static_cast<int32_T>(static_cast<uint32_T>(b_i) + 1U), 1,
              a.size(0), &e_emlrtBCI, &b_st);
        }
        i3 = (j + i) + 1;
        if ((i3 < 1) || (i3 > a.size(1))) {
          emlrtDynamicBoundsCheckR2012b(i3, 1, a.size(1), &f_emlrtBCI, &b_st);
        }
        a[b_i + a.size(0) * (i3 - 1)] = 0.0;
      }
    }
    k = (static_cast<int32_T>(pad[0]) + a_tmp.size(0)) + 1;
    for (int32_T j{0}; j < i1; j++) {
      b = a.size(0);
      c_st.site = &yc_emlrtRSI;
      if ((k <= a.size(0)) && (a.size(0) > 2147483646)) {
        d_st.site = &l_emlrtRSI;
        check_forloop_overflow_error(d_st);
      }
      for (int32_T b_i{k}; b_i <= b; b_i++) {
        if ((b_i < 1) || (b_i > a.size(0))) {
          emlrtDynamicBoundsCheckR2012b(b_i, 1, a.size(0), &k_emlrtBCI, &b_st);
        }
        i3 = (j + i) + 1;
        if ((i3 < 1) || (i3 > a.size(1))) {
          emlrtDynamicBoundsCheckR2012b(i3, 1, a.size(1), &l_emlrtBCI, &b_st);
        }
        a[(b_i + a.size(0) * (i3 - 1)) - 1] = 0.0;
      }
    }
    i3 = a_tmp.size(0);
    for (int32_T j{0}; j < i1; j++) {
      k = (j + i) + 1;
      for (int32_T b_i{0}; b_i < i3; b_i++) {
        if (b_i + 1 > i3) {
          emlrtDynamicBoundsCheckR2012b(b_i + 1, 1, i3, &g_emlrtBCI, &b_st);
        }
        if (j + 1 > i1) {
          emlrtDynamicBoundsCheckR2012b(j + 1, 1, i1, &h_emlrtBCI, &b_st);
        }
        b = (b_i + i2) + 1;
        if ((b < 1) || (b > a.size(0))) {
          emlrtDynamicBoundsCheckR2012b(b, 1, a.size(0), &i_emlrtBCI, &b_st);
        }
        if ((k < 1) || (k > a.size(1))) {
          emlrtDynamicBoundsCheckR2012b(k, 1, a.size(1), &j_emlrtBCI, &b_st);
        }
        a[(b + a.size(0) * (k - 1)) - 1] = a_tmp[b_i + a_tmp.size(0) * j];
      }
    }
  }
}

void imfilter(const emlrtStack &sp, array<real_T, 2U> &varargin_1,
              const array<real_T, 2U> &varargin_2)
{
  array<real_T, 2U> aTmp;
  array<real_T, 2U> a__2;
  array<real_T, 2U> bTmp;
  array<real_T, 2U> hrow;
  array<real_T, 2U> s;
  array<real_T, 2U> v;
  array<real_T, 1U> c_s;
  array<real_T, 1U> hcol;
  array<int32_T, 1U> r1;
  array<int32_T, 1U> r2;
  array<boolean_T, 2U> b_conn;
  array<boolean_T, 1U> conn;
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack d_st;
  emlrtStack e_st;
  emlrtStack f_st;
  emlrtStack g_st;
  emlrtStack h_st;
  emlrtStack i_st;
  emlrtStack j_st;
  emlrtStack st;
  real_T outSizeT[2];
  real_T startT[2];
  int32_T b_outSizeT_tmp;
  int32_T outSizeT_tmp;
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
  f_st.prev = &e_st;
  f_st.tls = e_st.tls;
  g_st.prev = &f_st;
  g_st.tls = f_st.tls;
  h_st.prev = &g_st;
  h_st.tls = g_st.tls;
  i_st.prev = &h_st;
  i_st.tls = h_st.tls;
  j_st.prev = &i_st;
  j_st.tls = i_st.tls;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)&sp);
  outSizeT_tmp = varargin_1.size(0);
  outSizeT[0] = outSizeT_tmp;
  startT[0] = static_cast<real_T>(varargin_2.size(0)) -
              muDoubleScalarFloor(
                  (static_cast<real_T>(varargin_2.size(0)) + 1.0) / 2.0);
  b_outSizeT_tmp = varargin_1.size(1);
  outSizeT[1] = b_outSizeT_tmp;
  startT[1] = static_cast<real_T>(varargin_2.size(1)) -
              muDoubleScalarFloor(
                  (static_cast<real_T>(varargin_2.size(1)) + 1.0) / 2.0);
  if ((varargin_1.size(0) != 0) && (varargin_1.size(1) != 0)) {
    if ((varargin_2.size(0) == 0) || (varargin_2.size(1) == 0)) {
      varargin_1.set_size(&qc_emlrtRTEI, &sp, outSizeT_tmp, varargin_1.size(1));
      varargin_1.set_size(&qc_emlrtRTEI, &sp, varargin_1.size(0),
                          b_outSizeT_tmp);
      for (int32_T k{0}; k < b_outSizeT_tmp; k++) {
        for (int32_T last_tmp{0}; last_tmp < outSizeT_tmp; last_tmp++) {
          varargin_1[last_tmp + varargin_1.size(0) * k] = 0.0;
        }
      }
    } else {
      real_T tol;
      int32_T b_s;
      int32_T idx;
      int32_T k;
      int32_T last_tmp;
      int32_T varargin_2_idx_0;
      boolean_T tooBig;
      st.site = &t_emlrtRSI;
      varargin_2_idx_0 = varargin_2.size(0) * varargin_2.size(1);
      if (varargin_2_idx_0 >= 49) {
        boolean_T b_varargin_2[2];
        b_varargin_2[0] = (varargin_2.size(0) != 1);
        b_varargin_2[1] = (varargin_2.size(1) != 1);
        if (all(b_varargin_2)) {
          conn.set_size(&ic_emlrtRTEI, &st, varargin_2_idx_0);
          for (k = 0; k < varargin_2_idx_0; k++) {
            conn[k] = ((!muDoubleScalarIsInf(varargin_2[k])) &&
                       (!muDoubleScalarIsNaN(varargin_2[k])));
          }
          b_st.site = &eb_emlrtRSI;
          if (b_all(b_st, conn)) {
            b_st.site = &fb_emlrtRSI;
            svd(b_st, varargin_2, aTmp, s, a__2);
            idx = s.size(0);
            b_s = s.size(1);
            for (k = 0; k < b_s; k++) {
              for (last_tmp = 0; last_tmp < idx; last_tmp++) {
                s[last_tmp + idx * k] = s[last_tmp + s.size(0) * k];
              }
            }
            b_st.site = &gb_emlrtRSI;
            diag(b_st, s, c_s);
            b_st.site = &hb_emlrtRSI;
            c_st.site = &ec_emlrtRSI;
            d_st.site = &fc_emlrtRSI;
            e_st.site = &gc_emlrtRSI;
            if (c_s.size(0) < 1) {
              emlrtErrorWithMessageIdR2018a(
                  &e_st, &n_emlrtRTEI,
                  "Coder:toolbox:eml_min_or_max_varDimZero",
                  "Coder:toolbox:eml_min_or_max_varDimZero", 0);
            }
            f_st.site = &hc_emlrtRSI;
            g_st.site = &ic_emlrtRSI;
            last_tmp = c_s.size(0);
            if (c_s.size(0) <= 2) {
              if (c_s.size(0) == 1) {
                tol = c_s[0];
              } else if ((c_s[0] < c_s[1]) ||
                         (muDoubleScalarIsNaN(c_s[0]) &&
                          (!muDoubleScalarIsNaN(c_s[1])))) {
                tol = c_s[1];
              } else {
                tol = c_s[0];
              }
            } else {
              h_st.site = &kc_emlrtRSI;
              if (!muDoubleScalarIsNaN(c_s[0])) {
                idx = 1;
              } else {
                boolean_T exitg1;
                idx = 0;
                i_st.site = &lc_emlrtRSI;
                if (c_s.size(0) > 2147483646) {
                  j_st.site = &l_emlrtRSI;
                  check_forloop_overflow_error(j_st);
                }
                k = 2;
                exitg1 = false;
                while ((!exitg1) && (k <= last_tmp)) {
                  if (!muDoubleScalarIsNaN(c_s[k - 1])) {
                    idx = k;
                    exitg1 = true;
                  } else {
                    k++;
                  }
                }
              }
              if (idx == 0) {
                tol = c_s[0];
              } else {
                h_st.site = &jc_emlrtRSI;
                tol = c_s[idx - 1];
                b_s = idx + 1;
                i_st.site = &mc_emlrtRSI;
                if ((idx + 1 <= c_s.size(0)) && (c_s.size(0) > 2147483646)) {
                  j_st.site = &l_emlrtRSI;
                  check_forloop_overflow_error(j_st);
                }
                for (k = b_s; k <= last_tmp; k++) {
                  real_T d;
                  d = c_s[k - 1];
                  if (tol < d) {
                    tol = d;
                  }
                }
              }
            }
            idx = varargin_2.size(0);
            b_s = varargin_2.size(1);
            tol = static_cast<real_T>(muIntScalarMax_sint32(idx, b_s)) * tol *
                  2.2204460492503131E-16;
            b_st.site = &ib_emlrtRSI;
            c_st.site = &nc_emlrtRSI;
            conn.set_size(&jc_emlrtRTEI, &c_st, c_s.size(0));
            for (k = 0; k < last_tmp; k++) {
              conn[k] = (c_s[k] > tol);
            }
            d_st.site = &oc_emlrtRSI;
            idx = combineVectorElements(d_st, conn);
            tooBig = (idx == 1);
          } else {
            tooBig = false;
          }
        } else {
          tooBig = false;
        }
      } else {
        tooBig = false;
      }
      if (tooBig) {
        __m128d r;
        real_T connDimsT[2];
        real_T out_size_row[2];
        real_T padSizeT[2];
        real_T start[2];
        st.site = &u_emlrtRSI;
        padImage(st, varargin_1, startT, aTmp);
        st.site = &v_emlrtRSI;
        svd(st, varargin_2, a__2, s, v);
        idx = s.size(0);
        b_s = s.size(1);
        for (k = 0; k < b_s; k++) {
          for (last_tmp = 0; last_tmp < idx; last_tmp++) {
            s[last_tmp + idx * k] = s[last_tmp + s.size(0) * k];
          }
        }
        st.site = &w_emlrtRSI;
        diag(st, s, c_s);
        if (a__2.size(1) < 1) {
          emlrtDynamicBoundsCheckR2012b(1, 1, a__2.size(1), &o_emlrtBCI,
                                        (emlrtConstCTX)&sp);
        }
        if (c_s.size(0) < 1) {
          emlrtDynamicBoundsCheckR2012b(1, 1, c_s.size(0), &p_emlrtBCI,
                                        (emlrtConstCTX)&sp);
        }
        tol = c_s[0];
        st.site = &x_emlrtRSI;
        if (tol < 0.0) {
          emlrtErrorWithMessageIdR2018a(
              &st, &o_emlrtRTEI, "Coder:toolbox:ElFunDomainError",
              "Coder:toolbox:ElFunDomainError", 3, 4, 4, "sqrt");
        }
        tol = muDoubleScalarSqrt(tol);
        last_tmp = a__2.size(0);
        hcol.set_size(&nc_emlrtRTEI, &sp, a__2.size(0));
        idx = (a__2.size(0) / 2) << 1;
        b_s = idx - 2;
        for (k = 0; k <= b_s; k += 2) {
          r = _mm_loadu_pd(&a__2[k]);
          _mm_storeu_pd(&hcol[k], _mm_mul_pd(r, _mm_set1_pd(tol)));
        }
        for (k = idx; k < last_tmp; k++) {
          hcol[k] = a__2[k] * tol;
        }
        if (v.size(1) < 1) {
          emlrtDynamicBoundsCheckR2012b(1, 1, v.size(1), &q_emlrtBCI,
                                        (emlrtConstCTX)&sp);
        }
        if (c_s.size(0) < 1) {
          emlrtDynamicBoundsCheckR2012b(1, 1, c_s.size(0), &r_emlrtBCI,
                                        (emlrtConstCTX)&sp);
        }
        tol = c_s[0];
        st.site = &y_emlrtRSI;
        if (tol < 0.0) {
          emlrtErrorWithMessageIdR2018a(
              &st, &o_emlrtRTEI, "Coder:toolbox:ElFunDomainError",
              "Coder:toolbox:ElFunDomainError", 3, 4, 4, "sqrt");
        }
        tol = muDoubleScalarSqrt(tol);
        last_tmp = v.size(0);
        hrow.set_size(&oc_emlrtRTEI, &sp, 1, v.size(0));
        idx = (v.size(0) / 2) << 1;
        b_s = idx - 2;
        for (k = 0; k <= b_s; k += 2) {
          r = _mm_loadu_pd(&v[k]);
          _mm_storeu_pd(&hrow[k], _mm_mul_pd(r, _mm_set1_pd(tol)));
        }
        for (k = idx; k < last_tmp; k++) {
          hrow[k] = v[k] * tol;
        }
        out_size_row[0] = aTmp.size(0);
        out_size_row[1] = b_outSizeT_tmp;
        start[0] = 0.0;
        start[1] = startT[1];
        st.site = &ab_emlrtRSI;
        last_tmp = hrow.size(1);
        b_conn.set_size(&kc_emlrtRTEI, &st, 1, hrow.size(1));
        for (k = 0; k < last_tmp; k++) {
          b_conn[k] = (hrow[k] != 0.0);
        }
        b_s = b_conn.size(1) - 1;
        idx = 0;
        for (last_tmp = 0; last_tmp <= b_s; last_tmp++) {
          if (b_conn[last_tmp]) {
            idx++;
          }
        }
        r1.set_size(&lc_emlrtRTEI, &st, idx);
        idx = 0;
        for (last_tmp = 0; last_tmp <= b_s; last_tmp++) {
          if (b_conn[last_tmp]) {
            r1[idx] = last_tmp;
            idx++;
          }
        }
        last_tmp = r1.size(0);
        c_s.set_size(&pc_emlrtRTEI, &st, r1.size(0));
        for (k = 0; k < last_tmp; k++) {
          if (r1[k] > b_s) {
            emlrtDynamicBoundsCheckR2012b(r1[k], 0, b_s, &m_emlrtBCI, &st);
          }
          c_s[k] = hrow[r1[k]];
        }
        b_st.site = &ad_emlrtRSI;
        tooBig = true;
        for (last_tmp = 0; last_tmp < 2; last_tmp++) {
          if ((!tooBig) || (!(out_size_row[last_tmp] > 65500.0))) {
            tooBig = false;
          }
        }
        if ((static_cast<real_T>(r1.size(0)) /
                 static_cast<real_T>(hrow.size(1)) >
             0.05) &&
            (!tooBig)) {
          tooBig = true;
        } else {
          tooBig = false;
        }
        c_st.site = &bd_emlrtRSI;
        bTmp.set_size(&mc_emlrtRTEI, &c_st, aTmp.size(0), b_outSizeT_tmp);
        if (tooBig) {
          d_st.site = &cd_emlrtRSI;
          padSizeT[0] = aTmp.size(0);
          connDimsT[0] = 1.0;
          padSizeT[1] = aTmp.size(1);
          connDimsT[1] = hrow.size(1);
          ippfilter_real64(&aTmp[0], &bTmp[0], &out_size_row[0], 2.0,
                           &padSizeT[0], &hrow[0], &connDimsT[0], true);
        } else {
          d_st.site = &dd_emlrtRSI;
          padSizeT[0] = aTmp.size(0);
          connDimsT[0] = 1.0;
          padSizeT[1] = aTmp.size(1);
          connDimsT[1] = b_conn.size(1);
          imfilter_real64(&aTmp[0], &bTmp[0], 2.0, &out_size_row[0], 2.0,
                          &padSizeT[0], &(c_s.data())[0],
                          static_cast<real_T>(r1.size(0)), &b_conn[0], 2.0,
                          &connDimsT[0], &start[0], 2.0, true, true);
        }
        start[0] = startT[0];
        start[1] = 0.0;
        st.site = &bb_emlrtRSI;
        last_tmp = hcol.size(0);
        conn.set_size(&kc_emlrtRTEI, &st, hcol.size(0));
        for (k = 0; k < last_tmp; k++) {
          conn[k] = (hcol[k] != 0.0);
        }
        b_s = conn.size(0) - 1;
        idx = 0;
        for (last_tmp = 0; last_tmp <= b_s; last_tmp++) {
          if (conn[last_tmp]) {
            idx++;
          }
        }
        r2.set_size(&lc_emlrtRTEI, &st, idx);
        idx = 0;
        for (last_tmp = 0; last_tmp <= b_s; last_tmp++) {
          if (conn[last_tmp]) {
            r2[idx] = last_tmp;
            idx++;
          }
        }
        last_tmp = r2.size(0);
        c_s.set_size(&pc_emlrtRTEI, &st, r2.size(0));
        for (k = 0; k < last_tmp; k++) {
          if (r2[k] > b_s) {
            emlrtDynamicBoundsCheckR2012b(r2[k], 0, b_s, &m_emlrtBCI, &st);
          }
          c_s[k] = hcol[r2[k]];
        }
        b_st.site = &ad_emlrtRSI;
        tooBig = (static_cast<real_T>(r2.size(0)) /
                      static_cast<real_T>(hcol.size(0)) >
                  0.05);
        c_st.site = &bd_emlrtRSI;
        varargin_1.set_size(&mc_emlrtRTEI, &c_st, outSizeT_tmp, b_outSizeT_tmp);
        if (tooBig) {
          d_st.site = &cd_emlrtRSI;
          padSizeT[0] = bTmp.size(0);
          padSizeT[1] = bTmp.size(1);
          connDimsT[0] = hcol.size(0);
          connDimsT[1] = 1.0;
          ippfilter_real64(&bTmp[0], &varargin_1[0], &outSizeT[0], 2.0,
                           &padSizeT[0], &(hcol.data())[0], &connDimsT[0],
                           true);
        } else {
          d_st.site = &dd_emlrtRSI;
          padSizeT[0] = bTmp.size(0);
          padSizeT[1] = bTmp.size(1);
          connDimsT[0] = conn.size(0);
          connDimsT[1] = 1.0;
          imfilter_real64(&bTmp[0], &varargin_1[0], 2.0, &outSizeT[0], 2.0,
                          &padSizeT[0], &(c_s.data())[0],
                          static_cast<real_T>(r2.size(0)), &(conn.data())[0],
                          2.0, &connDimsT[0], &start[0], 2.0, true, true);
        }
      } else {
        st.site = &cb_emlrtRSI;
        padImage(st, varargin_1, startT, aTmp);
        st.site = &db_emlrtRSI;
        b_conn.set_size(&kc_emlrtRTEI, &st, varargin_2.size(0),
                        varargin_2.size(1));
        for (k = 0; k < varargin_2_idx_0; k++) {
          b_conn[k] = (varargin_2[k] != 0.0);
        }
        tooBig = ((varargin_2.size(0) == 1) || (varargin_2.size(1) == 1));
        if (tooBig) {
          b_s = varargin_2_idx_0 - 1;
          idx = 0;
          for (last_tmp = 0; last_tmp <= b_s; last_tmp++) {
            if (b_conn[last_tmp]) {
              idx++;
            }
          }
          c_s.set_size(&lc_emlrtRTEI, &st, idx);
          idx = 0;
          for (last_tmp = 0; last_tmp <= b_s; last_tmp++) {
            if (b_conn[last_tmp]) {
              if (last_tmp > varargin_2_idx_0 - 1) {
                emlrtDynamicBoundsCheckR2012b(last_tmp, 0, varargin_2_idx_0 - 1,
                                              &m_emlrtBCI, &st);
              }
              c_s[idx] = varargin_2[last_tmp];
              idx++;
            }
          }
        } else {
          int32_T iv[2];
          int32_T iv1[2];
          iv[0] =
              (*(int32_T(*)[2])((array<real_T, 2U> *)&varargin_2)->size())[0];
          iv[1] =
              (*(int32_T(*)[2])((array<real_T, 2U> *)&varargin_2)->size())[1];
          iv1[0] = (*(int32_T(*)[2])b_conn.size())[0];
          iv1[1] = (*(int32_T(*)[2])b_conn.size())[1];
          b_st.site = &ed_emlrtRSI;
          internal::indexShapeCheck(b_st, iv, iv1);
          b_s = varargin_2_idx_0 - 1;
          idx = 0;
          for (last_tmp = 0; last_tmp <= b_s; last_tmp++) {
            if (b_conn[last_tmp]) {
              idx++;
            }
          }
          c_s.set_size(&lc_emlrtRTEI, &st, idx);
          idx = 0;
          for (last_tmp = 0; last_tmp <= b_s; last_tmp++) {
            if (b_conn[last_tmp]) {
              if (last_tmp > varargin_2_idx_0 - 1) {
                emlrtDynamicBoundsCheckR2012b(last_tmp, 0, varargin_2_idx_0 - 1,
                                              &n_emlrtBCI, &st);
              }
              c_s[idx] = varargin_2[last_tmp];
              idx++;
            }
          }
        }
        b_st.site = &ad_emlrtRSI;
        tooBig = (static_cast<real_T>(c_s.size(0)) /
                      static_cast<real_T>(varargin_2_idx_0) >
                  0.05);
        c_st.site = &bd_emlrtRSI;
        varargin_1.set_size(&mc_emlrtRTEI, &c_st, outSizeT_tmp, b_outSizeT_tmp);
        if (tooBig) {
          real_T connDimsT[2];
          real_T padSizeT[2];
          d_st.site = &cd_emlrtRSI;
          padSizeT[0] = aTmp.size(0);
          connDimsT[0] = varargin_2.size(0);
          padSizeT[1] = aTmp.size(1);
          connDimsT[1] = varargin_2.size(1);
          ippfilter_real64(&aTmp[0], &varargin_1[0], &outSizeT[0], 2.0,
                           &padSizeT[0], &varargin_2[0], &connDimsT[0], true);
        } else {
          real_T connDimsT[2];
          real_T padSizeT[2];
          d_st.site = &dd_emlrtRSI;
          padSizeT[0] = aTmp.size(0);
          connDimsT[0] = b_conn.size(0);
          padSizeT[1] = aTmp.size(1);
          connDimsT[1] = b_conn.size(1);
          imfilter_real64(&aTmp[0], &varargin_1[0], 2.0, &outSizeT[0], 2.0,
                          &padSizeT[0], &(c_s.data())[0],
                          static_cast<real_T>(c_s.size(0)), &b_conn[0], 2.0,
                          &connDimsT[0], &startT[0], 2.0, true, true);
        }
      }
    }
  }
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)&sp);
}

} // namespace coder

// End of code generation (imfilter.cpp)
