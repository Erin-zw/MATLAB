/*
 * Hessian2D.c
 *
 * Code generation for function 'Hessian2D'
 *
 */

/* Include files */
#include "Hessian2D.h"
#include "Hessian2D_data.h"
#include "Hessian2D_emxutil.h"
#include "Hessian2D_types.h"
#include "eml_mtimes_helper.h"
#include "exp.h"
#include "imfilter.h"
#include "ndgrid.h"
#include "rt_nonfinite.h"
#include "mwmathutil.h"
#include <emmintrin.h>

/* Variable Definitions */
static emlrtRSInfo emlrtRSI = {
    5,           /* lineNo */
    "Hessian2D", /* fcnName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pathName
                                                                         */
};

static emlrtRSInfo b_emlrtRSI = {
    6,           /* lineNo */
    "Hessian2D", /* fcnName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pathName
                                                                         */
};

static emlrtRSInfo c_emlrtRSI = {
    7,           /* lineNo */
    "Hessian2D", /* fcnName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pathName
                                                                         */
};

static emlrtRSInfo d_emlrtRSI = {
    8,           /* lineNo */
    "Hessian2D", /* fcnName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pathName
                                                                         */
};

static emlrtRSInfo e_emlrtRSI = {
    9,           /* lineNo */
    "Hessian2D", /* fcnName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pathName
                                                                         */
};

static emlrtRSInfo f_emlrtRSI = {
    12,          /* lineNo */
    "Hessian2D", /* fcnName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pathName
                                                                         */
};

static emlrtRSInfo g_emlrtRSI = {
    13,          /* lineNo */
    "Hessian2D", /* fcnName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pathName
                                                                         */
};

static emlrtRSInfo h_emlrtRSI = {
    14,          /* lineNo */
    "Hessian2D", /* fcnName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pathName
                                                                         */
};

static emlrtRSInfo i_emlrtRSI = {
    15,          /* lineNo */
    "Hessian2D", /* fcnName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pathName
                                                                         */
};

static emlrtRSInfo j_emlrtRSI = {
    16,          /* lineNo */
    "Hessian2D", /* fcnName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pathName
                                                                         */
};

static emlrtRSInfo k_emlrtRSI =
    {
        28,      /* lineNo */
        "colon", /* fcnName */
        "C:\\Program "
        "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\ops\\colon.m" /* pathName
                                                                          */
};

static emlrtRSInfo q_emlrtRSI =
    {
        71,      /* lineNo */
        "power", /* fcnName */
        "C:\\Program "
        "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\ops\\power.m" /* pathName
                                                                          */
};

static emlrtECInfo emlrtECI = {
    2,           /* nDims */
    9,           /* lineNo */
    12,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtECInfo b_emlrtECI = {
    1,           /* nDims */
    9,           /* lineNo */
    12,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtECInfo c_emlrtECI = {
    2,           /* nDims */
    9,           /* lineNo */
    48,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtECInfo d_emlrtECI = {
    2,           /* nDims */
    9,           /* lineNo */
    32,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtECInfo e_emlrtECI = {
    2,           /* nDims */
    8,           /* lineNo */
    12,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtECInfo f_emlrtECI = {
    1,           /* nDims */
    8,           /* lineNo */
    12,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtECInfo g_emlrtECI = {
    2,           /* nDims */
    8,           /* lineNo */
    59,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtECInfo h_emlrtECI = {
    2,           /* nDims */
    7,           /* lineNo */
    12,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtECInfo i_emlrtECI = {
    1,           /* nDims */
    7,           /* lineNo */
    12,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtECInfo j_emlrtECI = {
    2,           /* nDims */
    7,           /* lineNo */
    42,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtECInfo k_emlrtECI = {
    2,           /* nDims */
    6,           /* lineNo */
    12,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtECInfo l_emlrtECI = {
    1,           /* nDims */
    6,           /* lineNo */
    12,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtECInfo m_emlrtECI = {
    2,           /* nDims */
    6,           /* lineNo */
    42,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtECInfo n_emlrtECI = {
    1,           /* nDims */
    6,           /* lineNo */
    42,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo p_emlrtRTEI =
    {
        28,      /* lineNo */
        9,       /* colNo */
        "colon", /* fName */
        "C:\\Program "
        "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\ops\\colon.m" /* pName
                                                                          */
};

static emlrtRTEInfo q_emlrtRTEI = {
    6,           /* lineNo */
    42,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo r_emlrtRTEI = {
    6,           /* lineNo */
    49,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo s_emlrtRTEI = {
    6,           /* lineNo */
    12,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo t_emlrtRTEI = {
    7,           /* lineNo */
    42,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo u_emlrtRTEI = {
    7,           /* lineNo */
    49,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo v_emlrtRTEI = {
    7,           /* lineNo */
    12,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo w_emlrtRTEI = {
    8,           /* lineNo */
    59,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo x_emlrtRTEI = {
    8,           /* lineNo */
    66,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo y_emlrtRTEI = {
    8,           /* lineNo */
    12,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo ab_emlrtRTEI = {
    9,           /* lineNo */
    48,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo bb_emlrtRTEI = {
    9,           /* lineNo */
    55,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo cb_emlrtRTEI = {
    12,          /* lineNo */
    1,           /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo db_emlrtRTEI = {
    13,          /* lineNo */
    1,           /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo eb_emlrtRTEI = {
    14,          /* lineNo */
    1,           /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo fb_emlrtRTEI = {
    15,          /* lineNo */
    1,           /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo gb_emlrtRTEI = {
    9,           /* lineNo */
    12,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo hb_emlrtRTEI = {
    16,          /* lineNo */
    1,           /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo ib_emlrtRTEI = {
    10,          /* lineNo */
    12,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo jb_emlrtRTEI = {
    8,           /* lineNo */
    1,           /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo kb_emlrtRTEI = {
    5,           /* lineNo */
    16,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRTEInfo ed_emlrtRTEI = {
    9,           /* lineNo */
    46,          /* colNo */
    "Hessian2D", /* fName */
    "C:\\Users\\duoleimu\\Documents\\MATLAB\\steger_basic\\Hessian2D.m" /* pName
                                                                         */
};

static emlrtRSInfo hd_emlrtRSI =
    {
        76,                  /* lineNo */
        "eml_mtimes_helper", /* fcnName */
        "C:\\Program "
        "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\ops\\eml_mtimes_"
        "helper.m" /* pathName */
};

/* Function Declarations */
static void binary_expand_op(const emlrtStack *sp, const emlrtRSInfo in1,
                             emxArray_real_T *in2, const emxArray_real_T *in3,
                             const emxArray_real_T *in4);

static void binary_expand_op_3(const emlrtStack *sp, emxArray_real_T *in1,
                               const emxArray_real_T *in2, real_T in3);

static void times(const emlrtStack *sp, emxArray_real_T *in1,
                  const emxArray_real_T *in2);

/* Function Definitions */
static void binary_expand_op(const emlrtStack *sp, const emlrtRSInfo in1,
                             emxArray_real_T *in2, const emxArray_real_T *in3,
                             const emxArray_real_T *in4)
{
  emlrtStack st;
  emxArray_real_T *b_in3;
  const real_T *in3_data;
  const real_T *in4_data;
  real_T *b_in3_data;
  int32_T aux_0_1;
  int32_T aux_1_1;
  int32_T b_loop_ub;
  int32_T i;
  int32_T i1;
  int32_T loop_ub;
  int32_T stride_0_0;
  int32_T stride_0_1;
  int32_T stride_1_0;
  int32_T stride_1_1;
  st.prev = sp;
  st.tls = sp->tls;
  in4_data = in4->data;
  in3_data = in3->data;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)sp);
  emxInit_real_T(sp, &b_in3, 2, &gb_emlrtRTEI);
  if (in4->size[0] == 1) {
    loop_ub = in3->size[0];
  } else {
    loop_ub = in4->size[0];
  }
  i = b_in3->size[0] * b_in3->size[1];
  b_in3->size[0] = loop_ub;
  if (in4->size[1] == 1) {
    b_loop_ub = in3->size[1];
  } else {
    b_loop_ub = in4->size[1];
  }
  b_in3->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(sp, b_in3, i, &gb_emlrtRTEI);
  b_in3_data = b_in3->data;
  stride_0_0 = (in3->size[0] != 1);
  stride_0_1 = (in3->size[1] != 1);
  stride_1_0 = (in4->size[0] != 1);
  stride_1_1 = (in4->size[1] != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in3_data[i1 + b_in3->size[0] * i] =
          in3_data[i1 * stride_0_0 + in3->size[0] * aux_0_1] *
          in4_data[i1 * stride_1_0 + in4->size[0] * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  st.site = (emlrtRSInfo *)&in1;
  imfilter(&st, in2, b_in3);
  emxFree_real_T(sp, &b_in3);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)sp);
}

static void binary_expand_op_3(const emlrtStack *sp, emxArray_real_T *in1,
                               const emxArray_real_T *in2, real_T in3)
{
  emxArray_real_T *b_in1;
  const real_T *in2_data;
  real_T d;
  real_T *b_in1_data;
  real_T *in1_data;
  int32_T aux_0_1;
  int32_T aux_1_1;
  int32_T b_loop_ub;
  int32_T i;
  int32_T i1;
  int32_T loop_ub;
  int32_T stride_0_0;
  int32_T stride_0_1;
  int32_T stride_1_0;
  int32_T stride_1_1;
  in2_data = in2->data;
  in1_data = in1->data;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)sp);
  d = 2.0 * in3;
  emxInit_real_T(sp, &b_in1, 2, &ed_emlrtRTEI);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  i = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  if (in2->size[1] == 1) {
    b_loop_ub = in1->size[1];
  } else {
    b_loop_ub = in2->size[1];
  }
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(sp, b_in1, i, &ed_emlrtRTEI);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_1_1 = (in2->size[1] != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] =
          -(in1_data[i1 * stride_0_0 + in1->size[0] * aux_0_1] +
            in2_data[i1 * stride_1_0 + in2->size[0] * aux_1_1]) /
          d;
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  i = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(sp, in1, i, &ed_emlrtRTEI);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }
  emxFree_real_T(sp, &b_in1);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)sp);
}

static void times(const emlrtStack *sp, emxArray_real_T *in1,
                  const emxArray_real_T *in2)
{
  emxArray_real_T *b_in1;
  const real_T *in2_data;
  real_T *b_in1_data;
  real_T *in1_data;
  int32_T aux_0_1;
  int32_T aux_1_1;
  int32_T b_loop_ub;
  int32_T i;
  int32_T i1;
  int32_T loop_ub;
  int32_T stride_0_0;
  int32_T stride_0_1;
  int32_T stride_1_0;
  int32_T stride_1_1;
  in2_data = in2->data;
  in1_data = in1->data;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)sp);
  emxInit_real_T(sp, &b_in1, 2, &y_emlrtRTEI);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  i = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  if (in2->size[1] == 1) {
    b_loop_ub = in1->size[1];
  } else {
    b_loop_ub = in2->size[1];
  }
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(sp, b_in1, i, &y_emlrtRTEI);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_1_1 = (in2->size[1] != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] =
          in1_data[i1 * stride_0_0 + in1->size[0] * aux_0_1] *
          in2_data[i1 * stride_1_0 + in2->size[0] * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  i = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(sp, in1, i, &y_emlrtRTEI);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }
  emxFree_real_T(sp, &b_in1);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)sp);
}

void Hessian2D(const emlrtStack *sp, const emxArray_real_T *b_I, real_T Sigma,
               emxArray_real_T *Dx, emxArray_real_T *Dy, emxArray_real_T *Dxx,
               emxArray_real_T *Dxy, emxArray_real_T *Dyy)
{
  __m128d r6;
  __m128d r7;
  emlrtStack b_st;
  emlrtStack st;
  emxArray_real_T *DGaussxx;
  emxArray_real_T *X;
  emxArray_real_T *Y;
  emxArray_real_T *r;
  emxArray_real_T *r10;
  emxArray_real_T *r12;
  emxArray_real_T *r2;
  emxArray_real_T *r4;
  emxArray_real_T *r8;
  emxArray_real_T *y;
  const real_T *I_data;
  real_T a_tmp;
  real_T c_tmp;
  real_T y_tmp;
  real_T *DGaussxx_data;
  real_T *Dx_data;
  real_T *X_data;
  real_T *r1;
  real_T *r11;
  real_T *r13;
  real_T *r3;
  real_T *r5;
  real_T *r9;
  int32_T b_loop_ub_tmp;
  int32_T i;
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
  I_data = b_I->data;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)sp);
  covrtLogFcn(&emlrtCoverageInstance, 0U, 0U);
  covrtLogBasicBlock(&emlrtCoverageInstance, 0U, 0U);
  /* 构造高斯模板 */
  covrtLogIf(&emlrtCoverageInstance, 0U, 0U, 0, false);
  covrtLogBasicBlock(&emlrtCoverageInstance, 0U, 2U);
  emxInit_real_T(sp, &y, 2, &kb_emlrtRTEI);
  st.site = &emlrtRSI;
  y_tmp = muDoubleScalarRound(3.0 * Sigma);
  b_st.site = &k_emlrtRSI;
  if (muDoubleScalarIsNaN(-y_tmp) || muDoubleScalarIsNaN(y_tmp)) {
    i = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = 1;
    emxEnsureCapacity_real_T(&b_st, y, i, &p_emlrtRTEI);
    Dx_data = y->data;
    Dx_data[0] = rtNaN;
  } else if (y_tmp < -y_tmp) {
    y->size[0] = 1;
    y->size[1] = 0;
  } else if ((muDoubleScalarIsInf(-y_tmp) || muDoubleScalarIsInf(y_tmp)) &&
             (-y_tmp == y_tmp)) {
    i = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = 1;
    emxEnsureCapacity_real_T(&b_st, y, i, &p_emlrtRTEI);
    Dx_data = y->data;
    Dx_data[0] = rtNaN;
  } else {
    i = y->size[0] * y->size[1];
    y->size[0] = 1;
    loop_ub = (int32_T)(y_tmp - (-y_tmp));
    y->size[1] = loop_ub + 1;
    emxEnsureCapacity_real_T(&b_st, y, i, &p_emlrtRTEI);
    Dx_data = y->data;
    for (i = 0; i <= loop_ub; i++) {
      Dx_data[i] = -y_tmp + (real_T)i;
    }
  }
  emxInit_real_T(sp, &X, 2, &gb_emlrtRTEI);
  emxInit_real_T(sp, &Y, 2, &gb_emlrtRTEI);
  st.site = &emlrtRSI;
  ndgrid(&st, y, X, Y);
  Dx_data = Y->data;
  X_data = X->data;
  emxFree_real_T(sp, &y);
  st.site = &b_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  emxInit_real_T(&b_st, &r, 2, &q_emlrtRTEI);
  i = r->size[0] * r->size[1];
  r->size[0] = X->size[0];
  r->size[1] = X->size[1];
  emxEnsureCapacity_real_T(&b_st, r, i, &q_emlrtRTEI);
  r1 = r->data;
  loop_ub_tmp = X->size[0] * X->size[1];
  for (i = 0; i < loop_ub_tmp; i++) {
    y_tmp = X_data[i];
    r1[i] = y_tmp * y_tmp;
  }
  st.site = &b_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  emxInit_real_T(&b_st, &r2, 2, &q_emlrtRTEI);
  i = r2->size[0] * r2->size[1];
  r2->size[0] = Y->size[0];
  r2->size[1] = Y->size[1];
  emxEnsureCapacity_real_T(&b_st, r2, i, &r_emlrtRTEI);
  r3 = r2->data;
  b_loop_ub_tmp = Y->size[0] * Y->size[1];
  for (i = 0; i < b_loop_ub_tmp; i++) {
    y_tmp = Dx_data[i];
    r3[i] = y_tmp * y_tmp;
  }
  b = ((X->size[0] != Y->size[0]) && ((X->size[0] != 1) && (Y->size[0] != 1)));
  if (b) {
    emlrtDimSizeImpxCheckR2021b(X->size[0], Y->size[0], &n_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  if ((X->size[1] != Y->size[1]) && ((X->size[1] != 1) && (Y->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(X->size[1], Y->size[1], &m_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &b_emlrtRSI;
  a_tmp = 1.0 / (6.2832 * muDoubleScalarPower(Sigma, 4.0));
  emxInit_real_T(sp, &r4, 2, &s_emlrtRTEI);
  i = r4->size[0] * r4->size[1];
  r4->size[0] = X->size[0];
  r4->size[1] = X->size[1];
  emxEnsureCapacity_real_T(sp, r4, i, &s_emlrtRTEI);
  r5 = r4->data;
  loop_ub = (loop_ub_tmp / 2) << 1;
  vectorUB_tmp = loop_ub - 2;
  for (i = 0; i <= vectorUB_tmp; i += 2) {
    r6 = _mm_loadu_pd(&X_data[i]);
    _mm_storeu_pd(&r5[i], _mm_mul_pd(_mm_set1_pd(a_tmp),
                                     _mm_mul_pd(r6, _mm_set1_pd(-1.0))));
  }
  for (i = loop_ub; i < loop_ub_tmp; i++) {
    r5[i] = a_tmp * -X_data[i];
  }
  st.site = &b_emlrtRSI;
  c_tmp = Sigma * Sigma;
  b = ((r->size[0] == r2->size[0]) && (r->size[1] == r2->size[1]));
  if (b) {
    y_tmp = 2.0 * c_tmp;
    for (i = 0; i <= vectorUB_tmp; i += 2) {
      r6 = _mm_loadu_pd(&r1[i]);
      r7 = _mm_loadu_pd(&r3[i]);
      _mm_storeu_pd(
          &r1[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r6, r7), _mm_set1_pd(-1.0)),
                             _mm_set1_pd(y_tmp)));
    }
    for (i = loop_ub; i < loop_ub_tmp; i++) {
      r1[i] = -(r1[i] + r3[i]) / y_tmp;
    }
  } else {
    binary_expand_op_3(sp, r, r2, c_tmp);
  }
  st.site = &b_emlrtRSI;
  b_exp(&st, r);
  r1 = r->data;
  if ((r4->size[0] != r->size[0]) &&
      ((r4->size[0] != 1) && (r->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(r4->size[0], r->size[0], &l_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  if ((r4->size[1] != r->size[1]) &&
      ((r4->size[1] != 1) && (r->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(r4->size[1], r->size[1], &k_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &c_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  i = r2->size[0] * r2->size[1];
  r2->size[0] = X->size[0];
  r2->size[1] = X->size[1];
  emxEnsureCapacity_real_T(&b_st, r2, i, &t_emlrtRTEI);
  r3 = r2->data;
  for (i = 0; i < loop_ub_tmp; i++) {
    y_tmp = X_data[i];
    r3[i] = y_tmp * y_tmp;
  }
  st.site = &c_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  emxInit_real_T(&b_st, &r8, 2, &t_emlrtRTEI);
  i = r8->size[0] * r8->size[1];
  r8->size[0] = Y->size[0];
  r8->size[1] = Y->size[1];
  emxEnsureCapacity_real_T(&b_st, r8, i, &u_emlrtRTEI);
  r9 = r8->data;
  for (i = 0; i < b_loop_ub_tmp; i++) {
    y_tmp = Dx_data[i];
    r9[i] = y_tmp * y_tmp;
  }
  if ((X->size[1] != Y->size[1]) && ((X->size[1] != 1) && (Y->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(X->size[1], Y->size[1], &j_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &c_emlrtRSI;
  emxInit_real_T(sp, &r10, 2, &v_emlrtRTEI);
  i = r10->size[0] * r10->size[1];
  r10->size[0] = Y->size[0];
  r10->size[1] = Y->size[1];
  emxEnsureCapacity_real_T(sp, r10, i, &v_emlrtRTEI);
  r11 = r10->data;
  scalarLB = (b_loop_ub_tmp / 2) << 1;
  vectorUB = scalarLB - 2;
  for (i = 0; i <= vectorUB; i += 2) {
    r6 = _mm_loadu_pd(&Dx_data[i]);
    _mm_storeu_pd(&r11[i], _mm_mul_pd(_mm_set1_pd(a_tmp),
                                      _mm_mul_pd(r6, _mm_set1_pd(-1.0))));
  }
  for (i = scalarLB; i < b_loop_ub_tmp; i++) {
    r11[i] = a_tmp * -Dx_data[i];
  }
  st.site = &c_emlrtRSI;
  if (b) {
    y_tmp = 2.0 * c_tmp;
    for (i = 0; i <= vectorUB_tmp; i += 2) {
      r6 = _mm_loadu_pd(&r3[i]);
      r7 = _mm_loadu_pd(&r9[i]);
      _mm_storeu_pd(
          &r3[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r6, r7), _mm_set1_pd(-1.0)),
                             _mm_set1_pd(y_tmp)));
    }
    for (i = loop_ub; i < loop_ub_tmp; i++) {
      r3[i] = -(r3[i] + r9[i]) / y_tmp;
    }
  } else {
    binary_expand_op_3(sp, r2, r8, c_tmp);
  }
  st.site = &c_emlrtRSI;
  b_exp(&st, r2);
  r3 = r2->data;
  if ((r10->size[0] != r2->size[0]) &&
      ((r10->size[0] != 1) && (r2->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(r10->size[0], r2->size[0], &i_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  if ((r10->size[1] != r2->size[1]) &&
      ((r10->size[1] != 1) && (r2->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(r10->size[1], r2->size[1], &h_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &d_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  i = r8->size[0] * r8->size[1];
  r8->size[0] = X->size[0];
  r8->size[1] = X->size[1];
  emxEnsureCapacity_real_T(&b_st, r8, i, &w_emlrtRTEI);
  r9 = r8->data;
  for (i = 0; i < loop_ub_tmp; i++) {
    y_tmp = X_data[i];
    r9[i] = y_tmp * y_tmp;
  }
  st.site = &d_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  emxInit_real_T(&b_st, &r12, 2, &w_emlrtRTEI);
  i = r12->size[0] * r12->size[1];
  r12->size[0] = Y->size[0];
  r12->size[1] = Y->size[1];
  emxEnsureCapacity_real_T(&b_st, r12, i, &x_emlrtRTEI);
  r13 = r12->data;
  for (i = 0; i < b_loop_ub_tmp; i++) {
    y_tmp = Dx_data[i];
    r13[i] = y_tmp * y_tmp;
  }
  if ((X->size[1] != Y->size[1]) && ((X->size[1] != 1) && (Y->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(X->size[1], Y->size[1], &g_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &d_emlrtRSI;
  st.site = &d_emlrtRSI;
  st.site = &d_emlrtRSI;
  emxInit_real_T(sp, &DGaussxx, 2, &jb_emlrtRTEI);
  i = DGaussxx->size[0] * DGaussxx->size[1];
  DGaussxx->size[0] = X->size[0];
  DGaussxx->size[1] = X->size[1];
  emxEnsureCapacity_real_T(sp, DGaussxx, i, &y_emlrtRTEI);
  DGaussxx_data = DGaussxx->data;
  for (i = 0; i < loop_ub_tmp; i++) {
    y_tmp = X_data[i];
    DGaussxx_data[i] = a_tmp * (y_tmp * y_tmp / c_tmp - 1.0);
  }
  st.site = &d_emlrtRSI;
  if (b) {
    y_tmp = 2.0 * c_tmp;
    for (i = 0; i <= vectorUB_tmp; i += 2) {
      r6 = _mm_loadu_pd(&r9[i]);
      r7 = _mm_loadu_pd(&r13[i]);
      _mm_storeu_pd(
          &r9[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r6, r7), _mm_set1_pd(-1.0)),
                             _mm_set1_pd(y_tmp)));
    }
    for (i = loop_ub; i < loop_ub_tmp; i++) {
      r9[i] = -(r9[i] + r13[i]) / y_tmp;
    }
  } else {
    binary_expand_op_3(sp, r8, r12, c_tmp);
  }
  st.site = &d_emlrtRSI;
  b_exp(&st, r8);
  r9 = r8->data;
  if ((X->size[0] != r8->size[0]) &&
      ((X->size[0] != 1) && (r8->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(X->size[0], r8->size[0], &f_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  if ((X->size[1] != r8->size[1]) &&
      ((X->size[1] != 1) && (r8->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(X->size[1], r8->size[1], &e_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  if ((DGaussxx->size[0] == r8->size[0]) &&
      (DGaussxx->size[1] == r8->size[1])) {
    for (i = 0; i <= vectorUB_tmp; i += 2) {
      r6 = _mm_loadu_pd(&DGaussxx_data[i]);
      r7 = _mm_loadu_pd(&r9[i]);
      _mm_storeu_pd(&DGaussxx_data[i], _mm_mul_pd(r6, r7));
    }
    for (i = loop_ub; i < loop_ub_tmp; i++) {
      DGaussxx_data[i] *= r9[i];
    }
  } else {
    st.site = &d_emlrtRSI;
    times(&st, DGaussxx, r8);
    DGaussxx_data = DGaussxx->data;
  }
  if ((X->size[1] != Y->size[1]) && ((X->size[1] != 1) && (Y->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(X->size[1], Y->size[1], &d_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &e_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  i = r8->size[0] * r8->size[1];
  r8->size[0] = X->size[0];
  r8->size[1] = X->size[1];
  emxEnsureCapacity_real_T(&b_st, r8, i, &ab_emlrtRTEI);
  r9 = r8->data;
  for (i = 0; i < loop_ub_tmp; i++) {
    y_tmp = X_data[i];
    r9[i] = y_tmp * y_tmp;
  }
  st.site = &e_emlrtRSI;
  b_st.site = &q_emlrtRSI;
  i = r12->size[0] * r12->size[1];
  r12->size[0] = Y->size[0];
  r12->size[1] = Y->size[1];
  emxEnsureCapacity_real_T(&b_st, r12, i, &bb_emlrtRTEI);
  r13 = r12->data;
  for (i = 0; i < b_loop_ub_tmp; i++) {
    y_tmp = Dx_data[i];
    r13[i] = y_tmp * y_tmp;
  }
  if ((X->size[1] != Y->size[1]) && ((X->size[1] != 1) && (Y->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(X->size[1], Y->size[1], &c_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  st.site = &e_emlrtRSI;
  y_tmp = 1.0 / (6.2832 * muDoubleScalarPower(Sigma, 6.0));
  if (b) {
    for (i = 0; i <= vectorUB_tmp; i += 2) {
      r6 = _mm_loadu_pd(&X_data[i]);
      r7 = _mm_loadu_pd(&Dx_data[i]);
      _mm_storeu_pd(&X_data[i],
                    _mm_mul_pd(_mm_set1_pd(y_tmp), _mm_mul_pd(r6, r7)));
    }
    for (i = loop_ub; i < loop_ub_tmp; i++) {
      X_data[i] = y_tmp * (X_data[i] * Dx_data[i]);
    }
  } else {
    st.site = &hd_emlrtRSI;
    binary_expand_op_4(&st, X, y_tmp, Y);
    X_data = X->data;
  }
  st.site = &e_emlrtRSI;
  if (b) {
    y_tmp = 2.0 * c_tmp;
    for (i = 0; i <= vectorUB_tmp; i += 2) {
      r6 = _mm_loadu_pd(&r9[i]);
      r7 = _mm_loadu_pd(&r13[i]);
      _mm_storeu_pd(
          &r9[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r6, r7), _mm_set1_pd(-1.0)),
                             _mm_set1_pd(y_tmp)));
    }
    for (i = loop_ub; i < loop_ub_tmp; i++) {
      r9[i] = -(r9[i] + r13[i]) / y_tmp;
    }
  } else {
    binary_expand_op_3(sp, r8, r12, c_tmp);
  }
  st.site = &e_emlrtRSI;
  b_exp(&st, r8);
  r9 = r8->data;
  if ((X->size[0] != r8->size[0]) &&
      ((X->size[0] != 1) && (r8->size[0] != 1))) {
    emlrtDimSizeImpxCheckR2021b(X->size[0], r8->size[0], &b_emlrtECI,
                                (emlrtConstCTX)sp);
  }
  if ((X->size[1] != r8->size[1]) &&
      ((X->size[1] != 1) && (r8->size[1] != 1))) {
    emlrtDimSizeImpxCheckR2021b(X->size[1], r8->size[1], &emlrtECI,
                                (emlrtConstCTX)sp);
  }
  /* 卷积 */
  i = Dx->size[0] * Dx->size[1];
  Dx->size[0] = b_I->size[0];
  Dx->size[1] = b_I->size[1];
  emxEnsureCapacity_real_T(sp, Dx, i, &cb_emlrtRTEI);
  Dx_data = Dx->data;
  loop_ub_tmp = b_I->size[0] * b_I->size[1];
  for (i = 0; i < loop_ub_tmp; i++) {
    Dx_data[i] = I_data[i];
  }
  if ((r4->size[0] == r->size[0]) && (r4->size[1] == r->size[1])) {
    i = r12->size[0] * r12->size[1];
    r12->size[0] = r4->size[0];
    r12->size[1] = r4->size[1];
    emxEnsureCapacity_real_T(sp, r12, i, &s_emlrtRTEI);
    r13 = r12->data;
    loop_ub = r4->size[0] * r4->size[1];
    scalarLB = (loop_ub / 2) << 1;
    vectorUB = scalarLB - 2;
    for (i = 0; i <= vectorUB; i += 2) {
      r6 = _mm_loadu_pd(&r5[i]);
      r7 = _mm_loadu_pd(&r1[i]);
      _mm_storeu_pd(&r13[i], _mm_mul_pd(r6, r7));
    }
    for (i = scalarLB; i < loop_ub; i++) {
      r13[i] = r5[i] * r1[i];
    }
    st.site = &f_emlrtRSI;
    imfilter(&st, Dx, r12);
  } else {
    st.site = &f_emlrtRSI;
    binary_expand_op(&st, f_emlrtRSI, Dx, r4, r);
  }
  emxFree_real_T(sp, &r12);
  emxFree_real_T(sp, &r4);
  i = Dy->size[0] * Dy->size[1];
  Dy->size[0] = b_I->size[0];
  Dy->size[1] = b_I->size[1];
  emxEnsureCapacity_real_T(sp, Dy, i, &db_emlrtRTEI);
  Dx_data = Dy->data;
  for (i = 0; i < loop_ub_tmp; i++) {
    Dx_data[i] = I_data[i];
  }
  if ((r10->size[0] == r2->size[0]) && (r10->size[1] == r2->size[1])) {
    i = r->size[0] * r->size[1];
    r->size[0] = r10->size[0];
    r->size[1] = r10->size[1];
    emxEnsureCapacity_real_T(sp, r, i, &v_emlrtRTEI);
    r1 = r->data;
    loop_ub = r10->size[0] * r10->size[1];
    scalarLB = (loop_ub / 2) << 1;
    vectorUB = scalarLB - 2;
    for (i = 0; i <= vectorUB; i += 2) {
      r6 = _mm_loadu_pd(&r11[i]);
      r7 = _mm_loadu_pd(&r3[i]);
      _mm_storeu_pd(&r1[i], _mm_mul_pd(r6, r7));
    }
    for (i = scalarLB; i < loop_ub; i++) {
      r1[i] = r11[i] * r3[i];
    }
    st.site = &g_emlrtRSI;
    imfilter(&st, Dy, r);
  } else {
    st.site = &g_emlrtRSI;
    binary_expand_op(&st, g_emlrtRSI, Dy, r10, r2);
  }
  emxFree_real_T(sp, &r10);
  emxFree_real_T(sp, &r2);
  emxFree_real_T(sp, &r);
  i = Dxx->size[0] * Dxx->size[1];
  Dxx->size[0] = b_I->size[0];
  Dxx->size[1] = b_I->size[1];
  emxEnsureCapacity_real_T(sp, Dxx, i, &eb_emlrtRTEI);
  Dx_data = Dxx->data;
  for (i = 0; i < loop_ub_tmp; i++) {
    Dx_data[i] = I_data[i];
  }
  st.site = &h_emlrtRSI;
  imfilter(&st, Dxx, DGaussxx);
  i = Dxy->size[0] * Dxy->size[1];
  Dxy->size[0] = b_I->size[0];
  Dxy->size[1] = b_I->size[1];
  emxEnsureCapacity_real_T(sp, Dxy, i, &fb_emlrtRTEI);
  Dx_data = Dxy->data;
  for (i = 0; i < loop_ub_tmp; i++) {
    Dx_data[i] = I_data[i];
  }
  if ((X->size[0] == r8->size[0]) && (X->size[1] == r8->size[1])) {
    i = Y->size[0] * Y->size[1];
    Y->size[0] = X->size[0];
    Y->size[1] = X->size[1];
    emxEnsureCapacity_real_T(sp, Y, i, &gb_emlrtRTEI);
    Dx_data = Y->data;
    loop_ub = X->size[0] * X->size[1];
    scalarLB = (loop_ub / 2) << 1;
    vectorUB = scalarLB - 2;
    for (i = 0; i <= vectorUB; i += 2) {
      r6 = _mm_loadu_pd(&X_data[i]);
      r7 = _mm_loadu_pd(&r9[i]);
      _mm_storeu_pd(&Dx_data[i], _mm_mul_pd(r6, r7));
    }
    for (i = scalarLB; i < loop_ub; i++) {
      Dx_data[i] = X_data[i] * r9[i];
    }
    st.site = &i_emlrtRSI;
    imfilter(&st, Dxy, Y);
  } else {
    st.site = &i_emlrtRSI;
    binary_expand_op(&st, i_emlrtRSI, Dxy, X, r8);
  }
  emxFree_real_T(sp, &r8);
  emxFree_real_T(sp, &X);
  i = Dyy->size[0] * Dyy->size[1];
  Dyy->size[0] = b_I->size[0];
  Dyy->size[1] = b_I->size[1];
  emxEnsureCapacity_real_T(sp, Dyy, i, &hb_emlrtRTEI);
  Dx_data = Dyy->data;
  for (i = 0; i < loop_ub_tmp; i++) {
    Dx_data[i] = I_data[i];
  }
  loop_ub = DGaussxx->size[1];
  i = Y->size[0] * Y->size[1];
  Y->size[0] = DGaussxx->size[1];
  b_loop_ub_tmp = DGaussxx->size[0];
  Y->size[1] = DGaussxx->size[0];
  emxEnsureCapacity_real_T(sp, Y, i, &ib_emlrtRTEI);
  Dx_data = Y->data;
  for (i = 0; i < b_loop_ub_tmp; i++) {
    for (vectorUB_tmp = 0; vectorUB_tmp < loop_ub; vectorUB_tmp++) {
      Dx_data[vectorUB_tmp + Y->size[0] * i] =
          DGaussxx_data[i + DGaussxx->size[0] * vectorUB_tmp];
    }
  }
  emxFree_real_T(sp, &DGaussxx);
  st.site = &j_emlrtRSI;
  imfilter(&st, Dyy, Y);
  emxFree_real_T(sp, &Y);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)sp);
}

/* End of code generation (Hessian2D.c) */
