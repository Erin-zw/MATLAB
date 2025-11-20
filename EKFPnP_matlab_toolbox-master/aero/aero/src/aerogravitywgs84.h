/*
 * File: aerogravitywgs84.h
 *
 * Abstract:
 *
 *      Function prototypes to calculate World Geodetic System 
 *      (WGS 84) Earth gravity.
 *
 *  S. Gage, 16 JUL 2001
 *  Copyright 1990-2006 The MathWorks, Inc.
 *
 *  $Revision: 1.1.6.1 $ $Date: 2006/04/20 17:46:12 $
 */

#include "aerogravitystruct.h"

extern void wgs84_taylor_series(double     *h,
                                double     *phi,
                                WGS_params *WGS,
                                double      opt_m2ft,
                                double     *y,
                                size_t k );

extern void wgs84_approx(double *h,
                         double *phi, 
                         double *lambda,
                         const SFcnCache *udata,
                         double E2,
                         double GM,
                         double opt_m2ft,
                         double *y,
                         size_t k );

extern void wgs84_exact( double *h,
                         double *phi,
                         double *lambda,
                         const SFcnCache *udata,
                         double E2,
                         double GM,
                         double opt_m2ft,
                         double *y,
                         double *gamma_h,
                         double *gamma_phi,
                         size_t k );
