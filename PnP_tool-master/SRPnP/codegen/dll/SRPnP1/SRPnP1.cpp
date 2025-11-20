//
// File: SRPnP1.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2025-08-13 15:26:07
//

// Include Files
#include "SRPnP1.h"
#include "RefineGaussNewton.h"
#include "calcampose.h"
#include "minOrMax.h"
#include "mldivide.h"
#include "norm.h"
#include "nullAssignment.h"
#include "polyval.h"
#include "roots.h"
#include "rt_nonfinite.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <emmintrin.h>

// Function Definitions
//
// This version select the minimum with the least re-projetion resudual as
//  the optimum of the solution;
//
// Arguments    : double XX[12]
//                const double xx[8]
//                double R[9]
//                double t[3]
// Return Type  : void
//
void SRPnP1(double XX[12], const double xx[8], double R[9], double t[3])
{
  __m128d r;
  __m128d r1;
  creal_T t2s_data[7];
  creal_T c_data[4];
  double R_test_data[252];
  double B1[80];
  double E1[80];
  double C1[30];
  double err_data[28];
  double A[24];
  double E[24];
  double y_tmp[24];
  double XXc[12];
  double XXcs[12];
  double XXw[12];
  double xxv[12];
  double D4[10];
  double C[9];
  double Rx[9];
  double b_y_tmp[9];
  double D7[8];
  double b_D7[8];
  double b_t2s_data[7];
  double p[7];
  double y_data[7];
  double p0[3];
  double x[3];
  double y[3];
  double z[3];
  double A1;
  double A2;
  double A3;
  double A4;
  double A6;
  double D1;
  double D2;
  double a;
  double b_Rx;
  double b_a;
  double b_xxv;
  double c_Rx;
  double d_Rx;
  double factor;
  double l;
  double lmin;
  double maxreal;
  double sg1;
  double sg1_tmp;
  int err_size[2];
  int b_i1;
  int b_i2;
  int b_t2s_size;
  int i;
  int i1;
  int ibtile;
  int max_solutions;
  int t2s_size;
  int xxv_tmp;
  boolean_T b_y_data[7];
  //  Author :  Ping Wang
  //  Contact:  pingwangsky@gmail.com
  //  This programe is implemented in matlab 2018a
  //  License:  Copyright (c) 2019 Ping Wang, All rights reserved
  //  Address:  College of Electrical and Information Engineering, Lanzhou
  //  University of Technology My site:
  //  https://sites.google.com/view/ping-wang-homepage
  std::copy(&XX[0], &XX[12], &XXw[0]);
  A[0] = 1.0;
  A[8] = 0.0;
  A[16] = -xx[0];
  A[1] = 0.0;
  A[9] = 1.0;
  A[17] = -xx[1];
  D2 = xx[0] * XX[2];
  A1 = -2.0 * XX[2];
  A6 = 2.0 * XX[0];
  maxreal = A6 * xx[0];
  lmin = 2.0 * XX[1];
  l = lmin * xx[0];
  B1[0] = -XX[0] + D2;
  B1[8] = l;
  B1[16] = A1 - maxreal;
  B1[24] = lmin;
  B1[32] = -XX[0] - D2;
  B1[40] = -2.0 * XX[1];
  B1[48] = A1 + maxreal;
  B1[56] = XX[0] - D2;
  B1[64] = l;
  B1[72] = D2 + XX[0];
  D2 = xx[1] * XX[2];
  lmin *= xx[1];
  maxreal = -2.0 * XX[0];
  B1[1] = -XX[1] + D2;
  B1[9] = lmin + 2.0 * XX[2];
  B1[17] = maxreal * xx[1];
  B1[25] = maxreal;
  B1[33] = XX[1] - D2;
  B1[41] = maxreal;
  B1[49] = A6 * xx[1];
  B1[57] = -XX[1] - D2;
  B1[65] = A1 + lmin;
  B1[73] = D2 + XX[1];
  A[2] = 1.0;
  A[10] = 0.0;
  A[18] = -xx[2];
  A[3] = 0.0;
  A[11] = 1.0;
  A[19] = -xx[3];
  D2 = xx[2] * XX[5];
  A1 = -2.0 * XX[5];
  A6 = 2.0 * XX[3];
  maxreal = A6 * xx[2];
  lmin = 2.0 * XX[4];
  l = lmin * xx[2];
  B1[2] = -XX[3] + D2;
  B1[10] = l;
  B1[18] = A1 - maxreal;
  B1[26] = lmin;
  B1[34] = -XX[3] - D2;
  B1[42] = -2.0 * XX[4];
  B1[50] = A1 + maxreal;
  B1[58] = XX[3] - D2;
  B1[66] = l;
  B1[74] = D2 + XX[3];
  D2 = xx[3] * XX[5];
  lmin *= xx[3];
  maxreal = -2.0 * XX[3];
  B1[3] = -XX[4] + D2;
  B1[11] = lmin + 2.0 * XX[5];
  B1[19] = maxreal * xx[3];
  B1[27] = maxreal;
  B1[35] = XX[4] - D2;
  B1[43] = maxreal;
  B1[51] = A6 * xx[3];
  B1[59] = -XX[4] - D2;
  B1[67] = A1 + lmin;
  B1[75] = D2 + XX[4];
  A[4] = 1.0;
  A[12] = 0.0;
  A[20] = -xx[4];
  A[5] = 0.0;
  A[13] = 1.0;
  A[21] = -xx[5];
  D2 = xx[4] * XX[8];
  A1 = -2.0 * XX[8];
  A6 = 2.0 * XX[6];
  maxreal = A6 * xx[4];
  lmin = 2.0 * XX[7];
  l = lmin * xx[4];
  B1[4] = -XX[6] + D2;
  B1[12] = l;
  B1[20] = A1 - maxreal;
  B1[28] = lmin;
  B1[36] = -XX[6] - D2;
  B1[44] = -2.0 * XX[7];
  B1[52] = A1 + maxreal;
  B1[60] = XX[6] - D2;
  B1[68] = l;
  B1[76] = D2 + XX[6];
  D2 = xx[5] * XX[8];
  lmin *= xx[5];
  maxreal = -2.0 * XX[6];
  B1[5] = -XX[7] + D2;
  B1[13] = lmin + 2.0 * XX[8];
  B1[21] = maxreal * xx[5];
  B1[29] = maxreal;
  B1[37] = XX[7] - D2;
  B1[45] = maxreal;
  B1[53] = A6 * xx[5];
  B1[61] = -XX[7] - D2;
  B1[69] = A1 + lmin;
  B1[77] = D2 + XX[7];
  A[6] = 1.0;
  A[14] = 0.0;
  A[22] = -xx[6];
  A[7] = 0.0;
  A[15] = 1.0;
  A[23] = -xx[7];
  D2 = xx[6] * XX[11];
  A1 = -2.0 * XX[11];
  A6 = 2.0 * XX[9];
  maxreal = A6 * xx[6];
  lmin = 2.0 * XX[10];
  l = lmin * xx[6];
  B1[6] = -XX[9] + D2;
  B1[14] = l;
  B1[22] = A1 - maxreal;
  B1[30] = lmin;
  B1[38] = -XX[9] - D2;
  B1[46] = -2.0 * XX[10];
  B1[54] = A1 + maxreal;
  B1[62] = XX[9] - D2;
  B1[70] = l;
  B1[78] = D2 + XX[9];
  D2 = xx[7] * XX[11];
  lmin *= xx[7];
  maxreal = -2.0 * XX[9];
  B1[7] = -XX[10] + D2;
  B1[15] = lmin + 2.0 * XX[11];
  B1[23] = maxreal * xx[7];
  B1[31] = maxreal;
  B1[39] = XX[10] - D2;
  B1[47] = maxreal;
  B1[55] = A6 * xx[7];
  B1[63] = -XX[10] - D2;
  B1[71] = A1 + lmin;
  B1[79] = D2 + XX[10];
  for (i = 0; i < 8; i++) {
    y_tmp[3 * i] = A[i];
    y_tmp[3 * i + 1] = A[i + 8];
    y_tmp[3 * i + 2] = A[i + 16];
  }
  for (i = 0; i < 3; i++) {
    for (i1 = 0; i1 < 3; i1++) {
      D2 = 0.0;
      for (int i2{0}; i2 < 8; i2++) {
        D2 += y_tmp[i + 3 * i2] * A[i2 + (i1 << 3)];
      }
      b_y_tmp[i + 3 * i1] = D2;
    }
  }
  coder::mldivide(b_y_tmp, y_tmp, E);
  for (i = 0; i < 3; i++) {
    for (i1 = 0; i1 < 10; i1++) {
      D2 = 0.0;
      for (int i2{0}; i2 < 8; i2++) {
        D2 += E[i + 3 * i2] * B1[i2 + (i1 << 3)];
      }
      C1[i + 3 * i1] = D2;
    }
  }
  for (i = 0; i < 8; i++) {
    D2 = A[i];
    A1 = A[i + 8];
    A6 = A[i + 16];
    for (i1 = 0; i1 < 10; i1++) {
      max_solutions = i + (i1 << 3);
      E1[max_solutions] =
          ((D2 * C1[3 * i1] + A1 * C1[3 * i1 + 1]) + A6 * C1[3 * i1 + 2]) -
          B1[max_solutions];
    }
  }
  // normalized;
  for (i = 0; i < 4; i++) {
    xxv_tmp = i << 1;
    xxv[3 * i] = xx[xxv_tmp];
    xxv[3 * i + 1] = xx[xxv_tmp + 1];
    xxv[3 * i + 2] = 1.0;
  }
  D2 = coder::b_norm(&xxv[0]);
  r = _mm_loadu_pd(&xxv[0]);
  _mm_storeu_pd(&xxv[0], _mm_div_pd(r, _mm_set1_pd(D2)));
  xxv[2] /= D2;
  D2 = coder::b_norm(&xxv[3]);
  r = _mm_loadu_pd(&xxv[3]);
  _mm_storeu_pd(&xxv[3], _mm_div_pd(r, _mm_set1_pd(D2)));
  xxv[5] /= D2;
  D2 = coder::b_norm(&xxv[6]);
  r = _mm_loadu_pd(&xxv[6]);
  _mm_storeu_pd(&xxv[6], _mm_div_pd(r, _mm_set1_pd(D2)));
  xxv[8] /= D2;
  D2 = coder::b_norm(&xxv[9]);
  r = _mm_loadu_pd(&xxv[9]);
  _mm_storeu_pd(&xxv[9], _mm_div_pd(r, _mm_set1_pd(D2)));
  xxv[11] /= D2;
  //  selecting an edge $P_{i1}P_{i2}$ whose projection length
  //  is the longest in image plane.
  lmin = rtInf;
  b_i1 = -1;
  b_i2 = -1;
  for (int b_i{0}; b_i < 3; b_i++) {
    i = 2 - b_i;
    for (xxv_tmp = 0; xxv_tmp <= i; xxv_tmp++) {
      max_solutions = (b_i + xxv_tmp) + 1;
      l = (xxv[3 * b_i] * xxv[3 * max_solutions] +
           xxv[3 * b_i + 1] * xxv[3 * max_solutions + 1]) +
          xxv[3 * b_i + 2] * xxv[3 * max_solutions + 2];
      if (l < lmin) {
        b_i1 = b_i;
        b_i2 = max_solutions;
        lmin = l;
      }
    }
  }
  //  calculating the rotation matrix of $O_aX_aY_aZ_a$.
  r = _mm_loadu_pd(&XX[3 * b_i1]);
  r1 = _mm_loadu_pd(&XX[3 * b_i2]);
  r = _mm_div_pd(_mm_add_pd(r, r1), _mm_set1_pd(2.0));
  _mm_storeu_pd(&p0[0], r);
  r1 = _mm_loadu_pd(&XX[3 * b_i2]);
  _mm_storeu_pd(&x[0], _mm_sub_pd(r1, r));
  i = 3 * b_i2 + 2;
  D2 = XX[i];
  i1 = 3 * b_i1 + 2;
  A1 = (XX[i1] + D2) / 2.0;
  x[2] = D2 - A1;
  D2 = coder::b_norm(x);
  A6 = x[0] / D2;
  x[0] = A6;
  lmin = 0.0 * A6;
  A6 = x[1] / D2;
  x[1] = A6;
  a = lmin + A6;
  b_a = lmin + 0.0 * A6;
  A6 = x[2] / D2;
  a += 0.0 * A6;
  b_a += A6;
  if (std::abs(a) < std::abs(b_a)) {
    z[0] = x[1] * 0.0 - A6;
    z[1] = A6 * 0.0 - x[0] * 0.0;
    z[2] = x[0] - x[1] * 0.0;
    D2 = coder::b_norm(z);
    r = _mm_loadu_pd(&z[0]);
    _mm_storeu_pd(&z[0], _mm_div_pd(r, _mm_set1_pd(D2)));
    z[2] /= D2;
    y[0] = z[1] * A6 - x[1] * z[2];
    y[1] = x[0] * z[2] - z[0] * A6;
    y[2] = z[0] * x[1] - x[0] * z[1];
    D2 = coder::b_norm(y);
    r = _mm_loadu_pd(&y[0]);
    _mm_storeu_pd(&y[0], _mm_div_pd(r, _mm_set1_pd(D2)));
    y[2] /= D2;
  } else {
    y[0] = 0.0 * A6 - x[1];
    y[1] = x[0] - 0.0 * A6;
    y[2] = 0.0 * x[1] - 0.0 * x[0];
    D2 = coder::b_norm(y);
    r = _mm_loadu_pd(&y[0]);
    _mm_storeu_pd(&y[0], _mm_div_pd(r, _mm_set1_pd(D2)));
    y[2] /= D2;
    z[0] = x[1] * y[2] - y[1] * A6;
    z[1] = y[0] * A6 - x[0] * y[2];
    z[2] = x[0] * y[1] - y[0] * x[1];
    D2 = coder::b_norm(z);
    r = _mm_loadu_pd(&z[0]);
    _mm_storeu_pd(&z[0], _mm_div_pd(r, _mm_set1_pd(D2)));
    z[2] /= D2;
  }
  //  transforming the reference points form orignial object space
  //  to the new coordinate frame  $O_aX_aY_aZ_a$.
  D2 = p0[0];
  maxreal = p0[1];
  for (max_solutions = 0; max_solutions < 4; max_solutions++) {
    ibtile = max_solutions * 3;
    XXcs[ibtile] = D2;
    XXcs[ibtile + 1] = maxreal;
    XXcs[ibtile + 2] = A1;
  }
  Rx[0] = x[0];
  Rx[1] = y[0];
  Rx[2] = z[0];
  Rx[3] = x[1];
  Rx[4] = y[1];
  Rx[5] = z[1];
  Rx[6] = A6;
  Rx[7] = y[2];
  Rx[8] = z[2];
  for (int i2{0}; i2 <= 10; i2 += 2) {
    r = _mm_loadu_pd(&XX[i2]);
    r1 = _mm_loadu_pd(&XXcs[i2]);
    _mm_storeu_pd(&XXcs[i2], _mm_sub_pd(r, r1));
  }
  //  Dividing the n-point set into (n-2) 3-point subsets
  //  and setting up the P3P equations
  b_xxv = 0.0;
  for (int i2{0}; i2 < 3; i2++) {
    D2 = Rx[i2];
    A1 = Rx[i2 + 3];
    A6 = Rx[i2 + 6];
    for (max_solutions = 0; max_solutions < 4; max_solutions++) {
      XX[i2 + 3 * max_solutions] =
          (D2 * XXcs[3 * max_solutions] + A1 * XXcs[3 * max_solutions + 1]) +
          A6 * XXcs[3 * max_solutions + 2];
    }
    xxv_tmp = i2 + 3 * b_i1;
    max_solutions = i2 + 3 * b_i2;
    b_xxv += xxv[xxv_tmp] * xxv[max_solutions];
    x[i2] = XX[xxv_tmp] - XX[max_solutions];
  }
  sg1_tmp = 1.0 - b_xxv * b_xxv;
  sg1 = std::sqrt(sg1_tmp);
  D1 = coder::b_norm(x);
  std::memset(&D4[0], 0, 10U * sizeof(double));
  max_solutions = -1;
  for (int b_i{0}; b_i < 4; b_i++) {
    if ((b_i != b_i1) && (b_i != b_i2)) {
      double c_xxv;
      double d_xxv;
      max_solutions++;
      lmin = xxv[3 * b_i];
      x[0] = XX[3 * b_i1] - XX[3 * b_i];
      ibtile = 3 * b_i + 1;
      l = xxv[ibtile];
      xxv_tmp = 3 * b_i1 + 1;
      x[1] = XX[xxv_tmp] - XX[ibtile];
      ibtile = 3 * b_i + 2;
      maxreal = xxv[ibtile];
      c_xxv = (xxv[3 * b_i1] * lmin + xxv[xxv_tmp] * l) + xxv[i1] * maxreal;
      d_xxv = (xxv[3 * b_i2] * lmin + xxv[3 * b_i2 + 1] * l) + xxv[i] * maxreal;
      lmin = XX[ibtile];
      x[2] = XX[i1] - lmin;
      b_a = c_xxv * c_xxv;
      l = std::sqrt(1.0 - b_a);
      D2 = coder::b_norm(x);
      r = _mm_loadu_pd(&XX[3 * b_i]);
      r1 = _mm_loadu_pd(&XX[3 * b_i2]);
      _mm_storeu_pd(&x[0], _mm_sub_pd(r, r1));
      x[2] = lmin - XX[i];
      maxreal = coder::b_norm(x);
      //  Author :  Ping Wang
      //  Contact:  pingwangsky@gmail.com
      //  This programe is implemented in matlab 2018a
      //  License:  Copyright (c) 2019 Ping Wang, All rights reserved
      //  Address:  College of Electrical and Information Engineering, Lanzhou
      //  University of Technology My site:
      //  https://sites.google.com/view/ping-wang-homepage
      a = D2 / D1;
      A1 = a * a;
      factor = sg1 * sg1;
      A2 = A1 * factor - l * l;
      A3 = c_xxv * d_xxv - b_xxv;
      A4 = b_xxv * d_xxv - c_xxv;
      lmin = D1 * D1;
      A6 = ((maxreal * maxreal - lmin) - D2 * D2) / (2.0 * lmin);
      lmin = ((sg1_tmp - b_a) + b_xxv * c_xxv * d_xxv) + A6 * factor;
      l = d_xxv * d_xxv;
      D4[max_solutions] = A6 * A6 - A1 * l;
      D4[max_solutions + 2] = 2.0 * (A3 * A6 - A1 * A4 * d_xxv);
      maxreal = A4 * A4;
      D4[max_solutions + 4] =
          ((A3 * A3 + 2.0 * A6 * lmin) - A1 * maxreal) - A2 * l;
      D4[max_solutions + 6] = 2.0 * (A3 * lmin - A2 * A4 * d_xxv);
      D4[max_solutions + 8] = lmin * lmin - A2 * maxreal;
    }
  }
  std::memset(&D7[0], 0, 8U * sizeof(double));
  for (int b_i{0}; b_i < 2; b_i++) {
    //  Author :  Ping Wang
    //  Contact:  pingwangsky@gmail.com
    //  This programe is implemented in matlab 2018a
    //  License:  Copyright (c) 2019 Ping Wang, All rights reserved
    //  Address:  College of Electrical and Information Engineering, Lanzhou
    //  University of Technology My site:
    //  https://sites.google.com/view/ping-wang-homepage
    D2 = D4[b_i];
    b_D7[0] = D7[0] + 4.0 * (D2 * D2);
    lmin = D4[b_i + 2];
    b_D7[1] = D7[1] + 7.0 * lmin * D2;
    l = D4[b_i + 4];
    b_D7[2] = D7[2] + (6.0 * l * D2 + 3.0 * (lmin * lmin));
    maxreal = D4[b_i + 6];
    b_D7[3] = D7[3] + (5.0 * maxreal * D2 + 5.0 * l * lmin);
    A6 = D4[b_i + 8];
    b_D7[4] = D7[4] + ((4.0 * A6 * D2 + 4.0 * maxreal * lmin) + 2.0 * (l * l));
    b_D7[5] = D7[5] + (3.0 * A6 * lmin + 3.0 * maxreal * l);
    b_D7[6] = D7[6] + (2.0 * A6 * l + maxreal * maxreal);
    b_D7[7] = D7[7] + maxreal * A6;
    std::copy(&b_D7[0], &b_D7[8], &D7[0]);
  }
  t2s_size = coder::roots(D7, t2s_data);
  for (int k{0}; k < t2s_size; k++) {
    y_data[k] = std::abs(t2s_data[k].re);
  }
  maxreal = coder::internal::maximum(y_data, t2s_size);
  if (maxreal == 0.0) {
    maxreal = 1.0;
  }
  for (int k{0}; k < t2s_size; k++) {
    b_y_data[k] = (std::abs(t2s_data[k].im) / maxreal > 0.001);
  }
  coder::internal::nullAssignment(t2s_data, t2s_size, b_y_data, t2s_size);
  b_t2s_size = t2s_size;
  for (int i2{0}; i2 < t2s_size; i2++) {
    b_t2s_data[i2] = t2s_data[i2].re;
  }
  for (int i2{0}; i2 < 7; i2++) {
    p[i2] = (7.0 - static_cast<double>(i2)) * D7[i2];
  }
  ibtile = t2s_size;
  if (t2s_size != 0) {
    for (int i2{0}; i2 < t2s_size; i2++) {
      y_data[i2] = p[0];
    }
    for (int k{0}; k < 6; k++) {
      if (t2s_size == ibtile) {
        A6 = p[k + 1];
        ibtile = t2s_size;
        max_solutions = (t2s_size / 2) << 1;
        xxv_tmp = max_solutions - 2;
        for (int i2{0}; i2 <= xxv_tmp; i2 += 2) {
          r = _mm_loadu_pd(&b_t2s_data[i2]);
          r1 = _mm_loadu_pd(&y_data[i2]);
          _mm_storeu_pd(&y_data[i2],
                        _mm_add_pd(_mm_mul_pd(r, r1), _mm_set1_pd(A6)));
        }
        for (int i2{max_solutions}; i2 < t2s_size; i2++) {
          y_data[i2] = b_t2s_data[i2] * y_data[i2] + A6;
        }
      } else {
        binary_expand_op(y_data, ibtile, b_t2s_data, t2s_size, p, k);
      }
    }
  }
  for (int i2{0}; i2 < ibtile; i2++) {
    b_y_data[i2] = (y_data[i2] <= 0.0);
  }
  coder::internal::b_nullAssignment(b_t2s_data, b_t2s_size, b_y_data, ibtile);
  //  ========================= FIX 1: 处理无解的情况 =========================
  //  如果没有找到有效的解，为输出变量赋默认值，然后提前退出。
  if (b_t2s_size == 0) {
    std::printf("no solution!\n");
    std::fflush(stdout);
    std::memset(&R[0], 0, 9U * sizeof(double));
    //  返回单位矩阵
    R[0] = 1.0;
    t[0] = 0.0;
    R[4] = 1.0;
    t[1] = 0.0;
    R[8] = 1.0;
    t[2] = 0.0;
    //  返回零向量
  } else {
    double G[9];
    int count;
    //  =========================================================================
    max_solutions = b_t2s_size << 2;
    ibtile = 9 * max_solutions;
    std::memset(&R_test_data[0], 0,
                static_cast<unsigned int>(ibtile) * sizeof(double));
    err_size[0] = 1;
    std::memset(&err_data[0], 0,
                static_cast<unsigned int>(max_solutions) * sizeof(double));
    count = 0;
    r = _mm_loadu_pd(&xxv[3 * b_i2]);
    r1 = _mm_loadu_pd(&xxv[3 * b_i1]);
    for (int b_i{0}; b_i < b_t2s_size; b_i++) {
      __m128d r2;
      double B[24];
      double b_c_data[4];
      double c_c_data[4];
      boolean_T c_y_data[4];
      lmin = b_xxv + b_t2s_data[b_i];
      _mm_storeu_pd(&x[0], _mm_sub_pd(_mm_mul_pd(r, _mm_set1_pd(lmin)), r1));
      x[2] = xxv[i] * lmin - xxv[i1];
      D2 = coder::b_norm(x);
      A1 = x[0] / D2;
      x[0] = A1;
      lmin = 0.0 * A1;
      A1 = x[1] / D2;
      x[1] = A1;
      a = lmin + A1;
      b_a = lmin + 0.0 * A1;
      A1 = x[2] / D2;
      x[2] = A1;
      a += 0.0 * A1;
      b_a += A1;
      if (std::abs(a) < std::abs(b_a)) {
        z[0] = x[1] * 0.0 - A1;
        z[1] = A1 * 0.0 - x[0] * 0.0;
        z[2] = x[0] - x[1] * 0.0;
        D2 = coder::b_norm(z);
        r2 = _mm_loadu_pd(&z[0]);
        _mm_storeu_pd(&z[0], _mm_div_pd(r2, _mm_set1_pd(D2)));
        z[2] /= D2;
        y[0] = z[1] * A1 - x[1] * z[2];
        y[1] = x[0] * z[2] - z[0] * A1;
        y[2] = z[0] * x[1] - x[0] * z[1];
        D2 = coder::b_norm(y);
        r2 = _mm_loadu_pd(&y[0]);
        _mm_storeu_pd(&y[0], _mm_div_pd(r2, _mm_set1_pd(D2)));
        y[2] /= D2;
      } else {
        y[0] = 0.0 * A1 - x[1];
        y[1] = x[0] - 0.0 * A1;
        y[2] = 0.0 * x[1] - 0.0 * x[0];
        D2 = coder::b_norm(y);
        r2 = _mm_loadu_pd(&y[0]);
        _mm_storeu_pd(&y[0], _mm_div_pd(r2, _mm_set1_pd(D2)));
        y[2] /= D2;
        z[0] = x[1] * y[2] - y[1] * A1;
        z[1] = y[0] * A1 - x[0] * y[2];
        z[2] = x[0] * y[1] - y[0] * x[1];
        D2 = coder::b_norm(z);
        r2 = _mm_loadu_pd(&z[0]);
        _mm_storeu_pd(&z[0], _mm_div_pd(r2, _mm_set1_pd(D2)));
        z[2] /= D2;
      }
      Rx[0] = x[0];
      Rx[3] = y[0];
      Rx[6] = z[0];
      Rx[1] = x[1];
      Rx[4] = y[1];
      Rx[7] = z[1];
      Rx[5] = y[2];
      Rx[8] = z[2];
      D2 = XX[1] * y[2];
      A6 = z[2] * XX[2];
      maxreal = XX[1] * z[2];
      lmin = y[2] * XX[2];
      l = A1 * XX[0];
      B[0] = ((D2 * xx[0] + A6 * xx[0]) - y[0] * XX[1]) - z[0] * XX[2];
      B[8] = ((maxreal * xx[0] - lmin * xx[0]) - z[0] * XX[1]) + y[0] * XX[2];
      B[16] = l * xx[0] - x[0] * XX[0];
      B[1] = ((D2 * xx[1] + A6 * xx[1]) - y[1] * XX[1]) - z[1] * XX[2];
      B[9] = ((maxreal * xx[1] - lmin * xx[1]) - z[1] * XX[1]) + y[1] * XX[2];
      B[17] = l * xx[1] - XX[0] * x[1];
      D2 = y[2] * XX[4];
      A6 = z[2] * XX[5];
      maxreal = z[2] * XX[4];
      lmin = y[2] * XX[5];
      l = A1 * XX[3];
      B[2] = ((D2 * xx[2] + A6 * xx[2]) - y[0] * XX[4]) - z[0] * XX[5];
      B[10] = ((maxreal * xx[2] - lmin * xx[2]) - z[0] * XX[4]) + y[0] * XX[5];
      B[18] = l * xx[2] - x[0] * XX[3];
      B[3] = ((D2 * xx[3] + A6 * xx[3]) - y[1] * XX[4]) - z[1] * XX[5];
      B[11] = ((maxreal * xx[3] - lmin * xx[3]) - z[1] * XX[4]) + y[1] * XX[5];
      B[19] = l * xx[3] - x[1] * XX[3];
      D2 = y[2] * XX[7];
      A6 = z[2] * XX[8];
      maxreal = z[2] * XX[7];
      lmin = y[2] * XX[8];
      l = A1 * XX[6];
      B[4] = ((D2 * xx[4] + A6 * xx[4]) - y[0] * XX[7]) - z[0] * XX[8];
      B[12] = ((maxreal * xx[4] - lmin * xx[4]) - z[0] * XX[7]) + y[0] * XX[8];
      B[20] = l * xx[4] - x[0] * XX[6];
      B[5] = ((D2 * xx[5] + A6 * xx[5]) - y[1] * XX[7]) - z[1] * XX[8];
      B[13] = ((maxreal * xx[5] - lmin * xx[5]) - z[1] * XX[7]) + y[1] * XX[8];
      B[21] = l * xx[5] - x[1] * XX[6];
      D2 = y[2] * XX[10];
      A6 = z[2] * XX[11];
      maxreal = z[2] * XX[10];
      lmin = y[2] * XX[11];
      l = A1 * XX[9];
      B[6] = ((D2 * xx[6] + A6 * xx[6]) - y[0] * XX[10]) - z[0] * XX[11];
      B[14] =
          ((maxreal * xx[6] - lmin * xx[6]) - z[0] * XX[10]) + y[0] * XX[11];
      B[22] = l * xx[6] - x[0] * XX[9];
      B[7] = ((D2 * xx[7] + A6 * xx[7]) - y[1] * XX[10]) - z[1] * XX[11];
      B[15] =
          ((maxreal * xx[7] - lmin * xx[7]) - z[1] * XX[10]) + y[1] * XX[11];
      B[23] = l * xx[7] - x[1] * XX[9];
      coder::mldivide(b_y_tmp, y_tmp, E);
      for (int i2{0}; i2 < 3; i2++) {
        for (max_solutions = 0; max_solutions < 3; max_solutions++) {
          D2 = 0.0;
          for (ibtile = 0; ibtile < 8; ibtile++) {
            D2 += E[i2 + 3 * ibtile] * B[ibtile + (max_solutions << 3)];
          }
          C[i2 + 3 * max_solutions] = D2;
        }
      }
      for (int i2{0}; i2 < 8; i2++) {
        D2 = A[i2];
        A6 = A[i2 + 8];
        maxreal = A[i2 + 16];
        for (max_solutions = 0; max_solutions < 3; max_solutions++) {
          ibtile = i2 + (max_solutions << 3);
          E[ibtile] =
              ((D2 * C[3 * max_solutions] + A6 * C[3 * max_solutions + 1]) +
               maxreal * C[3 * max_solutions + 2]) -
              B[ibtile];
        }
      }
      for (int i2{0}; i2 < 3; i2++) {
        for (max_solutions = 0; max_solutions < 3; max_solutions++) {
          D2 = 0.0;
          for (ibtile = 0; ibtile < 8; ibtile++) {
            D2 += E[ibtile + (i2 << 3)] * E[ibtile + (max_solutions << 3)];
          }
          G[i2 + 3 * max_solutions] = D2;
        }
      }
      double dv[5];
      lmin = G[4] - G[0];
      D2 = G[3] * G[3];
      A6 = 4.0 * D2;
      maxreal = lmin * lmin;
      dv[0] = A6 + maxreal;
      lmin *= 2.0 * G[6];
      dv[1] = 4.0 * G[3] * G[7] - lmin;
      l = G[6] * G[6];
      dv[2] = ((G[7] * G[7] - A6) - maxreal) + l;
      dv[3] = -2.0 * G[3] * G[7] + lmin;
      dv[4] = D2 - l;
      ibtile = coder::b_roots(dv, c_data);
      for (int k{0}; k < ibtile; k++) {
        y_data[k] = std::abs(c_data[k].re);
      }
      A6 = coder::internal::maximum(y_data, ibtile);
      if (A6 == 0.0) {
        A6 = 1.0;
      }
      t2s_size = ibtile;
      for (int k{0}; k < ibtile; k++) {
        t2s_data[k] = c_data[k];
        c_y_data[k] = (std::abs(c_data[k].im) / A6 > 0.001);
      }
      coder::internal::nullAssignment(t2s_data, t2s_size, c_y_data, ibtile);
      for (int i2{0}; i2 < t2s_size; i2++) {
        c_data[i2] = t2s_data[i2];
        lmin = c_data[i2].re;
        b_c_data[i2] = lmin;
        c_c_data[i2] = lmin;
      }
      a = 2.0 * G[3];
      b_a = G[0] - G[4];
      A2 = G[7];
      A3 = G[3];
      A4 = G[6];
      if (t2s_size - 1 >= 0) {
        x[2] = 1.0;
        b_Rx = Rx[0];
        c_Rx = Rx[1];
        d_Rx = A1;
      }
      for (xxv_tmp = 0; xxv_tmp < t2s_size; xxv_tmp++) {
        __m128d r3;
        D2 = c_c_data[xxv_tmp];
        lmin = b_c_data[xxv_tmp];
        A1 = ((a * (lmin * lmin) + A2 * D2) - A3) / (b_a * D2 + A4);
        r2 = _mm_loadu_pd(&C[0]);
        r2 = _mm_mul_pd(r2, _mm_set1_pd(D2));
        r3 = _mm_loadu_pd(&C[3]);
        r3 = _mm_mul_pd(r3, _mm_set1_pd(A1));
        r2 = _mm_add_pd(r2, r3);
        r3 = _mm_loadu_pd(&C[6]);
        r3 = _mm_mul_pd(r3, _mm_set1_pd(x[2]));
        r2 = _mm_add_pd(r2, r3);
        _mm_storeu_pd(&p0[0], r2);
        p0[2] = (C[2] * D2 + C[5] * A1) + x[2] * C[8];
        l = Rx[3] * lmin + Rx[6] * A1;
        maxreal = -Rx[3] * A1 + Rx[6] * lmin;
        A6 = Rx[4] * lmin + A1 * Rx[7];
        D2 = -Rx[4] * A1 + Rx[7] * lmin;
        factor = Rx[5] * lmin + A1 * Rx[8];
        lmin = -Rx[5] * A1 + Rx[8] * lmin;
        XXcs[0] = ((b_Rx * XX[0] + l * XX[1]) + maxreal * XX[2]) + p0[0];
        XXcs[1] = ((XX[0] * c_Rx + A6 * XX[1]) + D2 * XX[2]) + p0[1];
        XXcs[2] = ((XX[0] * d_Rx + factor * XX[1]) + lmin * XX[2]) + p0[2];
        XXcs[3] = ((b_Rx * XX[3] + l * XX[4]) + maxreal * XX[5]) + p0[0];
        XXcs[4] = ((XX[3] * c_Rx + A6 * XX[4]) + D2 * XX[5]) + p0[1];
        XXcs[5] = ((XX[3] * d_Rx + factor * XX[4]) + lmin * XX[5]) + p0[2];
        XXcs[6] = ((b_Rx * XX[6] + l * XX[7]) + maxreal * XX[8]) + p0[0];
        XXcs[7] = ((XX[6] * c_Rx + A6 * XX[7]) + D2 * XX[8]) + p0[1];
        XXcs[8] = ((XX[6] * d_Rx + factor * XX[7]) + lmin * XX[8]) + p0[2];
        XXcs[9] = ((b_Rx * XX[9] + l * XX[10]) + maxreal * XX[11]) + p0[0];
        XXcs[10] = ((XX[9] * c_Rx + A6 * XX[10]) + D2 * XX[11]) + p0[1];
        XXcs[11] = ((XX[9] * d_Rx + factor * XX[10]) + lmin * XX[11]) + p0[2];
        lmin = coder::b_norm(&XXcs[0]);
        r2 = _mm_loadu_pd(&xxv[0]);
        _mm_storeu_pd(&XXc[0], _mm_mul_pd(r2, _mm_set1_pd(lmin)));
        XXc[2] = xxv[2] * lmin;
        lmin = coder::b_norm(&XXcs[3]);
        r2 = _mm_loadu_pd(&xxv[3]);
        _mm_storeu_pd(&XXc[3], _mm_mul_pd(r2, _mm_set1_pd(lmin)));
        XXc[5] = xxv[5] * lmin;
        lmin = coder::b_norm(&XXcs[6]);
        r2 = _mm_loadu_pd(&xxv[6]);
        _mm_storeu_pd(&XXc[6], _mm_mul_pd(r2, _mm_set1_pd(lmin)));
        XXc[8] = xxv[8] * lmin;
        lmin = coder::b_norm(&XXcs[9]);
        r2 = _mm_loadu_pd(&xxv[9]);
        _mm_storeu_pd(&XXc[9], _mm_mul_pd(r2, _mm_set1_pd(lmin)));
        XXc[11] = xxv[11] * lmin;
        calcampose(XXc, XXw, G, p0);
        for (int i2{0}; i2 < 3; i2++) {
          D2 = G[i2];
          A1 = G[i2 + 3];
          A6 = G[i2 + 6];
          for (max_solutions = 0; max_solutions < 4; max_solutions++) {
            XXc[i2 + 3 * max_solutions] = (D2 * XXw[3 * max_solutions] +
                                           A1 * XXw[3 * max_solutions + 1]) +
                                          A6 * XXw[3 * max_solutions + 2];
          }
        }
        D2 = p0[0];
        A1 = p0[1];
        A6 = p0[2];
        for (int i2{0}; i2 < 4; i2++) {
          XXcs[3 * i2] = D2;
          XXcs[3 * i2 + 1] = A1;
          XXcs[3 * i2 + 2] = A6;
        }
        for (int i2{0}; i2 <= 10; i2 += 2) {
          r2 = _mm_loadu_pd(&XXc[i2]);
          r3 = _mm_loadu_pd(&XXcs[i2]);
          _mm_storeu_pd(&XXc[i2], _mm_add_pd(r2, r3));
        }
        for (int i2{0}; i2 < 3; i2++) {
          ibtile = 3 * i2 + 9 * (count + xxv_tmp);
          R_test_data[ibtile] = G[3 * i2];
          R_test_data[ibtile + 1] = G[3 * i2 + 1];
          R_test_data[ibtile + 2] = G[3 * i2 + 2];
        }
        D7[0] = XXc[0] / XXc[2] - xx[0];
        D7[1] = XXc[1] / XXc[2] - xx[1];
        D7[2] = XXc[3] / XXc[5] - xx[2];
        D7[3] = XXc[4] / XXc[5] - xx[3];
        D7[4] = XXc[6] / XXc[8] - xx[4];
        D7[5] = XXc[7] / XXc[8] - xx[5];
        D7[6] = XXc[9] / XXc[11] - xx[6];
        D7[7] = XXc[10] / XXc[11] - xx[7];
        lmin = 0.0;
        l = 3.3121686421112381E-170;
        for (int k{0}; k < 8; k++) {
          maxreal = std::abs(D7[k]);
          if (maxreal > l) {
            A6 = l / maxreal;
            lmin = lmin * A6 * A6 + 1.0;
            l = maxreal;
          } else {
            A6 = maxreal / l;
            lmin += A6 * A6;
          }
        }
        lmin = l * std::sqrt(lmin);
        err_data[count + xxv_tmp] = lmin / 4.0;
      }
      if (t2s_size - 1 >= 0) {
        count += t2s_size;
      }
    }
    //  ====================== FIX 2: 裁剪预分配的数组到实际尺寸
    //  ====================== 这是至关重要的一步，确保 min
    //  函数只在有效的误差值上操作。
    if (count == 0) {
      //  如果循环找到了解，但没有一个通过内部测试，也视为无解
      std::printf("no valid solution after testing!\n");
      std::fflush(stdout);
      std::memset(&R[0], 0, 9U * sizeof(double));
      R[0] = 1.0;
      t[0] = 0.0;
      R[4] = 1.0;
      t[1] = 0.0;
      R[8] = 1.0;
      t[2] = 0.0;
    } else {
      double b_E1[100];
      err_size[1] = count;
      //  ===========================================================================
      //  determing the camera pose with the smallest reprojection error.
      coder::internal::minimum(err_data, err_size, max_solutions);
      //  refine solution by using single Gauss-Newton method;
      //  Author :  Ping Wang
      //  Contact:  pingwangsky@gmail.com
      //  This programe is implemented in matlab 2018a
      //  License:  Copyright (c) 2019 Ping Wang, All rights reserved
      //  Address:  College of Electrical and Information Engineering, Lanzhou
      //  University of Technology My site:
      //  https://sites.google.com/view/ping-wang-homepage
      for (i = 0; i < 3; i++) {
        ibtile = i + 9 * (max_solutions - 1);
        G[3 * i] = R_test_data[ibtile];
        G[3 * i + 1] = R_test_data[ibtile + 3];
        G[3 * i + 2] = R_test_data[ibtile + 6];
      }
      lmin = std::sqrt(((G[0] + 1.0) + G[4]) + G[8]) / 2.0;
      if (lmin > 0.01) {
        l = (G[5] - G[7]) / lmin / 4.0;
        maxreal = (G[6] - G[2]) / lmin / 4.0;
        A6 = (G[1] - G[3]) / lmin / 4.0;
      } else {
        l = std::sqrt(((G[0] + 1.0) - G[4]) - G[8]) / 2.0;
        maxreal = (G[1] + G[3]) / l / 4.0;
        A6 = (G[2] + G[6]) / l / 4.0;
        lmin = (G[5] - G[7]) / l / 4.0;
      }
      p0[0] = -l / lmin;
      p0[1] = -maxreal / lmin;
      p0[2] = -A6 / lmin;
      for (i = 0; i < 10; i++) {
        for (i1 = 0; i1 < 10; i1++) {
          D2 = 0.0;
          for (int i2{0}; i2 < 8; i2++) {
            D2 += E1[i2 + (i << 3)] * E1[i2 + (i1 << 3)];
          }
          b_E1[i + 10 * i1] = D2;
        }
      }
      RefineGaussNewton(p0, E1, b_E1);
      lmin = p0[0] * p0[0];
      l = p0[1] * p0[1];
      maxreal = p0[2] * p0[2];
      factor = 1.0 / (((lmin + 1.0) + l) + maxreal);
      R[0] = (((lmin + 1.0) - l) - maxreal) * factor;
      A6 = 2.0 * p0[0] * p0[1];
      R[3] = (A6 - 2.0 * p0[2]) * factor;
      D2 = 2.0 * p0[0] * p0[2];
      R[6] = (2.0 * p0[1] + D2) * factor;
      R[1] = (2.0 * p0[2] + A6) * factor;
      R[4] = (((1.0 - lmin) + l) - maxreal) * factor;
      A6 = 2.0 * p0[1] * p0[2];
      R[7] = (A6 - 2.0 * p0[0]) * factor;
      R[2] = (D2 - 2.0 * p0[1]) * factor;
      R[5] = (2.0 * p0[0] + A6) * factor;
      R[8] = (((1.0 - lmin) - l) + maxreal) * factor;
      D4[0] = 1.0;
      D4[1] = p0[0];
      D4[2] = p0[1];
      D4[3] = p0[2];
      D4[4] = lmin;
      D4[5] = p0[0] * p0[1];
      D4[6] = p0[0] * p0[2];
      D4[7] = l;
      D4[8] = p0[1] * p0[2];
      D4[9] = maxreal;
      for (i = 0; i < 3; i++) {
        D2 = 0.0;
        for (i1 = 0; i1 < 10; i1++) {
          D2 += C1[i + 3 * i1] * D4[i1];
        }
        t[i] = D2 * factor;
      }
    }
  }
}

//
// File trailer for SRPnP1.cpp
//
// [EOF]
//
