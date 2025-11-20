//
// File: roots.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2025-08-13 15:26:07
//

// Include Files
#include "roots.h"
#include "rt_nonfinite.h"
#include "xgeev.h"
#include <cmath>
#include <cstring>

// Function Definitions
//
// Arguments    : const double c[5]
//                creal_T r_data[]
// Return Type  : int
//
namespace coder {
int b_roots(const double c[5], creal_T r_data[])
{
  creal_T eiga_data[7];
  double a_data[16];
  int a_size[2];
  int j;
  int k1;
  int k2;
  int nTrailingZeros;
  int r_size;
  std::memset(&r_data[0], 0, 4U * sizeof(creal_T));
  k1 = 1;
  while ((k1 <= 5) && (!(c[k1 - 1] != 0.0))) {
    k1++;
  }
  k2 = 5;
  while ((k2 >= k1) && (!(c[k2 - 1] != 0.0))) {
    k2--;
  }
  nTrailingZeros = 4 - k2;
  if (k1 < k2) {
    double ctmp[5];
    int companDim;
    boolean_T exitg1;
    companDim = k2 - k1;
    exitg1 = false;
    while ((!exitg1) && (companDim > 0)) {
      boolean_T exitg2;
      j = 0;
      exitg2 = false;
      while ((!exitg2) && (j + 1 <= companDim)) {
        ctmp[j] = c[k1 + j] / c[k1 - 1];
        if (std::isinf(std::abs(ctmp[j]))) {
          exitg2 = true;
        } else {
          j++;
        }
      }
      if (j + 1 > companDim) {
        exitg1 = true;
      } else {
        k1++;
        companDim--;
      }
    }
    if (companDim < 1) {
      r_size = 5 - k2;
    } else {
      a_size[0] = companDim;
      a_size[1] = companDim;
      k1 = companDim * companDim;
      std::memset(&a_data[0], 0,
                  static_cast<unsigned int>(k1) * sizeof(double));
      for (k1 = 0; k1 <= companDim - 2; k1++) {
        j = companDim * k1;
        a_data[j] = -ctmp[k1];
        a_data[(k1 + j) + 1] = 1.0;
      }
      a_data[companDim * (companDim - 1)] = -ctmp[companDim - 1];
      if (nTrailingZeros >= 0) {
        std::memset(&r_data[0], 0,
                    static_cast<unsigned int>(nTrailingZeros + 1) *
                        sizeof(creal_T));
      }
      if (companDim == 1) {
        for (k1 = 0; k1 < companDim; k1++) {
          eiga_data[k1].re = a_data[k1];
          eiga_data[k1].im = 0.0;
        }
      } else {
        internal::lapack::xgeev(a_data, a_size, eiga_data, j);
      }
      for (k1 = 0; k1 < companDim; k1++) {
        r_data[(k1 - k2) + 5] = eiga_data[k1];
      }
      r_size = (companDim - k2) + 5;
    }
  } else {
    r_size = 5 - k2;
  }
  return r_size;
}

//
// Arguments    : const double c[8]
//                creal_T r_data[]
// Return Type  : int
//
int roots(const double c[8], creal_T r_data[])
{
  creal_T eiga_data[7];
  double a_data[49];
  int a_size[2];
  int j;
  int k1;
  int k2;
  int nTrailingZeros;
  int r_size;
  std::memset(&r_data[0], 0, 7U * sizeof(creal_T));
  k1 = 1;
  while ((k1 <= 8) && (!(c[k1 - 1] != 0.0))) {
    k1++;
  }
  k2 = 8;
  while ((k2 >= k1) && (!(c[k2 - 1] != 0.0))) {
    k2--;
  }
  nTrailingZeros = 7 - k2;
  if (k1 < k2) {
    double ctmp[8];
    int companDim;
    boolean_T exitg1;
    companDim = k2 - k1;
    exitg1 = false;
    while ((!exitg1) && (companDim > 0)) {
      boolean_T exitg2;
      j = 0;
      exitg2 = false;
      while ((!exitg2) && (j + 1 <= companDim)) {
        ctmp[j] = c[k1 + j] / c[k1 - 1];
        if (std::isinf(std::abs(ctmp[j]))) {
          exitg2 = true;
        } else {
          j++;
        }
      }
      if (j + 1 > companDim) {
        exitg1 = true;
      } else {
        k1++;
        companDim--;
      }
    }
    if (companDim < 1) {
      r_size = 8 - k2;
    } else {
      a_size[0] = companDim;
      a_size[1] = companDim;
      k1 = companDim * companDim;
      std::memset(&a_data[0], 0,
                  static_cast<unsigned int>(k1) * sizeof(double));
      for (k1 = 0; k1 <= companDim - 2; k1++) {
        j = companDim * k1;
        a_data[j] = -ctmp[k1];
        a_data[(k1 + j) + 1] = 1.0;
      }
      a_data[companDim * (companDim - 1)] = -ctmp[companDim - 1];
      if (nTrailingZeros >= 0) {
        std::memset(&r_data[0], 0,
                    static_cast<unsigned int>(nTrailingZeros + 1) *
                        sizeof(creal_T));
      }
      if (companDim == 1) {
        for (k1 = 0; k1 < companDim; k1++) {
          eiga_data[k1].re = a_data[k1];
          eiga_data[k1].im = 0.0;
        }
      } else {
        internal::lapack::xgeev(a_data, a_size, eiga_data, j);
      }
      for (k1 = 0; k1 < companDim; k1++) {
        r_data[(k1 - k2) + 8] = eiga_data[k1];
      }
      r_size = (companDim - k2) + 8;
    }
  } else {
    r_size = 8 - k2;
  }
  return r_size;
}

} // namespace coder

//
// File trailer for roots.cpp
//
// [EOF]
//
