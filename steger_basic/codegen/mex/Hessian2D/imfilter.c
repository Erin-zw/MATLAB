/*
 * imfilter.c
 *
 * Code generation for function 'imfilter'
 *
 */

/* Include files */
#include "imfilter.h"
#include "Hessian2D_data.h"
#include "Hessian2D_emxutil.h"
#include "Hessian2D_types.h"
#include "all.h"
#include "combineVectorElements.h"
#include "diag.h"
#include "eml_int_forloop_overflow_check.h"
#include "indexShapeCheck.h"
#include "rt_nonfinite.h"
#include "svd.h"
#include "libmwimfilter.h"
#include "libmwippfilter.h"
#include "mwmathutil.h"
#include <emmintrin.h>

/* Variable Definitions */
static emlrtRSInfo t_emlrtRSI = {
    59,         /* lineNo */
    "imfilter", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo u_emlrtRSI = {
    63,         /* lineNo */
    "imfilter", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo v_emlrtRSI = {
    68,         /* lineNo */
    "imfilter", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo w_emlrtRSI = {
    70,         /* lineNo */
    "imfilter", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo x_emlrtRSI = {
    71,         /* lineNo */
    "imfilter", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo y_emlrtRSI = {
    72,         /* lineNo */
    "imfilter", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo ab_emlrtRSI = {
    88,         /* lineNo */
    "imfilter", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo bb_emlrtRSI = {
    92,         /* lineNo */
    "imfilter", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo cb_emlrtRSI = {
    109,        /* lineNo */
    "imfilter", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo db_emlrtRSI = {
    121,        /* lineNo */
    "imfilter", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo eb_emlrtRSI = {
    708,           /* lineNo */
    "isSeparable", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo fb_emlrtRSI = {
    711,           /* lineNo */
    "isSeparable", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo gb_emlrtRSI = {
    714,           /* lineNo */
    "isSeparable", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo hb_emlrtRSI = {
    715,           /* lineNo */
    "isSeparable", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo ib_emlrtRSI = {
    716,           /* lineNo */
    "isSeparable", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo ec_emlrtRSI = {
    15,    /* lineNo */
    "max", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\datafun\\max.m" /* pathName
                                                                        */
};

static emlrtRSInfo fc_emlrtRSI =
    {
        44,         /* lineNo */
        "minOrMax", /* fcnName */
        "C:\\Program "
        "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+internal\\minOrMax."
        "m" /* pathName */
};

static emlrtRSInfo gc_emlrtRSI =
    {
        79,        /* lineNo */
        "maximum", /* fcnName */
        "C:\\Program "
        "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+internal\\minOrMax."
        "m" /* pathName */
};

static emlrtRSInfo hc_emlrtRSI = {
    190,             /* lineNo */
    "unaryMinOrMax", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+"
    "internal\\unaryMinOrMax.m" /* pathName */
};

static emlrtRSInfo ic_emlrtRSI = {
    901,                    /* lineNo */
    "maxRealVectorOmitNaN", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+"
    "internal\\unaryMinOrMax.m" /* pathName */
};

static emlrtRSInfo jc_emlrtRSI = {
    73,                      /* lineNo */
    "vectorMinOrMaxInPlace", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+"
    "internal\\vectorMinOrMaxInPlace.m" /* pathName */
};

static emlrtRSInfo kc_emlrtRSI = {
    65,                      /* lineNo */
    "vectorMinOrMaxInPlace", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+"
    "internal\\vectorMinOrMaxInPlace.m" /* pathName */
};

static emlrtRSInfo lc_emlrtRSI = {
    114,         /* lineNo */
    "findFirst", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+"
    "internal\\vectorMinOrMaxInPlace.m" /* pathName */
};

static emlrtRSInfo mc_emlrtRSI = {
    131,                        /* lineNo */
    "minOrMaxRealVectorKernel", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+"
    "internal\\vectorMinOrMaxInPlace.m" /* pathName */
};

static emlrtRSInfo nc_emlrtRSI = {
    15,    /* lineNo */
    "sum", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\datafun\\sum.m" /* pathName
                                                                        */
};

static emlrtRSInfo oc_emlrtRSI = {
    99,        /* lineNo */
    "sumprod", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\datafun\\private\\sumpro"
    "d.m" /* pathName */
};

static emlrtRSInfo rc_emlrtRSI = {
    881,        /* lineNo */
    "padImage", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo sc_emlrtRSI = {
    20,         /* lineNo */
    "padarray", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m" /* pathName
                                                                       */
};

static emlrtRSInfo tc_emlrtRSI = {
    77,         /* lineNo */
    "padarray", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m" /* pathName
                                                                       */
};

static emlrtRSInfo uc_emlrtRSI = {
    91,         /* lineNo */
    "padarray", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m" /* pathName
                                                                       */
};

static emlrtRSInfo vc_emlrtRSI = {
    93,                   /* lineNo */
    "validateattributes", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\lang\\validateattributes"
    ".m" /* pathName */
};

static emlrtRSInfo wc_emlrtRSI = {
    38,       /* lineNo */
    "repmat", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\elmat\\repmat.m" /* pathName
                                                                         */
};

static emlrtRSInfo xc_emlrtRSI = {
    685,           /* lineNo */
    "ConstantPad", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m" /* pathName
                                                                       */
};

static emlrtRSInfo yc_emlrtRSI = {
    700,           /* lineNo */
    "ConstantPad", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m" /* pathName
                                                                       */
};

static emlrtRSInfo ad_emlrtRSI = {
    950,                 /* lineNo */
    "filterPartOrWhole", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo bd_emlrtRSI = {
    1021,           /* lineNo */
    "imfiltercore", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo cd_emlrtRSI = {
    1049,               /* lineNo */
    "imfiltercoreAlgo", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo dd_emlrtRSI = {
    1061,               /* lineNo */
    "imfiltercoreAlgo", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRSInfo ed_emlrtRSI = {
    931,                 /* lineNo */
    "filterPartOrWhole", /* fcnName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pathName
                                                                       */
};

static emlrtRTEInfo f_emlrtRTEI = {
    64,                   /* lineNo */
    15,                   /* colNo */
    "assertValidSizeArg", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+"
    "internal\\assertValidSizeArg.m" /* pName */
};

static emlrtRTEInfo g_emlrtRTEI = {
    49,                   /* lineNo */
    19,                   /* colNo */
    "assertValidSizeArg", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+"
    "internal\\assertValidSizeArg.m" /* pName */
};

static emlrtRTEInfo h_emlrtRTEI = {
    13,                /* lineNo */
    37,                /* colNo */
    "validateinteger", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+internal\\+"
    "valattr\\validateinteger.m" /* pName */
};

static emlrtRTEInfo i_emlrtRTEI = {
    14,                    /* lineNo */
    37,                    /* colNo */
    "validatenonnegative", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+internal\\+"
    "valattr\\validatenonnegative.m" /* pName */
};

static emlrtRTEInfo j_emlrtRTEI = {
    14,               /* lineNo */
    37,               /* colNo */
    "validatenonnan", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+internal\\+"
    "valattr\\validatenonnan.m" /* pName */
};

static emlrtBCInfo emlrtBCI = {
    -1,            /* iFirst */
    -1,            /* iLast */
    680,           /* lineNo */
    19,            /* colNo */
    "",            /* aName */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo b_emlrtBCI = {
    -1,            /* iFirst */
    -1,            /* iLast */
    680,           /* lineNo */
    21,            /* colNo */
    "",            /* aName */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo c_emlrtBCI = {
    -1,            /* iFirst */
    -1,            /* iLast */
    687,           /* lineNo */
    19,            /* colNo */
    "",            /* aName */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo d_emlrtBCI = {
    -1,            /* iFirst */
    -1,            /* iLast */
    687,           /* lineNo */
    21,            /* colNo */
    "",            /* aName */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo e_emlrtBCI = {
    -1,            /* iFirst */
    -1,            /* iLast */
    694,           /* lineNo */
    19,            /* colNo */
    "",            /* aName */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo f_emlrtBCI = {
    -1,            /* iFirst */
    -1,            /* iLast */
    694,           /* lineNo */
    21,            /* colNo */
    "",            /* aName */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo g_emlrtBCI = {
    -1,            /* iFirst */
    -1,            /* iLast */
    724,           /* lineNo */
    102,           /* colNo */
    "",            /* aName */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo h_emlrtBCI = {
    -1,            /* iFirst */
    -1,            /* iLast */
    724,           /* lineNo */
    104,           /* colNo */
    "",            /* aName */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo i_emlrtBCI = {
    -1,            /* iFirst */
    -1,            /* iLast */
    724,           /* lineNo */
    19,            /* colNo */
    "",            /* aName */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo j_emlrtBCI = {
    -1,            /* iFirst */
    -1,            /* iLast */
    724,           /* lineNo */
    58,            /* colNo */
    "",            /* aName */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo k_emlrtBCI = {
    -1,            /* iFirst */
    -1,            /* iLast */
    701,           /* lineNo */
    19,            /* colNo */
    "",            /* aName */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo l_emlrtBCI = {
    -1,            /* iFirst */
    -1,            /* iLast */
    701,           /* lineNo */
    21,            /* colNo */
    "",            /* aName */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtDCInfo emlrtDCI = {
    41,       /* lineNo */
    14,       /* colNo */
    "repmat", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\elmat\\repmat.m", /* pName
                                                                          */
    4 /* checkKind */
};

static emlrtDCInfo b_emlrtDCI = {
    533,           /* lineNo */
    35,            /* colNo */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    1 /* checkKind */
};

static emlrtDCInfo c_emlrtDCI = {
    533,           /* lineNo */
    35,            /* colNo */
    "ConstantPad", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m", /* pName
                                                                        */
    4 /* checkKind */
};

static emlrtBCInfo m_emlrtBCI = {
    -1,                  /* iFirst */
    -1,                  /* iLast */
    928,                 /* lineNo */
    27,                  /* colNo */
    "",                  /* aName */
    "filterPartOrWhole", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo n_emlrtBCI = {
    -1,                  /* iFirst */
    -1,                  /* iLast */
    931,                 /* lineNo */
    23,                  /* colNo */
    "",                  /* aName */
    "filterPartOrWhole", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo o_emlrtBCI = {
    -1,         /* iFirst */
    -1,         /* iLast */
    71,         /* lineNo */
    20,         /* colNo */
    "",         /* aName */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo p_emlrtBCI = {
    -1,         /* iFirst */
    -1,         /* iLast */
    71,         /* lineNo */
    32,         /* colNo */
    "",         /* aName */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo q_emlrtBCI = {
    -1,         /* iFirst */
    -1,         /* iLast */
    72,         /* lineNo */
    20,         /* colNo */
    "",         /* aName */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtBCInfo r_emlrtBCI = {
    -1,         /* iFirst */
    -1,         /* iLast */
    72,         /* lineNo */
    33,         /* colNo */
    "",         /* aName */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m", /* pName
                                                                        */
    0 /* checkKind */
};

static emlrtRTEInfo n_emlrtRTEI = {
    134,             /* lineNo */
    27,              /* colNo */
    "unaryMinOrMax", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\eml\\+coder\\+"
    "internal\\unaryMinOrMax.m" /* pName */
};

static emlrtRTEInfo o_emlrtRTEI = {
    13,     /* lineNo */
    9,      /* colNo */
    "sqrt", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\elfun\\sqrt.m" /* pName
                                                                       */
};

static emlrtRTEInfo mc_emlrtRTEI = {
    533,        /* lineNo */
    28,         /* colNo */
    "padarray", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\padarray.m" /* pName
                                                                       */
};

static emlrtRTEInfo nc_emlrtRTEI = {
    881,        /* lineNo */
    5,          /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

static emlrtRTEInfo pc_emlrtRTEI = {
    37,         /* lineNo */
    5,          /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

static emlrtRTEInfo qc_emlrtRTEI = {
    14,         /* lineNo */
    5,          /* colNo */
    "isfinite", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\eml\\lib\\matlab\\elmat\\isfinite.m" /* pName
                                                                           */
};

static emlrtRTEInfo rc_emlrtRTEI = {
    922,        /* lineNo */
    1,          /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

static emlrtRTEInfo sc_emlrtRTEI = {
    1,          /* lineNo */
    14,         /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

static emlrtRTEInfo tc_emlrtRTEI = {
    71,         /* lineNo */
    9,          /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

static emlrtRTEInfo uc_emlrtRTEI = {
    1043,       /* lineNo */
    26,         /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

static emlrtRTEInfo vc_emlrtRTEI = {
    72,         /* lineNo */
    9,          /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

static emlrtRTEInfo wc_emlrtRTEI = {
    716,        /* lineNo */
    16,         /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

static emlrtRTEInfo xc_emlrtRTEI = {
    928,        /* lineNo */
    9,          /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

static emlrtRTEInfo yc_emlrtRTEI = {
    63,         /* lineNo */
    9,          /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

static emlrtRTEInfo ad_emlrtRTEI = {
    88,         /* lineNo */
    9,          /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

static emlrtRTEInfo bd_emlrtRTEI = {
    714,        /* lineNo */
    14,         /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

static emlrtRTEInfo cd_emlrtRTEI = {
    711,        /* lineNo */
    8,          /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

static emlrtRTEInfo dd_emlrtRTEI = {
    928,        /* lineNo */
    27,         /* colNo */
    "imfilter", /* fName */
    "C:\\Program "
    "Files\\MATLAB\\R2024a\\toolbox\\images\\images\\eml\\imfilter.m" /* pName
                                                                       */
};

/* Function Declarations */
static void padImage(const emlrtStack *sp, const emxArray_real_T *a_tmp,
                     const real_T pad[2], emxArray_real_T *a);

/* Function Definitions */
static void padImage(const emlrtStack *sp, const emxArray_real_T *a_tmp,
                     const real_T pad[2], emxArray_real_T *a)
{
  emlrtStack b_st;
  emlrtStack c_st;
  emlrtStack d_st;
  emlrtStack st;
  const real_T *a_tmp_data;
  real_T *a_data;
  int32_T b_i;
  int32_T i;
  int32_T j;
  int32_T k;
  boolean_T exitg1;
  boolean_T p;
  st.prev = sp;
  st.tls = sp->tls;
  b_st.prev = &st;
  b_st.tls = st.tls;
  c_st.prev = &b_st;
  c_st.tls = b_st.tls;
  d_st.prev = &c_st;
  d_st.tls = c_st.tls;
  a_tmp_data = a_tmp->data;
  st.site = &rc_emlrtRSI;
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
  if ((a_tmp->size[0] == 0) || (a_tmp->size[1] == 0)) {
    real_T varargin_1[2];
    real_T d;
    real_T sizeB_idx_0;
    real_T sizeB_idx_1;
    int32_T exitg2;
    boolean_T guard1;
    sizeB_idx_0 = (real_T)a_tmp->size[0] + 2.0 * pad[0];
    sizeB_idx_1 = (real_T)a_tmp->size[1] + 2.0 * pad[1];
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
    i = a->size[0] * a->size[1];
    a->size[0] = (int32_T)sizeB_idx_0;
    a->size[1] = (int32_T)sizeB_idx_1;
    emxEnsureCapacity_real_T(&b_st, a, i, &nc_emlrtRTEI);
    a_data = a->data;
    k = (int32_T)sizeB_idx_0 * (int32_T)sizeB_idx_1;
    for (i = 0; i < k; i++) {
      a_data[i] = 0.0;
    }
  } else {
    real_T sizeB_idx_0;
    real_T sizeB_idx_1;
    int32_T b;
    int32_T i1;
    int32_T i2;
    int32_T i3;
    b_st.site = &uc_emlrtRSI;
    sizeB_idx_0 = (real_T)a_tmp->size[0] + 2.0 * pad[0];
    if (!(sizeB_idx_0 >= 0.0)) {
      emlrtNonNegativeCheckR2012b(sizeB_idx_0, &c_emlrtDCI, &b_st);
    }
    if (sizeB_idx_0 != (int32_T)muDoubleScalarFloor(sizeB_idx_0)) {
      emlrtIntegerCheckR2012b(sizeB_idx_0, &b_emlrtDCI, &b_st);
    }
    sizeB_idx_1 = (real_T)a_tmp->size[1] + 2.0 * pad[1];
    if (!(sizeB_idx_1 >= 0.0)) {
      emlrtNonNegativeCheckR2012b(sizeB_idx_1, &c_emlrtDCI, &b_st);
    }
    if (sizeB_idx_1 != (int32_T)muDoubleScalarFloor(sizeB_idx_1)) {
      emlrtIntegerCheckR2012b(sizeB_idx_1, &b_emlrtDCI, &b_st);
    }
    i = a->size[0] * a->size[1];
    a->size[0] = (int32_T)sizeB_idx_0;
    a->size[1] = (int32_T)sizeB_idx_1;
    emxEnsureCapacity_real_T(&b_st, a, i, &mc_emlrtRTEI);
    a_data = a->data;
    i = (int32_T)pad[1];
    for (j = 0; j < i; j++) {
      i1 = a->size[0];
      for (b_i = 0; b_i < i1; b_i++) {
        if (b_i + 1 > a->size[0]) {
          emlrtDynamicBoundsCheckR2012b(b_i + 1, 1, a->size[0], &emlrtBCI,
                                        &b_st);
        }
        if (((int32_T)((uint32_T)j + 1U) < 1) ||
            ((int32_T)((uint32_T)j + 1U) > a->size[1])) {
          emlrtDynamicBoundsCheckR2012b((int32_T)((uint32_T)j + 1U), 1,
                                        a->size[1], &b_emlrtBCI, &b_st);
        }
        a_data[b_i + a->size[0] * j] = 0.0;
      }
    }
    k = (a_tmp->size[1] + (int32_T)pad[1]) + 1;
    b = a->size[1];
    c_st.site = &xc_emlrtRSI;
    if ((k <= a->size[1]) && (a->size[1] > 2147483646)) {
      d_st.site = &l_emlrtRSI;
      check_forloop_overflow_error(&d_st);
    }
    for (j = k; j <= b; j++) {
      i1 = a->size[0];
      for (b_i = 0; b_i < i1; b_i++) {
        if (b_i + 1 > a->size[0]) {
          emlrtDynamicBoundsCheckR2012b(b_i + 1, 1, a->size[0], &c_emlrtBCI,
                                        &b_st);
        }
        if ((j < 1) || (j > a->size[1])) {
          emlrtDynamicBoundsCheckR2012b(j, 1, a->size[1], &d_emlrtBCI, &b_st);
        }
        a_data[b_i + a->size[0] * (j - 1)] = 0.0;
      }
    }
    i1 = a_tmp->size[1];
    i2 = (int32_T)pad[0];
    for (j = 0; j < i1; j++) {
      for (b_i = 0; b_i < i2; b_i++) {
        if (((int32_T)((uint32_T)b_i + 1U) < 1) ||
            ((int32_T)((uint32_T)b_i + 1U) > a->size[0])) {
          emlrtDynamicBoundsCheckR2012b((int32_T)((uint32_T)b_i + 1U), 1,
                                        a->size[0], &e_emlrtBCI, &b_st);
        }
        i3 = (j + i) + 1;
        if ((i3 < 1) || (i3 > a->size[1])) {
          emlrtDynamicBoundsCheckR2012b(i3, 1, a->size[1], &f_emlrtBCI, &b_st);
        }
        a_data[b_i + a->size[0] * (i3 - 1)] = 0.0;
      }
    }
    k = ((int32_T)pad[0] + a_tmp->size[0]) + 1;
    for (j = 0; j < i1; j++) {
      b = a->size[0];
      c_st.site = &yc_emlrtRSI;
      if ((k <= a->size[0]) && (a->size[0] > 2147483646)) {
        d_st.site = &l_emlrtRSI;
        check_forloop_overflow_error(&d_st);
      }
      for (b_i = k; b_i <= b; b_i++) {
        if ((b_i < 1) || (b_i > a->size[0])) {
          emlrtDynamicBoundsCheckR2012b(b_i, 1, a->size[0], &k_emlrtBCI, &b_st);
        }
        i3 = (j + i) + 1;
        if ((i3 < 1) || (i3 > a->size[1])) {
          emlrtDynamicBoundsCheckR2012b(i3, 1, a->size[1], &l_emlrtBCI, &b_st);
        }
        a_data[(b_i + a->size[0] * (i3 - 1)) - 1] = 0.0;
      }
    }
    i3 = a_tmp->size[0];
    for (j = 0; j < i1; j++) {
      k = (j + i) + 1;
      for (b_i = 0; b_i < i3; b_i++) {
        if (b_i + 1 > i3) {
          emlrtDynamicBoundsCheckR2012b(b_i + 1, 1, i3, &g_emlrtBCI, &b_st);
        }
        if (j + 1 > i1) {
          emlrtDynamicBoundsCheckR2012b(j + 1, 1, i1, &h_emlrtBCI, &b_st);
        }
        b = (b_i + i2) + 1;
        if ((b < 1) || (b > a->size[0])) {
          emlrtDynamicBoundsCheckR2012b(b, 1, a->size[0], &i_emlrtBCI, &b_st);
        }
        if ((k < 1) || (k > a->size[1])) {
          emlrtDynamicBoundsCheckR2012b(k, 1, a->size[1], &j_emlrtBCI, &b_st);
        }
        a_data[(b + a->size[0] * (k - 1)) - 1] =
            a_tmp_data[b_i + a_tmp->size[0] * j];
      }
    }
  }
}

void imfilter(const emlrtStack *sp, emxArray_real_T *varargin_1,
              const emxArray_real_T *varargin_2)
{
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
  emxArray_boolean_T *b_conn;
  emxArray_boolean_T *c_conn;
  emxArray_boolean_T *conn;
  emxArray_int32_T *r;
  emxArray_int32_T *r1;
  emxArray_real_T *aTmp;
  emxArray_real_T *a__2;
  emxArray_real_T *bTmp;
  emxArray_real_T *b_s;
  emxArray_real_T *hcol;
  emxArray_real_T *hrow;
  emxArray_real_T *s;
  emxArray_real_T *v;
  real_T outSizeT[2];
  real_T startT[2];
  const real_T *varargin_2_data;
  real_T *aTmp_data;
  real_T *bTmp_data;
  real_T *hcol_data;
  real_T *hrow_data;
  real_T *s_data;
  int32_T b_outSizeT_tmp;
  int32_T i;
  int32_T k;
  int32_T last_tmp;
  int32_T outSizeT_tmp;
  int32_T *r3;
  boolean_T *conn_data;
  st.prev = sp;
  st.tls = sp->tls;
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
  varargin_2_data = varargin_2->data;
  emlrtHeapReferenceStackEnterFcnR2012b((emlrtConstCTX)sp);
  outSizeT_tmp = varargin_1->size[0];
  outSizeT[0] = outSizeT_tmp;
  startT[0] = (real_T)varargin_2->size[0] -
              muDoubleScalarFloor(((real_T)varargin_2->size[0] + 1.0) / 2.0);
  b_outSizeT_tmp = varargin_1->size[1];
  outSizeT[1] = b_outSizeT_tmp;
  startT[1] = (real_T)varargin_2->size[1] -
              muDoubleScalarFloor(((real_T)varargin_2->size[1] + 1.0) / 2.0);
  emxInit_real_T(sp, &v, 2, &sc_emlrtRTEI);
  emxInit_real_T(sp, &aTmp, 2, &yc_emlrtRTEI);
  emxInit_real_T(sp, &bTmp, 2, &ad_emlrtRTEI);
  emxInit_real_T(sp, &hcol, 1, &tc_emlrtRTEI);
  emxInit_real_T(sp, &hrow, 2, &vc_emlrtRTEI);
  emxInit_real_T(sp, &a__2, 2, &sc_emlrtRTEI);
  emxInit_real_T(sp, &s, 2, &bd_emlrtRTEI);
  emxInit_real_T(sp, &b_s, 1, &cd_emlrtRTEI);
  emxInit_boolean_T(sp, &conn, 2, &rc_emlrtRTEI);
  emxInit_boolean_T(sp, &b_conn, 2, &rc_emlrtRTEI);
  emxInit_int32_T(sp, &r, &dd_emlrtRTEI);
  emxInit_boolean_T(sp, &c_conn, 1, &rc_emlrtRTEI);
  emxInit_int32_T(sp, &r1, &dd_emlrtRTEI);
  if ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0)) {
    if ((varargin_2->size[0] == 0) || (varargin_2->size[1] == 0)) {
      i = varargin_1->size[0] * varargin_1->size[1];
      varargin_1->size[0] = outSizeT_tmp;
      emxEnsureCapacity_real_T(sp, varargin_1, i, &pc_emlrtRTEI);
      i = varargin_1->size[0] * varargin_1->size[1];
      varargin_1->size[1] = b_outSizeT_tmp;
      emxEnsureCapacity_real_T(sp, varargin_1, i, &pc_emlrtRTEI);
      hrow_data = varargin_1->data;
      for (i = 0; i < b_outSizeT_tmp; i++) {
        for (last_tmp = 0; last_tmp < outSizeT_tmp; last_tmp++) {
          hrow_data[last_tmp + varargin_1->size[0] * i] = 0.0;
        }
      }
    } else {
      real_T tol;
      int32_T c_s;
      int32_T idx;
      int32_T varargin_2_idx_0;
      boolean_T tooBig;
      st.site = &t_emlrtRSI;
      varargin_2_idx_0 = varargin_2->size[0] * varargin_2->size[1];
      if (varargin_2_idx_0 >= 49) {
        boolean_T b_varargin_2[2];
        b_varargin_2[0] = (varargin_2->size[0] != 1);
        b_varargin_2[1] = (varargin_2->size[1] != 1);
        if (all(b_varargin_2)) {
          i = c_conn->size[0];
          c_conn->size[0] = varargin_2_idx_0;
          emxEnsureCapacity_boolean_T(&st, c_conn, i, &qc_emlrtRTEI);
          conn_data = c_conn->data;
          for (i = 0; i < varargin_2_idx_0; i++) {
            conn_data[i] = ((!muDoubleScalarIsInf(varargin_2_data[i])) &&
                            (!muDoubleScalarIsNaN(varargin_2_data[i])));
          }
          b_st.site = &eb_emlrtRSI;
          if (b_all(&b_st, c_conn)) {
            b_st.site = &fb_emlrtRSI;
            svd(&b_st, varargin_2, aTmp, s, a__2);
            s_data = s->data;
            idx = s->size[0];
            c_s = s->size[1];
            for (i = 0; i < c_s; i++) {
              for (last_tmp = 0; last_tmp < idx; last_tmp++) {
                s_data[last_tmp + idx * i] = s_data[last_tmp + s->size[0] * i];
              }
            }
            b_st.site = &gb_emlrtRSI;
            diag(&b_st, s, b_s);
            s_data = b_s->data;
            b_st.site = &hb_emlrtRSI;
            c_st.site = &ec_emlrtRSI;
            d_st.site = &fc_emlrtRSI;
            e_st.site = &gc_emlrtRSI;
            if (b_s->size[0] < 1) {
              emlrtErrorWithMessageIdR2018a(
                  &e_st, &n_emlrtRTEI,
                  "Coder:toolbox:eml_min_or_max_varDimZero",
                  "Coder:toolbox:eml_min_or_max_varDimZero", 0);
            }
            f_st.site = &hc_emlrtRSI;
            g_st.site = &ic_emlrtRSI;
            last_tmp = b_s->size[0];
            if (b_s->size[0] <= 2) {
              if (b_s->size[0] == 1) {
                tol = s_data[0];
              } else if ((s_data[0] < s_data[1]) ||
                         (muDoubleScalarIsNaN(s_data[0]) &&
                          (!muDoubleScalarIsNaN(s_data[1])))) {
                tol = s_data[1];
              } else {
                tol = s_data[0];
              }
            } else {
              h_st.site = &kc_emlrtRSI;
              if (!muDoubleScalarIsNaN(s_data[0])) {
                idx = 1;
              } else {
                boolean_T exitg1;
                idx = 0;
                i_st.site = &lc_emlrtRSI;
                if (b_s->size[0] > 2147483646) {
                  j_st.site = &l_emlrtRSI;
                  check_forloop_overflow_error(&j_st);
                }
                k = 2;
                exitg1 = false;
                while ((!exitg1) && (k <= last_tmp)) {
                  if (!muDoubleScalarIsNaN(s_data[k - 1])) {
                    idx = k;
                    exitg1 = true;
                  } else {
                    k++;
                  }
                }
              }
              if (idx == 0) {
                tol = s_data[0];
              } else {
                h_st.site = &jc_emlrtRSI;
                tol = s_data[idx - 1];
                c_s = idx + 1;
                i_st.site = &mc_emlrtRSI;
                if ((idx + 1 <= b_s->size[0]) && (b_s->size[0] > 2147483646)) {
                  j_st.site = &l_emlrtRSI;
                  check_forloop_overflow_error(&j_st);
                }
                for (k = c_s; k <= last_tmp; k++) {
                  real_T d;
                  d = s_data[k - 1];
                  if (tol < d) {
                    tol = d;
                  }
                }
              }
            }
            tol = (real_T)muIntScalarMax_sint32(varargin_2->size[0],
                                                varargin_2->size[1]) *
                  tol * 2.2204460492503131E-16;
            b_st.site = &ib_emlrtRSI;
            c_st.site = &nc_emlrtRSI;
            i = c_conn->size[0];
            c_conn->size[0] = b_s->size[0];
            emxEnsureCapacity_boolean_T(&c_st, c_conn, i, &wc_emlrtRTEI);
            conn_data = c_conn->data;
            for (i = 0; i < last_tmp; i++) {
              conn_data[i] = (s_data[i] > tol);
            }
            d_st.site = &oc_emlrtRSI;
            idx = combineVectorElements(&d_st, c_conn);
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
        __m128d r2;
        real_T connDimsT[2];
        real_T out_size_row[2];
        real_T padSizeT[2];
        real_T start[2];
        st.site = &u_emlrtRSI;
        padImage(&st, varargin_1, startT, aTmp);
        aTmp_data = aTmp->data;
        st.site = &v_emlrtRSI;
        svd(&st, varargin_2, a__2, s, v);
        bTmp_data = v->data;
        s_data = s->data;
        hrow_data = a__2->data;
        idx = s->size[0];
        c_s = s->size[1];
        for (i = 0; i < c_s; i++) {
          for (last_tmp = 0; last_tmp < idx; last_tmp++) {
            s_data[last_tmp + idx * i] = s_data[last_tmp + s->size[0] * i];
          }
        }
        st.site = &w_emlrtRSI;
        diag(&st, s, b_s);
        s_data = b_s->data;
        if (a__2->size[1] < 1) {
          emlrtDynamicBoundsCheckR2012b(1, 1, a__2->size[1], &o_emlrtBCI,
                                        (emlrtConstCTX)sp);
        }
        if (b_s->size[0] < 1) {
          emlrtDynamicBoundsCheckR2012b(1, 1, b_s->size[0], &p_emlrtBCI,
                                        (emlrtConstCTX)sp);
        }
        tol = s_data[0];
        st.site = &x_emlrtRSI;
        if (tol < 0.0) {
          emlrtErrorWithMessageIdR2018a(
              &st, &o_emlrtRTEI, "Coder:toolbox:ElFunDomainError",
              "Coder:toolbox:ElFunDomainError", 3, 4, 4, "sqrt");
        }
        tol = muDoubleScalarSqrt(tol);
        last_tmp = a__2->size[0];
        i = hcol->size[0];
        hcol->size[0] = a__2->size[0];
        emxEnsureCapacity_real_T(sp, hcol, i, &tc_emlrtRTEI);
        hcol_data = hcol->data;
        idx = (a__2->size[0] / 2) << 1;
        c_s = idx - 2;
        for (i = 0; i <= c_s; i += 2) {
          r2 = _mm_loadu_pd(&hrow_data[i]);
          _mm_storeu_pd(&hcol_data[i], _mm_mul_pd(r2, _mm_set1_pd(tol)));
        }
        for (i = idx; i < last_tmp; i++) {
          hcol_data[i] = hrow_data[i] * tol;
        }
        if (v->size[1] < 1) {
          emlrtDynamicBoundsCheckR2012b(1, 1, v->size[1], &q_emlrtBCI,
                                        (emlrtConstCTX)sp);
        }
        if (b_s->size[0] < 1) {
          emlrtDynamicBoundsCheckR2012b(1, 1, b_s->size[0], &r_emlrtBCI,
                                        (emlrtConstCTX)sp);
        }
        tol = s_data[0];
        st.site = &y_emlrtRSI;
        if (tol < 0.0) {
          emlrtErrorWithMessageIdR2018a(
              &st, &o_emlrtRTEI, "Coder:toolbox:ElFunDomainError",
              "Coder:toolbox:ElFunDomainError", 3, 4, 4, "sqrt");
        }
        tol = muDoubleScalarSqrt(tol);
        i = hrow->size[0] * hrow->size[1];
        hrow->size[0] = 1;
        last_tmp = v->size[0];
        hrow->size[1] = v->size[0];
        emxEnsureCapacity_real_T(sp, hrow, i, &vc_emlrtRTEI);
        hrow_data = hrow->data;
        idx = (v->size[0] / 2) << 1;
        c_s = idx - 2;
        for (i = 0; i <= c_s; i += 2) {
          r2 = _mm_loadu_pd(&bTmp_data[i]);
          _mm_storeu_pd(&hrow_data[i], _mm_mul_pd(r2, _mm_set1_pd(tol)));
        }
        for (i = idx; i < last_tmp; i++) {
          hrow_data[i] = bTmp_data[i] * tol;
        }
        out_size_row[0] = aTmp->size[0];
        out_size_row[1] = b_outSizeT_tmp;
        start[0] = 0.0;
        start[1] = startT[1];
        st.site = &ab_emlrtRSI;
        i = b_conn->size[0] * b_conn->size[1];
        b_conn->size[0] = 1;
        last_tmp = hrow->size[1];
        b_conn->size[1] = hrow->size[1];
        emxEnsureCapacity_boolean_T(&st, b_conn, i, &rc_emlrtRTEI);
        conn_data = b_conn->data;
        for (i = 0; i < last_tmp; i++) {
          conn_data[i] = (hrow_data[i] != 0.0);
        }
        k = b_conn->size[1] - 1;
        c_s = 0;
        for (last_tmp = 0; last_tmp <= k; last_tmp++) {
          if (conn_data[last_tmp]) {
            c_s++;
          }
        }
        i = r->size[0];
        r->size[0] = c_s;
        emxEnsureCapacity_int32_T(&st, r, i, &sc_emlrtRTEI);
        r3 = r->data;
        idx = 0;
        for (last_tmp = 0; last_tmp <= k; last_tmp++) {
          if (conn_data[last_tmp]) {
            r3[idx] = last_tmp;
            idx++;
          }
        }
        last_tmp = r->size[0];
        i = b_s->size[0];
        b_s->size[0] = r->size[0];
        emxEnsureCapacity_real_T(&st, b_s, i, &xc_emlrtRTEI);
        s_data = b_s->data;
        for (i = 0; i < last_tmp; i++) {
          if (r3[i] > k) {
            emlrtDynamicBoundsCheckR2012b(r3[i], 0, k, &m_emlrtBCI, &st);
          }
          s_data[i] = hrow_data[r3[i]];
        }
        b_st.site = &ad_emlrtRSI;
        tooBig = true;
        for (last_tmp = 0; last_tmp < 2; last_tmp++) {
          if ((!tooBig) || (!(out_size_row[last_tmp] > 65500.0))) {
            tooBig = false;
          }
        }
        if (((real_T)r->size[0] / (real_T)hrow->size[1] > 0.05) && (!tooBig)) {
          tooBig = true;
        } else {
          tooBig = false;
        }
        c_st.site = &bd_emlrtRSI;
        i = bTmp->size[0] * bTmp->size[1];
        bTmp->size[0] = aTmp->size[0];
        bTmp->size[1] = b_outSizeT_tmp;
        emxEnsureCapacity_real_T(&c_st, bTmp, i, &uc_emlrtRTEI);
        bTmp_data = bTmp->data;
        if (tooBig) {
          d_st.site = &cd_emlrtRSI;
          padSizeT[0] = aTmp->size[0];
          connDimsT[0] = 1.0;
          padSizeT[1] = aTmp->size[1];
          connDimsT[1] = hrow->size[1];
          ippfilter_real64(&aTmp_data[0], &bTmp_data[0], &out_size_row[0], 2.0,
                           &padSizeT[0], &hrow_data[0], &connDimsT[0], true);
        } else {
          d_st.site = &dd_emlrtRSI;
          padSizeT[0] = aTmp->size[0];
          connDimsT[0] = 1.0;
          padSizeT[1] = aTmp->size[1];
          connDimsT[1] = b_conn->size[1];
          imfilter_real64(&aTmp_data[0], &bTmp_data[0], 2.0, &out_size_row[0],
                          2.0, &padSizeT[0], &s_data[0], (real_T)r->size[0],
                          &conn_data[0], 2.0, &connDimsT[0], &start[0], 2.0,
                          true, true);
        }
        start[0] = startT[0];
        start[1] = 0.0;
        st.site = &bb_emlrtRSI;
        last_tmp = hcol->size[0];
        i = c_conn->size[0];
        c_conn->size[0] = hcol->size[0];
        emxEnsureCapacity_boolean_T(&st, c_conn, i, &rc_emlrtRTEI);
        conn_data = c_conn->data;
        for (i = 0; i < last_tmp; i++) {
          conn_data[i] = (hcol_data[i] != 0.0);
        }
        k = c_conn->size[0] - 1;
        c_s = 0;
        for (last_tmp = 0; last_tmp <= k; last_tmp++) {
          if (conn_data[last_tmp]) {
            c_s++;
          }
        }
        i = r1->size[0];
        r1->size[0] = c_s;
        emxEnsureCapacity_int32_T(&st, r1, i, &sc_emlrtRTEI);
        r3 = r1->data;
        idx = 0;
        for (last_tmp = 0; last_tmp <= k; last_tmp++) {
          if (conn_data[last_tmp]) {
            r3[idx] = last_tmp;
            idx++;
          }
        }
        last_tmp = r1->size[0];
        i = b_s->size[0];
        b_s->size[0] = r1->size[0];
        emxEnsureCapacity_real_T(&st, b_s, i, &xc_emlrtRTEI);
        s_data = b_s->data;
        for (i = 0; i < last_tmp; i++) {
          if (r3[i] > k) {
            emlrtDynamicBoundsCheckR2012b(r3[i], 0, k, &m_emlrtBCI, &st);
          }
          s_data[i] = hcol_data[r3[i]];
        }
        b_st.site = &ad_emlrtRSI;
        tooBig = ((real_T)r1->size[0] / (real_T)hcol->size[0] > 0.05);
        c_st.site = &bd_emlrtRSI;
        i = varargin_1->size[0] * varargin_1->size[1];
        varargin_1->size[0] = outSizeT_tmp;
        varargin_1->size[1] = b_outSizeT_tmp;
        emxEnsureCapacity_real_T(&c_st, varargin_1, i, &uc_emlrtRTEI);
        hrow_data = varargin_1->data;
        if (tooBig) {
          d_st.site = &cd_emlrtRSI;
          padSizeT[0] = bTmp->size[0];
          padSizeT[1] = bTmp->size[1];
          connDimsT[0] = hcol->size[0];
          connDimsT[1] = 1.0;
          ippfilter_real64(&bTmp_data[0], &hrow_data[0], &outSizeT[0], 2.0,
                           &padSizeT[0], &hcol_data[0], &connDimsT[0], true);
        } else {
          d_st.site = &dd_emlrtRSI;
          padSizeT[0] = bTmp->size[0];
          padSizeT[1] = bTmp->size[1];
          connDimsT[0] = c_conn->size[0];
          connDimsT[1] = 1.0;
          imfilter_real64(&bTmp_data[0], &hrow_data[0], 2.0, &outSizeT[0], 2.0,
                          &padSizeT[0], &s_data[0], (real_T)r1->size[0],
                          &conn_data[0], 2.0, &connDimsT[0], &start[0], 2.0,
                          true, true);
        }
      } else {
        st.site = &cb_emlrtRSI;
        padImage(&st, varargin_1, startT, aTmp);
        aTmp_data = aTmp->data;
        st.site = &db_emlrtRSI;
        i = conn->size[0] * conn->size[1];
        conn->size[0] = varargin_2->size[0];
        conn->size[1] = varargin_2->size[1];
        emxEnsureCapacity_boolean_T(&st, conn, i, &rc_emlrtRTEI);
        conn_data = conn->data;
        for (i = 0; i < varargin_2_idx_0; i++) {
          conn_data[i] = (varargin_2_data[i] != 0.0);
        }
        tooBig = ((varargin_2->size[0] == 1) || (varargin_2->size[1] == 1));
        if (tooBig) {
          k = varargin_2_idx_0 - 1;
          c_s = 0;
          for (last_tmp = 0; last_tmp <= k; last_tmp++) {
            if (conn_data[last_tmp]) {
              c_s++;
            }
          }
          i = b_s->size[0];
          b_s->size[0] = c_s;
          emxEnsureCapacity_real_T(&st, b_s, i, &sc_emlrtRTEI);
          s_data = b_s->data;
          idx = 0;
          for (last_tmp = 0; last_tmp <= k; last_tmp++) {
            if (conn_data[last_tmp]) {
              if (last_tmp > varargin_2_idx_0 - 1) {
                emlrtDynamicBoundsCheckR2012b(last_tmp, 0, varargin_2_idx_0 - 1,
                                              &m_emlrtBCI, &st);
              }
              s_data[idx] = varargin_2_data[last_tmp];
              idx++;
            }
          }
        } else {
          b_st.site = &ed_emlrtRSI;
          indexShapeCheck(&b_st, varargin_2->size, conn->size);
          k = varargin_2_idx_0 - 1;
          c_s = 0;
          for (last_tmp = 0; last_tmp <= k; last_tmp++) {
            if (conn_data[last_tmp]) {
              c_s++;
            }
          }
          i = b_s->size[0];
          b_s->size[0] = c_s;
          emxEnsureCapacity_real_T(&st, b_s, i, &sc_emlrtRTEI);
          s_data = b_s->data;
          idx = 0;
          for (last_tmp = 0; last_tmp <= k; last_tmp++) {
            if (conn_data[last_tmp]) {
              if (last_tmp > varargin_2_idx_0 - 1) {
                emlrtDynamicBoundsCheckR2012b(last_tmp, 0, varargin_2_idx_0 - 1,
                                              &n_emlrtBCI, &st);
              }
              s_data[idx] = varargin_2_data[last_tmp];
              idx++;
            }
          }
        }
        b_st.site = &ad_emlrtRSI;
        tooBig = ((real_T)b_s->size[0] / (real_T)varargin_2_idx_0 > 0.05);
        c_st.site = &bd_emlrtRSI;
        i = varargin_1->size[0] * varargin_1->size[1];
        varargin_1->size[0] = outSizeT_tmp;
        varargin_1->size[1] = b_outSizeT_tmp;
        emxEnsureCapacity_real_T(&c_st, varargin_1, i, &uc_emlrtRTEI);
        hrow_data = varargin_1->data;
        if (tooBig) {
          real_T connDimsT[2];
          real_T padSizeT[2];
          d_st.site = &cd_emlrtRSI;
          padSizeT[0] = aTmp->size[0];
          connDimsT[0] = varargin_2->size[0];
          padSizeT[1] = aTmp->size[1];
          connDimsT[1] = varargin_2->size[1];
          ippfilter_real64(&aTmp_data[0], &hrow_data[0], &outSizeT[0], 2.0,
                           &padSizeT[0], &varargin_2_data[0], &connDimsT[0],
                           true);
        } else {
          real_T connDimsT[2];
          real_T padSizeT[2];
          d_st.site = &dd_emlrtRSI;
          padSizeT[0] = aTmp->size[0];
          connDimsT[0] = conn->size[0];
          padSizeT[1] = aTmp->size[1];
          connDimsT[1] = conn->size[1];
          imfilter_real64(&aTmp_data[0], &hrow_data[0], 2.0, &outSizeT[0], 2.0,
                          &padSizeT[0], &s_data[0], (real_T)b_s->size[0],
                          &conn_data[0], 2.0, &connDimsT[0], &startT[0], 2.0,
                          true, true);
        }
      }
    }
  }
  emxFree_int32_T(sp, &r1);
  emxFree_boolean_T(sp, &c_conn);
  emxFree_int32_T(sp, &r);
  emxFree_boolean_T(sp, &b_conn);
  emxFree_boolean_T(sp, &conn);
  emxFree_real_T(sp, &b_s);
  emxFree_real_T(sp, &s);
  emxFree_real_T(sp, &a__2);
  emxFree_real_T(sp, &hrow);
  emxFree_real_T(sp, &hcol);
  emxFree_real_T(sp, &bTmp);
  emxFree_real_T(sp, &aTmp);
  emxFree_real_T(sp, &v);
  emlrtHeapReferenceStackLeaveFcnR2012b((emlrtConstCTX)sp);
}

/* End of code generation (imfilter.c) */
