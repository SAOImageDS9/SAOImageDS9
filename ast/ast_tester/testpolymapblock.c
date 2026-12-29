/*
*  Name:
*     testpolymapblock

*  Purpose:
*     Check that a PolyMap gives the same results however many points it
*     transforms at once.

*  Description:
*     A PolyMap evaluates eight or more points in blocks, with the loop
*     over points innermost, and fewer points one at a time. The two loops
*     must agree bit for bit, so this test transforms the same points in
*     one call and in calls of fewer than eight points and compares the
*     results exactly. It covers:
*
*       - a degree-2 two-dimensional PolyMap over several blocks, with a
*         partial final block;
*       - the same with bad inputs scattered through the points, including
*         at the first and last point of a block, and the rule that an
*         output is bad only if one of its terms uses a non-zero power of
*         the bad input;
*       - terms with a zero power in each position, and terms with up to
*         five factors;
*       - calls that must raise no floating-point exception, whatever the
*         bad values in them;
*       - blocks in which every point has a bad input, whose terms are not
*         added up across the block;
*       - a PolyMap with three inputs whose third input is never used, with
*         bad values in that input, and a one-dimensional PolyMap;
*       - a bad coefficient, which makes its output bad at every point and
*         leaves the other output alone;
*       - the inverse coefficients, through the Invert attribute;
*       - the iterative inverse, which applies the forward transformation to
*         every point at once;
*       - the iterative inverse after the PolyMap has been used, copied, read
*         back, inverted twice and unlocked, and with points that are bad or
*         have no solution;
*       - the iterative inverse of enough points for several batches, with
*         such points either side of the edges of a batch;
*       - the position returned by the iterative inverse with one, two and
*         three axes, with outputs of ordinary size and very small ones;
*       - a PolyMap and a ChebyMap that have no terms, as read from a dump;
*       - a ChebyMap, whose powers are Chebyshev polynomials formed for a
*         block by its own method (testchebymapblock covers it fully);
*       - exactly eight and seven points, either side of the threshold;
*       - a transformation in place, with the output arrays the same arrays
*         as the inputs, which must equal the transformation out of place;
*       - the iterative inverse of a PolyMap and a ChebyMap, with output
*         arrays that are, or overlap, the input arrays.

*     Each comparison also checks that the single call raises no overflow or
*     invalid floating-point exception that the small calls do not.

*  Notes:
*     - This is a native C test with no Fortran original.
*     - Public C API only.
*/

#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "ast.h"

#define MAXPOINT 24100
#define MAXAXES 5

/* Degree-2 two-dimensional PolyMap, 10 terms: the SIP-like distortion of a
   Roman WCS. Rows are { coeff, output (1-based), power of x, power of y }. */
static const double POLY2[ 10*4 ] = {
    0.11034133, 1, 1, 0,
   -3.0e-8,     1, 2, 0,
    3.4168e-4,  1, 0, 1,
   -1.0e-8,     1, 0, 2,
    1.4e-7,     1, 1, 1,
    3.1436e-4,  2, 1, 0,
    7.0e-8,     2, 2, 0,
    0.10828278, 2, 0, 1,
    2.1e-7,     2, 0, 2,
   -2.0e-8,     2, 1, 1
};

/* Two outputs of two inputs: the first uses both inputs, the second uses
   only the second input, so a bad first input leaves it good. */
static const double DEP[ 5*4 ] = {
    0.5,  1, 0, 0,
    1.25, 1, 1, 0,
    1.0,  1, 0, 1,
    2.0,  2, 0, 1,
   -0.5,  2, 0, 2
};

/* Two outputs of three inputs, with powers up to four and the third input
   unused. */
static const double THREE[ 6*5 ] = {
    1.0,    1, 1, 0, 0,
    2.0e-3, 1, 2, 1, 0,
   -1.0e-9, 1, 4, 0, 0,
    3.0,    2, 0, 1, 0,
    5.0e-4, 2, 1, 2, 0,
    7.0e-7, 2, 0, 3, 0
};

/* One output of one input, a cubic. */
static const double CUBIC[ 4*3 ] = {
    1.0,   1, 0,
    0.5,   1, 1,
   -0.01,  1, 2,
    1.0e-4, 1, 3
};

/* A linear transformation and its exact inverse, for the inverse
   coefficients and the Invert attribute. */
static const double LIN_F[ 4*4 ] = {
    2.0, 1, 1, 0,
    1.0, 1, 0, 1,
    0.0, 2, 1, 0,
    4.0, 2, 0, 1
};
static const double LIN_I[ 4*4 ] = {
    0.5,   1, 1, 0,
   -0.125, 1, 0, 1,
    0.0,   2, 1, 0,
    0.25,  2, 0, 1
};

/* The forward transformation whose iterative inverse is tested: a mild
   quadratic distortion of the identity. */
static const double QUAD[ 6*4 ] = {
    1.0,    1, 1, 0,
    1.0e-5, 1, 2, 0,
    2.0e-5, 1, 1, 1,
    1.0,    2, 0, 1,
   -1.5e-5, 2, 0, 2,
    1.0e-5, 2, 1, 1
};

static int nfail = 0;

static void fail( const char *what ) {
   fprintf( stderr, "testpolymapblock: %s\n", what );
   nfail++;
}

/* A deterministic sequence of values in [lo,hi). */
static unsigned long long seed = 42ULL;
static double uniform( double lo, double hi ) {
   seed = seed*6364136223846793005ULL + 1442695040888963407ULL;
   return lo + ( hi - lo )*( (double)( seed >> 11 )/9007199254740992.0 );
}

static void fill( double *a, int n, double lo, double hi ) {
   for( int i = 0; i < n; i++ ) a[ i ] = uniform( lo, hi );
}

/* Transform "npoint" points through "map" in calls of at most "chunk"
   points each. */
static void tran_chunked( AstMapping *map, int npoint, int nin,
                          const double **in, int forward, int nout,
                          double **out, int chunk ) {
   const double *cin[ MAXAXES ];
   double *cout[ MAXAXES ];
   for( int start = 0; start < npoint; start += chunk ) {
      int n = npoint - start < chunk ? npoint - start : chunk;
      for( int i = 0; i < nin; i++ ) cin[ i ] = in[ i ] + start;
      for( int i = 0; i < nout; i++ ) cout[ i ] = out[ i ] + start;
      astTranP( map, n, nin, cin, forward, nout, cout );
   }
}

/* Return 1 if two arrays hold the same bits. */
static int same_bits( const double *a, const double *b, int n ) {
   return memcmp( a, b, (size_t) n*sizeof( double ) ) == 0;
}

/* The floating-point exceptions that a program may choose to trap. */
#if defined(FE_OVERFLOW) && defined(FE_INVALID)
#define TRAPS ( FE_OVERFLOW | FE_INVALID )
#else
#define TRAPS 0
#endif

/* Transform "npoint" points through "map" in one call and in calls of
   "chunk" points, and check that every output agrees bit for bit and that
   the one call raises no floating-point exception that the others do not,
   as arithmetic on the AST__BAD flag value could. The
   one-call results are left in "out". */
static void check_agree( const char *what, AstMapping *map, int npoint,
                         int nin, const double **in, int forward, int nout,
                         double **out, int chunk ) {
   static double ref[ MAXAXES ][ MAXPOINT ];
   double *pref[ MAXAXES ];
   char msg[ 200 ];

   for( int i = 0; i < nout; i++ ) pref[ i ] = ref[ i ];
   feclearexcept( TRAPS );
   astTranP( map, npoint, nin, in, forward, nout, out );
   int raised = fetestexcept( TRAPS );
   feclearexcept( TRAPS );
   tran_chunked( map, npoint, nin, in, forward, nout, pref, chunk );
   if( raised & ~fetestexcept( TRAPS ) ) {
      snprintf( msg, sizeof msg, "%s: one call raised a floating-point "
                "exception that small calls did not", what );
      fail( msg );
   }
   if( !astOK ) {
      snprintf( msg, sizeof msg, "%s: transformation failed", what );
      fail( msg );
      astClearStatus;
      return;
   }
   for( int i = 0; i < nout; i++ ) {
      if( !same_bits( out[ i ], ref[ i ], npoint ) ) {
         snprintf( msg, sizeof msg, "%s: output %d differs between one call "
                   "of %d points and calls of %d", what, i + 1, npoint,
                   chunk );
         fail( msg );
      }
   }
}

/* The degree-2 PolyMap over several blocks, then with bad inputs. */
static void test_poly2( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 1030;
   AstPolyMap *pm = astPolyMap( 2, 2, 10, POLY2, 0, NULL, " " );

   fill( x, np, -2048.0, 2048.0 );
   fill( y, np, -2048.0, 2048.0 );
   check_agree( "poly2", (AstMapping *) pm, np, 2, in, 1, 2, out, 7 );

/* Bad inputs scattered through the points and at the edges of the blocks
   of 256 points. */
   for( int i = 0; i < np; i++ ) {
      if( i % 7 == 0 ) x[ i ] = AST__BAD;
      if( i % 11 == 0 ) y[ i ] = AST__BAD;
   }
   x[ 255 ] = AST__BAD;
   y[ 256 ] = AST__BAD;
   x[ 511 ] = AST__BAD;
   x[ np - 1 ] = AST__BAD;
   check_agree( "poly2 with bad inputs", (AstMapping *) pm, np, 2, in, 1, 2,
                out, 7 );
   for( int i = 0; i < np; i++ ) {
      int bad = ( x[ i ] == AST__BAD || y[ i ] == AST__BAD );
      if( ( o1[ i ] == AST__BAD ) != bad || ( o2[ i ] == AST__BAD ) != bad ) {
         fail( "poly2 with bad inputs: an output is bad where no input is, "
               "or good where one is" );
         break;
      }
   }
   pm = astAnnul( pm );
}

/* An output that uses no power of a bad input stays good. */
static void test_dependence( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   static double g1[ MAXPOINT ], g2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   double *good[ 2 ] = { g1, g2 };
   int np = 600;
   AstPolyMap *pm = astPolyMap( 2, 2, 5, DEP, 0, NULL, " " );

   fill( x, np, -10.0, 10.0 );
   fill( y, np, -10.0, 10.0 );
   astTranP( pm, np, 2, in, 1, 2, good );
   for( int i = 0; i < np; i += 5 ) x[ i ] = AST__BAD;
   y[ 300 ] = AST__BAD;
   check_agree( "dependence", (AstMapping *) pm, np, 2, in, 1, 2, out, 7 );
   for( int i = 0; i < np; i++ ) {
      if( ( o1[ i ] == AST__BAD ) != ( x[ i ] == AST__BAD || y[ i ] == AST__BAD ) ) {
         fail( "dependence: the first output does not follow its inputs" );
         break;
      }
      if( ( o2[ i ] == AST__BAD ) != ( y[ i ] == AST__BAD ) ) {
         fail( "dependence: the second output, which uses only the second "
               "input, does not follow it" );
         break;
      }
      if( o2[ i ] != AST__BAD && !same_bits( o2 + i, g2 + i, 1 ) ) {
         fail( "dependence: a bad first input changed the second output" );
         break;
      }
   }
   pm = astAnnul( pm );
}

/* Terms in which the last, the first or every input has a zero power, with
   coefficients that are not exact, so that a zero power that was multiplied
   by rather than left out would change the rounding of the sum. */
static void test_zero_powers( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   static const double coeff[ 8*4 ] = {
      1.0/3.0, 1, 1, 0,
      1.0/7.0, 1, 0, 1,
      0.1,     1, 2, 0,
      0.3,     1, 0, 0,
      0.3,     2, 0, 0,
      0.1,     2, 0, 1,
      1.0/7.0, 2, 1, 0,
      1.0/3.0, 2, 1, 1
   };
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 600;
   AstPolyMap *pm = astPolyMap( 2, 2, 8, coeff, 0, NULL, " " );

   fill( x, np, -10.0, 10.0 );
   fill( y, np, -10.0, 10.0 );
   check_agree( "zero powers", (AstMapping *) pm, np, 2, in, 1, 2, out, 7 );
   pm = astAnnul( pm );
}

/* Blocks in which every point has a bad input: the first block of 256
   points, the third, where it is the first input of one point and the second
   input of the next, and the partial last block. The second output uses only
   the second input, so it stays good where only the first input is bad, and
   its values show that every point of such a block was evaluated. */
static void test_bad_blocks( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 1000;
   AstPolyMap *pm = astPolyMap( 2, 2, 5, DEP, 0, NULL, " " );

   fill( x, np, -10.0, 10.0 );
   fill( y, np, -10.0, 10.0 );
   for( int i = 0; i < np; i++ ) {
      if( i/256 == 1 ) continue;
      if( i/256 == 2 && i % 2 ) {
         y[ i ] = AST__BAD;
      } else {
         x[ i ] = AST__BAD;
      }
   }
   check_agree( "bad blocks", (AstMapping *) pm, np, 2, in, 1, 2, out, 7 );
   for( int i = 0; i < np; i++ ) {
      if( ( o1[ i ] == AST__BAD ) != ( x[ i ] == AST__BAD || y[ i ] == AST__BAD ) ) {
         fail( "bad blocks: the first output does not follow its inputs" );
         break;
      }
      if( ( o2[ i ] == AST__BAD ) != ( y[ i ] == AST__BAD ) ) {
         fail( "bad blocks: the second output, which uses only the second "
               "input, does not follow it" );
         break;
      }
   }
   pm = astAnnul( pm );
}

/* Three inputs, the third unused and full of bad values; and one input. */
static void test_shapes( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], z[ MAXPOINT ];
   static double o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 3 ] = { x, y, z };
   double *out[ 2 ] = { o1, o2 };
   int np = 700;
   AstPolyMap *pm = astPolyMap( 3, 2, 6, THREE, 0, NULL, " " );

   fill( x, np, -100.0, 100.0 );
   fill( y, np, -100.0, 100.0 );
   for( int i = 0; i < np; i++ ) z[ i ] = ( i % 3 ) ? AST__BAD : 1.0;
   check_agree( "three inputs", (AstMapping *) pm, np, 3, in, 1, 2, out, 7 );
   for( int i = 0; i < np; i++ ) {
      if( o1[ i ] == AST__BAD || o2[ i ] == AST__BAD ) {
         fail( "three inputs: a bad value in an unused input made an "
               "output bad" );
         break;
      }
   }
   pm = astAnnul( pm );

   pm = astPolyMap( 1, 1, 4, CUBIC, 0, NULL, " " );
   x[ 17 ] = AST__BAD;
   check_agree( "cubic", (AstMapping *) pm, np, 1, in, 1, 1, out, 5 );
   if( o1[ 17 ] != AST__BAD || o1[ 18 ] == AST__BAD ) {
      fail( "cubic: bad values are not where the bad input is" );
   }
   pm = astAnnul( pm );
}

/* A bad coefficient makes its output bad everywhere and only there. */
static void test_bad_coefficient( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   double coeff[ 5*4 ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 300;
   AstPolyMap *pm;

   memcpy( coeff, DEP, sizeof coeff );
   coeff[ 4*4 ] = AST__BAD;         /* the y*y term of the second output */
   pm = astPolyMap( 2, 2, 5, coeff, 0, NULL, " " );
   if( !astOK ) {
      astClearStatus;
      fprintf( stderr, "testpolymapblock: a PolyMap cannot be given a bad "
               "coefficient, so that case is not tested\n" );
      return;
   }
   fill( x, np, -10.0, 10.0 );
   fill( y, np, -10.0, 10.0 );
   check_agree( "bad coefficient", (AstMapping *) pm, np, 2, in, 1, 2, out,
                7 );
   for( int i = 0; i < np; i++ ) {
      if( o2[ i ] != AST__BAD || o1[ i ] == AST__BAD ) {
         fail( "bad coefficient: the second output is not bad everywhere, "
               "or the first is bad" );
         break;
      }
   }
   pm = astAnnul( pm );
}

/* Five inputs, and terms with one to five factors. */
static void test_many_inputs( void ) {
   static double x[ 5 ][ MAXPOINT ], o1[ MAXPOINT ];
   static const double coeff[ 7*7 ] = {
      1.0/3.0, 1, 1, 0, 0, 0, 0,
      1.0/7.0, 1, 0, 1, 0, 2, 0,
      0.1,     1, 1, 0, 1, 0, 1,
      0.3,     1, 1, 2, 0, 1, 1,
      0.7,     1, 1, 1, 1, 1, 0,
      1.1,     1, 2, 1, 3, 1, 1,
      0.9,     1, 0, 0, 0, 0, 0
   };
   const double *in[ 5 ] = { x[ 0 ], x[ 1 ], x[ 2 ], x[ 3 ], x[ 4 ] };
   double *out[ 1 ] = { o1 };
   int np = 600;
   AstPolyMap *pm = astPolyMap( 5, 1, 7, coeff, 0, NULL, " " );

   for( int i = 0; i < 5; i++ ) fill( x[ i ], np, -2.0, 2.0 );
   x[ 4 ][ 50 ] = AST__BAD;
   check_agree( "five inputs", (AstMapping *) pm, np, 5, in, 1, 1, out, 7 );
   if( o1[ 50 ] != AST__BAD || o1[ 51 ] == AST__BAD ) {
      fail( "five inputs: bad values are not where the bad input is" );
   }
   pm = astAnnul( pm );
}

/* Transform "npoint" points in calls of 1, 7 and "npoint" points, and check
   that none raises a floating-point exception. */
static void check_quiet( const char *what, AstMapping *map, int npoint,
                         const double **in, double **out ) {
   int chunk[ 3 ] = { 1, 7, 0 };
   char msg[ 200 ];
   chunk[ 2 ] = npoint;
   for( int i = 0; i < 3; i++ ) {
      feclearexcept( TRAPS );
      tran_chunked( map, npoint, 2, in, 1, 2, out, chunk[ i ] );
      if( fetestexcept( TRAPS ) ) {
         snprintf( msg, sizeof msg, "%s: a call of %d points raised a "
                   "floating-point exception", what, chunk[ i ] );
         fail( msg );
      }
   }
}

/* Bad values are never used in arithmetic. */
static void test_quiet( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   double coeff[ 5*4 ];
   int np = 600;
   AstPolyMap *pm = astPolyMap( 2, 2, 10, POLY2, 0, NULL, " " );

   fill( x, np, -10.0, 10.0 );
   fill( y, np, -10.0, 10.0 );
   for( int i = 0; i < np; i += 3 ) x[ i ] = AST__BAD;
   for( int i = 0; i < np; i += 5 ) y[ i ] = AST__BAD;
   check_quiet( "bad inputs", (AstMapping *) pm, np, in, out );
   pm = astAnnul( pm );

   memcpy( coeff, DEP, sizeof coeff );
   coeff[ 4*4 ] = AST__BAD;
   pm = astPolyMap( 2, 2, 5, coeff, 0, NULL, " " );
   check_quiet( "bad inputs and coefficient", (AstMapping *) pm, np, in, out );
   pm = astAnnul( pm );
}

/* The inverse coefficients, through the Invert attribute, and the
   iterative inverse. */
static void test_inverses( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 600;
   AstPolyMap *pm;

   fill( x, np, -1000.0, 1000.0 );
   fill( y, np, -1000.0, 1000.0 );
   x[ 100 ] = AST__BAD;

   pm = astPolyMap( 2, 2, 4, LIN_F, 4, LIN_I, " " );
   check_agree( "inverse coefficients", (AstMapping *) pm, np, 2, in, 0, 2,
                out, 7 );
   astInvert( pm );
   check_agree( "inverted PolyMap", (AstMapping *) pm, np, 2, in, 1, 2, out,
                7 );
   if( fabs( o1[ 0 ] - ( 0.5*x[ 0 ] - 0.125*y[ 0 ] ) ) > 1.0e-9 ) {
      fail( "inverted PolyMap: the inverse coefficients were not used" );
   }
   pm = astAnnul( pm );

   pm = astPolyMap( 2, 2, 6, QUAD, 0, NULL, " " );
   if( !astGetI( pm, "IterInverse" ) ) {
      fail( "iterative inverse: IterInverse is not on by default" );
   }
   check_agree( "iterative inverse", (AstMapping *) pm, np, 2, in, 0, 2, out,
                7 );
   if( o1[ 100 ] != AST__BAD || o1[ 101 ] == AST__BAD ) {
      fail( "iterative inverse: bad values are not where the bad input is" );
   }
   pm = astAnnul( pm );
}

/* The iterative inverse returns to the original position with one, two and
   three axes. With the smallest outputs the determinant of the equations is
   too small to be formed directly. */
static void test_round_trip( void ) {
   static const double unit[ 3 ] = { 1.0, 1.0e-120, 1.0e-250 };
   static double x[ 3 ][ MAXPOINT ], y[ 3 ][ MAXPOINT ], z[ 3 ][ MAXPOINT ];
   const double *in[ 3 ] = { x[ 0 ], x[ 1 ], x[ 2 ] };
   const double *mid_in[ 3 ] = { y[ 0 ], y[ 1 ], y[ 2 ] };
   double *mid[ 3 ] = { y[ 0 ], y[ 1 ], y[ 2 ] };
   double *out[ 3 ] = { z[ 0 ], z[ 1 ], z[ 2 ] };
   int np = 600;

   for( int i = 0; i < 3; i++ ) fill( x[ i ], np, -100.0, 100.0 );

   for( int nax = 1; nax <= 3; nax++ ) {
      for( int iunit = 0; iunit < 3; iunit++ ) {

/* Each output is a multiple of its own input, plus a little of the next
   input (or of its own, with one axis) and of its own square. */
         double coeff[ 9*5 ] = { 0.0 };
         double *pc = coeff;
         for( int i = 0; i < nax; i++ ) {
            *(pc++) = 1.5*unit[ iunit ];
            *(pc++) = i + 1;
            pc[ i ] = 1;
            pc += nax;
            *(pc++) = 0.25*unit[ iunit ];
            *(pc++) = i + 1;
            pc[ ( i + 1 ) % nax ] = 1;
            pc += nax;
            *(pc++) = 1.0e-4*unit[ iunit ];
            *(pc++) = i + 1;
            pc[ i ] = 2;
            pc += nax;
         }
         AstPolyMap *pm = astPolyMap( nax, nax, 3*nax, coeff, 0, NULL,
                                      "NiterInverse=20,TolInverse=1.0E-10" );
         astTranP( pm, np, nax, in, 1, nax, mid );
         astTranP( pm, np, nax, mid_in, 0, nax, out );
         for( int i = 0; i < nax && astOK; i++ ) {
            for( int k = 0; k < np; k++ ) {
               if( !( fabs( z[ i ][ k ] - x[ i ][ k ] ) <= 1.0e-9 ) ) {
                  printf( "axes %d, unit %g, axis %d, point %d: %.17g not "
                          "%.17g\n", nax, unit[ iunit ], i, k, z[ i ][ k ],
                          x[ i ][ k ] );
                  fail( "round trip: the inverse is not accurate" );
                  break;
               }
            }
         }
         pm = astAnnul( pm );
      }
   }
}

/* The iterative inverse gives the same bits after the PolyMap has been used,
   copied, dumped and read back, inverted twice, and unlocked and locked. */
static void test_inverse_after_use( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   static double r1[ MAXPOINT ], r2[ MAXPOINT ];
   static const char *what[ 5 ] = { "again", "copy", "read back",
                                    "inverted twice", "unlocked and locked" };
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   double *ref[ 2 ] = { r1, r2 };
   int np = 600;
   char msg[ 200 ];
   AstPolyMap *map = astPolyMap( 2, 2, 6, QUAD, 0, NULL, " " );

   fill( x, np, -500.0, 500.0 );
   fill( y, np, -500.0, 500.0 );
   astTranP( map, np, 2, in, 0, 2, ref );
   for( int i = 0; i < 5; i++ ) {
      AstPolyMap *other = astClone( map );
      if( i == 1 ) {
         other = astAnnul( other );
         other = astCopy( map );
      } else if( i == 2 ) {
         char *dump = astToString( map );
         other = astAnnul( other );
         other = astFromString( dump );
         dump = astFree( dump );
      } else if( i == 3 ) {
         astInvert( other );
         astTranP( other, np, 2, in, 1, 2, out );
         if( !same_bits( o1, r1, np ) || !same_bits( o2, r2, np ) ) {
            fail( "inverse after use: Invert changes the inverse" );
         }
         astInvert( other );
      } else if( i == 4 ) {
         astUnlock( other, 1 );
         astLock( other, 1 );
      }
      astTranP( other, np, 2, in, 0, 2, out );
      if( !astOK || !same_bits( o1, r1, np ) || !same_bits( o2, r2, np ) ) {
         snprintf( msg, sizeof msg, "inverse after use: %s: different "
                   "results", what[ i ] );
         fail( msg );
      }
      other = astAnnul( other );
   }
   map = astAnnul( map );
}

/* Points that are bad, or have no solution, do not affect the others. */
static void test_inverse_failures( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 600;
   AstPolyMap *map = astPolyMap( 2, 2, 6, QUAD, 0, NULL, " " );

   for( int i = 0; i < np; i++ ) x[ i ] = y[ i ] = AST__BAD;
   check_agree( "all bad", (AstMapping *) map, np, 2, in, 0, 2, out, 1 );
   for( int i = 0; i < np; i++ ) {
      if( o1[ i ] != AST__BAD || o2[ i ] != AST__BAD ) {
         fail( "all bad: a result is good" );
         break;
      }
   }

   fill( x, np, -500.0, 500.0 );
   fill( y, np, -500.0, 500.0 );
   for( int i = 0; i < np; i += 10 ) x[ i ] = -1.0e6;
   check_agree( "no solution", (AstMapping *) map, np, 2, in, 0, 2, out, 1 );

/* A PolyMap returns the last iterate where the iteration does not converge,
   so nothing says that those points have failed, but the others are good. */
   for( int i = 0; i < np; i++ ) {
      if( i % 10 && ( o1[ i ] == AST__BAD || o2[ i ] == AST__BAD ) ) {
         fail( "no solution: a point that has one is bad" );
         break;
      }
   }
   map = astAnnul( map );
}

/* An iterative inverse is done in batches of 12000 points. The points either
   side of the edges of a batch, the last few of an incomplete batch, and
   those that share a batch with a point that is bad or has no solution, must
   all get the results that they get in small calls. */
static void test_inverse_batches( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const int sizes[ 5 ] = { 11999, 12000, 12001, 24000, 24011 };
   const double lbnd[ 2 ] = { -600.0, -600.0 };
   const double ubnd[ 2 ] = { 600.0, 600.0 };
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   for( int k = 0; k < 2; k++ ) {
      const char *what = k ? "ChebyMap batches" : "PolyMap batches";
      double hi = k ? 0.9 : 500.0;
      AstMapping *map = k ?
         (AstMapping *) astChebyMap( 2, 2, 6, QUAD, 0, NULL, lbnd, ubnd, NULL,
                                     NULL, "IterInverse=1" ) :
         (AstMapping *) astPolyMap( 2, 2, 6, QUAD, 0, NULL, " " );
      fill( x, MAXPOINT, -hi, hi );
      fill( y, MAXPOINT, -hi, hi );
      x[ 11998 ] = AST__BAD;
      y[ 12001 ] = -1.0e6;
      y[ 23999 ] = AST__BAD;
      x[ 24009 ] = 1.0e6;
      for( int i = 0; i < 5; i++ ) {
         check_agree( what, map, sizes[ i ], 2, in, 0, 2, out, 7 );
      }
      for( int i = 0; i < 24011; i++ ) {
         int bad = ( o1[ i ] == AST__BAD || o2[ i ] == AST__BAD );
         if( i == 12001 || i == 24009 ) continue;
         if( bad != ( i == 11998 || i == 23999 ) ) {
            fail( "inverse batches: bad values are not where the bad inputs "
                  "are" );
            break;
         }
      }
      map = astAnnul( map );
   }
}

/* A PolyMap or ChebyMap read from a dump may have a forward transformation
   with no terms, which is zero everywhere. No point has an inverse, other
   than one that the initial guess already solves. */
static void test_no_terms( void ) {
   static const char *dump[ 2 ] = {
      " Begin PolyMap\n Nin = 1\n IsA Mapping\n MPF1 = 1\n NCF1 = 0\n"
      " IterInv = 1\n End PolyMap\n",
      " Begin ChebyMap\n Nin = 1\n IsA Mapping\n MPF1 = 1\n NCF1 = 0\n"
      " IterInv = 1\n IsA PolyMap\n FSCL1 = 1\n FOFF1 = 0\n"
      " End ChebyMap\n"
   };
   for( int i = 0; i < 2; i++ ) {
      double x[ 2 ] = { 0.25, 0.5 }, y[ 2 ] = { 1.0, 1.0 };
      AstMapping *map = astFromString( dump[ i ] );
      if( map ) astTran1( map, 2, x, 1, y );
      if( !astOK || y[ 0 ] != 0.0 || y[ 1 ] != 0.0 ) {
         fail( "no terms: the forward transformation is not zero" );
      }
      if( map ) astTran1( map, 2, x, 0, y );
      if( !astOK || y[ 0 ] != AST__BAD || y[ 1 ] != AST__BAD ) {
         fail( "no terms: the inverse is not bad" );
      }
      if( !astOK ) astClearStatus;
      if( map ) map = astAnnul( map );
   }
}

/* A ChebyMap forms its Chebyshev powers for a block through its own
   method; the two paths must still agree. */
static void test_chebymap( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double lbnd[ 2 ] = { -2048.0, -2048.0 };
   const double ubnd[ 2 ] = { 2048.0, 2048.0 };
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 600;
   AstChebyMap *cm = astChebyMap( 2, 2, 10, POLY2, 0, NULL, lbnd, ubnd,
                                  NULL, NULL, " " );

   fill( x, np, -2048.0, 2048.0 );
   fill( y, np, -2048.0, 2048.0 );
   x[ 8 ] = AST__BAD;
   check_agree( "ChebyMap", (AstMapping *) cm, np, 2, in, 1, 2, out, 7 );
   cm = astAnnul( cm );
}

/* Either side of the threshold between the two loops. */
static void test_threshold( void ) {
   static double x[ 8 ], y[ 8 ], o1[ 8 ], o2[ 8 ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   AstPolyMap *pm = astPolyMap( 2, 2, 10, POLY2, 0, NULL, " " );

   fill( x, 8, -2048.0, 2048.0 );
   fill( y, 8, -2048.0, 2048.0 );
   check_agree( "eight points", (AstMapping *) pm, 8, 2, in, 1, 2, out, 1 );
   check_agree( "seven points", (AstMapping *) pm, 7, 2, in, 1, 2, out, 1 );
   pm = astAnnul( pm );
}

/* Transforming in place must give the same results as out of place. */
static void test_in_place( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   static double x2[ MAXPOINT ], y2[ MAXPOINT ];
   int np = 600;
   AstPolyMap *pm = astPolyMap( 2, 2, 10, POLY2, 0, NULL, " " );

   fill( x, np, -2048.0, 2048.0 );
   fill( y, np, -2048.0, 2048.0 );
   y[ 300 ] = AST__BAD;
   memcpy( x2, x, sizeof x );
   memcpy( y2, y, sizeof y );
   astTran2( pm, np, x, y, 1, o1, o2 );
   astTran2( pm, np, x2, y2, 1, x2, y2 );
   if( !astOK ) {
      fail( "in place: transformation failed" );
      astClearStatus;
   } else if( !same_bits( x2, o1, np ) || !same_bits( y2, o2, np ) ) {
      fail( "in place: the results differ from the transformation out of "
            "place" );
   }
   pm = astAnnul( pm );
}

/* An iterative inverse must give the same results when its output arrays
   are its input arrays, are those arrays in another order, or overlap them
   in part. */
static void test_inverse_in_place( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   static double x2[ MAXPOINT + 1 ], y2[ MAXPOINT + 1 ];
   const double coeff[ 4*4 ] = { 1.0, 1, 1, 0,   0.001, 1, 2, 0,
                                 1.0, 2, 0, 1,   0.001, 2, 1, 1 };
   const double lbnd[ 2 ] = { -10.0, -10.0 };
   const double ubnd[ 2 ] = { 10.0, 10.0 };
   const int np[ 3 ] = { 5, 600, MAXPOINT };
   const char *name[ 3 ] = { "the same arrays", "swapped arrays",
                             "overlapping arrays" };
   AstMapping *map[ 2 ];

   map[ 0 ] = (AstMapping *) astPolyMap( 2, 2, 4, coeff, 0, NULL,
                                         "IterInverse=1" );
   map[ 1 ] = (AstMapping *) astChebyMap( 2, 2, 4, coeff, 0, NULL, lbnd, ubnd,
                                          NULL, NULL, "IterInverse=1" );
   for( int m = 0; m < 2; m++ ) {
      for( int k = 0; k < 3; k++ ) {
         size_t size = np[ k ]*sizeof( double );
         fill( x, np[ k ], -0.9, 0.9 );
         fill( y, np[ k ], -0.8, 0.8 );
         y[ 3 ] = AST__BAD;
         astTran2( map[ m ], np[ k ], x, y, 0, o1, o2 );
         for( int i = 0; i < 3; i++ ) {
            double *px = ( i == 1 ) ? y2 : x2;
            double *py = ( i == 1 ) ? x2 : y2;
            if( i == 2 ) {
               px++;
               py++;
            }
            memcpy( x2, x, size );
            memcpy( y2, y, size );
            astTran2( map[ m ], np[ k ], x2, y2, 0, px, py );
            if( !astOK ) {
               fail( "inverse in place: transformation failed" );
               astClearStatus;
            } else if( !same_bits( px, o1, np[ k ] ) ||
                       !same_bits( py, o2, np[ k ] ) ) {
               fprintf( stderr, "%s, %d points, %s: ",
                        m ? "ChebyMap" : "PolyMap", np[ k ], name[ i ] );
               fail( "inverse in place: the results differ from the "
                     "transformation out of place" );
            }
         }
      }
      map[ m ] = astAnnul( map[ m ] );
   }
}

int main( void ) {
   int status = 0;

   astWatch( &status );
   astBegin;

   test_poly2();
   test_dependence();
   test_zero_powers();
   test_many_inputs();
   test_quiet();
   test_bad_blocks();
   test_shapes();
   test_bad_coefficient();
   test_inverses();
   test_round_trip();
   test_inverse_after_use();
   test_inverse_failures();
   test_inverse_batches();
   test_no_terms();
   test_chebymap();
   test_threshold();
   test_in_place();
   test_inverse_in_place();

   if( !astOK ) {
      fail( "an AST error was left set" );
      astClearStatus;
   }

   astEnd;
   astFlushMemory( 1 );

   if( nfail == 0 ) {
      printf( " All PolyMap block tests passed\n" );
   } else {
      printf( "%d PolyMap block tests failed\n", nfail );
   }
   return nfail ? 1 : 0;
}
