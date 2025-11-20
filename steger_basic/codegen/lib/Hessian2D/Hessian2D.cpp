//
// File: Hessian2D.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-15 16:57:54
//

// Include Files
#include "Hessian2D.h"
#include "imfilter.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include <cmath>
#include <emmintrin.h>

// Function Declarations
static void binary_expand_op(double in1_data[], const double in2[2], double in3,
                             const coder::array<double, 2U> &in4,
                             const coder::array<double, 2U> &in5,
                             const coder::array<double, 2U> &in6,
                             int in1_size[2]);

static void binary_expand_op_1(double in1_data[], const double in2[2],
                               double in3, const coder::array<double, 2U> &in4,
                               const coder::array<double, 2U> &in5,
                               int in1_size[2]);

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
// Arguments    : double in1_data[]
//                const double in2[2]
//                double in3
//                const coder::array<double, 2U> &in4
//                const coder::array<double, 2U> &in5
//                const coder::array<double, 2U> &in6
//                int in1_size[2]
// Return Type  : void
//
static void binary_expand_op(double in1_data[], const double in2[2], double in3,
                             const coder::array<double, 2U> &in4,
                             const coder::array<double, 2U> &in5,
                             const coder::array<double, 2U> &in6,
                             int in1_size[2])
{
  coder::array<double, 2U> b_in3;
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
  if (in6.size(0) == 1) {
    if (in5.size(0) == 1) {
      loop_ub = in4.size(0);
    } else {
      loop_ub = in5.size(0);
    }
  } else {
    loop_ub = in6.size(0);
  }
  if (in6.size(1) == 1) {
    if (in5.size(1) == 1) {
      b_loop_ub = in4.size(1);
    } else {
      b_loop_ub = in5.size(1);
    }
  } else {
    b_loop_ub = in6.size(1);
  }
  b_in3.set_size(loop_ub, b_loop_ub);
  stride_0_0 = (in4.size(0) != 1);
  stride_0_1 = (in4.size(1) != 1);
  stride_1_0 = (in5.size(0) != 1);
  stride_1_1 = (in5.size(1) != 1);
  stride_2_0 = (in6.size(0) != 1);
  stride_2_1 = (in6.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  aux_2_1 = 0;
  for (int i{0}; i < b_loop_ub; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      b_in3[i1 + b_in3.size(0) * i] =
          in3 *
          (in4[i1 * stride_0_0 + in4.size(0) * aux_0_1] *
           in5[i1 * stride_1_0 + in5.size(0) * aux_1_1]) *
          in6[i1 * stride_2_0 + in6.size(0) * aux_2_1];
    }
    aux_2_1 += stride_2_1;
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  coder::imfilter(in2, b_in3, in1_data, in1_size);
}

//
// Arguments    : double in1_data[]
//                const double in2[2]
//                double in3
//                const coder::array<double, 2U> &in4
//                const coder::array<double, 2U> &in5
//                int in1_size[2]
// Return Type  : void
//
static void binary_expand_op_1(double in1_data[], const double in2[2],
                               double in3, const coder::array<double, 2U> &in4,
                               const coder::array<double, 2U> &in5,
                               int in1_size[2])
{
  coder::array<double, 2U> b_in3;
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  if (in5.size(0) == 1) {
    loop_ub = in4.size(0);
  } else {
    loop_ub = in5.size(0);
  }
  if (in5.size(1) == 1) {
    b_loop_ub = in4.size(1);
  } else {
    b_loop_ub = in5.size(1);
  }
  b_in3.set_size(loop_ub, b_loop_ub);
  stride_0_0 = (in4.size(0) != 1);
  stride_0_1 = (in4.size(1) != 1);
  stride_1_0 = (in5.size(0) != 1);
  stride_1_1 = (in5.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (int i{0}; i < b_loop_ub; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      b_in3[i1 + b_in3.size(0) * i] =
          in3 * -in4[i1 * stride_0_0 + in4.size(0) * aux_0_1] *
          in5[i1 * stride_1_0 + in5.size(0) * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  coder::imfilter(in2, b_in3, in1_data, in1_size);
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
// Arguments    : const double b_I[2]
//                double Sigma
//                double Dx_data[]
//                int Dx_size[2]
//                double Dy_data[]
//                int Dy_size[2]
//                double Dxx_data[]
//                int Dxx_size[2]
//                double Dxy_data[]
//                int Dxy_size[2]
//                double Dyy_data[]
//                int Dyy_size[2]
// Return Type  : void
//
void Hessian2D(const double b_I[2], double Sigma, double Dx_data[],
               int Dx_size[2], double Dy_data[], int Dy_size[2],
               double Dxx_data[], int Dxx_size[2], double Dxy_data[],
               int Dxy_size[2], double Dyy_data[], int Dyy_size[2])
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
  for (loop_ub = 0; loop_ub < nx; loop_ub++) {
    for (k = 0; k < nx; k++) {
      X[k + X.size(0) * loop_ub] = y[k];
    }
    for (k = 0; k < nx; k++) {
      Y[k + Y.size(0) * loop_ub] = y[loop_ub];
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
    k = (loop_ub_tmp / 2) << 1;
    nx = k - 2;
    for (i = 0; i <= nx; i += 2) {
      r3 = _mm_loadu_pd(&r[i]);
      r4 = _mm_loadu_pd(&a[i]);
      _mm_storeu_pd(
          &r1[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r3, r4), _mm_set1_pd(-1.0)),
                             _mm_set1_pd(d)));
    }
    for (i = k; i < loop_ub_tmp; i++) {
      r1[i] = -(r[i] + a[i]) / d;
    }
  } else {
    binary_expand_op_5(r1, r, a, c_tmp);
  }
  nx = r1.size(0) * r1.size(1);
  for (loop_ub = 0; loop_ub < nx; loop_ub++) {
    r1[loop_ub] = std::exp(r1[loop_ub]);
  }
  if ((r.size(0) == a.size(0)) && (r.size(1) == a.size(1))) {
    d = 2.0 * c_tmp;
    r2.set_size(r.size(0), r.size(1));
    loop_ub = r.size(0) * r.size(1);
    k = (loop_ub / 2) << 1;
    nx = k - 2;
    for (i = 0; i <= nx; i += 2) {
      r3 = _mm_loadu_pd(&r[i]);
      r4 = _mm_loadu_pd(&a[i]);
      _mm_storeu_pd(
          &r2[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r3, r4), _mm_set1_pd(-1.0)),
                             _mm_set1_pd(d)));
    }
    for (i = k; i < loop_ub; i++) {
      r2[i] = -(r[i] + a[i]) / d;
    }
  } else {
    binary_expand_op_5(r2, r, a, c_tmp);
  }
  nx = r2.size(0) * r2.size(1);
  for (loop_ub = 0; loop_ub < nx; loop_ub++) {
    r2[loop_ub] = std::exp(r2[loop_ub]);
  }
  if ((r.size(0) == a.size(0)) && (r.size(1) == a.size(1))) {
    d = 2.0 * c_tmp;
    DGaussxx.set_size(r.size(0), r.size(1));
    loop_ub = r.size(0) * r.size(1);
    k = (loop_ub / 2) << 1;
    nx = k - 2;
    for (i = 0; i <= nx; i += 2) {
      r3 = _mm_loadu_pd(&r[i]);
      r4 = _mm_loadu_pd(&a[i]);
      _mm_storeu_pd(&DGaussxx[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r3, r4),
                                                        _mm_set1_pd(-1.0)),
                                             _mm_set1_pd(d)));
    }
    for (i = k; i < loop_ub; i++) {
      DGaussxx[i] = -(r[i] + a[i]) / d;
    }
  } else {
    binary_expand_op_5(DGaussxx, r, a, c_tmp);
  }
  k = DGaussxx.size(0) * DGaussxx.size(1);
  for (loop_ub = 0; loop_ub < k; loop_ub++) {
    DGaussxx[loop_ub] = std::exp(DGaussxx[loop_ub]);
  }
  if ((r.size(0) == DGaussxx.size(0)) && (r.size(1) == DGaussxx.size(1))) {
    loop_ub = r.size(0) * r.size(1);
    DGaussxx.set_size(r.size(0), r.size(1));
    k = (loop_ub / 2) << 1;
    nx = k - 2;
    for (i = 0; i <= nx; i += 2) {
      r3 = _mm_loadu_pd(&r[i]);
      r4 = _mm_loadu_pd(&DGaussxx[i]);
      _mm_storeu_pd(
          &DGaussxx[i],
          _mm_mul_pd(_mm_mul_pd(_mm_set1_pd(y_tmp),
                                _mm_sub_pd(_mm_div_pd(r3, _mm_set1_pd(c_tmp)),
                                           _mm_set1_pd(1.0))),
                     r4));
    }
    for (i = k; i < loop_ub; i++) {
      DGaussxx[i] = y_tmp * (r[i] / c_tmp - 1.0) * DGaussxx[i];
    }
  } else {
    binary_expand_op_4(DGaussxx, y_tmp, r, c_tmp);
  }
  b_a = 1.0 / (6.2832 * rt_powd_snf(Sigma, 6.0));
  if ((r.size(0) == a.size(0)) && (r.size(1) == a.size(1))) {
    d = 2.0 * c_tmp;
    loop_ub = r.size(0) * r.size(1);
    k = (loop_ub / 2) << 1;
    nx = k - 2;
    for (i = 0; i <= nx; i += 2) {
      r3 = _mm_loadu_pd(&r[i]);
      r4 = _mm_loadu_pd(&a[i]);
      _mm_storeu_pd(
          &r[i], _mm_div_pd(_mm_mul_pd(_mm_add_pd(r3, r4), _mm_set1_pd(-1.0)),
                            _mm_set1_pd(d)));
    }
    for (i = k; i < loop_ub; i++) {
      r[i] = -(r[i] + a[i]) / d;
    }
  } else {
    binary_expand_op_3(r, a, c_tmp);
  }
  nx = r.size(0) * r.size(1);
  for (loop_ub = 0; loop_ub < nx; loop_ub++) {
    r[loop_ub] = std::exp(r[loop_ub]);
  }
  // 卷积
  if ((X.size(0) == r1.size(0)) && (X.size(1) == r1.size(1))) {
    a.set_size(y.size(1), y.size(1));
    k = (loop_ub_tmp / 2) << 1;
    nx = k - 2;
    for (i = 0; i <= nx; i += 2) {
      r3 = _mm_loadu_pd(&X[i]);
      r4 = _mm_loadu_pd(&r1[i]);
      _mm_storeu_pd(&a[i],
                    _mm_mul_pd(_mm_mul_pd(_mm_set1_pd(y_tmp),
                                          _mm_mul_pd(r3, _mm_set1_pd(-1.0))),
                               r4));
    }
    for (i = k; i < loop_ub_tmp; i++) {
      a[i] = y_tmp * -X[i] * r1[i];
    }
    coder::imfilter(b_I, a, Dx_data, Dx_size);
  } else {
    binary_expand_op_1(Dx_data, b_I, y_tmp, X, r1, Dx_size);
  }
  if ((Y.size(0) == r2.size(0)) && (Y.size(1) == r2.size(1))) {
    a.set_size(y.size(1), y.size(1));
    k = (loop_ub_tmp / 2) << 1;
    nx = k - 2;
    for (i = 0; i <= nx; i += 2) {
      r3 = _mm_loadu_pd(&Y[i]);
      r4 = _mm_loadu_pd(&r2[i]);
      _mm_storeu_pd(&a[i],
                    _mm_mul_pd(_mm_mul_pd(_mm_set1_pd(y_tmp),
                                          _mm_mul_pd(r3, _mm_set1_pd(-1.0))),
                               r4));
    }
    for (i = k; i < loop_ub_tmp; i++) {
      a[i] = y_tmp * -Y[i] * r2[i];
    }
    coder::imfilter(b_I, a, Dy_data, Dy_size);
  } else {
    binary_expand_op_1(Dy_data, b_I, y_tmp, Y, r2, Dy_size);
  }
  coder::imfilter(b_I, DGaussxx, Dxx_data, Dxx_size);
  if (X.size(0) == 1) {
    i = Y.size(0);
  } else {
    i = X.size(0);
  }
  if (X.size(1) == 1) {
    loop_ub_tmp = Y.size(1);
  } else {
    loop_ub_tmp = X.size(1);
  }
  if ((X.size(0) == Y.size(0)) && (X.size(1) == Y.size(1)) &&
      (i == r.size(0)) && (loop_ub_tmp == r.size(1))) {
    a.set_size(X.size(0), X.size(1));
    loop_ub = X.size(0) * X.size(1);
    k = (loop_ub / 2) << 1;
    nx = k - 2;
    for (i = 0; i <= nx; i += 2) {
      __m128d r5;
      r3 = _mm_loadu_pd(&X[i]);
      r4 = _mm_loadu_pd(&Y[i]);
      r5 = _mm_loadu_pd(&r[i]);
      _mm_storeu_pd(
          &a[i],
          _mm_mul_pd(_mm_mul_pd(_mm_set1_pd(b_a), _mm_mul_pd(r3, r4)), r5));
    }
    for (i = k; i < loop_ub; i++) {
      a[i] = b_a * (X[i] * Y[i]) * r[i];
    }
    coder::imfilter(b_I, a, Dxy_data, Dxy_size);
  } else {
    binary_expand_op(Dxy_data, b_I, b_a, X, Y, r, Dxy_size);
  }
  loop_ub = DGaussxx.size(1);
  k = DGaussxx.size(0);
  a.set_size(DGaussxx.size(1), DGaussxx.size(0));
  for (i = 0; i < k; i++) {
    for (nx = 0; nx < loop_ub; nx++) {
      a[nx + a.size(0) * i] = DGaussxx[i + DGaussxx.size(0) * nx];
    }
  }
  coder::imfilter(b_I, a, Dyy_data, Dyy_size);
}

//
// File trailer for Hessian2D.cpp
//
// [EOF]
//
