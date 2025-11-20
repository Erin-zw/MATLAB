//
// File: RefineGaussNewton.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2025-08-13 15:26:07
//

// Include Files
#include "RefineGaussNewton.h"
#include "rt_nonfinite.h"
#include <cmath>
#include <emmintrin.h>

// Function Definitions
//
// refine the solution by using one step Gauss Newton method
//
// Arguments    : double solution[3]
//                const double E[80]
//                const double G1[100]
// Return Type  : void
//
void RefineGaussNewton(double solution[3], const double E[80],
                       const double G1[100])
{
  __m128d b_r1;
  __m128d r;
  double dv[30];
  double Jk[24];
  double y_tmp[24];
  double dv1[10];
  double w[10];
  double A[9];
  double b_E[8];
  double dk[3];
  double y[3];
  double a21;
  double b_w;
  double b_w_tmp;
  double c_w_tmp;
  double d;
  double d_w_tmp;
  double maxval;
  double w_tmp;
  int r1;
  int r2;
  int r3;
  //  Author :  Ping Wang
  //  Contact:  pingwangsky@gmail.com
  //  This programe is implemented in matlab 2018a
  //  License:  Copyright (c) 2019 Ping Wang, All rights reserved
  //  Address:  College of Electrical and Information Engineering, Lanzhou
  //  University of Technology My site:
  //  https://sites.google.com/view/ping-wang-homepage
  w[0] = 1.0;
  w[1] = solution[0];
  w[2] = solution[1];
  w[3] = solution[2];
  maxval = solution[0] * solution[0];
  w[4] = maxval;
  a21 = solution[0] * solution[1];
  w[5] = a21;
  w_tmp = solution[0] * solution[2];
  w[6] = w_tmp;
  b_w_tmp = solution[1] * solution[1];
  w[7] = b_w_tmp;
  c_w_tmp = solution[1] * solution[2];
  w[8] = c_w_tmp;
  d_w_tmp = solution[2] * solution[2];
  w[9] = d_w_tmp;
  b_w = 0.0;
  for (r1 = 0; r1 < 10; r1++) {
    d = 0.0;
    for (r2 = 0; r2 < 10; r2++) {
      d += w[r2] * G1[r2 + 10 * r1];
    }
    b_w += d * w[r1];
  }
  // Jacobian matrix
  dv[0] = 0.0;
  dv[1] = 1.0;
  dv[2] = 0.0;
  dv[3] = 0.0;
  dv[10] = 0.0;
  dv[11] = 0.0;
  dv[12] = 1.0;
  dv[13] = 0.0;
  dv[20] = 0.0;
  dv[21] = 0.0;
  dv[22] = 0.0;
  dv[23] = 1.0;
  dv[4] = 2.0 * solution[0];
  dv[14] = 0.0;
  dv[24] = 0.0;
  dv[5] = solution[1];
  dv[15] = solution[0];
  dv[25] = 0.0;
  dv[6] = solution[2];
  dv[16] = 0.0;
  dv[26] = solution[0];
  dv[7] = 0.0;
  dv[17] = 2.0 * solution[1];
  dv[27] = 0.0;
  dv[8] = 0.0;
  dv[18] = solution[2];
  dv[28] = solution[1];
  dv[9] = 0.0;
  dv[19] = 0.0;
  dv[29] = 2.0 * solution[2];
  // increment
  dv1[0] = 1.0;
  dv1[1] = solution[0];
  dv1[2] = solution[1];
  dv1[3] = solution[2];
  dv1[4] = maxval;
  dv1[5] = a21;
  dv1[6] = w_tmp;
  dv1[7] = b_w_tmp;
  dv1[8] = c_w_tmp;
  dv1[9] = d_w_tmp;
  for (r1 = 0; r1 < 8; r1++) {
    for (r2 = 0; r2 < 3; r2++) {
      d = 0.0;
      for (r3 = 0; r3 < 10; r3++) {
        d += E[r1 + (r3 << 3)] * dv[r3 + 10 * r2];
      }
      Jk[r1 + (r2 << 3)] = d;
      y_tmp[r2 + 3 * r1] = d;
    }
    d = 0.0;
    for (r2 = 0; r2 < 10; r2++) {
      d += E[r1 + (r2 << 3)] * dv1[r2];
    }
    b_E[r1] = d;
  }
  for (r1 = 0; r1 < 3; r1++) {
    d = 0.0;
    for (r2 = 0; r2 < 8; r2++) {
      d += y_tmp[r1 + 3 * r2] * b_E[r2];
    }
    y[r1] = d;
    for (r2 = 0; r2 < 3; r2++) {
      d = 0.0;
      for (r3 = 0; r3 < 8; r3++) {
        d += y_tmp[r1 + 3 * r3] * Jk[r3 + (r2 << 3)];
      }
      A[r1 + 3 * r2] = -d;
    }
  }
  r1 = 0;
  r2 = 1;
  r3 = 2;
  maxval = std::abs(A[0]);
  a21 = std::abs(A[1]);
  if (a21 > maxval) {
    maxval = a21;
    r1 = 1;
    r2 = 0;
  }
  if (std::abs(A[2]) > maxval) {
    r1 = 2;
    r2 = 1;
    r3 = 0;
  }
  A[r2] /= A[r1];
  A[r3] /= A[r1];
  A[r2 + 3] -= A[r2] * A[r1 + 3];
  A[r3 + 3] -= A[r3] * A[r1 + 3];
  A[r2 + 6] -= A[r2] * A[r1 + 6];
  A[r3 + 6] -= A[r3] * A[r1 + 6];
  if (std::abs(A[r3 + 3]) > std::abs(A[r2 + 3])) {
    int rtemp;
    rtemp = r2;
    r2 = r3;
    r3 = rtemp;
  }
  A[r3 + 3] /= A[r2 + 3];
  A[r3 + 6] -= A[r3 + 3] * A[r2 + 6];
  dk[1] = y[r2] - y[r1] * A[r2];
  dk[2] = (y[r3] - y[r1] * A[r3]) - dk[1] * A[r3 + 3];
  dk[2] /= A[r3 + 6];
  dk[0] = y[r1] - dk[2] * A[r1 + 6];
  dk[1] -= dk[2] * A[r2 + 6];
  dk[1] /= A[r2 + 3];
  dk[0] -= dk[1] * A[r1 + 3];
  dk[0] /= A[r1];
  // update parameter
  r = _mm_loadu_pd(&solution[0]);
  b_r1 = _mm_loadu_pd(&dk[0]);
  _mm_storeu_pd(&dk[0], _mm_add_pd(r, b_r1));
  dk[2] += solution[2];
  w[0] = 1.0;
  w[1] = dk[0];
  w[2] = dk[1];
  w[3] = dk[2];
  w[4] = dk[0] * dk[0];
  w[5] = dk[0] * dk[1];
  w[6] = dk[0] * dk[2];
  w[7] = dk[1] * dk[1];
  w[8] = dk[1] * dk[2];
  w[9] = dk[2] * dk[2];
  // evaluate the error of objection;
  maxval = 0.0;
  for (r1 = 0; r1 < 10; r1++) {
    d = 0.0;
    for (r2 = 0; r2 < 10; r2++) {
      d += w[r2] * G1[r2 + 10 * r1];
    }
    maxval += d * w[r1];
  }
  if (maxval < b_w) {
    solution[0] = dk[0];
    solution[1] = dk[1];
    solution[2] = dk[2];
  }
}

//
// File trailer for RefineGaussNewton.cpp
//
// [EOF]
//
