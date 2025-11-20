//
// File: xgeev.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2025-08-13 15:26:07
//

// Include Files
#include "xgeev.h"
#include "SRPnP1_rtwutil.h"
#include "rt_nonfinite.h"
#include "xdlahqr.h"
#include "xnrm2.h"
#include "xzgebal.h"
#include "xzlascl.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <emmintrin.h>

// Function Definitions
//
// Arguments    : const double A_data[]
//                const int A_size[2]
//                creal_T W_data[]
//                int &W_size
// Return Type  : int
//
namespace coder {
namespace internal {
namespace lapack {
int xgeev(const double A_data[], const int A_size[2], creal_T W_data[],
          int &W_size)
{
  double b_A_data[49];
  double wi_data[7];
  double work_data[7];
  double tau_data[6];
  double absxk;
  double anrm;
  int b_A_size[2];
  int ihi;
  int info;
  int k;
  int knt;
  int rowleft;
  boolean_T exitg1;
  knt = A_size[0];
  b_A_size[0] = A_size[0];
  b_A_size[1] = A_size[1];
  rowleft = A_size[0] * A_size[1];
  if (rowleft - 1 >= 0) {
    std::copy(&A_data[0], &A_data[rowleft], &b_A_data[0]);
  }
  info = 0;
  anrm = 0.0;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k <= rowleft - 1)) {
    absxk = std::abs(A_data[k]);
    if (std::isnan(absxk)) {
      anrm = rtNaN;
      exitg1 = true;
    } else {
      if (absxk > anrm) {
        anrm = absxk;
      }
      k++;
    }
  }
  if (std::isinf(anrm) || std::isnan(anrm)) {
    W_size = A_size[0];
    for (int i{0}; i < knt; i++) {
      W_data[i].re = rtNaN;
      W_data[i].im = 0.0;
    }
  } else {
    __m128d r;
    double cfrom1;
    double cscale;
    double ctoc;
    int i;
    int ilo;
    int n_tmp;
    int scalarLB;
    int vectorUB;
    int vectorUB_tmp;
    boolean_T guard1;
    boolean_T scalea;
    cscale = anrm;
    scalea = false;
    guard1 = false;
    if ((anrm > 0.0) && (anrm < 6.7178761075670888E-139)) {
      scalea = true;
      cscale = 6.7178761075670888E-139;
      guard1 = true;
    } else if (anrm > 1.4885657073574029E+138) {
      scalea = true;
      cscale = 1.4885657073574029E+138;
      guard1 = true;
    }
    if (guard1) {
      boolean_T notdone;
      absxk = anrm;
      ctoc = cscale;
      notdone = true;
      while (notdone) {
        double cto1;
        double mul;
        cfrom1 = absxk * 2.0041683600089728E-292;
        cto1 = ctoc / 4.9896007738368E+291;
        if ((cfrom1 > ctoc) && (ctoc != 0.0)) {
          mul = 2.0041683600089728E-292;
          absxk = cfrom1;
        } else if (cto1 > absxk) {
          mul = 4.9896007738368E+291;
          ctoc = cto1;
        } else {
          mul = ctoc / absxk;
          notdone = false;
        }
        scalarLB = (knt / 2) << 1;
        vectorUB = scalarLB - 2;
        for (vectorUB_tmp = 0; vectorUB_tmp < knt; vectorUB_tmp++) {
          rowleft = vectorUB_tmp * knt - 1;
          for (int b_i{0}; b_i <= vectorUB; b_i += 2) {
            i = (rowleft + b_i) + 1;
            r = _mm_loadu_pd(&b_A_data[i]);
            _mm_storeu_pd(&b_A_data[i], _mm_mul_pd(r, _mm_set1_pd(mul)));
          }
          for (int b_i{scalarLB}; b_i < knt; b_i++) {
            i = (rowleft + b_i) + 1;
            b_A_data[i] *= mul;
          }
        }
      }
    }
    ilo = reflapack::xzgebal(b_A_data, b_A_size, ihi, work_data, W_size);
    n_tmp = b_A_size[0];
    rowleft = b_A_size[0] - 1;
    if ((ihi - ilo) + 1 > 1) {
      i = static_cast<unsigned char>(ilo - 1);
      if (i - 1 >= 0) {
        std::memset(&tau_data[0], 0,
                    static_cast<unsigned int>(i) * sizeof(double));
      }
      if (ihi <= rowleft) {
        std::memset(&tau_data[ihi + -1], 0,
                    static_cast<unsigned int>((rowleft - ihi) + 1) *
                        sizeof(double));
      }
      if (n_tmp - 1 >= 0) {
        std::memset(&work_data[0], 0,
                    static_cast<unsigned int>(n_tmp) * sizeof(double));
      }
      i = ihi - 1;
      for (int b_i{ilo}; b_i <= i; b_i++) {
        int alpha1_tmp;
        int b_lastv;
        int exitg2;
        int i1;
        int i2;
        int im1n_tmp;
        int in;
        int iv0_tmp;
        int jA;
        int lastc;
        int lastv;
        im1n_tmp = (b_i - 1) * n_tmp;
        in = b_i * n_tmp;
        alpha1_tmp = b_i + b_A_size[0] * (b_i - 1);
        cfrom1 = b_A_data[alpha1_tmp];
        rowleft = b_i + 2;
        if (rowleft > n_tmp) {
          rowleft = n_tmp;
        }
        lastv = rowleft + im1n_tmp;
        b_lastv = ihi - b_i;
        tau_data[b_i - 1] = 0.0;
        if (b_lastv > 0) {
          absxk = blas::xnrm2(b_lastv - 1, b_A_data, lastv);
          if (absxk != 0.0) {
            ctoc = rt_hypotd_snf(cfrom1, absxk);
            if (cfrom1 >= 0.0) {
              ctoc = -ctoc;
            }
            if (std::abs(ctoc) < 1.0020841800044864E-292) {
              knt = 0;
              i1 = (lastv + b_lastv) - 2;
              do {
                knt++;
                rowleft = ((((i1 - lastv) + 1) / 2) << 1) + lastv;
                vectorUB_tmp = rowleft - 2;
                for (k = lastv; k <= vectorUB_tmp; k += 2) {
                  r = _mm_loadu_pd(&b_A_data[k - 1]);
                  _mm_storeu_pd(
                      &b_A_data[k - 1],
                      _mm_mul_pd(_mm_set1_pd(9.9792015476736E+291), r));
                }
                for (k = rowleft; k <= i1; k++) {
                  b_A_data[k - 1] *= 9.9792015476736E+291;
                }
                ctoc *= 9.9792015476736E+291;
                cfrom1 *= 9.9792015476736E+291;
              } while ((std::abs(ctoc) < 1.0020841800044864E-292) &&
                       (knt < 20));
              ctoc = rt_hypotd_snf(cfrom1,
                                   blas::xnrm2(b_lastv - 1, b_A_data, lastv));
              if (cfrom1 >= 0.0) {
                ctoc = -ctoc;
              }
              tau_data[b_i - 1] = (ctoc - cfrom1) / ctoc;
              absxk = 1.0 / (cfrom1 - ctoc);
              for (k = lastv; k <= vectorUB_tmp; k += 2) {
                r = _mm_loadu_pd(&b_A_data[k - 1]);
                _mm_storeu_pd(&b_A_data[k - 1],
                              _mm_mul_pd(_mm_set1_pd(absxk), r));
              }
              for (k = rowleft; k <= i1; k++) {
                b_A_data[k - 1] *= absxk;
              }
              for (k = 0; k < knt; k++) {
                ctoc *= 1.0020841800044864E-292;
              }
              cfrom1 = ctoc;
            } else {
              tau_data[b_i - 1] = (ctoc - cfrom1) / ctoc;
              absxk = 1.0 / (cfrom1 - ctoc);
              i1 = (lastv + b_lastv) - 2;
              scalarLB = ((((i1 - lastv) + 1) / 2) << 1) + lastv;
              vectorUB = scalarLB - 2;
              for (k = lastv; k <= vectorUB; k += 2) {
                r = _mm_loadu_pd(&b_A_data[k - 1]);
                _mm_storeu_pd(&b_A_data[k - 1],
                              _mm_mul_pd(_mm_set1_pd(absxk), r));
              }
              for (k = scalarLB; k <= i1; k++) {
                b_A_data[k - 1] *= absxk;
              }
              cfrom1 = ctoc;
            }
          }
        }
        b_A_data[alpha1_tmp] = 1.0;
        iv0_tmp = b_i + im1n_tmp;
        vectorUB_tmp = in + 1;
        ctoc = tau_data[b_i - 1];
        if (ctoc != 0.0) {
          lastv = b_lastv;
          knt = iv0_tmp + b_lastv;
          while ((lastv > 0) && (b_A_data[knt - 1] == 0.0)) {
            lastv--;
            knt--;
          }
          lastc = ihi;
          exitg1 = false;
          while ((!exitg1) && (lastc > 0)) {
            rowleft = in + lastc;
            k = rowleft;
            do {
              exitg2 = 0;
              if ((n_tmp > 0) && (k <= rowleft + (lastv - 1) * n_tmp)) {
                if (b_A_data[k - 1] != 0.0) {
                  exitg2 = 1;
                } else {
                  k += n_tmp;
                }
              } else {
                lastc--;
                exitg2 = 2;
              }
            } while (exitg2 == 0);
            if (exitg2 == 1) {
              exitg1 = true;
            }
          }
        } else {
          lastv = 0;
          lastc = 0;
        }
        if (lastv > 0) {
          if (lastc != 0) {
            i1 = static_cast<unsigned char>(lastc);
            std::memset(&work_data[0], 0,
                        static_cast<unsigned int>(i1) * sizeof(double));
            rowleft = iv0_tmp;
            i1 = (in + n_tmp * (lastv - 1)) + 1;
            for (im1n_tmp = vectorUB_tmp;
                 n_tmp < 0 ? im1n_tmp >= i1 : im1n_tmp <= i1;
                 im1n_tmp += n_tmp) {
              i2 = (im1n_tmp + lastc) - 1;
              for (k = im1n_tmp; k <= i2; k++) {
                knt = k - im1n_tmp;
                work_data[knt] += b_A_data[k - 1] * b_A_data[rowleft];
              }
              rowleft++;
            }
          }
          if (!(-ctoc == 0.0)) {
            jA = in;
            i1 = static_cast<unsigned char>(lastv);
            for (vectorUB_tmp = 0; vectorUB_tmp < i1; vectorUB_tmp++) {
              absxk = b_A_data[iv0_tmp + vectorUB_tmp];
              if (absxk != 0.0) {
                absxk *= -ctoc;
                i2 = jA + 1;
                rowleft = lastc + jA;
                scalarLB = ((((rowleft - jA) / 2) << 1) + jA) + 1;
                vectorUB = scalarLB - 2;
                for (knt = i2; knt <= vectorUB; knt += 2) {
                  __m128d r1;
                  r = _mm_loadu_pd(&work_data[(knt - jA) - 1]);
                  r1 = _mm_loadu_pd(&b_A_data[knt - 1]);
                  _mm_storeu_pd(
                      &b_A_data[knt - 1],
                      _mm_add_pd(r1, _mm_mul_pd(r, _mm_set1_pd(absxk))));
                }
                for (knt = scalarLB; knt <= rowleft; knt++) {
                  b_A_data[knt - 1] += work_data[(knt - jA) - 1] * absxk;
                }
              }
              jA += n_tmp;
            }
          }
        }
        jA = (b_i + in) + 1;
        if (ctoc != 0.0) {
          knt = iv0_tmp + b_lastv;
          while ((b_lastv > 0) && (b_A_data[knt - 1] == 0.0)) {
            b_lastv--;
            knt--;
          }
          lastc = (n_tmp - b_i) - 1;
          exitg1 = false;
          while ((!exitg1) && (lastc + 1 > 0)) {
            rowleft = jA + lastc * n_tmp;
            k = rowleft;
            do {
              exitg2 = 0;
              if (k <= (rowleft + b_lastv) - 1) {
                if (b_A_data[k - 1] != 0.0) {
                  exitg2 = 1;
                } else {
                  k++;
                }
              } else {
                lastc--;
                exitg2 = 2;
              }
            } while (exitg2 == 0);
            if (exitg2 == 1) {
              exitg1 = true;
            }
          }
        } else {
          b_lastv = 0;
          lastc = -1;
        }
        if (b_lastv > 0) {
          if (lastc + 1 != 0) {
            if (lastc >= 0) {
              std::memset(&work_data[0], 0,
                          static_cast<unsigned int>(lastc + 1) *
                              sizeof(double));
            }
            rowleft = 0;
            i1 = jA + n_tmp * lastc;
            for (im1n_tmp = jA; n_tmp < 0 ? im1n_tmp >= i1 : im1n_tmp <= i1;
                 im1n_tmp += n_tmp) {
              absxk = 0.0;
              i2 = (im1n_tmp + b_lastv) - 1;
              for (k = im1n_tmp; k <= i2; k++) {
                absxk += b_A_data[k - 1] * b_A_data[(iv0_tmp + k) - im1n_tmp];
              }
              work_data[rowleft] += absxk;
              rowleft++;
            }
          }
          if (!(-ctoc == 0.0)) {
            for (vectorUB_tmp = 0; vectorUB_tmp <= lastc; vectorUB_tmp++) {
              absxk = work_data[vectorUB_tmp];
              if (absxk != 0.0) {
                absxk *= -ctoc;
                i1 = b_lastv + jA;
                for (knt = jA; knt < i1; knt++) {
                  b_A_data[knt - 1] += b_A_data[(iv0_tmp + knt) - jA] * absxk;
                }
              }
              jA += n_tmp;
            }
          }
        }
        b_A_data[alpha1_tmp] = cfrom1;
      }
    }
    info = reflapack::xdlahqr(ilo, ihi, b_A_data, b_A_size, work_data, W_size,
                              wi_data, rowleft);
    if (scalea) {
      i = A_size[0] - info;
      reflapack::xzlascl(cscale, anrm, i, work_data, info + 1);
      reflapack::xzlascl(cscale, anrm, i, wi_data, info + 1);
      if (info != 0) {
        reflapack::xzlascl(cscale, anrm, ilo - 1, work_data, 1);
        reflapack::xzlascl(cscale, anrm, ilo - 1, wi_data, 1);
      }
    }
    if (info != 0) {
      for (int b_i{ilo}; b_i <= info; b_i++) {
        work_data[b_i - 1] = rtNaN;
        wi_data[b_i - 1] = 0.0;
      }
    }
    for (i = 0; i < W_size; i++) {
      W_data[i].re = work_data[i];
      W_data[i].im = wi_data[i];
    }
  }
  return info;
}

} // namespace lapack
} // namespace internal
} // namespace coder

//
// File trailer for xgeev.cpp
//
// [EOF]
//
