//
// File: eig2image_spec.h
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2024-10-16 15:04:41
//

#ifndef EIG2IMAGE_SPEC_H
#define EIG2IMAGE_SPEC_H

// Include Files
#if defined(EIG2IMAGE_XIL_BUILD) || defined(BUILDING_EXE_EIG2IMAGE)
#if defined(_WIN32) || defined(__LCC__)
#define EIG2IMAGE_DLL_EXPORT __declspec(dllimport)
#else
#define EIG2IMAGE_DLL_EXPORT __attribute__((visibility("default")))
#endif
#elif defined(BUILDING_EIG2IMAGE)
#if defined(_WIN32) || defined(__LCC__)
#define EIG2IMAGE_DLL_EXPORT __declspec(dllexport)
#else
#define EIG2IMAGE_DLL_EXPORT __attribute__((visibility("default")))
#endif
#else
#define EIG2IMAGE_DLL_EXPORT
#endif

#endif
//
// File trailer for eig2image_spec.h
//
// [EOF]
//
