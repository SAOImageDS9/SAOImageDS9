/*
*  Name:
*     vmath.c

*  Purpose:
*     Trigonometric functions that a compiler can vectorise.

*  Description:
*     The kernels in this file give the arctangent of a quotient and the sine
*     and cosine of an angle with no branches and no calls to other
*     functions, so that a compiler can vectorise a loop in which they are
*     inlined.
*
*     Each kernel is valid for a stated range of arguments, and has a
*     companion "Covers" function that is true for exactly those arguments.
*     Within that range its result is within 1 ULP of the exact result,
*     rounded. The kernels never use the platform's libm. Other arguments
*     must be given to libm.
*
*     The kernels use fused multiply-adds if the processor has them, for
*     speed. Every such processor gives the same results, whatever its type
*     and whatever the compiler. A processor without them gives a second set
*     of results, which differ from the first in the last bit of a few of
*     them. Almost all processors in use have them: every 64-bit ARM, POWER
*     and IBM Z one, RISC-V ones with the D extension, and x86-64 ones since
*     about 2013. The second set is also given on x86-64 by a compiler that
*     cannot build the loops for AVX2 (see HAVE_VMATH_AVX2).
*
*     On x86-64 the loops are compiled three times, for any processor, for
*     those with AVX2 and FMA and for those with AVX-512 as well, and the
*     choice is made when they are used. The last two give the same results.
*
*     The kernels are a translation of those in the Rust port of AST
*     (starlink-astrs, crates/starlink-ast/src/vmath), and without fused
*     arithmetic give the same bits. Both use the algorithms and constants of
*     fdlibm, by way of musl, with each branch replaced by a selection:
*
*       - s_atan.c and e_atan2.c for the arctangent;
*       - e_rem_pio2.c, k_sin.c and k_cos.c for the sine and cosine.

*  Notes:
*     - The arithmetic must be done exactly as it is written. In particular
*     a compiler must not fuse a multiplication and an addition, other than
*     where VMATH_FMA is used, or change the order of a sum. Which operations
*     a compiler chooses to fuse differs between compilers. The build
*     systems give this file the compiler options needed for that.
*     - This file uses no other part of AST, not even the inherited status,
*     so that a test program can include it.

*  Copyright:
*     Copyright (C) 2026 Association of Universities for Research in
*     Astronomy (AURA)
*
*     The algorithms and constants are from fdlibm, which has this notice:
*
*     Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
*
*     Developed at SunPro and SunSoft, Sun Microsystems, Inc. businesses.
*     Permission to use, copy, modify, and distribute this
*     software is freely granted, provided that this notice
*     is preserved.

*  Licence:
*     This program is free software: you can redistribute it and/or
*     modify it under the terms of the GNU Lesser General Public
*     License as published by the Free Software Foundation, either
*     version 3 of the License, or (at your option) any later
*     version.
*
*     This program is distributed in the hope that it will be useful,
*     but WITHOUT ANY WARRANTY; without even the implied warranty of
*     MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
*     GNU Lesser General Public License for more details.
*
*     You should have received a copy of the GNU Lesser General
*     License along with this program.  If not, see
*     <http://www.gnu.org/licenses/>.

*  Authors:
*     TIMJ: Tim Jenness (NOIRLab)

*  History:
*     25-DEC-2026 (TIMJ):
*        Original version.
*     25-DEC-2026 (TIMJ):
*        Add a build of the loops for x86-64 processors with AVX-512.
*     26-DEC-2026 (TIMJ):
*        Move the macros and functions that choose a build to vmath_build.h.
*/

/* Include files. */
/* ============== */
#if HAVE_CONFIG_H
#include <config.h>
#endif

#include "vmath.h"
#include "vmath_build.h"

#include <float.h>
#include <math.h>

/* Module Macros. */
/* ============== */

/* Powers of two used to test the ranges of arguments. */
#define TWO_511    6.703903964971298549787012499102923e+153
#define TWO_M511   1.491668146240041348658193063092585e-154
#define TWO_M967   8.016673440035891e-292

#if !VMATH_LIBM_ONLY

/* Constants. */
/* ========== */
/* fdlibm's constants are written as fdlibm writes them, so that they can be
   checked against it digit for digit. */

/* pi, and what remains of it. */
static const double PI_HI = 3.14159265358979311600e+00;
static const double PI_LO = 1.2246467991473531772e-16;

/* 1.5*2^52: adding and then subtracting it rounds to the nearest integer. */
static const double TOINT = 1.5/DBL_EPSILON;

/* 2/pi, and pi/2 in three parts of 33 bits and what remains after them. */
static const double INVPIO2 = 6.36619772367581382433e-01;
static const double PIO2_1 = 1.57079632673412561417e+00;
static const double PIO2_2 = 6.07710050630396597660e-11;
static const double PIO2_3 = 2.02226624871116645580e-21;
static const double PIO2_3T = 8.47842766036889956997e-32;

/* What remains of pi/2 after PIO2_1, in two parts of 53 bits. These are not
   from fdlibm. */
static const double PIO2_2F = 6.077100506506192e-11;
static const double PIO2_3F = 3.5215598651832e-27;

/* The largest argument for a sine or cosine. fdlibm's medium-size reduction,
   in which the product of the quadrant number and each part of pi/2 is
   exact, holds up to 2^20*pi/2. */
static const double MAX_ARG = 1.0e6;

/* Functions. */
/* ========== */

static VMATH_INLINE double TwoSum( double a, double b, double *err ) {
/*
*  Name:
*     TwoSum

*  Purpose:
*     The rounded sum of two values, and its exact rounding error (Knuth).
*/
   double s = a + b;
   double bb = s - a;
   *err = ( a - ( s - bb ) ) + ( b - bb );
   return s;
}

static VMATH_INLINE double Residual( double y, double q, double x,
                                     int use_fma ) {
/*
*  Name:
*     Residual

*  Purpose:
*     Return y - q*x, rounded once, where q is the rounded quotient y/x.

*  Description:
*     This is a single fused multiply-add if "use_fma" is non-zero.
*     Otherwise Dekker's product gives q*x as p + e exactly, y - p is then
*     exact, and ( y - p ) - e is the one rounding of the exact residual. The
*     two give the same bits for arguments accepted by Atan2Covers. The
*     second is for processors without a fused multiply-add, where it would
*     be a call to a function and would stop a loop being vectorised.
*
*     "use_fma" should be a constant, so that the test is not compiled.
*/
   if( use_fma ) {
      return VMATH_FMA( -q, x, y );
   } else {
      const double split = 134217729.0;       /* 2^27 + 1 */
      double cq = split*q;
      double qh = cq - ( cq - q );
      double ql = q - qh;
      double cx = split*x;
      double xh = cx - ( cx - x );
      double xl = x - xh;
      double p = q*x;
      double e = ( ( qh*xh - p ) + qh*xl + ql*xh ) + ql*xl;
      return ( y - p ) - e;
   }
}

static VMATH_INLINE double AtanNonNeg( double a, double da, double *tail,
                                       int use_fma ) {
/*
*  Name:
*     AtanNonNeg

*  Purpose:
*     Return atan( a + da ) for a >= 0 and a small "da".

*  Description:
*     The result is the unevaluated sum of the returned value and "*tail",
*     so that the caller's last addition is the only one that rounds. The
*     argument is reduced to one of fdlibm's five intervals, which is chosen
*     by selection. The constants of the interval are selected too, rather
*     than looked up in an array, as an index that differs between the
*     elements of a vector stops a loop being vectorised.
*/
   int c0 = a < 0.4375;
   int c1 = a < 0.6875;
   int c2 = a < 1.1875;
   int c3 = a < 2.4375;

/* Find every alternative before choosing one of them, which is what a
   vectorised loop does. */
   double n1 = 2.0*a - 1.0, n2 = a - 1.0, n3 = a - 1.5;
   double d1 = 2.0 + a, d2 = a + 1.0, d3 = MA( 1.5, a, 1.0 );
   double num = c3 ? n3 : -1.0;
   double den = c3 ? d3 : a;
   num = c2 ? n2 : num;
   den = c2 ? d2 : den;
   num = c1 ? n1 : num;
   den = c1 ? d1 : den;
   num = c0 ? a : num;
   den = c0 ? 1.0 : den;
   double x = num/den;

/* The arctangent of 0.5, 1, 1.5 and infinity, in two parts. */
   double hi = c3 ? 9.82793723247329054082e-01 : 1.57079632679489655800e+00;
   double lo = c3 ? 1.39033110312309984516e-17 : 6.12323399573676603587e-17;
   hi = c2 ? 7.85398163397448278999e-01 : hi;
   lo = c2 ? 3.06161699786838301793e-17 : lo;
   hi = c1 ? 4.63647609000806093515e-01 : hi;
   lo = c1 ? 2.26987774529616870924e-17 : lo;

/* The polynomial for the arctangent on the reduced interval. */
   double z = x*x;
   double w = z*z;
   double s1 = z*MA( w, MA( w, MA( w, MA( w, MA( w, 1.62858201153657823623e-02,
               4.97687799461593236017e-02 ),
               6.66107313738753120669e-02 ),
               9.09088713343650656196e-02 ),
               1.42857142725034663711e-01 ),
               3.33333333333329318027e-01 );
   double s2 = w*MA( w, MA( w, MA( w, MA( w, -3.65315727442169155270e-02,
               -5.83357013379057348645e-02 ),
               -7.69187620504482999495e-02 ),
               -1.11111104054623557880e-01 ),
               -1.99999999998764832476e-01 );
   double s12 = s1 + s2;

/* atan( a + da ) - atan( a ) is da/( 1 + a^2 ) to far more than the
   precision of "da". It is zero where that is not finite. */
   double d = da/MA( a, a, 1.0 );
   d = fabs( d ) <= DBL_MAX ? d : 0.0;

/* fdlibm's hi - ( ( p - lo ) - x ) rounds twice. Here hi + x is kept
   exact. */
   double e;
   double h = TwoSum( hi, x, &e );
   double t0 = MA( -x, s12, d );
   double t1 = e + MA( -x, s12, lo + d );
   *tail = c0 ? t0 : t1;
   return c0 ? x : h;
}

static VMATH_INLINE double Atan2Kernel( double y, double x, int use_fma ) {
/*
*  Name:
*     Atan2Kernel

*  Purpose:
*     Return the arctangent of y/x in the quadrant of (x,y).

*  Description:
*     The result is in the range -pi to +pi. It is within 1 ULP of the exact
*     value, rounded, for arguments accepted by Atan2Covers, and is not
*     specified for any others.
*
*     fdlibm lets the rounding of the quotient carry into the result, which
*     takes it to 2 ULP. Here the exact rounding error of the quotient is
*     carried as a correction, and the final additions, including that of pi,
*     round once.
*
*     "use_fma" says whether to use fused multiply-adds, and should be a
*     constant. The result may differ in the last bit.
*/
   double t, e;
   double q = y/x;
   double eq = Residual( y, q, x, use_fma )/x;
   eq = fabs( eq ) <= DBL_MAX ? eq : 0.0;
   double h = AtanNonNeg( fabs( q ), q < 0.0 ? -eq : eq, &t,
                          use_fma );
   double s = TwoSum( PI_HI, -h, &e );
   double r1 = h + t;
   double r2 = s + ( e + ( PI_LO - t ) );
   double r = x > 0.0 ? r1 : r2;
   return y < 0.0 ? -r : r;
}

static VMATH_INLINE int Atan2InRange( double ay, double ax ) {
/*
*  Name:
*     Atan2InRange

*  Purpose:
*     The tests in Atan2Covers on the least size of the arguments and on
*     their quotient.

*  Description:
*     "ay" and "ax" are the magnitudes of the arguments. No test depends on
*     another, so that a loop can be vectorised, which means that all of them
*     are evaluated. None overflows if both arguments are below 2^511.
*/
   return ( ay >= TWO_M967 ) & ( ay < ax*TWO_511 ) &
          ( ay*TWO_511 >= ax*TWO_M511 );
}

static VMATH_INLINE int Atan2Covers( double y, double x ) {
/*
*  Name:
*     Atan2Covers

*  Purpose:
*     Is Atan2Kernel valid for these arguments?

*  Description:
*     The kernel corrects the quotient q = y/x by its exact residual, which
*     without a fused multiply-add comes from Dekker's product. That is exact
*     only if no partial product overflows or underflows. The split of "x"
*     and of "q" multiplies each by 2^27 + 1, so both must be below 2^996.
*     The smallest partial product is a multiple of ulp(q)*ulp(x), which is
*     more than 2^-106*|y|, and must be a multiple of the least subnormal,
*     2^-1074. So |y| must be at least 2^-967, with a factor of two to spare
*     for the rounding of "q", and "q" must be a normal number, and so at
*     least 2^-1022.
*
*     "q" must also be below 2^511, which is lower than the split needs, so
*     that its square does not overflow in AtanNonNeg.
*
*     The limits on "q" are tested without a division, by scaling |y| and |x|
*     by powers of two. The scale factor for the lower limit is divided
*     between the two sides, so that nothing can overflow given that both
*     arguments are below 2^511. That limit too is lower than the split
*     needs, but is the one above which the square of a coordinate may
*     overflow.
*
*     Zeros, infinities and NaNs fail these tests.
*/
   double ay = fabs( y );
   double ax = fabs( x );
   return ax < TWO_511 && ay < TWO_511 && Atan2InRange( ay, ax );
}

static VMATH_INLINE double KernelSin( double x, double y, int use_fma ) {
/*
*  Name:
*     KernelSin

*  Purpose:
*     Return sin( x + y ) for |x + y| <= pi/4, where "y" is the low part of
*     the reduced argument.
*/
   double z = x*x;
   double w = z*z;
   double ra = MA( z, 2.75573137070700676789e-06, -1.98412698298579493134e-04 );
   double rb = MA( z, 1.58969099521155010221e-10, -2.50507602534068634195e-08 );
   double r = use_fma ? VMATH_FMA( z, VMATH_FMA( w, rb, ra ),
                                   8.33333333332248946124e-03 ) :
              8.33333333332248946124e-03 + z*ra + z*w*rb;
   double v = z*x;
   double t = MA( z, MA( -v, r, 0.5*y ), -y );
   return x - MA( v, 1.66666666666666324348e-01, t );
}

static VMATH_INLINE double KernelCos( double x, double y, int use_fma ) {
/*
*  Name:
*     KernelCos

*  Purpose:
*     Return cos( x + y ) for |x + y| <= pi/4, where "y" is the low part of
*     the reduced argument.
*/
   double z = x*x;
   double w = z*z;
   double ra = MA( z, MA( z, 2.48015872894767294178e-05,
                          -1.38888888888741095749e-03 ),
                   4.16666666666666019037e-02 );
   double rb = MA( z, MA( z, -1.13596475577881948265e-11,
                          2.08757232129817482790e-09 ),
                   -2.75573143513906633035e-07 );
   double r = MA( z, ra, w*w*rb );
   double hz = 0.5*z;
   double u = 1.0 - hz;
   return u + ( ( ( 1.0 - u ) - hz ) + MA( z, r, -( x*y ) ) );
}

static VMATH_INLINE void SinCosKernel( double x, double *s, double *c,
                                       int use_fma ) {
/*
*  Name:
*     SinCosKernel

*  Purpose:
*     Return the sine and cosine of an angle in radians.

*  Description:
*     The results are within 1 ULP of the exact values, rounded, for an
*     argument accepted by SinCosCovers, and are not specified for any other.
*
*     The argument is reduced by the nearest multiple of pi/2, in three
*     parts. fdlibm takes the second and third rounds only when the first
*     cancels heavily, and its third round relies on the second subtraction
*     then being exact. Here every round is taken for every argument, and the
*     rounding error of each subtraction is carried by an exact sum instead,
*     which holds whether or not the subtraction cancels. Each product of the
*     quadrant number and a 33-bit part of pi/2 is exact, and so is "x" minus
*     the first.
*/
   double e2, e3, r3, e;
   double fnum = MA( x, INVPIO2, TOINT ) - TOINT;
   double r1 = MA( -fnum, PIO2_1, x );
   if( use_fma ) {

/* The second part need not be short, as the rounding error of its product can
   be found, so two parts are enough. */
      double w = fnum*PIO2_2F;
      double ew = VMATH_FMA( fnum, PIO2_2F, -w );
      r3 = TwoSum( r1, -w, &e2 );
      e = VMATH_FMA( -fnum, PIO2_3F, e2 - ew );
   } else {
      double r2 = TwoSum( r1, -( fnum*PIO2_2 ), &e2 );
      r3 = TwoSum( r2, -( fnum*PIO2_3 ), &e3 );
      e = ( e2 + e3 ) - fnum*PIO2_3T;
   }
   double y0 = r3 + e;
   double y1 = ( r3 - y0 ) + e;
   double ks = KernelSin( y0, y1, use_fma );
   double kc = KernelCos( y0, y1, use_fma );

/* The quadrant, as a floating-point number between -2 and 2 so that the
   selections can be vectorised. -1 is the same quadrant as 3, and -2 the
   same as 2. */
   double q = fnum - 4.0*( ( fnum*0.25 + TOINT ) - TOINT );
   double aq = fabs( q );
   *s = q == 0.0 ? ks : aq == 2.0 ? -ks : q == 1.0 ? kc : -kc;
   *c = q == 0.0 ? kc : aq == 2.0 ? -kc : q == 1.0 ? -ks : ks;
}

static VMATH_INLINE int SinCosCovers( double x ) {
/*
*  Name:
*     SinCosCovers

*  Purpose:
*     Is SinCosKernel valid for this argument?

*  Description:
*     Zero is not accepted because the reduction does not keep its sign.
*     Infinities and NaNs fail the test on the largest argument.
*/
   return x != 0.0 && fabs( x ) <= MAX_ARG;
}
#endif

static VMATH_INLINE double Atan2Value( double y, double x, int use_fma ) {
/*
*  Name:
*     Atan2Value

*  Purpose:
*     Return the arctangent of y/x in the quadrant of (x,y), for any
*     arguments.

*  Description:
*     The kernel is used if it accepts the arguments, and the platform's libm
*     otherwise.
*/
#if !VMATH_LIBM_ONLY
   if( Atan2Covers( y, x ) ) return Atan2Kernel( y, x, use_fma );
#else
   (void) use_fma;
#endif
   return atan2( y, x );
}

static VMATH_INLINE void SinCosValue( double x, double *s, double *c,
                                      int use_fma ) {
/*
*  Name:
*     SinCosValue

*  Purpose:
*     Return the sine and cosine of any angle in radians.

*  Description:
*     The kernel is used if it accepts the argument, and the platform's libm
*     otherwise. A zero is dealt with here, as a compiler may replace the
*     calls of sin and cos by one of a function that loses its sign: GCC uses
*     cexp on macOS.
*/
   if( x == 0.0 ) {
      *s = x;
      *c = 1.0;
      return;
   }
#if !VMATH_LIBM_ONLY
   if( SinCosCovers( x ) ) {
      SinCosKernel( x, s, c, use_fma );
      return;
   }
#else
   (void) use_fma;
#endif
   *s = sin( x );
   *c = cos( x );
}

static VMATH_INLINE int NearPole( double x, double y, double z ) {
/*
*  Name:
*     NearPole

*  Purpose:
*     Are "x" and "y" effectively zero compared with "z"?
*/
   double mxerr = fabs( 1000.0*z )*DBL_EPSILON;
   return ( fabs( x ) < mxerr ) & ( fabs( y ) < mxerr );
}

static VMATH_INLINE void SphPoint( double x, double y, double z,
                                   double polarlong, double *lon, double *lat,
                                   int use_fma ) {
/*
*  Name:
*     SphPoint

*  Purpose:
*     Convert one vector, with no bad values, to a longitude and latitude in
*     radians.

*  Description:
*     A vector at either pole is given the longitude "polarlong". Otherwise
*     this follows ERFA's eraC2s: the longitude is zero if x and y are, and
*     the latitude is zero if z is, whatever the signs of the zeros.
*
*     Each arctangent uses the kernel if its own arguments allow, so that a
*     coordinate which is zero does not make the other result depend on the
*     platform.
*
*     The arithmetic is that of the kernels in the caller's loop, so that a
*     point has the same result however it is found.
*/

/* This test is false for a vector that is entirely zero. */
   if( NearPole( x, y, z ) ) {
      *lon = polarlong;
      *lat = z < 0.0 ? -1.57079632679489661923 : 1.57079632679489661923;
   } else {
      double d2 = x*x + y*y;
      *lon = ( d2 == 0.0 ) ? 0.0 : Atan2Value( y, x, use_fma );
      *lat = ( z == 0.0 ) ? 0.0 : Atan2Value( z, sqrt( d2 ), use_fma );
   }
}

static VMATH_INLINE void CartPoint( double lon, double lat, double *x,
                                    double *y, double *z, int use_fma ) {
/*
*  Name:
*     CartPoint

*  Purpose:
*     Convert one longitude and latitude in radians to a unit vector.
*/
   double slon, clon, slat, clat;
   SinCosValue( lon, &slon, &clon, use_fma );
   SinCosValue( lat, &slat, &clat, use_fma );
   *x = clon*clat;
   *y = slon*clat;
   *z = slat;
}

/* Builds of the two functions above, for each value of "use_fma" that is
   given to the bodies of the block functions: 0 for no fused multiply-adds, 1
   for fused multiply-adds, and FMA_AVX2 for the same compiled for AVX2 and
   FMA. They are never inlined, so that a compiler cannot do their arithmetic
   before the caller's test for bad values. */
#define FMA_AVX2 2

static VMATH_NOINLINE void SphPointBase( double x, double y, double z,
                                         double polarlong, double *lon,
                                         double *lat, int use_fma ) {
   if( use_fma ) {
      SphPoint( x, y, z, polarlong, lon, lat, 1 );
   } else {
      SphPoint( x, y, z, polarlong, lon, lat, 0 );
   }
}

static VMATH_NOINLINE void CartPointBase( double lon, double lat, double *x,
                                          double *y, double *z, int use_fma ) {
   if( use_fma ) {
      CartPoint( lon, lat, x, y, z, 1 );
   } else {
      CartPoint( lon, lat, x, y, z, 0 );
   }
}

#if VMATH_USE_AVX2
static VMATH_NOINLINE VMATH_AVX2
void SphPointAvx2( double x, double y, double z, double polarlong,
                   double *lon, double *lat ) {
   SphPoint( x, y, z, polarlong, lon, lat, 1 );
}

static VMATH_NOINLINE VMATH_AVX2
void CartPointAvx2( double lon, double lat, double *x, double *y,
                    double *z ) {
   CartPoint( lon, lat, x, y, z, 1 );
}
#endif

static VMATH_INLINE void CartToSph( int n, double bad, double polarlong,
                                    const double *x, const double *y,
                                    const double *z, double *lon, double *lat,
                                    int use_fma ) {
/*
*  Name:
*     CartToSph

*  Purpose:
*     The body of astVmathCartToSph.

*  Description:
*     Any point that the kernels cannot deal with is replaced by a harmless
*     one while they are used, and then done again on its own. All the values
*     are held in local arrays until the end, so the output arrays may be the
*     input arrays.
*
*     "use_fma" is 0, 1 or FMA_AVX2, and should be a constant. FMA_AVX2 may
*     be used only in a function compiled for AVX2 and FMA.
*/
   double wlon[ AST__VMATH_BLOCK ], wlat[ AST__VMATH_BLOCK ];
   int i;

#if !VMATH_LIBM_ONLY
   double cx[ AST__VMATH_BLOCK ], cy[ AST__VMATH_BLOCK ];
   double cz[ AST__VMATH_BLOCK ];
   double wx[ AST__VMATH_BLOCK ], wy[ AST__VMATH_BLOCK ];
   double wz[ AST__VMATH_BLOCK ], wr[ AST__VMATH_BLOCK ];
   long long special[ AST__VMATH_BLOCK ];
   long long nspecial = 0;

/* Take a copy of each point, with any that has a bad or very large value
   replaced. A NaN fails the tests on size. This loop does no arithmetic, so
   that a compiler which is free to do arithmetic before the test that guards
   it never does any on a bad value, which could overflow. */
   for( i = 0; i < n; i++ ) {
      double xi = x[ i ], yi = y[ i ], zi = z[ i ];
      int ok = ( xi != bad ) & ( yi != bad ) & ( zi != bad ) &
               ( fabs( xi ) < TWO_511 ) & ( fabs( yi ) < TWO_511 ) &
               ( fabs( zi ) < TWO_511 );
      cx[ i ] = ok ? xi : 1.0;
      cy[ i ] = ok ? yi : 1.0;
      cz[ i ] = ok ? zi : 1.0;
      special[ i ] = !ok;
   }

/* Find and replace the other points that need special treatment. */
   for( i = 0; i < n; i++ ) {
      double xi = cx[ i ], yi = cy[ i ], zi = cz[ i ];
      double r = sqrt( xi*xi + yi*yi );
      int ok = ( NearPole( xi, yi, zi ) == 0 ) &
               Atan2InRange( fabs( yi ), fabs( xi ) ) &
               Atan2InRange( fabs( zi ), r );
      wx[ i ] = ok ? xi : 1.0;
      wy[ i ] = ok ? yi : 1.0;
      wz[ i ] = ok ? zi : 1.0;
      wr[ i ] = ok ? r : 1.0;
      special[ i ] |= !ok;
      nspecial += special[ i ];
   }

/* Transform every point, unless they are all special. Bad points often come
   in long runs. */
   if( nspecial < n ) {
      for( i = 0; i < n; i++ ) {
         wlon[ i ] = Atan2Kernel( wy[ i ], wx[ i ], use_fma );
      }
      for( i = 0; i < n; i++ ) {
         wlat[ i ] = Atan2Kernel( wz[ i ], wr[ i ], use_fma );
      }
   }

/* Do the special points again. */
   for( i = 0; nspecial > 0 && i < n; i++ ) {
      if( !special[ i ] ) continue;
      nspecial--;
#else
   for( i = 0; i < n; i++ ) {
#endif
      if( x[ i ] == bad || y[ i ] == bad || z[ i ] == bad ) {
         wlon[ i ] = bad;
         wlat[ i ] = bad;
      } else {
#if VMATH_USE_AVX2
         if( use_fma == FMA_AVX2 ) {
            SphPointAvx2( x[ i ], y[ i ], z[ i ], polarlong, wlon + i,
                          wlat + i );
            continue;
         }
#endif
         SphPointBase( x[ i ], y[ i ], z[ i ], polarlong, wlon + i, wlat + i,
                       use_fma );
      }
   }

   for( i = 0; i < n; i++ ) {
      lon[ i ] = wlon[ i ];
      lat[ i ] = wlat[ i ];
   }
}

static VMATH_INLINE void SphToCart( int n, double bad, const double *lon,
                                    const double *lat, double *x, double *y,
                                    double *z, int use_fma ) {
/*
*  Name:
*     SphToCart

*  Purpose:
*     The body of astVmathSphToCart.

*  Description:
*     This has the same structure as CartToSph.
*/
   double wx[ AST__VMATH_BLOCK ], wy[ AST__VMATH_BLOCK ];
   double wz[ AST__VMATH_BLOCK ];
   int i;

#if !VMATH_LIBM_ONLY
   double wlon[ AST__VMATH_BLOCK ], wlat[ AST__VMATH_BLOCK ];
   long long special[ AST__VMATH_BLOCK ];
   long long nspecial = 0;

/* Zero is replaced because the kernel does not keep its sign, and a bad
   value because it may not be used in arithmetic. NaNs fail the tests on
   size. */
   for( i = 0; i < n; i++ ) {
      double a = lon[ i ], b = lat[ i ];
      int ok = ( a != bad ) & ( b != bad ) & ( a != 0.0 ) & ( b != 0.0 ) &
               ( fabs( a ) <= MAX_ARG ) & ( fabs( b ) <= MAX_ARG );
      wlon[ i ] = ok ? a : 1.0;
      wlat[ i ] = ok ? b : 1.0;
      special[ i ] = !ok;
      nspecial += !ok;
   }

/* Transform every point, unless they are all special. */
   if( nspecial < n ) {
      for( i = 0; i < n; i++ ) {
         double slon, clon, slat, clat;
         SinCosKernel( wlon[ i ], &slon, &clon, use_fma );
         SinCosKernel( wlat[ i ], &slat, &clat, use_fma );
         wx[ i ] = clon*clat;
         wy[ i ] = slon*clat;
         wz[ i ] = slat;
      }
   }

/* Do the special points again. */
   for( i = 0; nspecial > 0 && i < n; i++ ) {
      if( !special[ i ] ) continue;
      nspecial--;
#else
   for( i = 0; i < n; i++ ) {
#endif
      if( lon[ i ] == bad || lat[ i ] == bad ) {
         wx[ i ] = bad;
         wy[ i ] = bad;
         wz[ i ] = bad;
      } else {
#if VMATH_USE_AVX2
         if( use_fma == FMA_AVX2 ) {
            CartPointAvx2( lon[ i ], lat[ i ], wx + i, wy + i, wz + i );
            continue;
         }
#endif
         CartPointBase( lon[ i ], lat[ i ], wx + i, wy + i, wz + i, use_fma );
      }
   }

   for( i = 0; i < n; i++ ) {
      x[ i ] = wx[ i ];
      y[ i ] = wy[ i ];
      z[ i ] = wz[ i ];
   }
}

/* The builds of the two block functions. Each has the body inlined in it, and
   so compiled for its own processors. To add another build, define a pair of
   functions like the "Avx2" ones, and choose it in astVmathCartToSph and
   astVmathSphToCart. */
static void CartToSphBase( int n, double bad, double polarlong,
                           const double *x, const double *y, const double *z,
                           double *lon, double *lat ) {
   CartToSph( n, bad, polarlong, x, y, z, lon, lat, VMATH_HAS_FMA );
}

static void SphToCartBase( int n, double bad, const double *lon,
                           const double *lat, double *x, double *y,
                           double *z ) {
   SphToCart( n, bad, lon, lat, x, y, z, VMATH_HAS_FMA );
}

#if VMATH_USE_AVX2
static VMATH_AVX2
void CartToSphAvx2( int n, double bad, double polarlong, const double *x,
                    const double *y, const double *z, double *lon,
                    double *lat ) {
   CartToSph( n, bad, polarlong, x, y, z, lon, lat, FMA_AVX2 );
}

static VMATH_AVX2
void SphToCartAvx2( int n, double bad, const double *lon, const double *lat,
                    double *x, double *y, double *z ) {
   SphToCart( n, bad, lon, lat, x, y, z, FMA_AVX2 );
}
#endif

#if VMATH_USE_AVX512
/* The special points are done one at a time, for which AVX-512 has nothing to
   offer, so these share the functions for AVX2 that do them. */
static VMATH_AVX512
void CartToSphAvx512( int n, double bad, double polarlong, const double *x,
                      const double *y, const double *z, double *lon,
                      double *lat ) {
   CartToSph( n, bad, polarlong, x, y, z, lon, lat, FMA_AVX2 );
}

static VMATH_AVX512
void SphToCartAvx512( int n, double bad, const double *lon,
                      const double *lat, double *x, double *y, double *z ) {
   SphToCart( n, bad, lon, lat, x, y, z, FMA_AVX2 );
}
#endif

void astVmathCartToSph( int n, double bad, double polarlong, const double *x,
                        const double *y, const double *z, double *lon,
                        double *lat ) {
/*
*  Name:
*     astVmathCartToSph

*  Purpose:
*     Convert a block of vectors to longitudes and latitudes in radians.

*  Parameters:
*     n
*        The number of points, which must be no more than AST__VMATH_BLOCK.
*     bad
*        The value that marks a bad coordinate. If any coordinate of a point
*        is bad, so are its longitude and latitude. Bad values are never used
*        in arithmetic.
*     polarlong
*        The longitude to give a point at either pole.
*     x, y, z
*        The coordinates of each vector, which need not be of unit length.
*     lon, lat
*        Returned holding the longitudes, from -pi to +pi, and latitudes.
*        These may be the same arrays as any of the inputs.

*  Notes:
*     - The results for a point do not depend on the other points or on the
*     number of points.
*     - A vector of zero length gives a longitude and latitude of zero.
*/
#if VMATH_USE_AVX512
   if( HaveAvx512() ) {
      CartToSphAvx512( n, bad, polarlong, x, y, z, lon, lat );
      return;
   }
#endif
#if VMATH_USE_AVX2
   if( HaveAvx2() ) {
      CartToSphAvx2( n, bad, polarlong, x, y, z, lon, lat );
      return;
   }
#endif
   CartToSphBase( n, bad, polarlong, x, y, z, lon, lat );
}

void astVmathSphToCart( int n, double bad, const double *lon,
                        const double *lat, double *x, double *y, double *z ) {
/*
*  Name:
*     astVmathSphToCart

*  Purpose:
*     Convert a block of longitudes and latitudes in radians to unit vectors.

*  Parameters:
*     n
*        The number of points, which must be no more than AST__VMATH_BLOCK.
*     bad
*        The value that marks a bad coordinate. If either coordinate of a
*        point is bad, so are all three outputs. Bad values are never used in
*        arithmetic.
*     lon, lat
*        The longitude and latitude of each point.
*     x, y, z
*        Returned holding the unit vectors. These may be the same arrays as
*        any of the inputs.

*  Notes:
*     - The results for a point do not depend on the other points or on the
*     number of points.
*/
#if VMATH_USE_AVX512
   if( HaveAvx512() ) {
      SphToCartAvx512( n, bad, lon, lat, x, y, z );
      return;
   }
#endif
#if VMATH_USE_AVX2
   if( HaveAvx2() ) {
      SphToCartAvx2( n, bad, lon, lat, x, y, z );
      return;
   }
#endif
   SphToCartBase( n, bad, lon, lat, x, y, z );
}
