/* -------------------------------------------------------------------- */
/* ---------  N R L M S I S E - 0 0    M O D E L    2 0 0 1  ---------- */
/* -------------------------------------------------------------------- */

/* This file is part of the NRLMSISE-00  C source code package - release
 * 20041227
 *
 * The NRLMSISE-00 model was developed by Mike Picone, Alan Hedin, and
 * Doug Drob. They also wrote a NRLMSISE-00 distribution package in 
 * FORTRAN which is available at
 * http://uap-www.nrl.navy.mil/models_web/msis/msis_home.htm
 *
 * This work is derived from the version Dominik Brodowski implemented in C. 
 * Modifications were made to the code to more easily work with mex and 
 * S-functions. See http://www.brodo.de/english/pub/nrlmsise/index.html for
 * details on the original C version.
 */

/*  $Revision: 1.1.6.1 $ $Date: 2007/04/25 03:01:41 $*/

/* ------------------------------------------------------------------- */
/* ------------------------------- INPUT ----------------------------- */
/* ------------------------------------------------------------------- */

struct nrlmsise_flags {
    int switches[24];
    double sw[24];
    double swc[24];
};
/*   
 *   Switches: to turn on and off particular variations use these switches.
 *   0 is off, 1 is on, and 2 is main effects off but cross terms on.
 *
 *   Standard values are 0 for switch 0 and 1 for switches 1 to 23. The 
 *   array "switches" needs to be set accordingly by the calling program. 
 *   The arrays sw and swc are set internally.
 *
 *   switches[i]:
 *    i - explanation
 *   -----------------
 *    0 - output in centimeters instead of meters
 *    1 - F10.7 effect on mean
 *    2 - time independent
 *    3 - symmetrical annual
 *    4 - symmetrical semiannual
 *    5 - asymmetrical annual
 *    6 - asymmetrical semiannual
 *    7 - diurnal
 *    8 - semidiurnal
 *    9 - daily ap [when this is set to -1 (!) the pointer
 *                  ap_a in struct nrlmsise_input must
 *                  point to a struct ap_array]
 *   10 - all UT/long effects
 *   11 - longitudinal
 *   12 - UT and mixed UT/long
 *   13 - mixed AP/UT/LONG
 *   14 - terdiurnal
 *   15 - departures from diffusive equilibrium
 *   16 - all TINF var
 *   17 - all TLB var
 *   18 - all TN1 var
 *   19 - all S var
 *   20 - all TN2 var
 *   21 - all NLB var
 *   22 - all TN3 var
 *   23 - turbo scale height var
 */


/* ------------------------------------------------------------------- */
/* --------------------------- PROTOTYPES ---------------------------- */
/* ------------------------------------------------------------------- */

/* GTD7 */
/*   Neutral Atmosphere Empircial Model from the surface to lower
 *   exosphere.
 */
void gtd7 (const int *doy, const double *sec, const double *alt, double *g_lat, 
           double *g_long, const double *stl, const double *f107a, const double *f107, 
		   double *ap, const double *ap_a, int numPoints,  struct nrlmsise_flags *flags, 
           double *dens, double *T);


/* GTD7D */
/*   This subroutine provides Effective Total Mass Density for output
 *   d[5] which includes contributions from "anomalous oxygen" which can
 *   affect satellite drag above 500 km. See the section "output" for
 *   additional details.
 */
void gtd7d(const int *doy, const double *sec, const double *alt, double *g_lat, 
           double *g_long, const double *stl, const double *f107a, 
		   const double *f107, double *ap, const double *ap_a, int numPoints, 
           struct nrlmsise_flags *flags, double *dens, double *T );

/* GTS7 */
/*   Thermospheric portion of NRLMSISE-00
 */
void gts7(const int doy, const double sec, const double alt, double glat, 
	      double glong, const double stl, const double f107a, const double f107, 
		  double ap, const double *aph,  int numPoints, int m, 
          struct nrlmsise_flags *flags, double zn20, double *dens, double *T, 
	      double *dm28, double gsurf, double re, double *ctloc, double *stloc, 
		  double *c2tloc, double *s2tloc, double *c3tloc, double *s3tloc,
		  double *apdf, double *apt, double *meso_tn1, 
		  double *meso_tgn1);


/* ------------------------------------------------------------------- */
/* ----------------------- COMPILATION TWEAKS ------------------------ */
/* ------------------------------------------------------------------- */

/* "inlining" of functions */
/*   Some compilers (e.g. gcc) allow the inlining of functions into the
 *   calling routine. This means a lot of overhead can be removed, and
 *   the execution of the program runs much faster. However, the filesize
 *   and thus the loading time is increased.
 */
#ifdef INLINE
#define __inline_double inline double
#else
#define __inline_double double
#endif
