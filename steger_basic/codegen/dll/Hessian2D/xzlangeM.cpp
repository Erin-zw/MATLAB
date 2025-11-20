//
// File: xzlangeM.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-16 09:43:01
//

// Include Files
#include "xzlangeM.h"
#include "rt_nonfinite.h"
#include "coder_array.h"
#include <cmath>

// Function Definitions
//
// Arguments    : const array<double, 2U> &x
// Return Type  : double
//
namespace coder {
namespace internal {
namespace reflapack {
double xzlangeM(const array<double, 2U> &x)
{
  double y;
  boolean_T b;
  boolean_T b1;
  y = 0.0;
  b = (x.size(0) == 0);
  b1 = (x.size(1) == 0);
  if ((!b) && (!b1)) {
    int k;
    boolean_T exitg1;
    k = 0;
    exitg1 = false;
    while ((!exitg1) && (k <= x.size(0) * x.size(1) - 1)) {
      double absxk;
      absxk = std::abs(x[k]);
      if (std::isnan(absxk)) {
        y = rtNaN;
        exitg1 = true;
      } else {
        if (absxk > y) {
          y = absxk;
        }
        k++;
      }
    }
  }
  return y;
}

} // namespace reflapack
} // namespace internal
} // namespace coder

//
// File trailer for xzlangeM.cpp
//
// [EOF]
//
