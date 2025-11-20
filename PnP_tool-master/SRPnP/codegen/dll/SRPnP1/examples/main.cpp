//
// File: main.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2025-08-13 15:26:07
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
#include "SRPnP1.h"
#include "SRPnP1_terminate.h"
#include "rt_nonfinite.h"

// Function Declarations
static void argInit_2x4_real_T(double result[8]);

static void argInit_3x4_real_T(double result[12]);

static double argInit_real_T();

// Function Definitions
//
// Arguments    : double result[8]
// Return Type  : void
//
static void argInit_2x4_real_T(double result[8])
{
  // Loop over the array to initialize each element.
  for (int i{0}; i < 8; i++) {
    // Set the value of the array element.
    // Change this value to the value that the application requires.
    result[i] = argInit_real_T();
  }
}

//
// Arguments    : double result[12]
// Return Type  : void
//
static void argInit_3x4_real_T(double result[12])
{
  // Loop over the array to initialize each element.
  for (int i{0}; i < 12; i++) {
    // Set the value of the array element.
    // Change this value to the value that the application requires.
    result[i] = argInit_real_T();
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
  main_SRPnP1();
  // Terminate the application.
  // You do not need to do this more than one time.
  SRPnP1_terminate();
  return 0;
}

//
// Arguments    : void
// Return Type  : void
//
void main_SRPnP1()
{
  double dv[12];
  double R[9];
  double dv1[8];
  double t[3];
  // Initialize function 'SRPnP1' input arguments.
  // Initialize function input argument 'XX'.
  // Initialize function input argument 'xx'.
  // Call the entry-point 'SRPnP1'.
  argInit_3x4_real_T(dv);
  argInit_2x4_real_T(dv1);
  SRPnP1(dv, dv1, R, t);
}

//
// File trailer for main.cpp
//
// [EOF]
//
