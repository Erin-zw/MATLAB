/*  [T, a, P, rho] = coesamethod( h )
 *      COESAMETHOD internal function selecting appropriate method for
 *      calculating COESA-extended 1976 ISA model.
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
 *  $Revision: 1.1.6.3 $ $Date: 2007/07/23 21:15:36 $
 *
 *  S. Gage   3-Feb-2006
 */

#include <stdlib.h>
#include <math.h>

#include "matrix.h"
#include "mex.h"
#include "aeroatmcoesa.h"

/* Input checking occurs in m-file front end */
void mexFunction( int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[] )
{
    mxArray *h;
    size_t k;
    mwSize row, col;
    double *T, *a, *P, *rho;
    
    /* Check inputs for MathWorks callers */
    if (nrhs != 1)
       mexErrMsgIdAndTxt("aero:coesamethods:devel",
                         "There must be one input argument");
    if (nlhs != 4)
       mexErrMsgIdAndTxt("aero:coesamethods:devel",
                         "There must be one output argument");
    
    if (!mxIsNumeric(prhs[0]))
       mexErrMsgIdAndTxt("aero:coesamethods:devel",
                         "Input must be a number.");

    /* Get the size of the altitude array. */
    k = mxGetNumberOfElements(prhs[0]); 
    row = mxGetM(prhs[0]);
    col = mxGetN(prhs[0]);

    h = mxGetData(prhs[0]);

    plhs[0] = mxCreateDoubleMatrix( row, col, mxREAL );
    plhs[1] = mxCreateDoubleMatrix( row, col, mxREAL );
    plhs[2] = mxCreateDoubleMatrix( row, col, mxREAL );
    plhs[3] = mxCreateDoubleMatrix( row, col, mxREAL );
    
    T   = mxGetPr(plhs[0]);
    a   = mxGetPr(plhs[1]);
    P   = mxGetPr(plhs[2]);
    rho = mxGetPr(plhs[3]);
    
    /* Initialize COESA pressure and temperature tables. */
    InitCalcAtmosCOESA();
    
    /* Compute COESA values. */
    CalcAtmosCOESA(( const double *) h,T,P,rho,a,k);
}







