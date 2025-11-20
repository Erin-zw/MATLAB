//
// File: eig2image.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-16 15:04:41
//

// Include Files
#include "eig2image.h"
#include "abs.h"
#include "eml_mtimes_helper.h"
#include "coder_array.h"
#include <cmath>
#include <emmintrin.h>

// Function Declarations
static void binary_expand_op_2(coder::array<double, 2U> &in1,
                               const coder::array<double, 2U> &in3,
                               const coder::array<double, 2U> &in4);

static void binary_expand_op_3(coder::array<double, 2U> &in1,
                               const coder::array<double, 2U> &in2,
                               const coder::array<double, 2U> &in3,
                               const coder::array<double, 2U> &in4);

static void binary_expand_op_4(coder::array<double, 2U> &in1,
                               const coder::array<double, 2U> &in3,
                               const coder::array<double, 2U> &in4,
                               const coder::array<double, 2U> &in5);

static void gt(coder::array<boolean_T, 2U> &in1,
               const coder::array<double, 2U> &in2,
               const coder::array<double, 2U> &in3);

static void plus(coder::array<double, 2U> &in1,
                 const coder::array<double, 2U> &in2,
                 const coder::array<double, 2U> &in3);

// Function Definitions
//
// Arguments    : coder::array<double, 2U> &in1
//                const coder::array<double, 2U> &in3
//                const coder::array<double, 2U> &in4
// Return Type  : void
//
static void binary_expand_op_2(coder::array<double, 2U> &in1,
                               const coder::array<double, 2U> &in3,
                               const coder::array<double, 2U> &in4)
{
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
  in1.set_size(loop_ub, in1.size(1));
  if (in4.size(1) == 1) {
    b_loop_ub = in3.size(1);
  } else {
    b_loop_ub = in4.size(1);
  }
  in1.set_size(in1.size(0), b_loop_ub);
  stride_0_0 = (in3.size(0) != 1);
  stride_0_1 = (in3.size(1) != 1);
  stride_1_0 = (in4.size(0) != 1);
  stride_1_1 = (in4.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (int i{0}; i < b_loop_ub; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      double b_varargin_1;
      double varargin_1;
      varargin_1 = in3[i1 * stride_0_0 + in3.size(0) * aux_0_1];
      b_varargin_1 = in4[i1 * stride_1_0 + in4.size(0) * aux_1_1];
      in1[i1 + in1.size(0) * i] =
          varargin_1 * varargin_1 + b_varargin_1 * b_varargin_1;
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
}

//
// Arguments    : coder::array<double, 2U> &in1
//                const coder::array<double, 2U> &in2
//                const coder::array<double, 2U> &in3
//                const coder::array<double, 2U> &in4
// Return Type  : void
//
static void binary_expand_op_3(coder::array<double, 2U> &in1,
                               const coder::array<double, 2U> &in2,
                               const coder::array<double, 2U> &in3,
                               const coder::array<double, 2U> &in4)
{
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
  if (in4.size(0) == 1) {
    if (in3.size(0) == 1) {
      loop_ub = in2.size(0);
    } else {
      loop_ub = in3.size(0);
    }
  } else {
    loop_ub = in4.size(0);
  }
  in1.set_size(loop_ub, in1.size(1));
  if (in4.size(1) == 1) {
    if (in3.size(1) == 1) {
      b_loop_ub = in2.size(1);
    } else {
      b_loop_ub = in3.size(1);
    }
  } else {
    b_loop_ub = in4.size(1);
  }
  in1.set_size(in1.size(0), b_loop_ub);
  stride_0_0 = (in2.size(0) != 1);
  stride_0_1 = (in2.size(1) != 1);
  stride_1_0 = (in3.size(0) != 1);
  stride_1_1 = (in3.size(1) != 1);
  stride_2_0 = (in4.size(0) != 1);
  stride_2_1 = (in4.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  aux_2_1 = 0;
  for (int i{0}; i < b_loop_ub; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      in1[i1 + in1.size(0) * i] =
          (in2[i1 * stride_0_0 + in2.size(0) * aux_0_1] -
           in3[i1 * stride_1_0 + in3.size(0) * aux_1_1]) +
          in4[i1 * stride_2_0 + in4.size(0) * aux_2_1];
    }
    aux_2_1 += stride_2_1;
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
}

//
// Arguments    : coder::array<double, 2U> &in1
//                const coder::array<double, 2U> &in3
//                const coder::array<double, 2U> &in4
//                const coder::array<double, 2U> &in5
// Return Type  : void
//
static void binary_expand_op_4(coder::array<double, 2U> &in1,
                               const coder::array<double, 2U> &in3,
                               const coder::array<double, 2U> &in4,
                               const coder::array<double, 2U> &in5)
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
  b_in3.set_size(loop_ub, b_loop_ub);
  stride_0_0 = (in3.size(0) != 1);
  stride_0_1 = (in3.size(1) != 1);
  stride_1_0 = (in4.size(0) != 1);
  stride_1_1 = (in4.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (int i{0}; i < b_loop_ub; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      b_in3[i1 + b_in3.size(0) * i] =
          in3[i1 * stride_0_0 + in3.size(0) * aux_0_1] -
          in4[i1 * stride_1_0 + in4.size(0) * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
  if (in5.size(0) == 1) {
    loop_ub = b_in3.size(0);
  } else {
    loop_ub = in5.size(0);
  }
  in1.set_size(loop_ub, in1.size(1));
  if (in5.size(1) == 1) {
    b_loop_ub = b_in3.size(1);
  } else {
    b_loop_ub = in5.size(1);
  }
  in1.set_size(in1.size(0), b_loop_ub);
  stride_0_0 = (b_in3.size(0) != 1);
  stride_0_1 = (b_in3.size(1) != 1);
  stride_1_0 = (in5.size(0) != 1);
  stride_1_1 = (in5.size(1) != 1);
  aux_0_1 = 0;
  aux_1_1 = 0;
  for (int i{0}; i < b_loop_ub; i++) {
    for (int i1{0}; i1 < loop_ub; i1++) {
      double b_varargin_1;
      double varargin_1;
      varargin_1 = b_in3[i1 * stride_0_0 + b_in3.size(0) * aux_0_1];
      b_varargin_1 = in5[i1 * stride_1_0 + in5.size(0) * aux_1_1];
      in1[i1 + in1.size(0) * i] =
          varargin_1 * varargin_1 + 4.0 * (b_varargin_1 * b_varargin_1);
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
}

//
// Arguments    : coder::array<boolean_T, 2U> &in1
//                const coder::array<double, 2U> &in2
//                const coder::array<double, 2U> &in3
// Return Type  : void
//
static void gt(coder::array<boolean_T, 2U> &in1,
               const coder::array<double, 2U> &in2,
               const coder::array<double, 2U> &in3)
{
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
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
          (in2[i1 * stride_0_0 + in2.size(0) * aux_0_1] >
           in3[i1 * stride_1_0 + in3.size(0) * aux_1_1]);
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
}

//
// Arguments    : coder::array<double, 2U> &in1
//                const coder::array<double, 2U> &in2
//                const coder::array<double, 2U> &in3
// Return Type  : void
//
static void plus(coder::array<double, 2U> &in1,
                 const coder::array<double, 2U> &in2,
                 const coder::array<double, 2U> &in3)
{
  int aux_0_1;
  int aux_1_1;
  int b_loop_ub;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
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
      in1[i1 + in1.size(0) * i] = in2[i1 * stride_0_0 + in2.size(0) * aux_0_1] +
                                  in3[i1 * stride_1_0 + in3.size(0) * aux_1_1];
    }
    aux_1_1 += stride_1_1;
    aux_0_1 += stride_0_1;
  }
}

//
// Arguments    : const coder::array<double, 2U> &Dxx
//                const coder::array<double, 2U> &Dxy
//                const coder::array<double, 2U> &Dyy
//                coder::array<double, 2U> &Lambda1
//                coder::array<double, 2U> &Lambda2
//                coder::array<double, 2U> &Ix
//                coder::array<double, 2U> &Iy
// Return Type  : void
//
void eig2image(const coder::array<double, 2U> &Dxx,
               const coder::array<double, 2U> &Dxy,
               const coder::array<double, 2U> &Dyy,
               coder::array<double, 2U> &Lambda1,
               coder::array<double, 2U> &Lambda2, coder::array<double, 2U> &Ix,
               coder::array<double, 2U> &Iy)
{
  __m128d r;
  __m128d r1;
  coder::array<double, 2U> mag;
  coder::array<double, 2U> mu1;
  coder::array<double, 2U> tmp;
  coder::array<double, 2U> v2y;
  coder::array<boolean_T, 2U> r2;
  double b_varargin_1;
  double varargin_1;
  int nx;
  int scalarLB;
  int vectorUB;
  boolean_T b;
  b = ((Dxx.size(0) == Dyy.size(0)) && (Dxx.size(1) == Dyy.size(1)));
  if (Dxx.size(0) == 1) {
    nx = Dyy.size(0);
  } else {
    nx = Dxx.size(0);
  }
  if (Dxx.size(1) == 1) {
    vectorUB = Dyy.size(1);
  } else {
    vectorUB = Dxx.size(1);
  }
  if (b && (nx == Dxy.size(0)) && (vectorUB == Dxy.size(1))) {
    tmp.set_size(Dxx.size(0), Dxx.size(1));
    nx = Dxx.size(0) * Dxx.size(1);
    for (int k{0}; k < nx; k++) {
      varargin_1 = Dxx[k] - Dyy[k];
      b_varargin_1 = Dxy[k];
      tmp[k] = varargin_1 * varargin_1 + 4.0 * (b_varargin_1 * b_varargin_1);
    }
  } else {
    binary_expand_op_4(tmp, Dxx, Dyy, Dxy);
  }
  nx = tmp.size(0) * tmp.size(1);
  scalarLB = (nx / 2) << 1;
  vectorUB = scalarLB - 2;
  for (int k{0}; k <= vectorUB; k += 2) {
    r = _mm_loadu_pd(&tmp[k]);
    _mm_storeu_pd(&tmp[k], _mm_sqrt_pd(r));
  }
  for (int k{scalarLB}; k < nx; k++) {
    tmp[k] = std::sqrt(tmp[k]);
  }
  Iy.set_size(Dxy.size(0), Dxy.size(1));
  nx = Dxy.size(0) * Dxy.size(1);
  scalarLB = (nx / 2) << 1;
  vectorUB = scalarLB - 2;
  for (int k{0}; k <= vectorUB; k += 2) {
    _mm_storeu_pd(&Iy[k], _mm_mul_pd(_mm_set1_pd(2.0), _mm_loadu_pd(&Dxy[k])));
  }
  for (int k{scalarLB}; k < nx; k++) {
    Iy[k] = 2.0 * Dxy[k];
  }
  if (Dyy.size(0) == 1) {
    nx = Dxx.size(0);
  } else {
    nx = Dyy.size(0);
  }
  if (Dyy.size(1) == 1) {
    vectorUB = Dxx.size(1);
  } else {
    vectorUB = Dyy.size(1);
  }
  if (b && (nx == tmp.size(0)) && (vectorUB == tmp.size(1))) {
    v2y.set_size(Dyy.size(0), Dyy.size(1));
    nx = Dyy.size(0) * Dyy.size(1);
    scalarLB = (nx / 2) << 1;
    vectorUB = scalarLB - 2;
    for (int k{0}; k <= vectorUB; k += 2) {
      r = _mm_loadu_pd(&tmp[k]);
      _mm_storeu_pd(&v2y[k], _mm_add_pd(_mm_sub_pd(_mm_loadu_pd(&Dyy[k]),
                                                   _mm_loadu_pd(&Dxx[k])),
                                        r));
    }
    for (int k{scalarLB}; k < nx; k++) {
      v2y[k] = (Dyy[k] - Dxx[k]) + tmp[k];
    }
  } else {
    binary_expand_op_3(v2y, Dyy, Dxx, tmp);
  }
  //  Normalize
  // 标准化
  if ((Iy.size(0) == v2y.size(0)) && (Iy.size(1) == v2y.size(1))) {
    mag.set_size(Iy.size(0), Iy.size(1));
    nx = Iy.size(0) * Iy.size(1);
    for (int k{0}; k < nx; k++) {
      varargin_1 = Iy[k];
      b_varargin_1 = v2y[k];
      mag[k] = varargin_1 * varargin_1 + b_varargin_1 * b_varargin_1;
    }
  } else {
    binary_expand_op_2(mag, Iy, v2y);
  }
  nx = mag.size(0) * mag.size(1);
  scalarLB = (nx / 2) << 1;
  vectorUB = scalarLB - 2;
  for (int k{0}; k <= vectorUB; k += 2) {
    r = _mm_loadu_pd(&mag[k]);
    _mm_storeu_pd(&mag[k], _mm_sqrt_pd(r));
  }
  for (int k{scalarLB}; k < nx; k++) {
    mag[k] = std::sqrt(mag[k]);
  }
  nx = mag.size(0) * mag.size(1) - 1;
  for (scalarLB = 0; scalarLB <= nx; scalarLB++) {
    if (mag[scalarLB] != 0.0) {
      Iy[scalarLB] = Iy[scalarLB] / mag[scalarLB];
    }
  }
  for (scalarLB = 0; scalarLB <= nx; scalarLB++) {
    if (mag[scalarLB] != 0.0) {
      v2y[scalarLB] = v2y[scalarLB] / mag[scalarLB];
    }
  }
  //  The eigenvectors are orthogonal
  // 实对称矩阵性质：不同特征值对应的特征向量是正交的
  Ix.set_size(v2y.size(0), v2y.size(1));
  nx = v2y.size(0) * v2y.size(1);
  scalarLB = (nx / 2) << 1;
  vectorUB = scalarLB - 2;
  for (int k{0}; k <= vectorUB; k += 2) {
    r = _mm_loadu_pd(&v2y[k]);
    _mm_storeu_pd(&Ix[k], _mm_mul_pd(r, _mm_set1_pd(-1.0)));
  }
  for (int k{scalarLB}; k < nx; k++) {
    Ix[k] = -v2y[k];
  }
  //  Compute the eigenvalues
  // 计算特征值
  if (b) {
    Lambda2.set_size(Dxx.size(0), Dxx.size(1));
    nx = Dxx.size(0) * Dxx.size(1);
    scalarLB = (nx / 2) << 1;
    vectorUB = scalarLB - 2;
    for (int k{0}; k <= vectorUB; k += 2) {
      _mm_storeu_pd(&Lambda2[k],
                    _mm_add_pd(_mm_loadu_pd(&Dxx[k]), _mm_loadu_pd(&Dyy[k])));
    }
    for (int k{scalarLB}; k < nx; k++) {
      Lambda2[k] = Dxx[k] + Dyy[k];
    }
  } else {
    plus(Lambda2, Dxx, Dyy);
  }
  if ((Lambda2.size(0) == tmp.size(0)) && (Lambda2.size(1) == tmp.size(1))) {
    mu1.set_size(Lambda2.size(0), Lambda2.size(1));
    nx = Lambda2.size(0) * Lambda2.size(1);
    scalarLB = (nx / 2) << 1;
    vectorUB = scalarLB - 2;
    for (int k{0}; k <= vectorUB; k += 2) {
      r = _mm_loadu_pd(&Lambda2[k]);
      r1 = _mm_loadu_pd(&tmp[k]);
      _mm_storeu_pd(&mu1[k], _mm_mul_pd(_mm_set1_pd(0.5), _mm_add_pd(r, r1)));
    }
    for (int k{scalarLB}; k < nx; k++) {
      mu1[k] = 0.5 * (Lambda2[k] + tmp[k]);
    }
  } else {
    binary_expand_op_1(mu1, Lambda2, tmp);
  }
  if ((Lambda2.size(0) == tmp.size(0)) && (Lambda2.size(1) == tmp.size(1))) {
    nx = Lambda2.size(0) * Lambda2.size(1);
    scalarLB = (nx / 2) << 1;
    vectorUB = scalarLB - 2;
    for (int k{0}; k <= vectorUB; k += 2) {
      r = _mm_loadu_pd(&Lambda2[k]);
      r1 = _mm_loadu_pd(&tmp[k]);
      _mm_storeu_pd(&Lambda2[k],
                    _mm_mul_pd(_mm_set1_pd(0.5), _mm_sub_pd(r, r1)));
    }
    for (int k{scalarLB}; k < nx; k++) {
      Lambda2[k] = 0.5 * (Lambda2[k] - tmp[k]);
    }
  } else {
    binary_expand_op(Lambda2, tmp);
  }
  //  Sort eigen values by absolute value abs(Lambda1)<abs(Lambda2)
  // 按绝对值abs(Lambda1)<abs(Lambda2)对特征值排序
  Lambda1.set_size(mu1.size(0), mu1.size(1));
  nx = mu1.size(0) * mu1.size(1);
  for (int k{0}; k < nx; k++) {
    Lambda1[k] = mu1[k];
  }
  nx = mu1.size(0) * mu1.size(1);
  mag.set_size(static_cast<int>(static_cast<short>(mu1.size(0))),
               static_cast<int>(static_cast<short>(mu1.size(1))));
  for (int k{0}; k < nx; k++) {
    mag[k] = std::abs(mu1[k]);
  }
  coder::b_abs(Lambda2, tmp);
  if ((mag.size(0) == tmp.size(0)) && (mag.size(1) == tmp.size(1))) {
    r2.set_size(mag.size(0), mag.size(1));
    nx = mag.size(0) * mag.size(1);
    for (int k{0}; k < nx; k++) {
      r2[k] = (mag[k] > tmp[k]);
    }
  } else {
    gt(r2, mag, tmp);
  }
  nx = r2.size(0) * r2.size(1) - 1;
  for (scalarLB = 0; scalarLB <= nx; scalarLB++) {
    if (r2[scalarLB]) {
      Lambda1[scalarLB] = Lambda2[scalarLB];
    }
  }
  for (scalarLB = 0; scalarLB <= nx; scalarLB++) {
    if (r2[scalarLB]) {
      Lambda2[scalarLB] = mu1[scalarLB];
    }
  }
  for (scalarLB = 0; scalarLB <= nx; scalarLB++) {
    if (r2[scalarLB]) {
      Ix[scalarLB] = Iy[scalarLB];
    }
  }
  for (scalarLB = 0; scalarLB <= nx; scalarLB++) {
    if (r2[scalarLB]) {
      Iy[scalarLB] = v2y[scalarLB];
    }
  }
}

//
// File trailer for eig2image.cpp
//
// [EOF]
//
