/* [g, gt] = wgs84methods( h, lat, lon, method, udata)
 *      WGS84METHODS internal function selecting appropriate method for
 *      calculating WGS84 model of ellipsoid normal gravity.
 *
 *      Uses the following function files in common with MATLAB
 *       .mex utility for producing gravity data suitable for 
 *      use in tables:
 *
 *      Standard                         C file
 *      -------------------------------  ----------------------
 *      World Geodetic System (WGS 84)    aerogravitywgs84.c
 *
 *      Height is entered in the same unit system as selected for gravity.  
 *      Latitude and longitude are entered in degrees. 
 *      
 *  S. Gage,  31-Jan-2006
 *  Copyright 1990-2007 The MathWorks, Inc.
 */
 
/*  $Revision: 1.1.6.3 $ $Date: 2007/07/23 21:15:41 $
 */

#include <stdlib.h>
#include <math.h>

#include "matrix.h"
#include "mex.h"
#include "aerogravitywgs84.h"
#include "aerowgs84.h"

static WGS_params WGS = {A, INV_F, W_DEF, GM_DEF, GM_PRM, W_PRM, G_E, K, E_2, 
                         EL, B, B_A};
                                  
static SFcnCache master_udata = {(TypeIdx)1, (UnitIdx)1, 0, 0, (MonthIdx)1,
                                  1, 2000, 0, &WGS, 0, 0, 0, 0, 0};
                                  
/* Input checking occurs in m-file front end */
void mexFunction(int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[])
{ 
   size_t   num_inputs;
   double  *phi_ptr, *h_ptr, GM, E2;
   double  *y;
   
   SFcnCache   *udata = &master_udata;
   WGS_params  *WGS84 = &WGS;
    
    /* Check inputs for MathWorks callers */
    if (nrhs < 5) 
       mexErrMsgIdAndTxt("aero:wgs84methods:devel",
                         "There must be greater than five input arguments");
    if (nlhs > 3) 
       mexErrMsgIdAndTxt("aero:wgs84methods:devel",
                         "There must be no more than three output arguments");
    
    if (!mxIsStruct(prhs[4]))
       mexErrMsgIdAndTxt("aero:wgs84methods:devel",
                         "User data must be a structure.");

    /* Populate the cache members */
     udata->noatmos     = (int)mxGetScalar(mxGetField(prhs[4],0,"noatmos"));
     udata->precessing  = (int)mxGetScalar(mxGetField(prhs[4],0,"precessing"));
     udata->day         = (double)mxGetScalar(mxGetField(prhs[4],0,"JD"));
     udata->year        = 99.0;
     udata->centrifugal = (int)mxGetScalar(mxGetField(prhs[4],0,"centrifugal"));
     
     /* Linear Eccentricity Squared */  
     E2 = WGS84->E*WGS84->E;        
     /* Use Earth's Atmosphere in Gravitational Const? */
     GM = (udata->noatmos == 0) ? WGS84->GM_default : WGS84->GM_prime;

     h_ptr = mxGetPr(prhs[0]);
     phi_ptr = mxGetPr(prhs[1]);
    
     plhs[0] = mxCreateDoubleMatrix( mxGetM(prhs[0]), mxGetN(prhs[0]), 
                                                                  mxREAL );
     y = mxGetPr(plhs[0]);

     num_inputs = mxGetNumberOfElements(prhs[0]);
     
     switch ( (TypeIdx)mxGetScalar(prhs[3])) {
         case WGS84TAYLORSERIES:
             wgs84_taylor_series( h_ptr,phi_ptr,WGS84,1.0,y,num_inputs );
             break;
         case WGS84CLOSEAPPROX: {
             /* Get additional inputs for methods */
             double *lambda_ptr;
             
             lambda_ptr = mxGetPr(prhs[2]);
             
             /* Calculating approximate normal gravity */
             
             /* Return normal gravity */
             wgs84_approx( h_ptr, phi_ptr, lambda_ptr, udata, E2, GM,
                           1.0, y, num_inputs);
             }
             break;
         case WGS84EXACT: {
             /* Get additional inputs for methods */
             double *lambda_ptr, *yd, *ynout;
             
             lambda_ptr = mxGetPr(prhs[2]);
             
             plhs[1] = mxCreateDoubleMatrix( mxGetM(prhs[0]), 
                                             mxGetN(prhs[0]), mxREAL );
             yd = mxGetPr(plhs[1]);
             
             plhs[2] = mxCreateDoubleMatrix( mxGetM(prhs[0]), 
                                             mxGetN(prhs[0]), mxREAL );
             ynout = mxGetPr(plhs[2]);
             
             /* Return total normal gravity */
             wgs84_exact( h_ptr, phi_ptr, lambda_ptr, udata, E2, GM, 
                          1.0, y, yd, ynout, num_inputs);
             }
             break;
     }
     
        return;
}

