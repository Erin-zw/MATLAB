//
// File: calcampose.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2025-08-13 15:26:07
//

// Include Files
#include "calcampose.h"
#include "rt_nonfinite.h"
#include "svd.h"
#include <cmath>
#include <cstring>
#include <emmintrin.h>

// Function Definitions
//
// Arguments    : const double XXc[12]
//                const double XXw[12]
//                double R2[9]
//                double t2[3]
// Return Type  : void
//
void calcampose(const double XXc[12], const double XXw[12], double R2[9],
                double t2[3])
{
  static const double b[16]{0.75,  -0.25, -0.25, -0.25, -0.25, 0.75,
                            -0.25, -0.25, -0.25, -0.25, 0.75,  -0.25,
                            -0.25, -0.25, -0.25, 0.75};
  __m128d r;
  double c_y[12];
  double d_y[12];
  double D[9];
  double SXY[9];
  double U[9];
  double V[9];
  double e_y[4];
  double b_y[3];
  double s[3];
  double y[3];
  double b_s;
  double d;
  double d1;
  double d2;
  double f_y;
  double smax;
  int i;
  int jp1j;
  int xoffset;
  int xpageoffset;
  signed char S[9];
  signed char ipiv[3];
  boolean_T isodd;
  //  Author :  Ping Wang
  //  Contact:  pingwangsky@gmail.com
  //  This programe is implemented in matlab 2018a
  //  License:  Copyright (c) 2019 Ping Wang, All rights reserved
  //  Address:  College of Electrical and Information Engineering, Lanzhou
  //  University of Technology My site:
  //  https://sites.google.com/view/ping-wang-homepage
  y[0] = XXw[0];
  y[1] = XXw[1];
  y[2] = XXw[2];
  r = _mm_loadu_pd(&y[0]);
  _mm_storeu_pd(&y[0], _mm_add_pd(r, _mm_loadu_pd(&XXw[3])));
  y[2] += XXw[5];
  b_y[0] = XXc[0];
  r = _mm_loadu_pd(&y[0]);
  _mm_storeu_pd(&y[0], _mm_add_pd(r, _mm_loadu_pd(&XXw[6])));
  y[2] += XXw[8];
  b_y[1] = XXc[1];
  r = _mm_loadu_pd(&y[0]);
  _mm_storeu_pd(&y[0], _mm_add_pd(r, _mm_loadu_pd(&XXw[9])));
  y[2] += XXw[11];
  b_y[2] = XXc[2];
  for (int k{0}; k < 3; k++) {
    xoffset = (k + 1) * 3;
    r = _mm_loadu_pd(&b_y[0]);
    _mm_storeu_pd(&b_y[0], _mm_add_pd(r, _mm_loadu_pd(&XXc[xoffset])));
    b_y[2] += XXc[xoffset + 2];
    d = XXw[k];
    d1 = XXw[k + 3];
    d2 = XXw[k + 6];
    smax = XXw[k + 9];
    for (i = 0; i < 4; i++) {
      jp1j = i << 2;
      c_y[k + 3 * i] = ((d * b[jp1j] + d1 * b[jp1j + 1]) + d2 * b[jp1j + 2]) +
                       smax * b[jp1j + 3];
    }
  }
  for (int k{0}; k <= 10; k += 2) {
    r = _mm_loadu_pd(&c_y[k]);
    _mm_storeu_pd(&d_y[k], _mm_mul_pd(r, r));
  }
  for (xoffset = 0; xoffset < 4; xoffset++) {
    xpageoffset = xoffset * 3;
    e_y[xoffset] =
        (d_y[xpageoffset] + d_y[xpageoffset + 1]) + d_y[xpageoffset + 2];
  }
  f_y = e_y[0];
  for (int k{0}; k < 3; k++) {
    f_y += e_y[k + 1];
    d = XXc[k];
    d1 = XXc[k + 3];
    d2 = XXc[k + 6];
    smax = XXc[k + 9];
    for (i = 0; i < 4; i++) {
      jp1j = i << 2;
      c_y[k + 3 * i] = ((d * b[jp1j] + d1 * b[jp1j + 1]) + d2 * b[jp1j + 2]) +
                       smax * b[jp1j + 3];
    }
    d = c_y[k];
    d1 = c_y[k + 3];
    d2 = c_y[k + 6];
    smax = c_y[k + 9];
    for (i = 0; i < 3; i++) {
      SXY[k + 3 * i] = (((d * XXw[i] + d1 * XXw[i + 3]) + d2 * XXw[i + 6]) +
                        smax * XXw[i + 9]) /
                       4.0;
    }
  }
  isodd = true;
  for (int k{0}; k < 9; k++) {
    if (isodd) {
      d = SXY[k];
      if (std::isinf(d) || std::isnan(d)) {
        isodd = false;
      }
    } else {
      isodd = false;
    }
  }
  if (isodd) {
    coder::internal::svd(SXY, U, s, V);
  } else {
    s[0] = rtNaN;
    s[1] = rtNaN;
    s[2] = rtNaN;
    for (i = 0; i < 9; i++) {
      U[i] = rtNaN;
      V[i] = rtNaN;
    }
  }
  std::memset(&D[0], 0, 9U * sizeof(double));
  D[0] = s[0];
  D[4] = s[1];
  D[8] = s[2];
  for (i = 0; i < 9; i++) {
    S[i] = 0;
  }
  S[0] = 1;
  ipiv[0] = 1;
  S[4] = 1;
  ipiv[1] = 2;
  S[8] = 1;
  for (int j{0}; j < 2; j++) {
    int b_tmp;
    int mmj_tmp;
    mmj_tmp = 1 - j;
    b_tmp = j << 2;
    jp1j = b_tmp + 2;
    xoffset = 3 - j;
    xpageoffset = 0;
    smax = std::abs(SXY[b_tmp]);
    for (int k{2}; k <= xoffset; k++) {
      b_s = std::abs(SXY[(b_tmp + k) - 1]);
      if (b_s > smax) {
        xpageoffset = k - 1;
        smax = b_s;
      }
    }
    if (SXY[b_tmp + xpageoffset] != 0.0) {
      if (xpageoffset != 0) {
        xoffset = j + xpageoffset;
        ipiv[j] = static_cast<signed char>(xoffset + 1);
        smax = SXY[j];
        SXY[j] = SXY[xoffset];
        SXY[xoffset] = smax;
        smax = SXY[j + 3];
        SXY[j + 3] = SXY[xoffset + 3];
        SXY[xoffset + 3] = smax;
        smax = SXY[j + 6];
        SXY[j + 6] = SXY[xoffset + 6];
        SXY[xoffset + 6] = smax;
      }
      i = (b_tmp - j) + 3;
      for (xoffset = jp1j; xoffset <= i; xoffset++) {
        SXY[xoffset - 1] /= SXY[b_tmp];
      }
    }
    xoffset = b_tmp;
    for (xpageoffset = 0; xpageoffset <= mmj_tmp; xpageoffset++) {
      smax = SXY[(b_tmp + xpageoffset * 3) + 3];
      if (smax != 0.0) {
        i = xoffset + 5;
        jp1j = (xoffset - j) + 6;
        for (int k{i}; k <= jp1j; k++) {
          SXY[k - 1] += SXY[((b_tmp + k) - xoffset) - 4] * -smax;
        }
      }
      xoffset += 3;
    }
  }
  isodd = (ipiv[0] > 1);
  smax = SXY[0] * SXY[4] * SXY[8];
  if (ipiv[1] > 2) {
    isodd = !isodd;
  }
  if (isodd) {
    smax = -smax;
  }
  if (smax < 0.0) {
    S[8] = -1;
  }
  for (i = 0; i < 3; i++) {
    d = U[i];
    d1 = U[i + 3];
    d2 = U[i + 6];
    for (jp1j = 0; jp1j < 3; jp1j++) {
      SXY[i + 3 * jp1j] = (d * static_cast<double>(S[3 * jp1j]) +
                           d1 * static_cast<double>(S[3 * jp1j + 1])) +
                          d2 * static_cast<double>(S[3 * jp1j + 2]);
    }
    d = SXY[i];
    d1 = SXY[i + 3];
    d2 = SXY[i + 6];
    for (jp1j = 0; jp1j < 3; jp1j++) {
      R2[i + 3 * jp1j] = (d * V[jp1j] + d1 * V[jp1j + 3]) + d2 * V[jp1j + 6];
    }
    d = D[i];
    d1 = D[i + 3];
    d2 = D[i + 6];
    for (jp1j = 0; jp1j < 3; jp1j++) {
      SXY[i + 3 * jp1j] = (d * static_cast<double>(S[3 * jp1j]) +
                           d1 * static_cast<double>(S[3 * jp1j + 1])) +
                          d2 * static_cast<double>(S[3 * jp1j + 2]);
    }
  }
  y[0] /= 4.0;
  y[1] /= 4.0;
  y[2] /= 4.0;
  smax = ((SXY[0] + SXY[4]) + SXY[8]) / (f_y / 4.0);
  s[0] = (R2[1] * R2[5] - R2[2] * R2[4]) - R2[6];
  s[1] = (R2[2] * R2[3] - R2[0] * R2[5]) - R2[7];
  s[2] = (R2[0] * R2[4] - R2[1] * R2[3]) - R2[8];
  f_y = 0.0;
  b_s = 3.3121686421112381E-170;
  d = y[0];
  d1 = y[1];
  d2 = y[2];
  for (int k{0}; k < 3; k++) {
    double absxk;
    t2[k] = b_y[k] / 4.0 - ((smax * R2[k] * d + smax * R2[k + 3] * d1) +
                            smax * R2[k + 6] * d2);
    absxk = std::abs(s[k]);
    if (absxk > b_s) {
      double t;
      t = b_s / absxk;
      f_y = f_y * t * t + 1.0;
      b_s = absxk;
    } else {
      double t;
      t = absxk / b_s;
      f_y += t * t;
    }
  }
  f_y = b_s * std::sqrt(f_y);
  if (f_y > 0.02) {
    r = _mm_loadu_pd(&R2[6]);
    _mm_storeu_pd(&R2[6], _mm_mul_pd(r, _mm_set1_pd(-1.0)));
    R2[8] = -R2[8];
  }
}

//
// File trailer for calcampose.cpp
//
// [EOF]
//
