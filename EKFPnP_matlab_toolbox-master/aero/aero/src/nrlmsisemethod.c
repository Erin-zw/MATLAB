/* [T, rho] = nrlmsisemethods(doy, year, sec, lat, lon, alt, lst , f107a, 
                              f107, ap, aph_in, switches)
 *      NRLMSISEMETHODS internal function selecting appropriate method for
 *      calculating NRLMSISE-00 model of the neutral atmosphere empirical 
 *      model from the surface to lower exosphere.
 *
 *      Uses the following function files in common with MATLAB
 *       .mex utility for producing atmosphere data suitable for 
 *      use in tables:
 *
 *      Standard                         C file
 *      -------------------------------  ----------------------
 *      2000 United States Naval 
 *      Research Laboratory Mass
 *      Spectrometer and Incoherent 
 *      Scatter Radar Exosphere
 *      (NRLMSISE-00)                    aeroatmnrlmsise00.c
 *
 *      Day of year is an integer in the range of 1 to 366.
 *      Year is an integer. 
 *      Seconds are entered in seconds in day in UT. 
 *      Latitude and longitude are entered in degrees. 
 *      Altitude is entered in meters.  
 *      Local apparent solar time is entered in hours.  
 *      81 day average of F10.7 flux (centered on doy) is a scalar value.
 *      Daily F10.7 flux (centered on doy) is a scalar value.
 *      Magnetic index information is an array of m-by-7.
 *      Switches is a numerical array of 24 values.
 *
 *      Temperature is in Kelvin.
 *      Density is in m^-3 and kg/m^3 for total mass density.
 *      
 *  S. Gage,  13-Mar-2007
 *  Copyright 2007 The MathWorks, Inc.
 */
 
/*  $Revision: 1.1.6.2 $ $Date: 2007/07/23 21:15:38 $*/

#include <stdlib.h>
#include <math.h>

#include "matrix.h"
#include "mex.h"
#include "aeroatmnrlmsise00.h"

#define NUM_DENS_OUTS 9
#define NUM_TEMP_OUTS 2

/* Input checking occurs in m-file front end */
void mexFunction( int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[] )
{
    struct nrlmsise_flags flags;
    int i;

    double *T, *rho;
    int *doy, *year, *switches;
    double *sec, *lat, *lon, *alt, *lst, *f107a, *f107, *ap, *aph_in;
    
    mwSize numstrct = (mwSize)mxGetM(prhs[0]);
    size_t k = mxGetNumberOfElements(prhs[0]);

    /* Check inputs for MathWorks callers */
    if (nrhs != 12)
       mexErrMsgIdAndTxt("aero:nrlmsisemethod:devel",
                         "There must be 12 input arguments");
    if (nlhs != 2)
       mexErrMsgIdAndTxt("aero:nrlmsisemethod:devel",
                         "There must be 2 output arguments");
    
    doy      = mxGetData(prhs[0]);
    year     = mxGetData(prhs[1]);
    sec      = mxGetData(prhs[2]);
    lat      = mxGetData(prhs[3]);
    lon      = mxGetData(prhs[4]);
    alt      = mxGetData(prhs[5]);
    lst      = mxGetData(prhs[6]);
    f107a    = mxGetData(prhs[7]);
    f107     = mxGetData(prhs[8]);
    ap       = mxGetData(prhs[9]);
    aph_in   = mxGetData(prhs[10]);
    switches = mxGetData(prhs[11]);
    
    /* define outputs and output sizes */    
    plhs[0] = mxCreateDoubleMatrix( numstrct, NUM_TEMP_OUTS, mxREAL);
    plhs[1] = mxCreateDoubleMatrix( numstrct, NUM_DENS_OUTS, mxREAL);

    T     = mxGetPr(plhs[0]);
    rho   = mxGetPr(plhs[1]);

    /* initialize switch structure */    
    for (i = 0; i < 24; i++){
        flags.switches[i] = switches[i];
    }

    gtd7( doy, sec, alt, lat, lon, lst, f107a, f107, ap, 
          aph_in, (int) k, &flags, rho, T);
    
}
