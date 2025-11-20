/*  h = paltmethod( P )
 *      PALTMETHOD internal function selecting appropriate method for
 *      calculating pressure altitude.
 *
 *      Uses the following  files in common with MATLAB .mex utility for 
 *      producing pressure data suitable for use in tables:
 *
 *      Standard                         C file
 *      -------------------------------  ----------------------
 *      COESA-extended 1976 ISA          aeroatmcoesa.c
 *
 *
 *
 *  Copyright 1990-2007 The MathWorks, Inc.
 *  $Revision: 1.1.6.3 $ $Date: 2007/07/23 21:15:40 $
 *
 *  S. Gage   17-Feb-2006
 */

#include <stdlib.h>
#include <math.h>

#include "matrix.h"
#include "mex.h"
#include "aeroatmcoesa.h"

/* Input checking occurs in m-file front end */
void mexFunction( int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[] )
{
    mxArray *P;
    size_t k;
    mwSize row, col;
    double *h;
    
    /* Check inputs for MathWorks callers */
    if (nrhs != 1)
       mexErrMsgIdAndTxt("aero:paltmethod:devel",
                         "There must be one input argument");
    if (nlhs != 1)
       mexErrMsgIdAndTxt("aero:paltmethod:devel",
                         "There must be one output argument");
    
    if (!mxIsNumeric(prhs[0]))
       mexErrMsgIdAndTxt("aero:paltmethod:devel","Input must be a number.");

    /* Get the size of the altitude array. */
    k = mxGetNumberOfElements(prhs[0]); 
    row = mxGetM(prhs[0]);
    col = mxGetN(prhs[0]);

    P = mxGetData(prhs[0]);

    plhs[0] = mxCreateDoubleMatrix( row, col, mxREAL );
    
    h   = mxGetPr(plhs[0]);
    
    /* Initialize COESA pressure and temperature tables. */
    InitCalcAtmosCOESA();
    
    /* Compute pressure altitudes. */
    CalcPAltCOESA((const double *)P, h, k);
}
