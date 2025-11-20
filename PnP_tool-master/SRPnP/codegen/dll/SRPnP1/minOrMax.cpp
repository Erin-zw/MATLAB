//
// File: minOrMax.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2025-08-13 15:26:07
//

// Include Files
#include "minOrMax.h"
#include "rt_nonfinite.h"
#include <cmath>

// Function Definitions
//
// Arguments    : const double x_data[]
//                int x_size
// Return Type  : double
//
namespace coder {
namespace internal {
double maximum(const double x_data[], int x_size)
{
  double ex;
  if (x_size <= 2) {
    if (x_size == 1) {
      ex = x_data[0];
    } else {
      ex = x_data[x_size - 1];
      if ((!(x_data[0] < ex)) && ((!std::isnan(x_data[0])) || std::isnan(ex))) {
        ex = x_data[0];
      }
    }
  } else {
    int idx;
    int k;
    if (!std::isnan(x_data[0])) {
      idx = 1;
    } else {
      boolean_T exitg1;
      idx = 0;
      k = 2;
      exitg1 = false;
      while ((!exitg1) && (k <= x_size)) {
        if (!std::isnan(x_data[k - 1])) {
          idx = k;
          exitg1 = true;
        } else {
          k++;
        }
      }
    }
    if (idx == 0) {
      ex = x_data[0];
    } else {
      ex = x_data[idx - 1];
      idx++;
      for (k = idx; k <= x_size; k++) {
        double d;
        d = x_data[k - 1];
        if (ex < d) {
          ex = d;
        }
      }
    }
  }
  return ex;
}

//
// Arguments    : const double x_data[]
//                const int x_size[2]
//                int &idx
// Return Type  : double
//
double minimum(const double x_data[], const int x_size[2], int &idx)
{
  double ex;
  int last_tmp;
  last_tmp = x_size[1];
  if (static_cast<unsigned char>(x_size[1] - 1) + 1 <= 2) {
    if (static_cast<unsigned char>(x_size[1] - 1) + 1 == 1) {
      ex = x_data[0];
      idx = 1;
    } else {
      ex = x_data[x_size[1] - 1];
      if ((x_data[0] > ex) || (std::isnan(x_data[0]) && (!std::isnan(ex)))) {
        idx = x_size[1];
      } else {
        ex = x_data[0];
        idx = 1;
      }
    }
  } else {
    int k;
    if (!std::isnan(x_data[0])) {
      idx = 1;
    } else {
      boolean_T exitg1;
      idx = 0;
      k = 2;
      exitg1 = false;
      while ((!exitg1) && (k <= last_tmp)) {
        if (!std::isnan(x_data[k - 1])) {
          idx = k;
          exitg1 = true;
        } else {
          k++;
        }
      }
    }
    if (idx == 0) {
      ex = x_data[0];
      idx = 1;
    } else {
      int i;
      ex = x_data[idx - 1];
      i = idx + 1;
      for (k = i; k <= last_tmp; k++) {
        double d;
        d = x_data[k - 1];
        if (ex > d) {
          ex = d;
          idx = k;
        }
      }
    }
  }
  return ex;
}

} // namespace internal
} // namespace coder

//
// File trailer for minOrMax.cpp
//
// [EOF]
//
