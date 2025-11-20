//
// File: main.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-15 16:57:54
//

/*************************************************************************/
/* This automatically generated example C++ main file shows how to call  */
/* entry-point functions that MATLAB Coder generated. You must customize */
/* this file for your application. Do not modify this file directly.     */
/* Instead, make a copy of this file, modify it, and integrate it into   */
/* your development environment.                                         */
/*                                                                       */
/* This file initializes entry-point function arguments to a default     */
/* size and value before calling the entry-point functions. It does      */
/* not store or use any values returned from the entry-point functions.  */
/* If necessary, it does pre-allocate memory for returned values.        */
/* You can use this file as a starting point for a main function that    */
/* you can deploy in your application.                                   */
/*                                                                       */
/* After you copy the file, and before you deploy it, you must make the  */
/* following changes:                                                    */
/* * For variable-size function arguments, change the example sizes to   */
/* the sizes that your application requires.                             */
/* * Change the example values of function arguments to the values that  */
/* your application requires.                                            */
/* * If the entry-point functions return values, store these values or   */
/* otherwise use them as required by your application.                   */
/*                                                                       */
/*************************************************************************/

// Include Files
#include "main.h"
#include "Hessian2D.h"
#include "Hessian2D_terminate.h"
#include "rt_nonfinite.h"

// Function Declarations
static void argInit_1x2_real_T(double result[2]);

static double argInit_real_T();

// Function Definitions
//
// Arguments    : double result[2]
// Return Type  : void
//
static void argInit_1x2_real_T(double result[2])
{
  // Loop over the array to initialize each element.
  for (int idx1{0}; idx1 < 2; idx1++) {
    // Set the value of the array element.
    // Change this value to the value that the application requires.
    result[idx1] = argInit_real_T();
  }
}

//
// Arguments    : void
// Return Type  : double
//
static double argInit_real_T()
{
  return 0.0;
}

//
// Arguments    : int argc
//                char **argv
// Return Type  : int
//
int main(int, char **)
{
  // The initialize function is being called automatically from your entry-point
  // function. So, a call to initialize is not included here. Invoke the
  // entry-point functions.
  // You can call entry-point functions multiple times.
  main_Hessian2D();
  // Terminate the application.
  // You do not need to do this more than one time.
  Hessian2D_terminate();
  return 0;
}

//
// Arguments    : void
// Return Type  : void
//
void main_Hessian2D()
{
  double Dx_data[2];
  double Dxx_data[2];
  double Dxy_data[2];
  double Dy_data[2];
  double Dyy_data[2];
  double dv[2];
  int Dx_size[2];
  int Dxx_size[2];
  int Dxy_size[2];
  int Dy_size[2];
  int Dyy_size[2];
  // Initialize function 'Hessian2D' input arguments.
  // Initialize function input argument 'I'.
  // Call the entry-point 'Hessian2D'.
  argInit_1x2_real_T(dv);
  Hessian2D(dv, argInit_real_T(), Dx_data, Dx_size, Dy_data, Dy_size, Dxx_data,
            Dxx_size, Dxy_data, Dxy_size, Dyy_data, Dyy_size);
}

//
// File trailer for main.cpp
//
// [EOF]
//
