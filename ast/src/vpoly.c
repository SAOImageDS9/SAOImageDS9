/*
*  Name:
*     vpoly.c

*  Purpose:
*     The arithmetic of polynomials, in loops that a compiler can vectorise.

*  Description:
*     The functions in this file form the powers, or Chebyshev values, of
*     the inputs of a polynomial and add up its terms. Those for a block of
*     points have the loop over points innermost, with no branches and no
*     calls to other functions, so that a compiler can vectorise it. There
*     is a function for one point to match each of them, which gives the same
*     bits.
*
*     Every product and every sum is rounded. No fused multiply-add is used,
*     so all processors give the same results, if they are finite, whatever
*     the compiler.
*
*     On x86-64 the functions for a block are compiled three times, for any
*     processor, for those with AVX2 and for those with AVX-512 as well, and
*     the choice is made when they are used.

*  Notes:
*     - The arithmetic must be done exactly as it is written, as in vmath.c,
*     and the build systems give this file the same compiler options.
*     - This file uses no other part of AST, not even the inherited status,
*     so that a test program can include it.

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
*     26-DEC-2026 (TIMJ):
*        Original version.
*/

/* Include files. */
/* ============== */
#if HAVE_CONFIG_H
#include <config.h>
#endif

#include "vpoly.h"
#include "vmath_build.h"

#include <stddef.h>

/* Functions. */
/* ========== */
/* The pointers to rows are "restrict" since no row overlaps another, or the
   output, which lets a compiler vectorise the loops without testing for it. */

static VMATH_INLINE void PowersRow( int n, const double *restrict x,
                                    const double *restrict prev,
                                    double *restrict next ) {
/*
*  Name:
*     PowersRow

*  Purpose:
*     Form one power of an input at each point from the power below it.
*/
   int i;
   for( i = 0; i < n; i++ ) next[ i ] = prev[ i ]*x[ i ];
}

static VMATH_INLINE void PowersKernel( int n, int mxpow, int stride,
                                       double *rows ) {
/*
*  Name:
*     PowersKernel

*  Purpose:
*     Form the powers of an input from the second up. See astVpolyPowers.
*/
   const double *x = rows + stride;
   double *prev = rows + stride;
   int ip;
   for( ip = 2; ip <= mxpow; ip++ ) {
      PowersRow( n, x, prev, prev + stride );
      prev += stride;
   }
}

static VMATH_INLINE void ChebyRow( int n, const double *restrict x,
                                   const double *restrict prev2,
                                   const double *restrict prev,
                                   double *restrict next ) {
/*
*  Name:
*     ChebyRow

*  Purpose:
*     Form one Chebyshev value of an input at each point from the two below
*     it.
*/
   int i;
   for( i = 0; i < n; i++ ) {
      next[ i ] = 2.0*x[ i ]*prev[ i ] - prev2[ i ];
   }
}

static VMATH_INLINE void ChebyKernel( int n, int mxpow, int stride,
                                      double *rows ) {
/*
*  Name:
*     ChebyKernel

*  Purpose:
*     Form the Chebyshev values of an input from the second degree up. See
*     astVpolyCheby.
*/
   const double *x = rows + stride;
   double *prev = rows + stride;
   int ip;
   for( ip = 2; ip <= mxpow; ip++ ) {
      ChebyRow( n, x, prev - stride, prev, prev + stride );
      prev += stride;
   }
}

static VMATH_INLINE void ScaleKernel( int n, double scale, double offset,
                                      double *x ) {
/*
*  Name:
*     ScaleKernel

*  Purpose:
*     Scale and shift an input. See astVpolyScale.
*/
   int i;
   for( i = 0; i < n; i++ ) x[ i ] = x[ i ]*scale + offset;
}

static VMATH_INLINE void Add0( int n, double c, double *restrict out ) {
/*
*  Name:
*     Add0

*  Purpose:
*     Add a constant to a sum at each point.
*/
   int i;
   for( i = 0; i < n; i++ ) out[ i ] += c;
}

static VMATH_INLINE void Add1( int n, double c, const double *restrict f1,
                               double *restrict out ) {
/*
*  Name:
*     Add1

*  Purpose:
*     Add a term with one factor to a sum at each point.
*/
   int i;
   for( i = 0; i < n; i++ ) out[ i ] += c*f1[ i ];
}

static VMATH_INLINE void Add2( int n, double c, const double *restrict f1,
                               const double *restrict f2,
                               double *restrict out ) {
/*
*  Name:
*     Add2

*  Purpose:
*     Add a term with two factors to a sum at each point.
*/
   int i;
   for( i = 0; i < n; i++ ) out[ i ] += c*f1[ i ]*f2[ i ];
}

static VMATH_INLINE void Add3( int n, double c, const double *restrict f1,
                               const double *restrict f2,
                               const double *restrict f3,
                               double *restrict out ) {
/*
*  Name:
*     Add3

*  Purpose:
*     Add a term with three factors to a sum at each point.
*/
   int i;
   for( i = 0; i < n; i++ ) out[ i ] += c*f1[ i ]*f2[ i ]*f3[ i ];
}

static VMATH_INLINE void AddPair( int n, double c, int nf,
                                  const double *restrict f1,
                                  const double *restrict f2, double d,
                                  int ng, const double *restrict g1,
                                  const double *restrict g2,
                                  double *restrict out ) {
/*
*  Name:
*     AddPair

*  Purpose:
*     Add two terms, the first with "nf" factors and the second with "ng",
*     to a sum at each point.

*  Description:
*     This gives the bits of two calls of Add1 or Add2, but reads and writes
*     the sum once. "nf" and "ng" must be constants equal to one or two, so
*     that the tests are not compiled.
*/
   int i;
   for( i = 0; i < n; i++ ) {
      double sum = out[ i ] + ( nf == 1 ? c*f1[ i ] : c*f1[ i ]*f2[ i ] );
      out[ i ] = sum + ( ng == 1 ? d*g1[ i ] : d*g1[ i ]*g2[ i ] );
   }
}

static VMATH_INLINE void Product3( int n, double c, const double *restrict f1,
                                   const double *restrict f2,
                                   const double *restrict f3,
                                   double *restrict work ) {
/*
*  Name:
*     Product3

*  Purpose:
*     Form the product of a coefficient and three factors at each point.
*/
   int i;
   for( i = 0; i < n; i++ ) work[ i ] = c*f1[ i ]*f2[ i ]*f3[ i ];
}

static VMATH_INLINE void Multiply( int n, const double *restrict f,
                                   double *restrict work ) {
/*
*  Name:
*     Multiply

*  Purpose:
*     Multiply a product by one more factor at each point.
*/
   int i;
   for( i = 0; i < n; i++ ) work[ i ] *= f[ i ];
}

static VMATH_INLINE void AddProduct( int n, const double *restrict work,
                                     const double *restrict f,
                                     double *restrict out ) {
/*
*  Name:
*     AddProduct

*  Purpose:
*     Add a product, times its last factor, to a sum at each point.
*/
   int i;
   for( i = 0; i < n; i++ ) out[ i ] += work[ i ]*f[ i ];
}

static VMATH_INLINE int Factors( int ncoord, const int *pw,
                                 double *const *rows, int stride,
                                 const double **f, int *next ) {
/*
*  Name:
*     Factors

*  Purpose:
*     Find the rows of the first factors of a term, up to four of them.

*  Description:
*     The factors are the inputs whose power "pw" is not zero. Their number
*     is returned, and "*next" is the first input not looked at.
*/
   int nf = 0;
   int i;
   for( i = 0; i < ncoord && nf < 4; i++ ) {
      if( pw[ i ] > 0 ) f[ nf++ ] = rows[ i ] + (long) pw[ i ]*stride;
   }
   *next = i;
   return nf;
}

static VMATH_INLINE void SumKernel( int n, int ncoord, int nterm,
                                    const double *coeff, int *const *power,
                                    double *const *rows, int stride,
                                    double *out ) {
/*
*  Name:
*     SumKernel

*  Purpose:
*     Add up the terms of an output. See astVpolySum.

*  Description:
*     A term with up to three factors is added in one pass over the points,
*     and two neighbours with one or two factors each in a pass between them.
*     A term with more forms its product in a work array first.
*/
   double work[ AST__VPOLY_BLOCK ];
   int i;
   int k;

   for( i = 0; i < n; i++ ) out[ i ] = 0.0;

   for( k = 0; k < nterm; k++ ) {
      const int *pw = power[ k ];
      const double *f[ 4 ] = { NULL, NULL, NULL, NULL };
      const double *g[ 4 ] = { NULL, NULL, NULL, NULL };
      double c = coeff[ k ];
      int nf = Factors( ncoord, pw, rows, stride, f, &i );
      int ng = 0;

/* If this term has one or two factors, see if the next has too. */
      if( ( nf == 1 || nf == 2 ) && k + 1 < nterm ) {
         int j;
         ng = Factors( ncoord, power[ k + 1 ], rows, stride, g, &j );
      }
      if( ng == 1 || ng == 2 ) {
         double d = coeff[ ++k ];
         if( nf == 1 && ng == 1 ) {
            AddPair( n, c, 1, f[ 0 ], f[ 1 ], d, 1, g[ 0 ], g[ 1 ], out );
         } else if( nf == 1 ) {
            AddPair( n, c, 1, f[ 0 ], f[ 1 ], d, 2, g[ 0 ], g[ 1 ], out );
         } else if( ng == 1 ) {
            AddPair( n, c, 2, f[ 0 ], f[ 1 ], d, 1, g[ 0 ], g[ 1 ], out );
         } else {
            AddPair( n, c, 2, f[ 0 ], f[ 1 ], d, 2, g[ 0 ], g[ 1 ], out );
         }

      } else if( nf == 0 ) {
         Add0( n, c, out );
      } else if( nf == 1 ) {
         Add1( n, c, f[ 0 ], out );
      } else if( nf == 2 ) {
         Add2( n, c, f[ 0 ], f[ 1 ], out );
      } else if( nf == 3 ) {
         Add3( n, c, f[ 0 ], f[ 1 ], f[ 2 ], out );

/* The last factor found is kept back, as the one that turns out to be the
   last of all goes with the addition. */
      } else {
         const double *pending = f[ 3 ];
         Product3( n, c, f[ 0 ], f[ 1 ], f[ 2 ], work );
         for( ; i < ncoord; i++ ) {
            if( pw[ i ] > 0 ) {
               Multiply( n, pending, work );
               pending = rows[ i ] + (long) pw[ i ]*stride;
            }
         }
         AddProduct( n, work, pending, out );
      }
   }
}

/* The builds for particular x86-64 processors. */
#if VMATH_USE_AVX2
static VMATH_AVX2
void PowersAvx2( int n, int mxpow, int stride, double *rows ) {
   PowersKernel( n, mxpow, stride, rows );
}

static VMATH_AVX2
void ChebyAvx2( int n, int mxpow, int stride, double *rows ) {
   ChebyKernel( n, mxpow, stride, rows );
}

static VMATH_AVX2
void ScaleAvx2( int n, double scale, double offset, double *x ) {
   ScaleKernel( n, scale, offset, x );
}

static VMATH_AVX2
void SumAvx2( int n, int ncoord, int nterm, const double *coeff,
              int *const *power, double *const *rows, int stride,
              double *out ) {
   SumKernel( n, ncoord, nterm, coeff, power, rows, stride, out );
}
#endif

#if VMATH_USE_AVX512
static VMATH_AVX512
void PowersAvx512( int n, int mxpow, int stride, double *rows ) {
   PowersKernel( n, mxpow, stride, rows );
}

static VMATH_AVX512
void ChebyAvx512( int n, int mxpow, int stride, double *rows ) {
   ChebyKernel( n, mxpow, stride, rows );
}

static VMATH_AVX512
void ScaleAvx512( int n, double scale, double offset, double *x ) {
   ScaleKernel( n, scale, offset, x );
}

static VMATH_AVX512
void SumAvx512( int n, int ncoord, int nterm, const double *coeff,
                int *const *power, double *const *rows, int stride,
                double *out ) {
   SumKernel( n, ncoord, nterm, coeff, power, rows, stride, out );
}
#endif

void astVpolyPowers( int n, int mxpow, int stride, double *rows ) {
/*
*  Name:
*     astVpolyPowers

*  Purpose:
*     Form the powers of one input at each point of a block.

*  Parameters:
*     n
*        The number of points, which must be no more than AST__VPOLY_BLOCK.
*     mxpow
*        The highest power to form.
*     stride
*        The number of elements between the start of one row and the next,
*        which must be at least "n".
*     rows
*        Rows of "n" values, row "p" holding power "p" of the input at each
*        point. Rows 0 and 1 must hold 1.0 and the input on entry, and are
*        not changed. Rows 2 to "mxpow" are filled, each power being the one
*        below it times the input.
*/
#if VMATH_USE_AVX512
   if( HaveAvx512() ) {
      PowersAvx512( n, mxpow, stride, rows );
      return;
   }
#endif
#if VMATH_USE_AVX2
   if( HaveAvx2() ) {
      PowersAvx2( n, mxpow, stride, rows );
      return;
   }
#endif
   PowersKernel( n, mxpow, stride, rows );
}

void astVpolyCheby( int n, int mxpow, int stride, double *rows ) {
/*
*  Name:
*     astVpolyCheby

*  Purpose:
*     Form the Chebyshev values of one input at each point of a block.

*  Description:
*     This is like astVpolyPowers, but row "p" holds the Chebyshev
*     polynomial of the first kind of degree "p" at the input. It uses the
*     recurrence T(n+1) = 2*x*T(n) - T(n-1).
*/
#if VMATH_USE_AVX512
   if( HaveAvx512() ) {
      ChebyAvx512( n, mxpow, stride, rows );
      return;
   }
#endif
#if VMATH_USE_AVX2
   if( HaveAvx2() ) {
      ChebyAvx2( n, mxpow, stride, rows );
      return;
   }
#endif
   ChebyKernel( n, mxpow, stride, rows );
}

void astVpolyScale( int n, double scale, double offset, double *x ) {
/*
*  Name:
*     astVpolyScale

*  Purpose:
*     Replace each of a block of values by x*scale + offset.
*/
#if VMATH_USE_AVX512
   if( HaveAvx512() ) {
      ScaleAvx512( n, scale, offset, x );
      return;
   }
#endif
#if VMATH_USE_AVX2
   if( HaveAvx2() ) {
      ScaleAvx2( n, scale, offset, x );
      return;
   }
#endif
   ScaleKernel( n, scale, offset, x );
}

void astVpolySum( int n, int ncoord, int nterm, const double *coeff,
                  int *const *power, double *const *rows, int stride,
                  double *out ) {
/*
*  Name:
*     astVpolySum

*  Purpose:
*     Add up the terms of one output of a polynomial at each point of a
*     block.

*  Parameters:
*     n
*        The number of points, which must be no more than AST__VPOLY_BLOCK.
*     ncoord
*        The number of inputs.
*     nterm
*        The number of terms. The sum of none is zero.
*     coeff
*        The coefficient of each term. None may be bad.
*     power
*        For each term, a pointer to the power of each input.
*     rows
*        For each input, a pointer to its rows of powers or Chebyshev values
*        (see astVpolyPowers).
*     stride
*        The number of elements between the start of one row and the next.
*     out
*        Returned holding the sum at each point. It must not overlap the
*        rows.
*/
#if VMATH_USE_AVX512
   if( HaveAvx512() ) {
      SumAvx512( n, ncoord, nterm, coeff, power, rows, stride, out );
      return;
   }
#endif
#if VMATH_USE_AVX2
   if( HaveAvx2() ) {
      SumAvx2( n, ncoord, nterm, coeff, power, rows, stride, out );
      return;
   }
#endif
   SumKernel( n, ncoord, nterm, coeff, power, rows, stride, out );
}

void astVpolyPowers1( int mxpow, double *powers ) {
/*
*  Name:
*     astVpolyPowers1

*  Purpose:
*     Do as astVpolyPowers does for one point: "powers[ p ]" is power "p".
*/
   double x = powers[ 1 ];
   int ip;
   for( ip = 2; ip <= mxpow; ip++ ) powers[ ip ] = powers[ ip - 1 ]*x;
}

void astVpolyCheby1( int mxpow, double *powers ) {
/*
*  Name:
*     astVpolyCheby1

*  Purpose:
*     Do as astVpolyCheby does for one point: "powers[ p ]" is the value of
*     degree "p".
*/
   double x2 = 2.0*powers[ 1 ];
   int ip;
   for( ip = 2; ip <= mxpow; ip++ ) {
      powers[ ip ] = x2*powers[ ip - 1 ] - powers[ ip - 2 ];
   }
}

double astVpolyScale1( double x, double scale, double offset ) {
/*
*  Name:
*     astVpolyScale1

*  Purpose:
*     Return x*scale + offset, as astVpolyScale gives it.
*/
   return x*scale + offset;
}

double astVpolySum1( int ncoord, int nterm, const double *coeff,
                     int *const *power, double *const *powers ) {
/*
*  Name:
*     astVpolySum1

*  Purpose:
*     Return the sum that astVpolySum gives, for one point: "powers[ i ]"
*     points to the powers of input "i" at the point.
*/
   double sum = 0.0;
   int i;
   int k;

/* A zero power is 1.0, and changes nothing. */
   for( k = 0; k < nterm; k++ ) {
      const int *pw = power[ k ];
      double t = coeff[ k ];
      for( i = 0; i < ncoord; i++ ) t *= powers[ i ][ pw[ i ] ];
      sum += t;
   }
   return sum;
}
