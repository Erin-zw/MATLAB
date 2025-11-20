/*  [T, a, P, rho] = nonstdmethods(h,atype,extreme,freq,extalt,spec,action)
 *      NONSTDMETHODS internal function selecting appropriate method for
 *      calculating non-standard day atmosphere model.
 *
 *      Uses the following files in common with MATLAB .mex utility for 
 *      producing pressure data suitable for use in tables:
 *
 *      Standard                         C file
 *      -------------------------------  ----------------------
 *      MIL-HDBK-310                     aeroatmenvelope310.c,
 *                                       aeroatmprofile310.c 
 *      MIL-STD-210C                     aeroatmenvelope210c.c,
 *                                       aeroatmprofile210c.c
 *
 *
 *
 *  Copyright 1990-2008 The MathWorks, Inc.
 *  $Revision: 1.1.6.3 $ $Date: 2008/05/31 23:11:59 $
 *
 *  S. Gage   6-Feb-2006
 */

#include <stdlib.h>
#include <math.h>

#include "matrix.h"
#include "mex.h"
#include "aeroatmosstruct.h"
#include "aeroatm310.h"
#include "aeroatm210c.h"  
#include "aeroatmnonstd.h"

/* Parameters for this atmosphere */

#define MAX_PROFILE_SIZE 41
#define MAX_ENVELOPE_SIZE 27

static SFcnCache master_udata;
                                
/* Function: CheckHeight ==============================================
 * Abstract:
 *   Check height and warn once if output values are extrapolated.
 *
 */
static void fcn_CheckHeight(double *alt, 
                            size_t numPoints,
                            SFcnCache *udata,
                            ActionIdx action)
{ 
    static const char *IDwarn = "aero:nonstdmethods:warnalt";
    static const char *IDerr = "aero:nonstdmethods:erralt";
    static const char *AltMsg = "Height is  outside the range of minimum "
                          "and maximum altitude values."
                          "  Output values will be held.";

    static const char *AltEMsg = "Height is outside the range of minimum "
                          "and maximum altitude values.";

    size_t i;

    switch( action ){
      case ACTION_NONE:
        break;
      case ACTION_WARNING:
        for ( i = 0; i < numPoints; i++ ){
            if (( alt[i] >= udata->lower_alt ) && (alt[i] <= udata->upper_alt )){
                /* do nothing */
            }
            else {
                if ( (!udata->below_min) && (!udata->over_max)){
                    udata->below_min = true;
                    udata->over_max = true;

                    mexWarnMsgIdAndTxt(IDwarn, AltMsg);
                }
           }
        }
        break;
      case ACTION_ERROR:
        for ( i = 0; i < numPoints; i++ ){
            if (( alt[i] >= udata->lower_alt ) && (alt[i] <= udata->upper_alt )){
                /* do nothing */
            }
            else {
                  mexErrMsgIdAndTxt(IDerr, AltEMsg);
           }
        }
	break;
    }
    return;
}
                                
/* Most input checking occurs in m-file front end */
void mexFunction( int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[] )
{
    double *alt_gm, *T, *SoS, *P, *rho;
    size_t k, nWorkVector;
    double temp_table[MAX_PROFILE_SIZE];
    double dens_table[MAX_PROFILE_SIZE];
    double pres_table[MAX_PROFILE_SIZE];
    double alt_table[MAX_PROFILE_SIZE];
    
    static const char *Smsg = "Unknown specification";
    static const char *Mmsg = "Unknown model type";

    SFcnCache *udata = &master_udata;
    ActionIdx action;
 
    /* Check inputs for MathWorks callers */
    if (nrhs < 7) 
       mexErrMsgIdAndTxt("aero:nonstdmethods:devel",
                         "There must be seven input arguments");
    if (nlhs > 4) 
       mexErrMsgIdAndTxt("aero:nonstdmethods:devel",
                         "There must be four output arguments");

    /* === Populate the cache members ========== */
    udata->type      = (TypeIdx)mxGetScalar(prhs[5]);
    udata->model     = (ModelIdx)mxGetScalar(prhs[1]);
    udata->palt      = (PAltIdx)mxGetScalar(prhs[4]);
    
    if ((ModelIdx)mxGetScalar(prhs[1]) == PROFILE ){
        nWorkVector = 3;
        udata->pvar      = (VarIdx)mxGetScalar(prhs[2]);
        udata->ppercent  = (PPercentIdx)mxGetScalar(prhs[3]);
    }else{
        nWorkVector =5;
        udata->evar      = (VarIdx)mxGetScalar(prhs[2]);
        udata->epercent  = (EPercentIdx)mxGetScalar(prhs[3]);
    }
     
    alt_gm = mxGetPr(prhs[0]);
    k   = mxGetNumberOfElements(prhs[0]);
    action = (ActionIdx)mxGetScalar(prhs[6]);

    plhs[0] = mxCreateDoubleMatrix( mxGetM(prhs[0]), mxGetN(prhs[0]), mxREAL );
    T   = mxGetPr(plhs[0]);
    
    plhs[1] = mxCreateDoubleMatrix( mxGetM(prhs[0]), mxGetN(prhs[0]), mxREAL );
    SoS = mxGetPr(plhs[1]);
    
    plhs[2] = mxCreateDoubleMatrix( mxGetM(prhs[0]), mxGetN(prhs[0]), mxREAL );
    P   = mxGetPr(plhs[2]);
    
    plhs[3] = mxCreateDoubleMatrix( mxGetM(prhs[0]), mxGetN(prhs[0]), mxREAL );
    rho = mxGetPr(plhs[3]);
     
    switch (udata->type){
      case MILHDBK310:
        switch (udata->model){
          case PROFILE:
            {
            InitCalcAtmosProfile310( udata,alt_table,temp_table,dens_table );
            fcn_CheckHeight(alt_gm,k,udata,action);
            CalcAtmosProfile(alt_gm,alt_table,temp_table,
                                dens_table,T,P,rho,SoS,k,
                                 udata->maxidx,udata->lower_alt,
				                 udata->upper_alt);
            }
            break;
          case ENVELOPE:
            {
            InitCalcAtmosEnvelope310( udata,alt_table,temp_table,
                                      dens_table,pres_table );
            fcn_CheckHeight(alt_gm,k,udata,action);
            CalcAtmosEnvelope(alt_gm,alt_table,
                              temp_table,dens_table,
                              pres_table,T,P,rho,SoS,k,udata);
            }
            break;
          default:
            mexErrMsgIdAndTxt("aero:nonstdmethods:devel",Mmsg);

        } 
        break;
      case MILSTD210C:
        switch (udata->model){
          case PROFILE:
            {
            InitCalcAtmosProfile210c( udata,alt_table,
                                     temp_table, dens_table );
            fcn_CheckHeight(alt_gm,k,udata,action);
            CalcAtmosProfile(alt_gm,alt_table,temp_table,
                                 dens_table,T,P,rho,SoS,k,
                                 udata->maxidx,udata->lower_alt,
				                 udata->upper_alt);
            }
            break;
          case ENVELOPE:
            {
            InitCalcAtmosEnvelope210c( udata, alt_table,
                                      temp_table, 
                                      dens_table,
                                      pres_table );
            fcn_CheckHeight(alt_gm,k,udata,action);
            CalcAtmosEnvelope(alt_gm,alt_table,
                              temp_table,dens_table,
                              pres_table,T,P,rho,SoS,k,udata);
            }
            break;
          default:
            mexErrMsgIdAndTxt("aero:nonstdmethods:devel",Mmsg);

        } 
        break;
      default:
        mexErrMsgIdAndTxt("aero:nonstdmethods:devel",Smsg);
    }
     
    return;
}
