/*
*+
*  Name:
*     vspline.c

*  Purpose:
*     The arithmetic of bivariate splines for blocks of points.

*  Description:
*     SplineMap uses these functions to evaluate two splines that have the
*     same knots, and their derivatives, and to take the steps of its
*     iterative inverse.
*
*     A point is evaluated in three stages. Its knot interval is found on
*     each axis. Then the B-splines that are not zero in that interval, of
*     which there are as many as the order of the spline, are found on each
*     axis by the Cox-de Boor recurrence, with their derivatives if these
*     are wanted. Last, the products of these with the coefficients that
*     apply are added up. Both splines, and all their derivatives, use the
*     same values from the first two stages.
*
*     The order of the operations is fixed, so that a point has the same
*     result wherever it is in a block. Where the MA macro is used, the
*     product and the sum are rounded once, by a fused multiply-add, on all
*     processors that have one, and these give the same results. On others
*     each is rounded, and results may differ in the last digits. The
*     argument "use_fma" of the functions below says which to do, and should
*     be a constant.

*  Notes:
*     - This file must be compiled with the options in AST_VMATH_FLAGS (see
*     CMakeLists.txt) or VMATH_CFLAGS (see configure.ac).
*     - It uses no other part of AST, so that a test program can include it.

*  Copyright:
*     Copyright (C) 2026 Association of Universities for Research in
*     Astronomy (AURA)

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
*     27-DEC-2026 (TIMJ):
*        Original version.
*-
*/

#if HAVE_CONFIG_H
#include <config.h>
#endif

#include "vspline.h"
#include "vmath_build.h"

#include <math.h>

/* Macros. */
/* ======= */

/* Short names. */
#define MAXK AST__VSPLINE_MAXK
#define BLOCK AST__VSPLINE_BLOCK

/* The number of knots on one axis that the B-splines of a point depend on,
   for the highest order. */
#define MAXKNOT ( 2*MAXK - 2 )

/* Functions. */
/* ========== */

static VMATH_INLINE int FindInterval( const double *t, int k, int n,
                                      double x, int hint ) {
/*
*  Name:
*     FindInterval

*  Purpose:
*     Find the knot interval that holds a position on one axis.

*  Description:
*     The returned index "i" is such that t[ i ] <= x < t[ i + 1 ]. At the
*     upper limit of the spline, t[ n ], it is the last interval that has a
*     width. The position must be from t[ k - 1 ] to t[ n ], and these must
*     differ. The interval "hint" is tried first. It has no effect on the
*     result.
*/
   int hi;
   int lo;

   if( x >= t[ hint ] && x < t[ hint + 1 ] ) return hint;

   if( x >= t[ n ] ) {
      lo = n - 1;
      while( t[ lo ] == t[ n ] ) lo--;
      return lo;
   }

   lo = k - 1;
   hi = n;
   while( hi - lo > 1 ) {
      int mid = ( lo + hi )/2;
      if( x < t[ mid ] ) {
         hi = mid;
      } else {
         lo = mid;
      }
   }
   return lo;
}

static VMATH_INLINE void Recur( int n, const double *restrict x,
                                const double *restrict lo,
                                const double *restrict hi,
                                double *restrict b, double *restrict saved,
                                double *restrict w, int use_fma ) {
/*
*  Name:
*     Recur

*  Purpose:
*     Do one step of the recurrence for the B-splines at each point.

*  Description:
*     On entry "b" is a B-spline of one order and "lo" and "hi" are the
*     knots between which it is not zero. It contributes to two B-splines
*     of the next order. "saved" has what the one before it contributed to
*     the first of these, which is completed and returned in "b". "saved" is
*     returned holding what it contributes to the second. "w" is returned
*     holding the B-spline divided by the distance between the knots.
*/
   int p;
   for( p = 0; p < n; p++ ) {
      const double q = b[ p ]/( hi[ p ] - lo[ p ] );
      b[ p ] = MA( hi[ p ] - x[ p ], q, saved[ p ] );
      saved[ p ] = ( x[ p ] - lo[ p ] )*q;
      w[ p ] = q;
   }
}

static VMATH_INLINE void Slope( int n, double factor,
                                const double *restrict w0,
                                const double *restrict w1,
                                double *restrict d ) {
/*
*  Name:
*     Slope

*  Purpose:
*     Find the derivative of a B-spline at each point, from the two of the
*     order below that contribute to it.
*/
   int p;
   for( p = 0; p < n; p++ ) d[ p ] = factor*( w0[ p ] - w1[ p ] );
}

static VMATH_INLINE void Basis( int n, int k, const double *t,
                                const int *restrict interval, const double *x,
                                int deriv, double (*b)[ BLOCK ],
                                double (*d)[ BLOCK ], int use_fma ) {
/*
*  Name:
*     Basis

*  Purpose:
*     Find the B-splines on one axis that are not zero at each point.

*  Parameters:
*     n
*        The number of points.
*     k
*        The order of the spline.
*     t
*        The knots.
*     interval
*        The knot interval that holds each point.
*     x
*        The position of each point.
*     deriv
*        Are derivatives needed?
*     b
*        Returned with element [r][p] holding the value at point "p" of the
*        B-spline that multiplies coefficient "interval[ p ] - k + 1 + r".
*     d
*        Returned holding the derivatives in the same way, if "deriv" is
*        non-zero.
*/
   double knot[ MAXKNOT ][ BLOCK ];
   double w[ MAXK + 1 ][ BLOCK ];
   double saved[ BLOCK ];
   int j;
   int p;
   int r;

/* Row "r" of "knot" is knot "r - k + 2" from the start of the interval. */
   for( r = 0; r < 2*k - 2; r++ ) {
      const double *tr = t - k + 2 + r;
      for( p = 0; p < n; p++ ) knot[ r ][ p ] = tr[ interval[ p ] ];
   }

/* Start with the B-spline of order one, and raise the order. */
   for( p = 0; p < n; p++ ) b[ 0 ][ p ] = 1.0;
   for( j = 1; j < k; j++ ) {
      for( p = 0; p < n; p++ ) saved[ p ] = 0.0;
      for( r = 0; r < j; r++ ) {
         Recur( n, x, knot[ r + k - 1 - j ], knot[ r + k - 1 ], b[ r ],
                saved, w[ r + 1 ], use_fma );
      }
      for( p = 0; p < n; p++ ) b[ j ][ p ] = saved[ p ];
   }

/* The last pass has left the values that give the derivatives in rows 1 to
   k-1 of "w". The rows on either side are zero. */
   if( deriv ) {
      for( p = 0; p < n; p++ ) w[ 0 ][ p ] = 0.0;
      for( p = 0; p < n; p++ ) w[ k ][ p ] = 0.0;
      for( r = 0; r < k; r++ ) Slope( n, k - 1, w[ r ], w[ r + 1 ], d[ r ] );
   }
}

static VMATH_INLINE double RowSum( int k, const double *c,
                                   double (*b)[ BLOCK ], int p,
                                   int use_fma ) {
/*
*  Name:
*     RowSum

*  Purpose:
*     Add up the products of the "k" coefficients in a row with the values
*     of the B-splines, or their derivatives, at point "p".
*/
   double sum = c[ 0 ]*b[ 0 ][ p ];
   if( k > 1 ) sum = MA( c[ 1 ], b[ 1 ][ p ], sum );
   if( k == 3 ) {
      sum = MA( c[ 2 ], b[ 2 ][ p ], sum );
   } else if( k > 3 ) {
      sum += MA( c[ 3 ], b[ 3 ][ p ], c[ 2 ]*b[ 2 ][ p ] );
   }
   if( k == 5 ) {
      sum = MA( c[ 4 ], b[ 4 ][ p ], sum );
   } else if( k > 5 ) {
      sum += MA( c[ 5 ], b[ 5 ][ p ], c[ 4 ]*b[ 4 ][ p ] );
   }
   return sum;
}

static VMATH_INLINE void EvalKernel( const AstVspline *spline, int kx, int ky,
                                     int n, const double *x, const double *y,
                                     int deriv, double *const *out,
                                     int use_fma ) {
/*
*  Name:
*     EvalKernel

*  Purpose:
*     Evaluate two splines at each point of a block. See astVsplineEval.

*  Description:
*     The orders are given as arguments, so that a call with constants is
*     compiled for those orders alone.
*/
   const int nx = spline->nx;
   double bx[ MAXK ][ BLOCK ];
   double by[ MAXK ][ BLOCK ];
   double dx[ MAXK ][ BLOCK ];
   double dy[ MAXK ][ BLOCK ];
   int ix[ BLOCK ];
   int iy[ BLOCK ];
   int i;
   int p;
   int r;

/* Find the knot intervals. Neighbouring points are often in the same one. */
   i = kx - 1;
   for( p = 0; p < n; p++ ) {
      i = FindInterval( spline->tx, kx, nx, x[ p ], i );
      ix[ p ] = i;
   }
   i = ky - 1;
   for( p = 0; p < n; p++ ) {
      i = FindInterval( spline->ty, ky, spline->ny, y[ p ], i );
      iy[ p ] = i;
   }

/* Find the B-splines on each axis. */
   Basis( n, kx, spline->tx, ix, x, deriv, bx, dx, use_fma );
   Basis( n, ky, spline->ty, iy, y, deriv, by, dy, use_fma );

/* Add up the coefficients that apply to each point: along x first, and then
   over the rows. */
   for( p = 0; p < n; p++ ) {
      const int first = ix[ p ] - kx + 1 + nx*( iy[ p ] - ky + 1 );
      const double *cu = spline->cu + first;
      const double *cv = spline->cv + first;
      double s;
      double su;
      double sv;

      su = by[ 0 ][ p ]*RowSum( kx, cu, bx, p, use_fma );
      sv = by[ 0 ][ p ]*RowSum( kx, cv, bx, p, use_fma );
      if( !deriv ) {
         for( r = 1; r < ky; r++ ) {
            su = MA( by[ r ][ p ],
                     RowSum( kx, cu + r*nx, bx, p, use_fma ), su );
            sv = MA( by[ r ][ p ],
                     RowSum( kx, cv + r*nx, bx, p, use_fma ), sv );
         }

      } else {
         double ux;
         double uy;
         double vx;
         double vy;

         ux = by[ 0 ][ p ]*RowSum( kx, cu, dx, p, use_fma );
         vx = by[ 0 ][ p ]*RowSum( kx, cv, dx, p, use_fma );
         uy = dy[ 0 ][ p ]*RowSum( kx, cu, bx, p, use_fma );
         vy = dy[ 0 ][ p ]*RowSum( kx, cv, bx, p, use_fma );
         for( r = 1; r < ky; r++ ) {
            s = RowSum( kx, cu + r*nx, bx, p, use_fma );
            su = MA( by[ r ][ p ], s, su );
            uy = MA( dy[ r ][ p ], s, uy );
            s = RowSum( kx, cv + r*nx, bx, p, use_fma );
            sv = MA( by[ r ][ p ], s, sv );
            vy = MA( dy[ r ][ p ], s, vy );
            ux = MA( by[ r ][ p ],
                     RowSum( kx, cu + r*nx, dx, p, use_fma ), ux );
            vx = MA( by[ r ][ p ],
                     RowSum( kx, cv + r*nx, dx, p, use_fma ), vx );
         }
         out[ 2 ][ p ] = ux;
         out[ 3 ][ p ] = uy;
         out[ 4 ][ p ] = vx;
         out[ 5 ][ p ] = vy;
      }
      out[ 0 ][ p ] = su;
      out[ 1 ][ p ] = sv;
   }
}

static void EvalAny( const AstVspline *spline, int n, const double *x,
                     const double *y, int deriv, double *const *out ) {
/*
*  Name:
*     EvalAny

*  Purpose:
*     Do as astVsplineEval does, on any processor, for splines of any order.
*/
   EvalKernel( spline, spline->kx, spline->ky, n, x, y, deriv, out,
               VMATH_HAS_FMA );
}

static VMATH_INLINE void EvalCubic( const AstVspline *spline, int n,
                                    const double *x, const double *y,
                                    int deriv, double *const *out,
                                    int use_fma ) {
/*
*  Name:
*     EvalCubic

*  Purpose:
*     Do as astVsplineEval does, for splines of order four on both axes.
*/
   if( deriv ) {
      EvalKernel( spline, 4, 4, n, x, y, 1, out, use_fma );
   } else {
      EvalKernel( spline, 4, 4, n, x, y, 0, out, use_fma );
   }
}

static void EvalBase( const AstVspline *spline, int n, const double *x,
                      const double *y, int deriv, double *const *out ) {
/*
*  Name:
*     EvalBase

*  Purpose:
*     Do as astVsplineEval does, on any processor.
*/
   if( spline->kx == 4 && spline->ky == 4 ) {
      EvalCubic( spline, n, x, y, deriv, out, VMATH_HAS_FMA );
   } else {
      EvalAny( spline, n, x, y, deriv, out );
   }
}

/* The builds for particular x86-64 processors. */
#if VMATH_USE_AVX2
static VMATH_AVX2
void EvalAvx2( const AstVspline *spline, int n, const double *x,
               const double *y, int deriv, double *const *out ) {
   if( spline->kx == 4 && spline->ky == 4 ) {
      EvalCubic( spline, n, x, y, deriv, out, 1 );
   } else {
      EvalKernel( spline, spline->kx, spline->ky, n, x, y, deriv, out, 1 );
   }
}
#endif

#if VMATH_USE_AVX512
static VMATH_AVX512
void EvalAvx512( const AstVspline *spline, int n, const double *x,
                 const double *y, int deriv, double *const *out ) {
   if( spline->kx == 4 && spline->ky == 4 ) {
      EvalCubic( spline, n, x, y, deriv, out, 1 );
   } else {
      EvalKernel( spline, spline->kx, spline->ky, n, x, y, deriv, out, 1 );
   }
}
#endif

void astVsplineEval( const AstVspline *spline, int n, const double *x,
                     const double *y, int deriv, double *const *out ) {
/*
*  Name:
*     astVsplineEval

*  Purpose:
*     Evaluate two splines at each point of a block.

*  Parameters:
*     spline
*        The splines, u and v. The first and last knots of the area they
*        cover, "kx - 1" and "nx" of "tx" and "ky - 1" and "ny" of "ty",
*        must not be equal.
*     n
*        The number of points, from one to AST__VSPLINE_BLOCK.
*     x
*        The position of each point on the first axis, which must be from
*        tx[ kx - 1 ] to tx[ nx ].
*     y
*        The position of each point on the second axis, which must be from
*        ty[ ky - 1 ] to ty[ ny ].
*     deriv
*        Are derivatives needed?
*     out
*        Pointers to arrays that are returned holding, at each point, u and
*        v and, if "deriv" is non-zero, du/dx, du/dy, dv/dx and dv/dy. If it
*        is zero, there need only be two. They must not overlap each other,
*        or "x" and "y".

*  Notes:
*     - A knot belongs to the interval above it, so that is where the values
*     at a repeated knot come from. Those at the upper limit of an axis are
*     the limits from below.
*/
#if VMATH_USE_AVX512
   if( HaveAvx512() ) {
      EvalAvx512( spline, n, x, y, deriv, out );
      return;
   }
#endif
#if VMATH_USE_AVX2
   if( HaveAvx2() ) {
      EvalAvx2( spline, n, x, y, deriv, out );
      return;
   }
#endif
   EvalBase( spline, n, x, y, deriv, out );
}

void astVsplineGuess( int n, const double *want, const double *got,
                      double *guess ) {
/*
*  Name:
*     astVsplineGuess

*  Purpose:
*     Estimate the position at which a spline has a wanted value.

*  Description:
*     The spline is taken to add a small displacement to a position, which
*     hardly changes over that distance. "got" is its value at the position
*     "want" on each axis, so the displacement is their difference.

*  Parameters:
*     n
*        The number of points.
*     want
*        The wanted value at each point.
*     got
*        The value at that position.
*     guess
*        Returned holding the estimate. It can be one of the other arrays.
*/
   int p;
   for( p = 0; p < n; p++ ) guess[ p ] = 2.0*want[ p ] - got[ p ];
}

void astVsplineStep( int n, const double *const *f, double dettol,
                     double minsum, double maxsum, double *dx, double *dy,
                     int *solved ) {
/*
*  Name:
*     astVsplineStep

*  Purpose:
*     Find the step at each point that removes a residual.

*  Description:
*     This solves two linear equations at each point, by the formulae that
*     astMtrSolveVec uses, if that can be done safely.

*  Parameters:
*     n
*        The number of points.
*     f
*        Pointers to six arrays, laid out like the output of
*        astVsplineEval, holding the residuals in u and v, and then du/dx,
*        du/dy, dv/dx and dv/dy.
*     dettol
*        The smallest usable determinant, as a fraction of the sum of the
*        absolute values of its two terms.
*     minsum
*        The value that this sum must exceed.
*     maxsum
*        The value that it must be less than.
*     dx
*        Returned holding the step on the first axis at each point.
*     dy
*        Returned holding the step on the second axis.
*     solved
*        Returned holding one if the equations for a point have been solved,
*        or zero if they are outside those limits, or not finite. The step
*        then has no meaning.
*/
   int p;
   for( p = 0; p < n; p++ ) {
      const double p0 = f[ 2 ][ p ]*f[ 5 ][ p ];
      const double p1 = f[ 3 ][ p ]*f[ 4 ][ p ];
      const double sum = fabs( p0 ) + fabs( p1 );
      const double det = p0 - p1;
      dx[ p ] = ( f[ 5 ][ p ]*f[ 0 ][ p ] - f[ 3 ][ p ]*f[ 1 ][ p ] )/det;
      dy[ p ] = ( f[ 2 ][ p ]*f[ 1 ][ p ] - f[ 4 ][ p ]*f[ 0 ][ p ] )/det;
      solved[ p ] = ( sum > minsum && sum < maxsum &&
                      fabs( det ) > dettol*sum );
   }
}
