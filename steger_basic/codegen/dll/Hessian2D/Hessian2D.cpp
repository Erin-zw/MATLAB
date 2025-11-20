//
// File: Hessian2D.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-16 09:43:01
//

// Include Files
#include "Hessian2D.h"
#include "imfilter.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include <cmath>
#include <emmintrin.h>

// Function Declarations
static void binary_expand_op(coder::array<double, 2U> &in1, double in2,
                             const coder::array<double, 2U> &in3,
                             const coder::array<double, 2U> &in4,
                             const coder::array<double, 2U> &in5);

static void binary_expand_op_1(coder::array<double, 2U> &in1, double in2,
                               const coder::array<double, 2U> &in3,
                               const coder::array<double, 2U> &in4);

static void binary_expand_op_3(coder::array<double, 2U> &in1,
                               const coder::array<double, 2U> &in2, double in3);

static void binary_expand_op_4(coder::array<double, 2U> &in1, double in2,
                               const coder::array<double, 2U> &in3, double in4);

static void binary_expand_op_5(coder::array<double, 2U> &in1,
                               const coder::array<double, 2U> &in2,
                               const coder::array<double, 2U> &in3, double in4);

static double rt_powd_snf(double u0, double u1);

// Function Definitions
//
// Arguments    : coder::array<double, 2U> &in1
//                double in2
//                const coder::array<double, 2U> &in3
//                const coder::array<double, 2U> &in4
//                const coder::array<double, 2U> &in5
// Return Type  : void
//
static void binary_expand_op(coder::array<double, 2U> &in1, double in2,
                             const coder::array<double, 2U> &in3,
                             const coder::array<double, 2U> &in4,
                             const coder::array<double, 2U> &in5)
{
  coder::array<double, 2U> b_in2;
  int aux_0_1;
  int aux_1_1;
  int aux_2_1;
  int b_loop_ub;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  int stride_2_0;
  int stride_2_1;
  if (in5.size(0) == 1) {
    if (in4.size(0) == 1) {
      loop_ub = in3.size(0);
    } else {
      loop_ub = in4.size(0);
    }
  } else {
    loop_ub = in5.size(0);
  }
  if (in5.size(1) == 1) {
    if (in4.size(1) == 1) {
      b_loop_ub = in3.size(1);
    } else {
      b_loop_ub = in4.size(1);
    }
  } else {
    b_loop_ub = in5.size(1);
  }
  b_in2.set_size(loop_ub, b_loop_ub);
  stride_0_0 = (in3.size(0) != 1);
  stride_0_1 = (in3.size(1) != 1);
  stride_1_0 = (in4.size(0) != 1);
  stride_1_1 = (in4.size(1) != 1);
  stride_2_0 = (in5.size(0) != 1);
  stride_2_1 = (in5.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  aux_2_1 = 0;
  for (int i{0}; i < b_loop_ub; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      b_in2[i1 + b_in2.size(0) * i] =
          in2 *
          (in3[i1 * stride_0_0 + in3.size(0) * aux_0_1] *
           in4[i1 * stride_1_0 + in4.size(0) * aux_1_1]) *
          in5[i1 * stride_2_0 + in5.size(0) * aux_2_1];
    }
    aux_2_1 += stride_2_1;
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  coder::imfilter(in1, b_in2);
}

//
// Arguments    : coder::array<double, 2U> &in1
//                double in2
//                const coder::array<double, 2U> &in3
//                const coder::array<double, 2U> &in4
// Return Type  : void
//
static void binary_expand_op_1(coder::array<double, 2U> &in1, double in2,
                               const coder::array<double, 2U> &in3,
                               const coder::array<double, 2U> &in4)
{
  coder::array<double, 2U> b_in2;
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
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
  b_in2.set_size(loop_ub, b_loop_ub);
  stride_0_0 = (in3.size(0) != 1);
  stride_0_1 = (in3.size(1) != 1);
  stride_1_0 = (in4.size(0) != 1);
  stride_1_1 = (in4.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (int i{0}; i < b_loop_ub; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      b_in2[i1 + b_in2.size(0) * i] =
          in2 * -in3[i1 * stride_0_0 + in3.size(0) * aux_0_1] *
          in4[i1 * stride_1_0 + in4.size(0) * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  coder::imfilter(in1, b_in2);
}

//
// Arguments    : coder::array<double, 2U> &in1
//                const coder::array<double, 2U> &in2
//                double in3
// Return Type  : void
//
static void binary_expand_op_3(coder::array<double, 2U> &in1,
                               const coder::array<double, 2U> &in2, double in3)
{
  coder::array<double, 2U> b_in1;
  double d;
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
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
  b_in1.set_size(loop_ub, b_loop_ub);
  stride_0_0 = (in1.size(0) != 1);
  stride_0_1 = (in1.size(1) != 1);
  stride_1_0 = (in2.size(0) != 1);
  stride_1_1 = (in2.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (int i{0}; i < b_loop_ub; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      b_in1[i1 + b_in1.size(0) * i] =
          -(in1[i1 * stride_0_0 + in1.size(0) * aux_0_1] +
            in2[i1 * stride_1_0 + in2.size(0) * aux_1_1]) /
          d;
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  in1.set_size(loop_ub, b_loop_ub);
  for (int i{0}; i < b_loop_ub; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      in1[i1 + in1.size(0) * i] = b_in1[i1 + b_in1.size(0) * i];
    }
  }
}

//
// Arguments    : coder::array<double, 2U> &in1
//                double in2
//                const coder::array<double, 2U> &in3
//                double in4
// Return Type  : void
//
static void binary_expand_op_4(coder::array<double, 2U> &in1, double in2,
                               const coder::array<double, 2U> &in3, double in4)
{
  coder::array<double, 2U> b_in2;
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  if (in1.size(0) == 1) {
    loop_ub = in3.size(0);
  } else {
    loop_ub = in1.size(0);
  }
  if (in1.size(1) == 1) {
    b_loop_ub = in3.size(1);
  } else {
    b_loop_ub = in1.size(1);
  }
  b_in2.set_size(loop_ub, b_loop_ub);
  stride_0_0 = (in3.size(0) != 1);
  stride_0_1 = (in3.size(1) != 1);
  stride_1_0 = (in1.size(0) != 1);
  stride_1_1 = (in1.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (int i{0}; i < b_loop_ub; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      b_in2[i1 + b_in2.size(0) * i] =
          in2 * (in3[i1 * stride_0_0 + in3.size(0) * aux_0_1] / in4 - 1.0) *
          in1[i1 * stride_1_0 + in1.size(0) * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  in1.set_size(loop_ub, b_loop_ub);
  for (int i{0}; i < b_loop_ub; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      in1[i1 + in1.size(0) * i] = b_in2[i1 + b_in2.size(0) * i];
    }
  }
}

//
// Arguments    : coder::array<double, 2U> &in1
//                const coder::array<double, 2U> &in2
//                const coder::array<double, 2U> &in3
//                double in4
// Return Type  : void
//
static void binary_expand_op_5(coder::array<double, 2U> &in1,
                               const coder::array<double, 2U> &in2,
                               const coder::array<double, 2U> &in3, double in4)
{
  double d;
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  d = 2.0 * in4;
  if (in3.size(0) == 1) {
    loop_ub = in2.size(0);
  } else {
    loop_ub = in3.size(0);
  }
  in1.set_size(loop_ub, in1.size(1));
  if (in3.size(1) == 1) {
    b_loop_ub = in2.size(1);
  } else {
    b_loop_ub = in3.size(1);
  }
  in1.set_size(in1.size(0), b_loop_ub);
  stride_0_0 = (in2.size(0) != 1);
  stride_0_1 = (in2.size(1) != 1);
  stride_1_0 = (in3.size(0) != 1);
  stride_1_1 = (in3.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (int i{0}; i < b_loop_ub; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      in1[i1 + in1.size(0) * i] =
          -(in2[i1 * stride_0_0 + in2.size(0) * aux_0_1] +
            in3[i1 * stride_1_0 + in3.size(0) * aux_1_1]) /
          d;
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
}

//
// Arguments    : double u0
//                double u1
// Return Type  : double
//
static double rt_powd_snf(double u0, double u1)
{
  double y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = rtNaN;
  } else {
    double d;
    double d1;
    d = std::abs(u0);
    d1 = std::abs(u1);
    if (std::isinf(u1)) {
      if (d == 1.0) {
        y = 1.0;
      } else if (d > 1.0) {
        if (u1 > 0.0) {
          y = rtInf;
        } else {
          y = 0.0;
        }
      } else if (u1 > 0.0) {
        y = 0.0;
      } else {
        y = rtInf;
      }
    } else if (d1 == 0.0) {
      y = 1.0;
    } else if (d1 == 1.0) {
      if (u1 > 0.0) {
        y = u0;
      } else {
        y = 1.0 / u0;
      }
    } else if (u1 == 2.0) {
      y = u0 * u0;
    } else if ((u1 == 0.5) && (u0 >= 0.0)) {
      y = std::sqrt(u0);
    } else if ((u0 < 0.0) && (u1 > std::floor(u1))) {
      y = rtNaN;
    } else {
      y = std::pow(u0, u1);
    }
  }
  return y;
}

//
// Arguments    : const coder::array<double, 2U> &b_I
//                double Sigma
//                coder::array<double, 2U> &Dx
//                coder::array<double, 2U> &Dy
//                coder::array<double, 2U> &Dxx
//                coder::array<double, 2U> &Dxy
//                coder::array<double, 2U> &Dyy
// Return Type  : void
//
void Hessian2D(const coder::array<double, 2U> &b_I, double Sigma,
               coder::array<double, 2U> &Dx, coder::array<double, 2U> &Dy,
               coder::array<double, 2U> &Dxx, coder::array<double, 2U> &Dxy,
               coder::array<double, 2U> &Dyy)
{
  __m128d r3;
  __m128d r4;
  coder::array<double, 2U> DGaussxx;
  coder::array<double, 2U> X;
  coder::array<double, 2U> Y;
  coder::array<double, 2U> a;
  coder::array<double, 2U> r;
  coder::array<double, 2U> r1;
  coder::array<double, 2U> r2;
  coder::array<double, 2U> y;
  double b_a;
  double c_tmp;
  double d;
  double y_tmp;
  int b_k;
  int i;
  int k;
  int loop_ub;
  int loop_ub_tmp;
  int nx;
  // 构造高斯模板
  y_tmp = std::round(3.0 * Sigma);
  if (std::isnan(-y_tmp) || std::isnan(y_tmp)) {
    y.set_size(1, 1);
    y[0] = rtNaN;
  } else if (y_tmp < -y_tmp) {
    y.set_size(1, 0);
  } else if ((std::isinf(-y_tmp) || std::isinf(y_tmp)) && (-y_tmp == y_tmp)) {
    y.set_size(1, 1);
    y[0] = rtNaN;
  } else {
    loop_ub = static_cast<int>(y_tmp - (-y_tmp));
    y.set_size(1, loop_ub + 1);
    for (i = 0; i <= loop_ub; i++) {
      y[i] = -y_tmp + static_cast<double>(i);
    }
  }
  nx = y.size(1);
  X.set_size(y.size(1), y.size(1));
  Y.set_size(y.size(1), y.size(1));
  for (k = 0; k < nx; k++) {
    for (b_k = 0; b_k < nx; b_k++) {
      X[b_k + X.size(0) * k] = y[b_k];
    }
    for (b_k = 0; b_k < nx; b_k++) {
      Y[b_k + Y.size(0) * k] = y[k];
    }
  }
  r.set_size(y.size(1), y.size(1));
  loop_ub_tmp = X.size(0) * X.size(1);
  for (i = 0; i < loop_ub_tmp; i++) {
    y_tmp = X[i];
    r[i] = y_tmp * y_tmp;
  }
  a.set_size(y.size(1), y.size(1));
  for (i = 0; i < loop_ub_tmp; i++) {
    y_tmp = Y[i];
    a[i] = y_tmp * y_tmp;
  }
  y_tmp = 1.0 / (6.2832 * rt_powd_snf(Sigma, 4.0));
  c_tmp = Sigma * Sigma;
  if ((r.size(0) == a.size(0)) && (r.size(1) == a.size(1))) {
    d = 2.0 * c_tmp;
    r1.set_size(y.size(1), y.size(1));
    nx = (loop_ub_tmp / 2) << 1;
    b_k = nx - 2;
    for (i = 0; i <= b_k; i += 2) {
      r3 = _mm_loadu_pd(&r[i]);
      r4 = _mm_loadu_pd(&a[i]);
      _mm_storeu_pd(
          &r1[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r3, r4), _mm_set1_pd(-1.0)),
                             _mm_set1_pd(d)));
    }
    for (i = nx; i < loop_ub_tmp; i++) {
      r1[i] = -(r[i] + a[i]) / d;
    }
  } else {
    binary_expand_op_5(r1, r, a, c_tmp);
  }
  nx = r1.size(0) * r1.size(1);
  for (k = 0; k < nx; k++) {
    r1[k] = std::exp(r1[k]);
  }
  if ((r.size(0) == a.size(0)) && (r.size(1) == a.size(1))) {
    d = 2.0 * c_tmp;
    r2.set_size(r.size(0), r.size(1));
    loop_ub = r.size(0) * r.size(1);
    nx = (loop_ub / 2) << 1;
    b_k = nx - 2;
    for (i = 0; i <= b_k; i += 2) {
      r3 = _mm_loadu_pd(&r[i]);
      r4 = _mm_loadu_pd(&a[i]);
      _mm_storeu_pd(
          &r2[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r3, r4), _mm_set1_pd(-1.0)),
                             _mm_set1_pd(d)));
    }
    for (i = nx; i < loop_ub; i++) {
      r2[i] = -(r[i] + a[i]) / d;
    }
  } else {
    binary_expand_op_5(r2, r, a, c_tmp);
  }
  nx = r2.size(0) * r2.size(1);
  for (k = 0; k < nx; k++) {
    r2[k] = std::exp(r2[k]);
  }
  if ((r.size(0) == a.size(0)) && (r.size(1) == a.size(1))) {
    d = 2.0 * c_tmp;
    DGaussxx.set_size(r.size(0), r.size(1));
    loop_ub = r.size(0) * r.size(1);
    nx = (loop_ub / 2) << 1;
    b_k = nx - 2;
    for (i = 0; i <= b_k; i += 2) {
      r3 = _mm_loadu_pd(&r[i]);
      r4 = _mm_loadu_pd(&a[i]);
      _mm_storeu_pd(&DGaussxx[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r3, r4),
                                                        _mm_set1_pd(-1.0)),
                                             _mm_set1_pd(d)));
    }
    for (i = nx; i < loop_ub; i++) {
      DGaussxx[i] = -(r[i] + a[i]) / d;
    }
  } else {
    binary_expand_op_5(DGaussxx, r, a, c_tmp);
  }
  nx = DGaussxx.size(0) * DGaussxx.size(1);
  for (k = 0; k < nx; k++) {
    DGaussxx[k] = std::exp(DGaussxx[k]);
  }
  if ((r.size(0) == DGaussxx.size(0)) && (r.size(1) == DGaussxx.size(1))) {
    loop_ub = r.size(0) * r.size(1);
    DGaussxx.set_size(r.size(0), r.size(1));
    nx = (loop_ub / 2) << 1;
    b_k = nx - 2;
    for (i = 0; i <= b_k; i += 2) {
      r3 = _mm_loadu_pd(&r[i]);
      r4 = _mm_loadu_pd(&DGaussxx[i]);
      _mm_storeu_pd(
          &DGaussxx[i],
          _mm_mul_pd(_mm_mul_pd(_mm_set1_pd(y_tmp),
                                _mm_sub_pd(_mm_div_pd(r3, _mm_set1_pd(c_tmp)),
                                           _mm_set1_pd(1.0))),
                     r4));
    }
    for (i = nx; i < loop_ub; i++) {
      DGaussxx[i] = y_tmp * (r[i] / c_tmp - 1.0) * DGaussxx[i];
    }
  } else {
    binary_expand_op_4(DGaussxx, y_tmp, r, c_tmp);
  }
  b_a = 1.0 / (6.2832 * rt_powd_snf(Sigma, 6.0));
  if ((r.size(0) == a.size(0)) && (r.size(1) == a.size(1))) {
    d = 2.0 * c_tmp;
    loop_ub = r.size(0) * r.size(1);
    nx = (loop_ub / 2) << 1;
    b_k = nx - 2;
    for (i = 0; i <= b_k; i += 2) {
      r3 = _mm_loadu_pd(&r[i]);
      r4 = _mm_loadu_pd(&a[i]);
      _mm_storeu_pd(
          &r[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r3, r4), _mm_set1_pd(-1.0)),
                            _mm_set1_pd(d)));
    }
    for (i = nx; i < loop_ub; i++) {
      r[i] = -(r[i] + a[i]) / d;
    }
  } else {
    binary_expand_op_3(r, a, c_tmp);
  }
  nx = r.size(0) * r.size(1);
  for (k = 0; k < nx; k++) {
    r[k] = std::exp(r[k]);
  }
  // 卷积
  Dx.set_size(b_I.size(0), b_I.size(1));
  k = b_I.size(0) * b_I.size(1);
  for (i = 0; i < k; i++) {
    Dx[i] = b_I[i];
  }
  if ((X.size(0) == r1.size(0)) && (X.size(1) == r1.size(1))) {
    a.set_size(y.size(1), y.size(1));
    nx = (loop_ub_tmp / 2) << 1;
    b_k = nx - 2;
    for (i = 0; i <= b_k; i += 2) {
      r3 = _mm_loadu_pd(&X[i]);
      r4 = _mm_loadu_pd(&r1[i]);
      _mm_storeu_pd(&a[i],
                    _mm_mul_pd(_mm_mul_pd(_mm_set1_pd(y_tmp),
                                          _mm_mul_pd(r3, _mm_set1_pd(-1.0))),
                               r4));
    }
    for (i = nx; i < loop_ub_tmp; i++) {
      a[i] = y_tmp * -X[i] * r1[i];
    }
    coder::imfilter(Dx, a);
  } else {
    binary_expand_op_1(Dx, y_tmp, X, r1);
  }
  Dy.set_size(b_I.size(0), b_I.size(1));
  for (i = 0; i < k; i++) {
    Dy[i] = b_I[i];
  }
  if ((Y.size(0) == r2.size(0)) && (Y.size(1) == r2.size(1))) {
    a.set_size(y.size(1), y.size(1));
    nx = (loop_ub_tmp / 2) << 1;
    b_k = nx - 2;
    for (i = 0; i <= b_k; i += 2) {
      r3 = _mm_loadu_pd(&Y[i]);
      r4 = _mm_loadu_pd(&r2[i]);
      _mm_storeu_pd(&a[i],
                    _mm_mul_pd(_mm_mul_pd(_mm_set1_pd(y_tmp),
                                          _mm_mul_pd(r3, _mm_set1_pd(-1.0))),
                               r4));
    }
    for (i = nx; i < loop_ub_tmp; i++) {
      a[i] = y_tmp * -Y[i] * r2[i];
    }
    coder::imfilter(Dy, a);
  } else {
    binary_expand_op_1(Dy, y_tmp, Y, r2);
  }
  Dxx.set_size(b_I.size(0), b_I.size(1));
  for (i = 0; i < k; i++) {
    Dxx[i] = b_I[i];
  }
  coder::imfilter(Dxx, DGaussxx);
  Dxy.set_size(b_I.size(0), b_I.size(1));
  for (i = 0; i < k; i++) {
    Dxy[i] = b_I[i];
  }
  if (X.size(0) == 1) {
    i = Y.size(0);
  } else {
    i = X.size(0);
  }
  if (X.size(1) == 1) {
    loop_ub = Y.size(1);
  } else {
    loop_ub = X.size(1);
  }
  if ((X.size(0) == Y.size(0)) && (X.size(1) == Y.size(1)) &&
      (i == r.size(0)) && (loop_ub == r.size(1))) {
    a.set_size(X.size(0), X.size(1));
    loop_ub = X.size(0) * X.size(1);
    nx = (loop_ub / 2) << 1;
    b_k = nx - 2;
    for (i = 0; i <= b_k; i += 2) {
      __m128d r5;
      r3 = _mm_loadu_pd(&X[i]);
      r4 = _mm_loadu_pd(&Y[i]);
      r5 = _mm_loadu_pd(&r[i]);
      _mm_storeu_pd(
          &a[i],
          _mm_mul_pd(_mm_mul_pd(_mm_set1_pd(b_a), _mm_mul_pd(r3, r4)), r5));
    }
    for (i = nx; i < loop_ub; i++) {
      a[i] = b_a * (X[i] * Y[i]) * r[i];
    }
    coder::imfilter(Dxy, a);
  } else {
    binary_expand_op(Dxy, b_a, X, Y, r);
  }
  Dyy.set_size(b_I.size(0), b_I.size(1));
  for (i = 0; i < k; i++) {
    Dyy[i] = b_I[i];
  }
  loop_ub = DGaussxx.size(1);
  nx = DGaussxx.size(0);
  a.set_size(DGaussxx.size(1), DGaussxx.size(0));
  for (i = 0; i < nx; i++) {
    for (k = 0; k < loop_ub; k++) {
      a[k + a.size(0) * i] = DGaussxx[i + DGaussxx.size(0) * k];
    }
  }
  coder::imfilter(Dyy, a);
}

//
// File trailer for Hessian2D.cpp
//
// [EOF]
//
