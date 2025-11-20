//
// File: polyval.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2025-08-13 15:26:07
//

// Include Files
#include "polyval.h"
#include "rt_nonfinite.h"
#include <algorithm>

// Function Definitions
//
// Arguments    : double in1_data[]
//                int &in1_size
//                const double in2_data[]
//                const int &in2_size
//                const double in3[7]
//                int in4
// Return Type  : void
//
void binary_expand_op(double in1_data[], int &in1_size, const double in2_data[],
                      const int &in2_size, const double in3[7], int in4)
{
  double b_in2_data[7];
  double b_in3;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  b_in3 = in3[in4 + 1];
  if (in1_size == 1) {
    loop_ub = in2_size;
  } else {
    loop_ub = in1_size;
  }
  stride_0_0 = (in2_size != 1);
  stride_1_0 = (in1_size != 1);
  for (int i{0}; i < loop_ub; i++) {
    b_in2_data[i] = in2_data[i * stride_0_0] * in1_data[i * stride_1_0] + b_in3;
  }
  in1_size = loop_ub;
  if (loop_ub - 1 >= 0) {
    std::copy(&b_in2_data[0], &b_in2_data[loop_ub], &in1_data[0]);
  }
}

//
// File trailer for polyval.cpp
//
// [EOF]
//
