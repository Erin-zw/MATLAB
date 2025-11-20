/* $Revision: 1.1.6.1 $ */
/*
 * File: aerointerpolate.h
 *
 * Abstract:
 *
 *   Function prototypes to interpolate. 
 *     
 * Copyright 1990-2006 The MathWorks, Inc.
 *
 * Author: S. Gage      8-MAR-2006
 */

extern unsigned int LookBinXd(const double   altitude,
                              double        *fraction,
                              const double  *altitudeTab,
                              const unsigned int  maxIndex);

extern void InterpolateTempAndDens(const double altitude,
                                   const double  *temperatureTab,
                                   const double  *densityTab,
                                   double  *temp, 
                                   double  *density, 
                                   const double  fraction,
                                   const unsigned int idx,
                                   const double  lower_alt,
                                   const double  upper_alt );

extern void AltitudeLimitLinearInterpolate(const double altitude,
                                           const double *Tab,
                                           const double  fraction,
                                           double *result,
                                           const unsigned int idx,
                                           const double lower_alt,
                                           const double upper_alt);


extern void AltitudeLimitLogInterpolate(const double altitude,
                                        const double *Tab,
                                        const double  fraction,
                                        double *result,
                                        const unsigned int idx,
                                        const double lower_alt,
                                        const double upper_alt);
