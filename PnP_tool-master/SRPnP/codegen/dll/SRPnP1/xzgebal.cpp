//
// File: xzgebal.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2025-08-13 15:26:07
//

// Include Files
#include "xzgebal.h"
#include "rt_nonfinite.h"
#include "xnrm2.h"
#include <cmath>
#include <emmintrin.h>

// Function Definitions
//
// Arguments    : double A_data[]
//                const int A_size[2]
//                int &ihi
//                double scale_data[]
//                int &scale_size
// Return Type  : int
//
namespace coder {
namespace internal {
namespace reflapack {
int xzgebal(double A_data[], const int A_size[2], int &ihi, double scale_data[],
            int &scale_size)
{
  double scale;
  int c_tmp;
  int exitg5;
  int i;
  int ilo;
  int ix;
  int iy;
  int k;
  int kend;
  int n_tmp;
  boolean_T converged;
  boolean_T notdone;
  scale_size = A_size[0];
  for (i = 0; i < scale_size; i++) {
    scale_data[i] = 1.0;
  }
  k = 0;
  ihi = scale_size;
  notdone = true;
  do {
    exitg5 = 0;
    if (notdone) {
      int exitg4;
      notdone = false;
      c_tmp = ihi;
      do {
        exitg4 = 0;
        if (c_tmp > 0) {
          boolean_T exitg6;
          converged = false;
          ix = 0;
          exitg6 = false;
          while ((!exitg6) && (ix <= static_cast<unsigned char>(ihi) - 1)) {
            if ((ix + 1 == c_tmp) ||
                (!(A_data[(c_tmp + A_size[0] * ix) - 1] != 0.0))) {
              ix++;
            } else {
              converged = true;
              exitg6 = true;
            }
          }
          if (converged) {
            c_tmp--;
          } else {
            scale_data[ihi - 1] = c_tmp;
            if (c_tmp != ihi) {
              int temp_tmp;
              ix = (c_tmp - 1) * scale_size;
              iy = (ihi - 1) * scale_size;
              i = static_cast<unsigned char>(ihi);
              for (int b_k{0}; b_k < i; b_k++) {
                temp_tmp = ix + b_k;
                scale = A_data[temp_tmp];
                n_tmp = iy + b_k;
                A_data[temp_tmp] = A_data[n_tmp];
                A_data[n_tmp] = scale;
              }
              for (int b_k{0}; b_k < scale_size; b_k++) {
                temp_tmp = b_k * scale_size;
                n_tmp = (c_tmp + temp_tmp) - 1;
                scale = A_data[n_tmp];
                i = (ihi + temp_tmp) - 1;
                A_data[n_tmp] = A_data[i];
                A_data[i] = scale;
              }
            }
            exitg4 = 1;
          }
        } else {
          exitg4 = 2;
        }
      } while (exitg4 == 0);
      if (exitg4 == 1) {
        if (ihi == 1) {
          ilo = 1;
          ihi = 1;
          exitg5 = 1;
        } else {
          ihi--;
          notdone = true;
        }
      }
    } else {
      notdone = true;
      while (notdone) {
        boolean_T exitg6;
        notdone = false;
        c_tmp = k;
        exitg6 = false;
        while ((!exitg6) && (c_tmp + 1 <= ihi)) {
          boolean_T exitg7;
          converged = false;
          ix = k;
          exitg7 = false;
          while ((!exitg7) && (ix + 1 <= ihi)) {
            if ((ix + 1 == c_tmp + 1) ||
                (!(A_data[ix + A_size[0] * c_tmp] != 0.0))) {
              ix++;
            } else {
              converged = true;
              exitg7 = true;
            }
          }
          if (converged) {
            c_tmp++;
          } else {
            scale_data[k] = c_tmp + 1;
            if (c_tmp + 1 != k + 1) {
              int temp_tmp;
              ix = c_tmp * scale_size;
              kend = k * scale_size;
              i = static_cast<unsigned char>(ihi);
              for (int b_k{0}; b_k < i; b_k++) {
                temp_tmp = ix + b_k;
                scale = A_data[temp_tmp];
                n_tmp = kend + b_k;
                A_data[temp_tmp] = A_data[n_tmp];
                A_data[n_tmp] = scale;
              }
              ix = kend + c_tmp;
              iy = kend + k;
              kend = scale_size - k;
              for (int b_k{0}; b_k < kend; b_k++) {
                temp_tmp = b_k * scale_size;
                n_tmp = ix + temp_tmp;
                scale = A_data[n_tmp];
                i = iy + temp_tmp;
                A_data[n_tmp] = A_data[i];
                A_data[i] = scale;
              }
            }
            k++;
            notdone = true;
            exitg6 = true;
          }
        }
      }
      ilo = k + 1;
      converged = false;
      exitg5 = 2;
    }
  } while (exitg5 == 0);
  if (exitg5 != 1) {
    boolean_T exitg3;
    exitg3 = false;
    while ((!exitg3) && (!converged)) {
      int exitg2;
      converged = true;
      ix = k;
      do {
        exitg2 = 0;
        if (ix + 1 <= ihi) {
          double absxk;
          double c;
          double ca;
          double r;
          double t;
          kend = ihi - k;
          c_tmp = ix * scale_size;
          c = blas::xnrm2(kend, A_data, (c_tmp + k) + 1);
          iy = k * scale_size + ix;
          r = 0.0;
          if (kend >= 1) {
            if (kend == 1) {
              r = std::abs(A_data[iy]);
            } else {
              scale = 3.3121686421112381E-170;
              kend = (iy + (kend - 1) * scale_size) + 1;
              for (int b_k{iy + 1}; scale_size < 0 ? b_k >= kend : b_k <= kend;
                   b_k += scale_size) {
                absxk = std::abs(A_data[b_k - 1]);
                if (absxk > scale) {
                  t = scale / absxk;
                  r = r * t * t + 1.0;
                  scale = absxk;
                } else {
                  t = absxk / scale;
                  r += t * t;
                }
              }
              r = scale * std::sqrt(r);
            }
          }
          kend = 1;
          if (ihi > 1) {
            scale = std::abs(A_data[c_tmp]);
            for (int b_k{2}; b_k <= ihi; b_k++) {
              t = std::abs(A_data[(c_tmp + b_k) - 1]);
              if (t > scale) {
                kend = b_k;
                scale = t;
              }
            }
          }
          ca = std::abs(A_data[(kend + A_size[0] * ix) - 1]);
          n_tmp = scale_size - k;
          if (n_tmp < 1) {
            kend = 0;
          } else {
            kend = 1;
            if (n_tmp > 1) {
              scale = std::abs(A_data[iy]);
              for (int b_k{2}; b_k <= n_tmp; b_k++) {
                t = std::abs(A_data[iy + (b_k - 1) * scale_size]);
                if (t > scale) {
                  kend = b_k;
                  scale = t;
                }
              }
            }
          }
          scale = std::abs(A_data[ix + A_size[0] * ((kend + k) - 1)]);
          if ((c == 0.0) || (r == 0.0)) {
            ix++;
          } else {
            double f;
            int exitg1;
            absxk = r / 2.0;
            f = 1.0;
            t = c + r;
            do {
              exitg1 = 0;
              if ((c < absxk) &&
                  (std::fmax(f, std::fmax(c, ca)) < 4.9896007738368E+291) &&
                  (std::fmin(r, std::fmin(absxk, scale)) >
                   2.0041683600089728E-292)) {
                if (std::isnan(((((c + f) + ca) + r) + absxk) + scale)) {
                  exitg1 = 1;
                } else {
                  f *= 2.0;
                  c *= 2.0;
                  ca *= 2.0;
                  r /= 2.0;
                  absxk /= 2.0;
                  scale /= 2.0;
                }
              } else {
                absxk = c / 2.0;
                while ((absxk >= r) &&
                       (std::fmax(r, scale) < 4.9896007738368E+291) &&
                       (std::fmin(std::fmin(f, c), std::fmin(absxk, ca)) >
                        2.0041683600089728E-292)) {
                  f /= 2.0;
                  c /= 2.0;
                  absxk /= 2.0;
                  ca /= 2.0;
                  r *= 2.0;
                  scale *= 2.0;
                }
                if ((!(c + r >= 0.95 * t)) &&
                    ((!(f < 1.0)) || (!(scale_data[ix] < 1.0)) ||
                     (!(f * scale_data[ix] <= 1.0020841800044864E-292))) &&
                    ((!(f > 1.0)) || (!(scale_data[ix] > 1.0)) ||
                     (!(scale_data[ix] >= 9.9792015476736E+291 / f)))) {
                  scale = 1.0 / f;
                  scale_data[ix] *= f;
                  kend = iy + 1;
                  i = (iy + scale_size * (n_tmp - 1)) + 1;
                  for (int b_k{kend}; scale_size < 0 ? b_k >= i : b_k <= i;
                       b_k += scale_size) {
                    A_data[b_k - 1] *= scale;
                  }
                  i = c_tmp + ihi;
                  kend = ((((i - c_tmp) / 2) << 1) + c_tmp) + 1;
                  n_tmp = kend - 2;
                  for (int b_k{c_tmp + 1}; b_k <= n_tmp; b_k += 2) {
                    __m128d b_r;
                    b_r = _mm_loadu_pd(&A_data[b_k - 1]);
                    _mm_storeu_pd(&A_data[b_k - 1],
                                  _mm_mul_pd(_mm_set1_pd(f), b_r));
                  }
                  for (int b_k{kend}; b_k <= i; b_k++) {
                    A_data[b_k - 1] *= f;
                  }
                  converged = false;
                }
                exitg1 = 2;
              }
            } while (exitg1 == 0);
            if (exitg1 == 1) {
              exitg2 = 2;
            } else {
              ix++;
            }
          }
        } else {
          exitg2 = 1;
        }
      } while (exitg2 == 0);
      if (exitg2 != 1) {
        exitg3 = true;
      }
    }
  }
  return ilo;
}

} // namespace reflapack
} // namespace internal
} // namespace coder

//
// File trailer for xzgebal.cpp
//
// [EOF]
//
