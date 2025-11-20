//
// File: imfilter.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-15 16:57:54
//

// Include Files
#include "imfilter.h"
#include "rt_nonfinite.h"
#include "svd.h"
#include "coder_array.h"
#include "libmwimfilter.h"
#include "libmwippfilter.h"
#include <cmath>
#include <emmintrin.h>

// Function Declarations
namespace coder {
static void padImage(const double a_tmp[2], const double pad[2],
                     array<double, 2U> &a);

}

// Function Definitions
//
// Arguments    : const double a_tmp[2]
//                const double pad[2]
//                array<double, 2U> &a
// Return Type  : void
//
namespace coder {
static void padImage(const double a_tmp[2], const double pad[2],
                     array<double, 2U> &a)
{
  int i;
  int i1;
  int i2;
  int i3;
  i = static_cast<int>(2.0 * pad[0] + 1.0);
  i1 = static_cast<int>(2.0 * pad[1] + 2.0);
  a.set_size(i, i1);
  i2 = static_cast<int>(pad[1]);
  for (int j{0}; j < i2; j++) {
    for (int b_i{0}; b_i < i; b_i++) {
      a[b_i + a.size(0) * j] = 0.0;
    }
  }
  i3 = static_cast<int>(pad[1]) + 3;
  for (int j{i3}; j <= i1; j++) {
    for (int b_i{0}; b_i < i; b_i++) {
      a[b_i + a.size(0) * (j - 1)] = 0.0;
    }
  }
  i1 = static_cast<int>(pad[0]);
  for (int j{0}; j < 2; j++) {
    for (int b_i{0}; b_i < i1; b_i++) {
      a[b_i + a.size(0) * (j + i2)] = 0.0;
    }
  }
  i1 = static_cast<int>(pad[0]) + 2;
  for (int j{0}; j < 2; j++) {
    for (int b_i{i1}; b_i <= i; b_i++) {
      a[(b_i + a.size(0) * (j + i2)) - 1] = 0.0;
    }
  }
  a[static_cast<int>(pad[0]) + a.size(0) * static_cast<int>(pad[1])] = a_tmp[0];
  a[static_cast<int>(pad[0]) + a.size(0) * (static_cast<int>(pad[1]) + 1)] =
      a_tmp[1];
}

//
// Arguments    : const double varargin_1[2]
//                const array<double, 2U> &varargin_2
//                double b_data[]
//                int b_size[2]
// Return Type  : void
//
void imfilter(const double varargin_1[2], const array<double, 2U> &varargin_2,
              double b_data[], int b_size[2])
{
  array<double, 2U> aTmp;
  array<double, 2U> a__2;
  array<double, 2U> bTmp;
  array<double, 2U> hrow;
  array<double, 2U> s;
  array<double, 2U> v;
  array<double, 1U> b_s;
  array<double, 1U> hcol;
  array<int, 1U> r1;
  array<int, 1U> r2;
  array<boolean_T, 2U> conn;
  array<boolean_T, 1U> b_conn;
  double outSizeT[2];
  double startT[2];
  outSizeT[0] = 1.0;
  startT[0] = static_cast<double>(varargin_2.size(0)) -
              std::floor((static_cast<double>(varargin_2.size(0)) + 1.0) / 2.0);
  outSizeT[1] = 2.0;
  startT[1] = static_cast<double>(varargin_2.size(1)) -
              std::floor((static_cast<double>(varargin_2.size(1)) + 1.0) / 2.0);
  if ((varargin_2.size(0) == 0) || (varargin_2.size(1) == 0)) {
    b_size[0] = 1;
    b_size[1] = 2;
    b_data[0] = 0.0;
    b_data[1] = 0.0;
  } else {
    double tol;
    int i;
    int idx;
    int k;
    int loop_ub;
    int nz;
    boolean_T tooBig;
    loop_ub = varargin_2.size(0) * varargin_2.size(1);
    if (loop_ub >= 49) {
      boolean_T x[2];
      boolean_T exitg1;
      x[0] = (varargin_2.size(0) != 1);
      x[1] = (varargin_2.size(1) != 1);
      tooBig = true;
      k = 0;
      exitg1 = false;
      while ((!exitg1) && (k < 2)) {
        if (!x[k]) {
          tooBig = false;
          exitg1 = true;
        } else {
          k++;
        }
      }
      if (tooBig) {
        b_conn.set_size(loop_ub);
        for (i = 0; i < loop_ub; i++) {
          b_conn[i] =
              ((!std::isinf(varargin_2[i])) && (!std::isnan(varargin_2[i])));
        }
        tooBig = true;
        idx = 1;
        exitg1 = false;
        while ((!exitg1) && (idx <= b_conn.size(0))) {
          if (!b_conn[idx - 1]) {
            tooBig = false;
            exitg1 = true;
          } else {
            idx++;
          }
        }
        if (tooBig) {
          int last_tmp;
          svd(varargin_2, aTmp, s, a__2);
          if ((s.size(0) == 1) && (s.size(1) == 1)) {
            b_s.set_size(1);
            b_s[0] = s[0];
          } else {
            idx = s.size(0);
            nz = s.size(1);
            if (idx <= nz) {
              nz = idx;
            }
            if (s.size(1) > 0) {
              idx = nz;
            } else {
              idx = 0;
            }
            b_s.set_size(idx);
            i = idx - 1;
            for (k = 0; k <= i; k++) {
              b_s[k] = s[k + s.size(0) * k];
            }
          }
          last_tmp = b_s.size(0);
          if (b_s.size(0) <= 2) {
            if (b_s.size(0) == 1) {
              tol = b_s[0];
            } else {
              tol = b_s[b_s.size(0) - 1];
              if ((!(b_s[0] < tol)) &&
                  ((!std::isnan(b_s[0])) || std::isnan(tol))) {
                tol = b_s[0];
              }
            }
          } else {
            if (!std::isnan(b_s[0])) {
              idx = 1;
            } else {
              idx = 0;
              k = 2;
              exitg1 = false;
              while ((!exitg1) && (k <= last_tmp)) {
                if (!std::isnan(b_s[k - 1])) {
                  idx = k;
                  exitg1 = true;
                } else {
                  k++;
                }
              }
            }
            if (idx == 0) {
              tol = b_s[0];
            } else {
              tol = b_s[idx - 1];
              i = idx + 1;
              for (k = i; k <= last_tmp; k++) {
                double d;
                d = b_s[k - 1];
                if (tol < d) {
                  tol = d;
                }
              }
            }
          }
          idx = varargin_2.size(0);
          nz = varargin_2.size(1);
          if (idx >= nz) {
            nz = idx;
          }
          tol = static_cast<double>(nz) * tol * 2.2204460492503131E-16;
          b_conn.set_size(b_s.size(0));
          for (i = 0; i < last_tmp; i++) {
            b_conn[i] = (b_s[i] > tol);
          }
          nz = b_conn[0];
          for (k = 2; k <= last_tmp; k++) {
            nz += b_conn[k - 1];
          }
          tooBig = (nz == 1);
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
      double connDimsT[2];
      double out_size_row[2];
      double padSizeT[2];
      double start[2];
      padImage(varargin_1, startT, aTmp);
      svd(varargin_2, a__2, s, v);
      if ((s.size(0) == 1) && (s.size(1) == 1)) {
        b_s.set_size(1);
        b_s[0] = s[0];
      } else {
        idx = s.size(0);
        nz = s.size(1);
        if (idx <= nz) {
          nz = idx;
        }
        if (s.size(1) > 0) {
          idx = nz;
        } else {
          idx = 0;
        }
        b_s.set_size(idx);
        i = idx - 1;
        for (k = 0; k <= i; k++) {
          b_s[k] = s[k + s.size(0) * k];
        }
      }
      tol = std::sqrt(b_s[0]);
      loop_ub = a__2.size(0);
      hcol.set_size(a__2.size(0));
      idx = (a__2.size(0) / 2) << 1;
      nz = idx - 2;
      for (i = 0; i <= nz; i += 2) {
        r = _mm_loadu_pd(&a__2[i]);
        _mm_storeu_pd(&hcol[i], _mm_mul_pd(r, _mm_set1_pd(tol)));
      }
      for (i = idx; i < loop_ub; i++) {
        hcol[i] = a__2[i] * tol;
      }
      loop_ub = v.size(0);
      hrow.set_size(1, v.size(0));
      idx = (v.size(0) / 2) << 1;
      nz = idx - 2;
      for (i = 0; i <= nz; i += 2) {
        r = _mm_loadu_pd(&v[i]);
        _mm_storeu_pd(&hrow[i], _mm_mul_pd(r, _mm_set1_pd(tol)));
      }
      for (i = idx; i < loop_ub; i++) {
        hrow[i] = v[i] * tol;
      }
      out_size_row[0] = aTmp.size(0);
      out_size_row[1] = 2.0;
      start[0] = 0.0;
      start[1] = startT[1];
      loop_ub = hrow.size(1);
      conn.set_size(1, hrow.size(1));
      for (i = 0; i < loop_ub; i++) {
        conn[i] = (hrow[i] != 0.0);
      }
      nz = conn.size(1) - 1;
      idx = 0;
      for (k = 0; k <= nz; k++) {
        if (conn[k]) {
          idx++;
        }
      }
      r1.set_size(idx);
      idx = 0;
      for (k = 0; k <= nz; k++) {
        if (conn[k]) {
          r1[idx] = k;
          idx++;
        }
      }
      loop_ub = r1.size(0);
      b_s.set_size(r1.size(0));
      for (i = 0; i < loop_ub; i++) {
        b_s[i] = hrow[r1[i]];
      }
      tooBig = true;
      for (k = 0; k < 2; k++) {
        if ((!tooBig) || (!(out_size_row[k] > 65500.0))) {
          tooBig = false;
        }
      }
      if ((static_cast<double>(r1.size(0)) / static_cast<double>(hrow.size(1)) >
           0.05) &&
          (!tooBig)) {
        tooBig = true;
      } else {
        tooBig = false;
      }
      bTmp.set_size(aTmp.size(0), 2);
      if (tooBig) {
        padSizeT[0] = aTmp.size(0);
        connDimsT[0] = 1.0;
        padSizeT[1] = aTmp.size(1);
        connDimsT[1] = hrow.size(1);
        ippfilter_real64(&aTmp[0], &bTmp[0], &out_size_row[0], 2.0,
                         &padSizeT[0], &hrow[0], &connDimsT[0], true);
      } else {
        padSizeT[0] = aTmp.size(0);
        connDimsT[0] = 1.0;
        padSizeT[1] = aTmp.size(1);
        connDimsT[1] = conn.size(1);
        imfilter_real64(&aTmp[0], &bTmp[0], 2.0, &out_size_row[0], 2.0,
                        &padSizeT[0], &(b_s.data())[0],
                        static_cast<double>(r1.size(0)), &conn[0], 2.0,
                        &connDimsT[0], &start[0], 2.0, true, true);
      }
      start[0] = startT[0];
      start[1] = 0.0;
      loop_ub = hcol.size(0);
      b_conn.set_size(hcol.size(0));
      for (i = 0; i < loop_ub; i++) {
        b_conn[i] = (hcol[i] != 0.0);
      }
      nz = b_conn.size(0) - 1;
      idx = 0;
      for (k = 0; k <= nz; k++) {
        if (b_conn[k]) {
          idx++;
        }
      }
      r2.set_size(idx);
      idx = 0;
      for (k = 0; k <= nz; k++) {
        if (b_conn[k]) {
          r2[idx] = k;
          idx++;
        }
      }
      loop_ub = r2.size(0);
      b_s.set_size(r2.size(0));
      for (i = 0; i < loop_ub; i++) {
        b_s[i] = hcol[r2[i]];
      }
      tooBig =
          (static_cast<double>(r2.size(0)) / static_cast<double>(hcol.size(0)) >
           0.05);
      b_size[0] = 1;
      b_size[1] = 2;
      if (tooBig) {
        padSizeT[0] = bTmp.size(0);
        padSizeT[1] = 2.0;
        connDimsT[0] = hcol.size(0);
        connDimsT[1] = 1.0;
        ippfilter_real64(&bTmp[0], &b_data[0], &outSizeT[0], 2.0, &padSizeT[0],
                         &(hcol.data())[0], &connDimsT[0], true);
      } else {
        padSizeT[0] = bTmp.size(0);
        padSizeT[1] = 2.0;
        connDimsT[0] = b_conn.size(0);
        connDimsT[1] = 1.0;
        imfilter_real64(&bTmp[0], &b_data[0], 2.0, &outSizeT[0], 2.0,
                        &padSizeT[0], &(b_s.data())[0],
                        static_cast<double>(r2.size(0)), &(b_conn.data())[0],
                        2.0, &connDimsT[0], &start[0], 2.0, true, true);
      }
    } else {
      padImage(varargin_1, startT, aTmp);
      conn.set_size(varargin_2.size(0), varargin_2.size(1));
      for (i = 0; i < loop_ub; i++) {
        conn[i] = (varargin_2[i] != 0.0);
      }
      tooBig = ((varargin_2.size(0) == 1) || (varargin_2.size(1) == 1));
      if (tooBig) {
        nz = loop_ub - 1;
        idx = 0;
        for (k = 0; k <= nz; k++) {
          if (conn[k]) {
            idx++;
          }
        }
        b_s.set_size(idx);
        idx = 0;
        for (k = 0; k <= nz; k++) {
          if (conn[k]) {
            b_s[idx] = varargin_2[k];
            idx++;
          }
        }
      } else {
        nz = loop_ub - 1;
        idx = 0;
        for (k = 0; k <= nz; k++) {
          if (conn[k]) {
            idx++;
          }
        }
        b_s.set_size(idx);
        idx = 0;
        for (k = 0; k <= nz; k++) {
          if (conn[k]) {
            b_s[idx] = varargin_2[k];
            idx++;
          }
        }
      }
      tooBig =
          (static_cast<double>(b_s.size(0)) / static_cast<double>(loop_ub) >
           0.05);
      b_size[0] = 1;
      b_size[1] = 2;
      if (tooBig) {
        double connDimsT[2];
        double padSizeT[2];
        padSizeT[0] = aTmp.size(0);
        connDimsT[0] = varargin_2.size(0);
        padSizeT[1] = aTmp.size(1);
        connDimsT[1] = varargin_2.size(1);
        ippfilter_real64(&aTmp[0], &b_data[0], &outSizeT[0], 2.0, &padSizeT[0],
                         &varargin_2[0], &connDimsT[0], true);
      } else {
        double connDimsT[2];
        double padSizeT[2];
        padSizeT[0] = aTmp.size(0);
        connDimsT[0] = conn.size(0);
        padSizeT[1] = aTmp.size(1);
        connDimsT[1] = conn.size(1);
        imfilter_real64(&aTmp[0], &b_data[0], 2.0, &outSizeT[0], 2.0,
                        &padSizeT[0], &(b_s.data())[0],
                        static_cast<double>(b_s.size(0)), &conn[0], 2.0,
                        &connDimsT[0], &startT[0], 2.0, true, true);
      }
    }
  }
}

} // namespace coder

//
// File trailer for imfilter.cpp
//
// [EOF]
//
