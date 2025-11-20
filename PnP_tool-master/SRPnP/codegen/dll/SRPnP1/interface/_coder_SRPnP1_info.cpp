//
// File: _coder_SRPnP1_info.cpp
//
// MATLAB Coder version            : 24.1
// C/C++ source code generated on  : 2025-08-13 15:26:07
//

// Include Files
#include "_coder_SRPnP1_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

// Function Declarations
static const mxArray *emlrtMexFcnResolvedFunctionsInfo();

// Function Definitions
//
// Arguments    : void
// Return Type  : const mxArray *
//
static const mxArray *emlrtMexFcnResolvedFunctionsInfo()
{
  const mxArray *nameCaptureInfo;
  const char_T *data[7]{
      "789ced98dd72934014c78953b5e38c1a2ff411bcb3d3f89158ef52088969929284361fe2"
      "28258b896159642185be84b73e8297defa263e81cf61289b2f1c9a38"
      "3041327b2eb239fc81ffc939f09bcc3299b7f50cc3300f183fbe3df5d7fb24cf92f516b3"
      "1a413d43d6bb817c16b799bd95eb66fa57b22a48b78063f9892e4330",
      "bf7280e04897754b740dc09800236d0206d78a3ad2803882a0bd9c34bc0cf24bd23cf124"
      "ef3b3b04cab86d43c61ce24585da7232efc7f790dfbbb7613fb8907e"
      "6403fabbd27bf68d74868189a5818d343082b6c421c58640b7b0542f8ab5e2b124e8c207"
      "0b21ed1994b1054ca9dd9a1ef13f730770b9ee8f11ebbe135ab7af38",
      "8a8930de9edf00d9171a48d75cfc1e6d3697871bd61d5c17e7ef5fafbf7ffeca6cd38f99"
      "68f5adfa9148cacf09b9dfa6cfdde310bf6c40e79c66a791cb158a00"
      "9bed53b30986e8c25caa4358e3b3ae0e2624dfd6fdd3f0fe26c1d54fc0325e1894ab37cd"
      "c5ef11e56aac7e24d2cad527217ed980ee5e8d2b6ec128575af9eaa4",
      "307dead4a1d8e72857d3ced5fd40bea8db573c6620cd2da495ab7ca8dfaa1e95ab5e8fbc"
      "c950aec6e44762e7b9aae7751ef73a5f74856795713e7ffe1aab25ca"
      "d5a4b96a44acfbde9aba67ba226b8a0c0d84c9c64d5a395b09f55bd5a3cc69d1ab034839"
      "1b931f895de7ac2058f8647224bf7a993ba98b9f4b6ae7ec523ca69c",
      "fd5fdf5fbadfea07dd6f8dc78f72d50fbadffa6ff74fc3fb9bc47e2b2bbb1a7029576f9a"
      "8bdf23cad558fd48a495ab9bfe5f2d9f8b3528a85da797b3203b569f"
      "d7aabd12dd17489cab51e7ff684ddd33bd05d4910ecab28d71035c5a4827c793e2ed8f88"
      "7ea7a17eab7a9479fdd5b3e9e8287763f223b1ebdc3dca57bb7dc473",
      "5dc7c1cdc37ef19047571536fddcfd03866c4e38",
      ""};
  nameCaptureInfo = nullptr;
  emlrtNameCaptureMxArrayR2016a(&data[0], 9904U, &nameCaptureInfo);
  return nameCaptureInfo;
}

//
// Arguments    : void
// Return Type  : mxArray *
//
mxArray *emlrtMexFcnProperties()
{
  mxArray *xEntryPoints;
  mxArray *xInputs;
  mxArray *xResult;
  const char_T *propFieldName[9]{"Version",
                                 "ResolvedFunctions",
                                 "Checksum",
                                 "EntryPoints",
                                 "CoverageInfo",
                                 "IsPolymorphic",
                                 "PropertyList",
                                 "UUID",
                                 "ClassEntryPointIsHandle"};
  const char_T *epFieldName[8]{
      "Name",     "NumberOfInputs", "NumberOfOutputs", "ConstantInputs",
      "FullPath", "TimeStamp",      "Constructor",     "Visible"};
  xEntryPoints =
      emlrtCreateStructMatrix(1, 1, 8, (const char_T **)&epFieldName[0]);
  xInputs = emlrtCreateLogicalMatrix(1, 2);
  emlrtSetField(xEntryPoints, 0, "Name", emlrtMxCreateString("SRPnP1"));
  emlrtSetField(xEntryPoints, 0, "NumberOfInputs",
                emlrtMxCreateDoubleScalar(2.0));
  emlrtSetField(xEntryPoints, 0, "NumberOfOutputs",
                emlrtMxCreateDoubleScalar(2.0));
  emlrtSetField(xEntryPoints, 0, "ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 0, "FullPath",
      emlrtMxCreateString("C:\\Users\\duoleimu\\Documents\\MATLAB\\PnP_tool-"
                          "master\\SRPnP\\SRPnP1.m"));
  emlrtSetField(xEntryPoints, 0, "TimeStamp",
                emlrtMxCreateDoubleScalar(739842.6393634259));
  emlrtSetField(xEntryPoints, 0, "Constructor",
                emlrtMxCreateLogicalScalar(false));
  emlrtSetField(xEntryPoints, 0, "Visible", emlrtMxCreateLogicalScalar(true));
  xResult =
      emlrtCreateStructMatrix(1, 1, 9, (const char_T **)&propFieldName[0]);
  emlrtSetField(xResult, 0, "Version",
                emlrtMxCreateString("24.1.0.2537033 (R2024a)"));
  emlrtSetField(xResult, 0, "ResolvedFunctions",
                (mxArray *)emlrtMexFcnResolvedFunctionsInfo());
  emlrtSetField(xResult, 0, "Checksum",
                emlrtMxCreateString("nfiphtTjPU1qYod5XcKCWG"));
  emlrtSetField(xResult, 0, "EntryPoints", xEntryPoints);
  return xResult;
}

//
// File trailer for _coder_SRPnP1_info.cpp
//
// [EOF]
//
