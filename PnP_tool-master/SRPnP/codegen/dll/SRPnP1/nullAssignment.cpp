//
// File: nullAssignment.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2025-08-13 15:26:07
//

// Include Files
#include "nullAssignment.h"
#include "rt_nonfinite.h"

// Function Definitions
//
// Arguments    : double x_data[]
//                int &x_size
//                const boolean_T idx_data[]
//                int idx_size
// Return Type  : void
//
namespace coder {
namespace internal {
void b_nullAssignment(double x_data[], int &x_size, const boolean_T idx_data[],
                      int idx_size)
{
  int k0;
  int nxout;
  nxout = 0;
  for (int k{0}; k < idx_size; k++) {
    nxout += idx_data[k];
  }
  nxout = x_size - nxout;
  k0 = -1;
  for (int k{0}; k < x_size; k++) {
    if ((k + 1 > idx_size) || (!idx_data[k])) {
      k0++;
      x_data[k0] = x_data[k];
    }
  }
  if (nxout < 1) {
    x_size = 0;
  } else {
    x_size = nxout;
  }
}

//
// Arguments    : creal_T x_data[]
//                int &x_size
//                const boolean_T idx_data[]
//                int idx_size
// Return Type  : void
//
void nullAssignment(creal_T x_data[], int &x_size, const boolean_T idx_data[],
                    int idx_size)
{
  int k0;
  int nxout;
  nxout = 0;
  for (int k{0}; k < idx_size; k++) {
    nxout += idx_data[k];
  }
  nxout = x_size - nxout;
  k0 = -1;
  for (int k{0}; k < x_size; k++) {
    if ((k + 1 > idx_size) || (!idx_data[k])) {
      k0++;
      x_data[k0] = x_data[k];
    }
  }
  if (nxout < 1) {
    x_size = 0;
  } else {
    x_size = nxout;
  }
}

} // namespace internal
} // namespace coder

//
// File trailer for nullAssignment.cpp
//
// [EOF]
//
