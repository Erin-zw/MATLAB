/* $Revision: 1.1.6.1 $ */
/*
 * File: aeroatmnonstd.h
 *
 * Abstract:
 *
 *   Function prototypes to non-standard day atmosphere calculations. 
 *     
 * Copyright 1990-2006 The MathWorks, Inc.
 *
 * Author: S. Gage      15-MAR-2006
 */

extern void CalcAtmosEnvelope(const double *altitude,
                              const double *altitudeTab,
                              const double *temperatureTab,
                              const double *densityTab,
                              const double *pressureTab, 
                              double *temp, 
                              double *pressure, 
                              double *density,
                              double *speedofsound,
                              const size_t numPoints,
                              const SFcnCache *udata);

extern void CalcAtmosProfile(const double *altitude,
                             const double *altitudeTab,
                             const double  *temperatureTab,
                             const double  *densityTab, 
                             double *temp, 
                             double *pressure, 
                             double *density,
                             double *speedofsound,
                             const size_t  numPoints,
                             const unsigned int maxIdx,
                             const double  lower_alt,
                             const double  upper_alt  );
