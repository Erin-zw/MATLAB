//
// MATLAB Compiler: 24.1 (R2024a)
// Date: Tue Oct 15 16:06:43 2024
// Arguments:
// "-B""macro_default""-W""cpplib:Hessian2D""-T""link:lib""Hessian2D.m""-C"
//

#ifndef Hessian2D_h
#define Hessian2D_h 1

#if defined(__cplusplus) && !defined(mclmcrrt_h) && defined(__linux__)
#  pragma implementation "mclmcrrt.h"
#endif
#include "mclmcrrt.h"
#include "mclcppclass.h"
#ifdef __cplusplus
extern "C" { // sbcheck:ok:extern_c
#endif

/* This symbol is defined in shared libraries. Define it here
 * (to nothing) in case this isn't a shared library. 
 */
#ifndef LIB_Hessian2D_C_API 
#define LIB_Hessian2D_C_API /* No special import/export declaration */
#endif

/* GENERAL LIBRARY FUNCTIONS -- START */

extern LIB_Hessian2D_C_API 
bool MW_CALL_CONV Hessian2DInitializeWithHandlers(
       mclOutputHandlerFcn error_handler, 
       mclOutputHandlerFcn print_handler);

extern LIB_Hessian2D_C_API 
bool MW_CALL_CONV Hessian2DInitialize(void);
extern LIB_Hessian2D_C_API 
void MW_CALL_CONV Hessian2DTerminate(void);

extern LIB_Hessian2D_C_API 
void MW_CALL_CONV Hessian2DPrintStackTrace(void);

/* GENERAL LIBRARY FUNCTIONS -- END */

/* C INTERFACE -- MLX WRAPPERS FOR USER-DEFINED MATLAB FUNCTIONS -- START */

extern LIB_Hessian2D_C_API 
bool MW_CALL_CONV mlxHessian2D(int nlhs, mxArray *plhs[], int nrhs, mxArray *prhs[]);

/* C INTERFACE -- MLX WRAPPERS FOR USER-DEFINED MATLAB FUNCTIONS -- END */

#ifdef __cplusplus
}
#endif


/* C++ INTERFACE -- WRAPPERS FOR USER-DEFINED MATLAB FUNCTIONS -- START */

#ifdef __cplusplus

/* On Windows, use __declspec to control the exported API */
#if defined(_MSC_VER) || defined(__MINGW64__)

#ifdef EXPORTING_Hessian2D
#define PUBLIC_Hessian2D_CPP_API __declspec(dllexport)
#else
#define PUBLIC_Hessian2D_CPP_API __declspec(dllimport)
#endif

#define LIB_Hessian2D_CPP_API PUBLIC_Hessian2D_CPP_API

#else

#if !defined(LIB_Hessian2D_CPP_API)
#if defined(LIB_Hessian2D_C_API)
#define LIB_Hessian2D_CPP_API LIB_Hessian2D_C_API
#else
#define LIB_Hessian2D_CPP_API /* empty! */ 
#endif
#endif

#endif

extern LIB_Hessian2D_CPP_API void MW_CALL_CONV Hessian2D(int nargout, mwArray& Dx, mwArray& Dy, mwArray& Dxx, mwArray& Dxy, mwArray& Dyy, const mwArray& I, const mwArray& Sigma);

/* C++ INTERFACE -- WRAPPERS FOR USER-DEFINED MATLAB FUNCTIONS -- END */
#endif

#endif
