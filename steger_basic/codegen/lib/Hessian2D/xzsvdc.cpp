//
// File: xzsvdc.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-15 16:57:54
//

// Include Files
#include "xzsvdc.h"
#include "rt_nonfinite.h"
#include "xaxpy.h"
#include "xnrm2.h"
#include "xrotg.h"
#include "xzlangeM.h"
#include "xzlascl.h"
#include "coder_array.h"
#include <cmath>
#include <emmintrin.h>

// Function Definitions
//
// Arguments    : array<double, 2U> &A
//                array<double, 2U> &U
//                array<double, 1U> &S
//                array<double, 2U> &V
// Return Type  : void
//
namespace coder {
namespace internal {
namespace reflapack {
void xzsvdc(array<double, 2U> &A, array<double, 2U> &U, array<double, 1U> &S,
            array<double, 2U> &V)
{
  array<double, 1U> e;
  array<double, 1U> s;
  array<double, 1U> work;
  double anrm;
  double b_r;
  double cscale;
  double nrm;
  double sm;
  int i;
  int minnp;
  int n_tmp;
  int ns;
  int p_tmp;
  int qjj;
  boolean_T doscale;
  n_tmp = A.size(0);
  p_tmp = A.size(1);
  if (A.size(0) + 1 <= A.size(1)) {
    ns = A.size(0);
  } else {
    ns = A.size(1) - 1;
  }
  qjj = A.size(0);
  minnp = A.size(1);
  if (qjj <= minnp) {
    minnp = qjj;
  }
  s.set_size(ns + 1);
  for (i = 0; i <= ns; i++) {
    s[i] = 0.0;
  }
  e.set_size(A.size(1));
  for (i = 0; i < p_tmp; i++) {
    e[i] = 0.0;
  }
  work.set_size(A.size(0));
  for (i = 0; i < n_tmp; i++) {
    work[i] = 0.0;
  }
  U.set_size(A.size(0), A.size(0));
  ns = A.size(0) * A.size(0);
  for (i = 0; i < ns; i++) {
    U[i] = 0.0;
  }
  V.set_size(A.size(1), A.size(1));
  ns = A.size(1) * A.size(1);
  for (i = 0; i < ns; i++) {
    V[i] = 0.0;
  }
  doscale = false;
  cscale = 0.0;
  anrm = xzlangeM(A);
  if ((A.size(0) == 0) || (A.size(1) == 0)) {
    for (int ii{0}; ii < n_tmp; ii++) {
      U[ii + U.size(0) * ii] = 1.0;
    }
    for (int ii{0}; ii < p_tmp; ii++) {
      V[ii + V.size(0) * ii] = 1.0;
    }
  } else {
    __m128d r;
    double snorm;
    int ii;
    int m;
    int nct;
    int nctp1;
    int nmq;
    int nrt;
    int qp1;
    int qq;
    int vectorUB;
    cscale = anrm;
    if ((anrm > 0.0) && (anrm < 6.7178761075670888E-139)) {
      doscale = true;
      cscale = 6.7178761075670888E-139;
      xzlascl(anrm, cscale, A.size(0), A.size(1), A, A.size(0));
    } else if (anrm > 1.4885657073574029E+138) {
      doscale = true;
      cscale = 1.4885657073574029E+138;
      xzlascl(anrm, cscale, A.size(0), A.size(1), A, A.size(0));
    }
    if (A.size(1) >= 2) {
      qjj = A.size(1) - 2;
    } else {
      qjj = 0;
    }
    nrt = A.size(0);
    if (qjj <= nrt) {
      nrt = qjj;
    }
    if (A.size(0) >= 1) {
      qjj = A.size(0) - 1;
    } else {
      qjj = 0;
    }
    nct = A.size(1);
    if (qjj <= nct) {
      nct = qjj;
    }
    nctp1 = nct + 1;
    if (nct >= nrt) {
      i = nct;
    } else {
      i = nrt;
    }
    for (int q{0}; q < i; q++) {
      boolean_T apply_transform;
      qp1 = q + 2;
      qq = (q + n_tmp * q) + 1;
      nmq = (n_tmp - q) - 1;
      apply_transform = false;
      if (q + 1 <= nct) {
        nrm = blas::xnrm2(nmq + 1, A, qq);
        if (nrm > 0.0) {
          apply_transform = true;
          if (A[qq - 1] < 0.0) {
            nrm = -nrm;
          }
          s[q] = nrm;
          if (std::abs(nrm) >= 1.0020841800044864E-292) {
            nrm = 1.0 / nrm;
            ns = qq + nmq;
            qjj = ((((ns - qq) + 1) / 2) << 1) + qq;
            vectorUB = qjj - 2;
            for (int k{qq}; k <= vectorUB; k += 2) {
              r = _mm_loadu_pd(&A[k - 1]);
              _mm_storeu_pd(&A[k - 1], _mm_mul_pd(_mm_set1_pd(nrm), r));
            }
            for (int k{qjj}; k <= ns; k++) {
              A[k - 1] = nrm * A[k - 1];
            }
          } else {
            ns = qq + nmq;
            qjj = ((((ns - qq) + 1) / 2) << 1) + qq;
            vectorUB = qjj - 2;
            for (int k{qq}; k <= vectorUB; k += 2) {
              r = _mm_loadu_pd(&A[k - 1]);
              _mm_storeu_pd(&A[k - 1], _mm_div_pd(r, _mm_set1_pd(s[q])));
            }
            for (int k{qjj}; k <= ns; k++) {
              A[k - 1] = A[k - 1] / s[q];
            }
          }
          A[qq - 1] = A[qq - 1] + 1.0;
          s[q] = -s[q];
        } else {
          s[q] = 0.0;
        }
      }
      for (vectorUB = qp1; vectorUB <= p_tmp; vectorUB++) {
        qjj = q + n_tmp * (vectorUB - 1);
        if (apply_transform) {
          nrm = 0.0;
          if (nmq + 1 >= 1) {
            for (int k{0}; k <= nmq; k++) {
              nrm += A[(qq + k) - 1] * A[qjj + k];
            }
          }
          nrm = -(nrm / A[q + A.size(0) * q]);
          blas::xaxpy(nmq + 1, nrm, qq, A, qjj + 1);
        }
        e[vectorUB - 1] = A[qjj];
      }
      if (q + 1 <= nct) {
        for (ii = q + 1; ii <= n_tmp; ii++) {
          U[(ii + U.size(0) * q) - 1] = A[(ii + A.size(0) * q) - 1];
        }
      }
      if (q + 1 <= nrt) {
        qq = p_tmp - q;
        nrm = blas::xnrm2(qq - 1, e, q + 2);
        if (nrm == 0.0) {
          e[q] = 0.0;
        } else {
          if (e[q + 1] < 0.0) {
            e[q] = -nrm;
          } else {
            e[q] = nrm;
          }
          nrm = e[q];
          if (std::abs(e[q]) >= 1.0020841800044864E-292) {
            nrm = 1.0 / e[q];
            ns = q + qq;
            qjj = (((((ns - q) - 1) / 2) << 1) + q) + 2;
            vectorUB = qjj - 2;
            for (int k{qp1}; k <= vectorUB; k += 2) {
              r = _mm_loadu_pd(&e[k - 1]);
              _mm_storeu_pd(&e[k - 1], _mm_mul_pd(_mm_set1_pd(nrm), r));
            }
            for (int k{qjj}; k <= ns; k++) {
              e[k - 1] = nrm * e[k - 1];
            }
          } else {
            ns = q + qq;
            qjj = (((((ns - q) - 1) / 2) << 1) + q) + 2;
            vectorUB = qjj - 2;
            for (int k{qp1}; k <= vectorUB; k += 2) {
              r = _mm_loadu_pd(&e[k - 1]);
              _mm_storeu_pd(&e[k - 1], _mm_div_pd(r, _mm_set1_pd(nrm)));
            }
            for (int k{qjj}; k <= ns; k++) {
              e[k - 1] = e[k - 1] / nrm;
            }
          }
          e[q + 1] = e[q + 1] + 1.0;
          e[q] = -e[q];
          if (q + 2 <= n_tmp) {
            for (ii = qp1; ii <= n_tmp; ii++) {
              work[ii - 1] = 0.0;
            }
            for (vectorUB = qp1; vectorUB <= p_tmp; vectorUB++) {
              blas::xaxpy(nmq, e[vectorUB - 1], A,
                          (q + n_tmp * (vectorUB - 1)) + 2, work, q + 2);
            }
            for (vectorUB = qp1; vectorUB <= p_tmp; vectorUB++) {
              blas::xaxpy(nmq, -e[vectorUB - 1] / e[q + 1], work, q + 2, A,
                          (q + n_tmp * (vectorUB - 1)) + 2);
            }
          }
        }
        for (ii = qp1; ii <= p_tmp; ii++) {
          V[(ii + V.size(0) * q) - 1] = e[ii - 1];
        }
      }
    }
    if (A.size(1) <= A.size(0) + 1) {
      m = A.size(1) - 1;
    } else {
      m = A.size(0);
    }
    if (nct < A.size(1)) {
      s[nct] = A[nct + A.size(0) * nct];
    }
    if (A.size(0) < m + 1) {
      s[m] = 0.0;
    }
    if (nrt + 1 < m + 1) {
      e[nrt] = A[nrt + A.size(0) * m];
    }
    e[m] = 0.0;
    if (nct + 1 <= A.size(0)) {
      for (vectorUB = nctp1; vectorUB <= n_tmp; vectorUB++) {
        for (ii = 0; ii < n_tmp; ii++) {
          U[ii + U.size(0) * (vectorUB - 1)] = 0.0;
        }
        U[(vectorUB + U.size(0) * (vectorUB - 1)) - 1] = 1.0;
      }
    }
    for (int q{nct}; q >= 1; q--) {
      qp1 = q + 1;
      ns = n_tmp - q;
      qq = (q + n_tmp * (q - 1)) - 1;
      if (s[q - 1] != 0.0) {
        for (vectorUB = qp1; vectorUB <= n_tmp; vectorUB++) {
          qjj = q + n_tmp * (vectorUB - 1);
          nrm = 0.0;
          if (ns + 1 >= 1) {
            for (int k{0}; k <= ns; k++) {
              nrm += U[qq + k] * U[(qjj + k) - 1];
            }
          }
          nrm = -(nrm / U[qq]);
          blas::xaxpy(ns + 1, nrm, qq + 1, U, qjj);
        }
        qjj = (((ns + 1) / 2) << 1) + q;
        vectorUB = qjj - 2;
        for (ii = q; ii <= vectorUB; ii += 2) {
          r = _mm_loadu_pd(&U[(ii + U.size(0) * (q - 1)) - 1]);
          _mm_storeu_pd(&U[(ii + U.size(0) * (q - 1)) - 1],
                        _mm_mul_pd(r, _mm_set1_pd(-1.0)));
        }
        for (ii = qjj; ii <= n_tmp; ii++) {
          U[(ii + U.size(0) * (q - 1)) - 1] =
              -U[(ii + U.size(0) * (q - 1)) - 1];
        }
        U[qq] = U[qq] + 1.0;
        for (ii = 0; ii <= q - 2; ii++) {
          U[ii + U.size(0) * (q - 1)] = 0.0;
        }
      } else {
        for (ii = 0; ii < n_tmp; ii++) {
          U[ii + U.size(0) * (q - 1)] = 0.0;
        }
        U[qq] = 1.0;
      }
    }
    for (int q{p_tmp}; q >= 1; q--) {
      if ((q <= nrt) && (e[q - 1] != 0.0)) {
        qp1 = q + 1;
        qq = p_tmp - q;
        ns = q + p_tmp * (q - 1);
        for (vectorUB = qp1; vectorUB <= p_tmp; vectorUB++) {
          qjj = q + p_tmp * (vectorUB - 1);
          nrm = 0.0;
          if (qq >= 1) {
            for (int k{0}; k < qq; k++) {
              nrm += V[ns + k] * V[qjj + k];
            }
          }
          nrm = -(nrm / V[ns]);
          blas::xaxpy(qq, nrm, ns + 1, V, qjj + 1);
        }
      }
      for (ii = 0; ii < p_tmp; ii++) {
        V[ii + V.size(0) * (q - 1)] = 0.0;
      }
      V[(q + V.size(0) * (q - 1)) - 1] = 1.0;
    }
    nrt = m;
    nct = 0;
    snorm = 0.0;
    for (int q{0}; q <= m; q++) {
      if (s[q] != 0.0) {
        nrm = std::abs(s[q]);
        b_r = s[q] / nrm;
        s[q] = nrm;
        if (q + 1 < m + 1) {
          e[q] = e[q] / b_r;
        }
        if (q + 1 <= n_tmp) {
          ns = n_tmp * q;
          i = ns + n_tmp;
          qjj = ((((i - ns) / 2) << 1) + ns) + 1;
          vectorUB = qjj - 2;
          for (int k{ns + 1}; k <= vectorUB; k += 2) {
            r = _mm_loadu_pd(&U[k - 1]);
            _mm_storeu_pd(&U[k - 1], _mm_mul_pd(_mm_set1_pd(b_r), r));
          }
          for (int k{qjj}; k <= i; k++) {
            U[k - 1] = b_r * U[k - 1];
          }
        }
      }
      if ((q + 1 < m + 1) && (e[q] != 0.0)) {
        nrm = std::abs(e[q]);
        b_r = nrm / e[q];
        e[q] = nrm;
        s[q + 1] = s[q + 1] * b_r;
        ns = p_tmp * (q + 1);
        i = ns + p_tmp;
        qjj = ((((i - ns) / 2) << 1) + ns) + 1;
        vectorUB = qjj - 2;
        for (int k{ns + 1}; k <= vectorUB; k += 2) {
          r = _mm_loadu_pd(&V[k - 1]);
          _mm_storeu_pd(&V[k - 1], _mm_mul_pd(_mm_set1_pd(b_r), r));
        }
        for (int k{qjj}; k <= i; k++) {
          V[k - 1] = b_r * V[k - 1];
        }
      }
      snorm = std::fmax(snorm, std::fmax(std::abs(s[q]), std::abs(e[q])));
    }
    while ((m + 1 > 0) && (nct < 75)) {
      boolean_T exitg1;
      ii = m;
      exitg1 = false;
      while (!(exitg1 || (ii == 0))) {
        nrm = std::abs(e[ii - 1]);
        if ((nrm <= 2.2204460492503131E-16 *
                        (std::abs(s[ii - 1]) + std::abs(s[ii]))) ||
            (nrm <= 1.0020841800044864E-292) ||
            ((nct > 20) && (nrm <= 2.2204460492503131E-16 * snorm))) {
          e[ii - 1] = 0.0;
          exitg1 = true;
        } else {
          ii--;
        }
      }
      if (ii == m) {
        ns = 4;
      } else {
        qjj = m + 1;
        ns = m + 1;
        exitg1 = false;
        while ((!exitg1) && (ns >= ii)) {
          qjj = ns;
          if (ns == ii) {
            exitg1 = true;
          } else {
            nrm = 0.0;
            if (ns < m + 1) {
              nrm = std::abs(e[ns - 1]);
            }
            if (ns > ii + 1) {
              nrm += std::abs(e[ns - 2]);
            }
            b_r = std::abs(s[ns - 1]);
            if ((b_r <= 2.2204460492503131E-16 * nrm) ||
                (b_r <= 1.0020841800044864E-292)) {
              s[ns - 1] = 0.0;
              exitg1 = true;
            } else {
              ns--;
            }
          }
        }
        if (qjj == ii) {
          ns = 3;
        } else if (qjj == m + 1) {
          ns = 1;
        } else {
          ns = 2;
          ii = qjj;
        }
      }
      switch (ns) {
      case 1: {
        b_r = e[m - 1];
        e[m - 1] = 0.0;
        for (int k{m}; k >= ii + 1; k--) {
          double sqds;
          sqds = blas::xrotg(&s[k - 1], b_r, sm);
          if (k > ii + 1) {
            double b;
            b = e[k - 2];
            b_r = -sm * b;
            e[k - 2] = b * sqds;
          }
          if (p_tmp >= 1) {
            qq = p_tmp * (k - 1);
            nmq = p_tmp * m;
            for (nctp1 = 0; nctp1 < p_tmp; nctp1++) {
              double scale;
              double temp_tmp;
              ns = nmq + nctp1;
              scale = V[ns];
              qjj = qq + nctp1;
              temp_tmp = V[qjj];
              V[ns] = sqds * scale - sm * temp_tmp;
              V[qjj] = sqds * temp_tmp + sm * scale;
            }
          }
        }
      } break;
      case 2: {
        b_r = e[ii - 1];
        e[ii - 1] = 0.0;
        for (int k{ii + 1}; k <= m + 1; k++) {
          double b;
          double sqds;
          sqds = blas::xrotg(&s[k - 1], b_r, sm);
          b = e[k - 1];
          b_r = -sm * b;
          e[k - 1] = b * sqds;
          if (n_tmp >= 1) {
            qq = n_tmp * (k - 1);
            nmq = n_tmp * (ii - 1);
            for (nctp1 = 0; nctp1 < n_tmp; nctp1++) {
              double scale;
              double temp_tmp;
              ns = nmq + nctp1;
              scale = U[ns];
              qjj = qq + nctp1;
              temp_tmp = U[qjj];
              U[ns] = sqds * scale - sm * temp_tmp;
              U[qjj] = sqds * temp_tmp + sm * scale;
            }
          }
        }
      } break;
      case 3: {
        double b;
        double scale;
        double sqds;
        nrm = s[m - 1];
        b_r = e[m - 1];
        scale = std::fmax(
            std::fmax(std::fmax(std::fmax(std::abs(s[m]), std::abs(nrm)),
                                std::abs(b_r)),
                      std::abs(s[ii])),
            std::abs(e[ii]));
        sm = s[m] / scale;
        nrm /= scale;
        b_r /= scale;
        sqds = s[ii] / scale;
        b = ((nrm + sm) * (nrm - sm) + b_r * b_r) / 2.0;
        nrm = sm * b_r;
        nrm *= nrm;
        if ((b != 0.0) || (nrm != 0.0)) {
          b_r = std::sqrt(b * b + nrm);
          if (b < 0.0) {
            b_r = -b_r;
          }
          b_r = nrm / (b + b_r);
        } else {
          b_r = 0.0;
        }
        b_r += (sqds + sm) * (sqds - sm);
        nrm = sqds * (e[ii] / scale);
        for (int k{ii + 1}; k <= m; k++) {
          double temp_tmp;
          sqds = blas::xrotg(&b_r, nrm, sm);
          if (k > ii + 1) {
            e[k - 2] = b_r;
          }
          nrm = e[k - 1];
          b = s[k - 1];
          e[k - 1] = sqds * nrm - sm * b;
          b_r = sm * s[k];
          s[k] = s[k] * sqds;
          if (p_tmp >= 1) {
            qq = p_tmp * (k - 1);
            nmq = p_tmp * k;
            for (nctp1 = 0; nctp1 < p_tmp; nctp1++) {
              ns = nmq + nctp1;
              scale = V[ns];
              qjj = qq + nctp1;
              temp_tmp = V[qjj];
              V[ns] = sqds * scale - sm * temp_tmp;
              V[qjj] = sqds * temp_tmp + sm * scale;
            }
          }
          s[k - 1] = sqds * b + sm * nrm;
          sqds = blas::xrotg(&s[k - 1], b_r, sm);
          b = e[k - 1];
          b_r = sqds * b + sm * s[k];
          s[k] = -sm * b + sqds * s[k];
          nrm = sm * e[k];
          e[k] = e[k] * sqds;
          if ((k < n_tmp) && (n_tmp >= 1)) {
            qq = n_tmp * (k - 1);
            nmq = n_tmp * k;
            for (nctp1 = 0; nctp1 < n_tmp; nctp1++) {
              ns = nmq + nctp1;
              scale = U[ns];
              qjj = qq + nctp1;
              temp_tmp = U[qjj];
              U[ns] = sqds * scale - sm * temp_tmp;
              U[qjj] = sqds * temp_tmp + sm * scale;
            }
          }
        }
        e[m - 1] = b_r;
        nct++;
      } break;
      default:
        if (s[ii] < 0.0) {
          s[ii] = -s[ii];
          ns = p_tmp * ii;
          i = ns + p_tmp;
          qjj = ((((i - ns) / 2) << 1) + ns) + 1;
          vectorUB = qjj - 2;
          for (int k{ns + 1}; k <= vectorUB; k += 2) {
            r = _mm_loadu_pd(&V[k - 1]);
            _mm_storeu_pd(&V[k - 1], _mm_mul_pd(r, _mm_set1_pd(-1.0)));
          }
          for (int k{qjj}; k <= i; k++) {
            V[k - 1] = -V[k - 1];
          }
        }
        qp1 = ii + 1;
        while ((ii + 1 < nrt + 1) && (s[ii] < s[qp1])) {
          nrm = s[ii];
          s[ii] = s[qp1];
          s[qp1] = nrm;
          if (ii + 1 < p_tmp) {
            qq = p_tmp * ii;
            nmq = p_tmp * (ii + 1);
            for (int k{0}; k < p_tmp; k++) {
              ns = qq + k;
              nrm = V[ns];
              i = nmq + k;
              V[ns] = V[i];
              V[i] = nrm;
            }
          }
          if (ii + 1 < n_tmp) {
            qq = n_tmp * ii;
            nmq = n_tmp * (ii + 1);
            for (int k{0}; k < n_tmp; k++) {
              ns = qq + k;
              nrm = U[ns];
              i = nmq + k;
              U[ns] = U[i];
              U[i] = nrm;
            }
          }
          ii = qp1;
          qp1++;
        }
        nct = 0;
        m--;
        break;
      }
    }
  }
  S.set_size(minnp);
  for (int k{0}; k < minnp; k++) {
    S[k] = s[k];
  }
  if (doscale) {
    xzlascl(cscale, anrm, minnp, S);
  }
}

} // namespace reflapack
} // namespace internal
} // namespace coder

//
// File trailer for xzsvdc.cpp
//
// [EOF]
//
