//
// File: abs.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-16 15:04:41
//

// Include Files
#include "abs.h"
#include "coder_array.h"
#include <cmath>

// Function Definitions
//
// Arguments    : const array<double, 2U> &x
//                array<double, 2U> &y
// Return Type  : void
//
namespace coder {
void b_abs(const array<double, 2U> &x, array<double, 2U> &y)
{
  int nx;
  nx = x.size(0) * x.size(1);
  y.set_size(static_cast<int>(static_cast<short>(x.size(0))),
             static_cast<int>(static_cast<short>(x.size(1))));
  for (int k{0}; k < nx; k++) {
    y[k] = std::abs(x[k]);
  }
}

} // namespace coder

//
// File trailer for abs.cpp
//
// [EOF]
//
