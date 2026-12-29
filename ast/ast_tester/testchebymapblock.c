/*
*  Name:
*     testchebymapblock

*  Purpose:
*     Check that a ChebyMap gives the same results however many points it
*     transforms at once.

*  Description:
*     A ChebyMap evaluates eight or more points in blocks, forming the
*     Chebyshev polynomials of each input at every point of a block before
*     accumulating the terms, and fewer points one at a time. A point
*     outside the box, or with a bad input, is evaluated again one at a
*     time after its block. The two loops must agree bit for bit, so this
*     test transforms the same points in one call and in calls of fewer
*     than eight points and compares the results exactly. It covers:
*
*       - a degree-3 two-dimensional ChebyMap over several blocks, with a
*         partial final block, then with bad inputs at the first and last
*         point and either side of a block boundary;
*       - points outside the box, a point exactly on the edge of the box,
*         which is inside, a NaN input, which is outside, and an output
*         that uses no power of an input that is outside the box, which
*         stays good;
*       - the edges of boxes whose scales and offsets are not exact, and the
*         inverse there;
*       - calls that must raise no floating-point exception, whatever the
*         bad values in them;
*       - blocks in which every point is outside the box or has a bad input,
*         whose terms are not added up across the block;
*       - three inputs and two outputs with the third input unused and
*         holding bad and out-of-box values, two inputs and one output,
*         and one input and one output;
*       - a legacy ChebyMap read from a dump without its scales and
*         offsets, whose powers are plain powers;
*       - the inverse coefficients, directly and through the Invert
*         attribute;
*       - the iterative inverse, which applies the forward transformation
*         to every point at once;
*       - the iterative inverse after the ChebyMap has been used, copied, read
*         back, inverted twice and unlocked, and with points that are bad or
*         have no solution;
*       - exactly eight and seven points, either side of the threshold;
*       - a transformation in place, with the output arrays the same arrays
*         as the inputs, which must equal the transformation out of place.

*     Each comparison also checks that the single call raises no overflow or
*     invalid floating-point exception that the small calls do not.

*  Notes:
*     - This is a native C test with no Fortran original.
*     - Public C API only.
*/

#include <ctype.h>
#include <fenv.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "ast.h"

#define MAXPOINT 1100
#define MAXAXES 3

/* The half-width of the box of the degree-3 ChebyMap. */
#define BOX 2048.0

/* Degree-3 two-dimensional ChebyMap, 12 terms: a slightly distorted
   rotation of a 4096-pixel square. Rows are { coeff, output (1-based),
   power of x, power of y }. */
static const double CHEBY3[ 12*4 ] = {
   -1024.0, 1, 1, 0,
   -1773.6, 1, 0, 1,
    0.9,    1, 2, 0,
   -0.4,    1, 1, 1,
    0.3,    1, 0, 2,
    0.05,   1, 3, 0,
   -1773.6, 2, 1, 0,
    1024.0, 2, 0, 1,
   -0.7,    2, 2, 0,
    0.2,    2, 1, 1,
    0.6,    2, 0, 2,
   -0.04,   2, 0, 3
};
static const double LBND[ 2 ] = { -BOX, -BOX };
static const double UBND[ 2 ] = {  BOX,  BOX };

/* Two outputs of two inputs, the first using only the first input and the
   second only the second. */
static const double SPLIT[ 2*4 ] = {
    1.0, 1, 1, 0,
    1.0, 2, 0, 1
};

/* Two outputs of three inputs, with the third input unused. */
static const double DEP3[ 4*5 ] = {
    1.0,  1, 1, 0, 0,
    0.5,  1, 2, 0, 0,
    1.0,  2, 0, 1, 0,
    0.25, 2, 0, 2, 0
};
static const double LBND3[ 3 ] = { -8.0, -8.0, -8.0 };
static const double UBND3[ 3 ] = {  8.0,  8.0,  8.0 };

/* One output of two inputs. */
static const double TWO_ONE[ 3*4 ] = {
    1.0, 1, 1, 0,
    0.5, 1, 0, 1,
    0.1, 1, 1, 1
};
static const double LBND8[ 2 ] = { -8.0, -8.0 };
static const double UBND8[ 2 ] = {  8.0,  8.0 };

/* One output of one input, a cubic. */
static const double ONE_ONE[ 2*3 ] = {
    1.0, 1, 1,
    0.3, 1, 3
};
static const double LBND1[ 1 ] = { -4.0 };
static const double UBND1[ 1 ] = {  4.0 };

static int nfail = 0;

static void fail( const char *what ) {
   fprintf( stderr, "testchebymapblock: %s\n", what );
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
   as arithmetic on the AST__BAD flag value could. Comparing a NaN with the
   bounds of the box may itself raise the invalid exception, depending on the
   instructions the compiler chooses, so that exception is ignored if any
   input is NaN. The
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
#ifdef FE_INVALID
   for( int i = 0; i < nin; i++ ) {
      for( int j = 0; j < npoint; j++ ) {
         if( isnan( in[ i ][ j ] ) ) raised &= ~FE_INVALID;
      }
   }
#endif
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

/* The degree-3 ChebyMap with no inverse coefficients. */
static AstChebyMap *make_cheby3( void ) {
   return astChebyMap( 2, 2, 12, CHEBY3, 0, NULL, LBND, UBND, NULL, NULL,
                       " " );
}

/* The degree-3 ChebyMap over several blocks, then with bad inputs. */
static void test_cheby3( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 600;
   AstChebyMap *cm = make_cheby3();

   fill( x, np, -BOX, BOX );
   fill( y, np, -BOX, BOX );
   check_agree( "cheby3", (AstMapping *) cm, np, 2, in, 1, 2, out, 7 );

/* Bad inputs at the first and last point, either side of a chunk boundary
   and either side of the boundary between blocks of 256 points. */
   x[ 0 ] = AST__BAD;
   x[ 6 ] = AST__BAD;
   x[ 7 ] = AST__BAD;
   y[ 255 ] = AST__BAD;
   y[ 256 ] = AST__BAD;
   x[ np - 1 ] = AST__BAD;
   check_agree( "cheby3 with bad inputs", (AstMapping *) cm, np, 2, in, 1, 2,
                out, 7 );
   for( int i = 0; i < np; i++ ) {
      int bad = ( x[ i ] == AST__BAD || y[ i ] == AST__BAD );
      if( ( o1[ i ] == AST__BAD ) != bad || ( o2[ i ] == AST__BAD ) != bad ) {
         fail( "cheby3 with bad inputs: an output is bad where no input is, "
               "or good where one is" );
         break;
      }
   }
   cm = astAnnul( cm );
}

/* Points outside the box, on its edge, and not a number. */
static void test_outside_box( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 600;
   AstChebyMap *cm = make_cheby3();

   fill( x, np, -BOX, BOX );
   fill( y, np, -BOX, BOX );
   x[ 0 ] = -3000.0;
   y[ 12 ] = 2049.0;
   x[ 256 ] = 5000.0;
   y[ 256 ] = -5000.0;
   x[ 511 ] = -BOX;
   y[ 511 ] = BOX;
   x[ 300 ] = NAN;
   check_agree( "outside the box", (AstMapping *) cm, np, 2, in, 1, 2, out,
                7 );
   if( o1[ 511 ] == AST__BAD || o2[ 511 ] == AST__BAD ) {
      fail( "outside the box: a point exactly on the edge of the box is bad" );
   }
   if( o1[ 0 ] != AST__BAD || o1[ 12 ] != AST__BAD || o1[ 256 ] != AST__BAD ||
       o2[ 0 ] != AST__BAD || o2[ 12 ] != AST__BAD || o2[ 256 ] != AST__BAD ) {
      fail( "outside the box: a point outside the box is not bad" );
   }
   if( o1[ 300 ] != AST__BAD || o2[ 300 ] != AST__BAD ) {
      fail( "outside the box: a NaN input did not give bad outputs" );
   }
   if( o1[ 1 ] == AST__BAD || o2[ 1 ] == AST__BAD ) {
      fail( "outside the box: a point inside the box is bad" );
   }
   cm = astAnnul( cm );

/* An output that uses no power of an input that is outside the box stays
   good, as it does for a bad input. */
   cm = astChebyMap( 2, 2, 2, SPLIT, 0, NULL, LBND, UBND, NULL, NULL, " " );
   fill( x, np, -BOX, BOX );
   fill( y, np, -BOX, BOX );
   x[ 5 ] = 9999.0;
   check_agree( "one input outside the box", (AstMapping *) cm, np, 2, in, 1,
                2, out, 7 );
   if( o1[ 5 ] != AST__BAD ) {
      fail( "one input outside the box: the output that uses it is not bad" );
   }
   if( o2[ 5 ] == AST__BAD ) {
      fail( "one input outside the box: the output that does not use it "
            "is bad" );
   }
   cm = astAnnul( cm );
}

/* Positions on the edges of boxes whose scales and offsets are not exact,
   and the doubles just inside them, are good, and so are the inverses of
   their images. */
static void test_edges( void ) {
   static const double box[ 3 ][ 2 ] = {
      { 0.1, 0.3 }, { -3.0, 13.0 }, { 1.0e6, 1.0e6 + 0.7 }
   };
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   static double r1[ MAXPOINT ], r2[ MAXPOINT ];
   static const double coeff[ 5*4 ] = {
      1.0,  1, 1, 0,
      0.05, 1, 2, 0,
      1.0,  2, 0, 1,
      0.1,  2, 1, 0,
      0.02, 2, 0, 3
   };
   const double *in[ 2 ] = { x, y };
   const double *fin[ 2 ] = { o1, o2 };
   double *out[ 2 ] = { o1, o2 };
   double *back[ 2 ] = { r1, r2 };
   int np = 600;
   char msg[ 200 ];

   for( int bx = 0; bx < 3; bx++ ) {
      for( int by = 0; by < 3; by++ ) {
         double lb[ 2 ], ub[ 2 ];
         lb[ 0 ] = box[ bx ][ 0 ];
         ub[ 0 ] = box[ bx ][ 1 ];
         lb[ 1 ] = box[ by ][ 0 ];
         ub[ 1 ] = box[ by ][ 1 ];
         AstChebyMap *cm = astChebyMap( 2, 2, 5, coeff, 0, NULL, lb, ub,
                                        NULL, NULL, " " );
         for( int i = 0; i < np; i++ ) {
            int ix = i % 4, iy = ( i/4 ) % 4;
            x[ i ] = ( ix == 0 ) ? lb[ 0 ] : ( ix == 1 ) ? ub[ 0 ] :
                     ( ix == 2 ) ? nextafter( lb[ 0 ], ub[ 0 ] ) :
                                   nextafter( ub[ 0 ], lb[ 0 ] );
            y[ i ] = ( iy == 0 ) ? lb[ 1 ] : ( iy == 1 ) ? ub[ 1 ] :
                     ( iy == 2 ) ? nextafter( lb[ 1 ], ub[ 1 ] ) :
                                   nextafter( ub[ 1 ], lb[ 1 ] );
         }
         snprintf( msg, sizeof msg, "edges of boxes %d and %d", bx, by );
         check_agree( msg, (AstMapping *) cm, np, 2, in, 1, 2, out, 1 );
         for( int i = 0; i < np; i++ ) {
            if( o1[ i ] == AST__BAD || o2[ i ] == AST__BAD ) {
               snprintf( msg, sizeof msg, "edges of boxes %d and %d: point %d "
                         "is bad", bx, by, i );
               fail( msg );
               break;
            }
         }
         check_agree( msg, (AstMapping *) cm, np, 2, fin, 0, 2, back, 1 );
         for( int i = 0; i < np; i++ ) {
            if( r1[ i ] == AST__BAD || r2[ i ] == AST__BAD ||
                fabs( r1[ i ] - x[ i ] ) > 0.5e-6*( ub[ 0 ] - lb[ 0 ] ) ||
                fabs( r2[ i ] - y[ i ] ) > 0.5e-6*( ub[ 1 ] - lb[ 1 ] ) ) {
               snprintf( msg, sizeof msg, "edges of boxes %d and %d: the "
                         "inverse of point %d is wrong", bx, by, i );
               fail( msg );
               break;
            }
         }
         cm = astAnnul( cm );
      }
   }
}

/* Bad values, and positions outside the box, are never used in arithmetic
   that could raise a floating-point exception. */
static void test_quiet( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const int chunk[ 3 ] = { 1, 7, 600 };
   double coeff[ 12*4 ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 600;
   char msg[ 200 ];

   fill( x, np, -BOX, BOX );
   fill( y, np, -BOX, BOX );
   for( int i = 0; i < np; i += 3 ) x[ i ] = AST__BAD;
   for( int i = 0; i < np; i += 5 ) y[ i ] = AST__BAD;
   for( int i = 1; i < np; i += 7 ) x[ i ] = 1.0e300;
   memcpy( coeff, CHEBY3, sizeof coeff );
   for( int badco = 0; badco < 2; badco++ ) {
      if( badco ) coeff[ 11*4 ] = AST__BAD;
      AstChebyMap *cm = astChebyMap( 2, 2, 12, coeff, 0, NULL, LBND, UBND,
                                     NULL, NULL, " " );
      for( int i = 0; i < 3; i++ ) {
         feclearexcept( TRAPS );
         tran_chunked( (AstMapping *) cm, np, 2, in, 1, 2, out, chunk[ i ] );
         if( fetestexcept( TRAPS ) ) {
            snprintf( msg, sizeof msg, "quiet: a call of %d points raised a "
                      "floating-point exception", chunk[ i ] );
            fail( msg );
         }
      }
      for( int i = 0; i < np; i++ ) {
         int good = i % 3 && i % 5 && i % 7 != 1;
         if( ( o1[ i ] != AST__BAD ) != good ||
             ( o2[ i ] != AST__BAD ) != ( good && !badco ) ) {
            fail( "quiet: bad values are not where they should be" );
            break;
         }
      }
      cm = astAnnul( cm );
   }
}

/* Blocks in which every point is outside the box or has a bad input: the
   first block of 256 points, where the first input is outside the box, and
   the partial last block, where the first input of one point is bad and the
   second input of the next is outside the box. Each output uses one input,
   so it stays good where only the other cannot be used, and its values show
   that every point of such a block was evaluated. */
static void test_flagged_blocks( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 600;
   AstChebyMap *cm = astChebyMap( 2, 2, 2, SPLIT, 0, NULL, LBND, UBND, NULL,
                                  NULL, " " );

   fill( x, np, -BOX, BOX );
   fill( y, np, -BOX, BOX );
   for( int i = 0; i < 256; i++ ) x[ i ] = 2.0*BOX;
   for( int i = 512; i < np; i++ ) {
      if( i % 2 ) {
         y[ i ] = -2.0*BOX;
      } else {
         x[ i ] = AST__BAD;
      }
   }
   check_agree( "flagged blocks", (AstMapping *) cm, np, 2, in, 1, 2, out,
                7 );
   for( int i = 0; i < np; i++ ) {
      int xbad = i < 256 || ( i >= 512 && i % 2 == 0 );
      int ybad = i >= 512 && i % 2 == 1;
      if( ( o1[ i ] == AST__BAD ) != xbad || ( o2[ i ] == AST__BAD ) != ybad ) {
         fail( "flagged blocks: an output does not follow the one input "
               "that it uses" );
         break;
      }
   }
   cm = astAnnul( cm );
}

/* Three inputs, the third unused and holding bad and out-of-box values. */
static void test_dependence( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], z[ MAXPOINT ];
   static double o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 3 ] = { x, y, z };
   double *out[ 2 ] = { o1, o2 };
   int np = 300;
   AstChebyMap *cm = astChebyMap( 3, 2, 4, DEP3, 0, NULL, LBND3, UBND3, NULL,
                                  NULL, " " );

   fill( x, np, -8.0, 8.0 );
   fill( y, np, -8.0, 8.0 );
   fill( z, np, -8.0, 8.0 );
   for( int i = 0; i < np; i += 3 ) z[ i ] = AST__BAD;
   z[ 7 ] = 100.0;
   z[ 100 ] = NAN;
   check_agree( "unused input", (AstMapping *) cm, np, 3, in, 1, 2, out, 7 );
   for( int i = 0; i < np; i++ ) {
      if( o1[ i ] == AST__BAD || o2[ i ] == AST__BAD ) {
         fail( "unused input: a bad or out-of-box value in an unused input "
               "made an output bad" );
         break;
      }
   }
   cm = astAnnul( cm );
}

/* Two inputs and one output; one input and one output. */
static void test_shapes( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 1 ] = { o1 };
   int np = 300;
   AstChebyMap *cm = astChebyMap( 2, 1, 3, TWO_ONE, 0, NULL, LBND8, UBND8,
                                  NULL, NULL, " " );

   fill( x, np, -8.0, 8.0 );
   fill( y, np, -8.0, 8.0 );
   x[ 20 ] = AST__BAD;
   y[ 40 ] = 9.0;
   check_agree( "two inputs, one output", (AstMapping *) cm, np, 2, in, 1, 1,
                out, 7 );
   if( o1[ 20 ] != AST__BAD || o1[ 40 ] != AST__BAD || o1[ 41 ] == AST__BAD ) {
      fail( "two inputs, one output: bad values are not where the bad and "
            "out-of-box inputs are" );
   }
   cm = astAnnul( cm );

   cm = astChebyMap( 1, 1, 2, ONE_ONE, 0, NULL, LBND1, UBND1, NULL, NULL,
                     " " );
   fill( x, np, -4.0, 4.0 );
   x[ 17 ] = AST__BAD;
   x[ 40 ] = 5.0;
   check_agree( "one input, one output", (AstMapping *) cm, np, 1, in, 1, 1,
                out, 7 );
   if( o1[ 17 ] != AST__BAD || o1[ 40 ] != AST__BAD || o1[ 18 ] == AST__BAD ) {
      fail( "one input, one output: bad values are not where the bad and "
            "out-of-box inputs are" );
   }
   cm = astAnnul( cm );
}

/* Does "line" (of "len" characters) contain "key", ignoring case? "key"
   is upper case. */
static int line_has( const char *line, size_t len, const char *key ) {
   size_t klen = strlen( key );
   for( size_t i = 0; i + klen <= len; i++ ) {
      size_t j;
      for( j = 0; j < klen; j++ ) {
         if( toupper( (unsigned char) line[ i + j ] ) != key[ j ] ) break;
      }
      if( j == klen ) return 1;
   }
   return 0;
}

/* A ChebyMap read from a dump that lacks its scales and offsets, as dumps
   written before they were recorded do, evaluates plain powers: bit for
   bit, it is the PolyMap with the same coefficients. */
static void test_legacy( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   static double p1[ MAXPOINT ], p2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   double *pout[ 2 ] = { p1, p2 };
   int np = 600;
   AstChebyMap *cm = make_cheby3();
   char *dump = astToString( cm );
   char *kept = NULL;
   size_t nkept = 0;
   AstChebyMap *legacy;
   AstPolyMap *pm;

   cm = astAnnul( cm );
   if( !dump ) {
      fail( "legacy: astToString failed" );
      astClearStatus;
      return;
   }

/* Copy every line that does not name a scale or an offset. */
   kept = astMalloc( strlen( dump ) + 1 );
   if( astOK ) {
      const char *p = dump;
      while( *p ) {
         const char *nl = strchr( p, '\n' );
         size_t len = nl ? (size_t) ( nl - p ) + 1 : strlen( p );
         if( !line_has( p, len, "FSCL" ) && !line_has( p, len, "FOFF" ) ) {
            memcpy( kept + nkept, p, len );
            nkept += len;
         }
         p += len;
      }
      kept[ nkept ] = '\0';
   }
   dump = astFree( dump );

   legacy = astFromString( kept );
   kept = astFree( kept );
   if( !astOK || !legacy ) {
      fail( "legacy: astFromString failed" );
      astClearStatus;
      return;
   }
   if( !astGetI( legacy, "TranForward" ) ) {
      fail( "legacy: the ChebyMap has no forward transformation" );
   }

   fill( x, np, -1.0, 1.0 );
   fill( y, np, -1.0, 1.0 );
   x[ 30 ] = AST__BAD;
   check_agree( "legacy", (AstMapping *) legacy, np, 2, in, 1, 2, out, 7 );
   if( o1[ 30 ] != AST__BAD || o1[ 31 ] == AST__BAD ) {
      fail( "legacy: bad values are not where the bad input is" );
   }

/* The same points through a PolyMap with the same coefficients must give
   the same bits, which they would not if the scales had been kept. */
   pm = astPolyMap( 2, 2, 12, CHEBY3, 0, NULL, " " );
   astTranP( (AstMapping *) pm, np, 2, in, 1, 2, pout );
   if( !astOK ) {
      fail( "legacy: the PolyMap with the same coefficients failed" );
      astClearStatus;
   } else if( !same_bits( o1, p1, np ) || !same_bits( o2, p2, np ) ) {
      fail( "legacy: the outputs differ from those of a PolyMap with the "
            "same coefficients" );
   }
   pm = astAnnul( pm );
   legacy = astAnnul( legacy );
}

/* The inverse coefficients, directly and through the Invert attribute. */
static void test_inverse_coefficients( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double lbnd2[ 2 ] = { -1024.0, -1024.0 };
   const double ubnd2[ 2 ] = {  1024.0,  1024.0 };
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 600;
   AstChebyMap *cm = astChebyMap( 2, 2, 12, CHEBY3, 12, CHEBY3, LBND, UBND,
                                  lbnd2, ubnd2, " " );

   fill( x, np, -1024.0, 1024.0 );
   fill( y, np, -1024.0, 1024.0 );
   x[ 100 ] = AST__BAD;
   y[ 200 ] = 1500.0;
   check_agree( "inverse coefficients", (AstMapping *) cm, np, 2, in, 0, 2,
                out, 7 );
   if( o1[ 100 ] != AST__BAD || o1[ 200 ] != AST__BAD || o1[ 201 ] == AST__BAD ) {
      fail( "inverse coefficients: bad values are not where the bad and "
            "out-of-box inputs are" );
   }
   astInvert( cm );
   check_agree( "inverted ChebyMap", (AstMapping *) cm, np, 2, in, 1, 2, out,
                7 );
   cm = astAnnul( cm );
}

/* The iterative inverse, fed with the forward transformation of points
   inside the box so that it has a solution to find at every point. */
static void test_iterative_inverse( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], fx[ MAXPOINT ], fy[ MAXPOINT ];
   static double o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   const double *fin[ 2 ] = { fx, fy };
   double *fout[ 2 ] = { fx, fy };
   double *out[ 2 ] = { o1, o2 };
   int np = 600;
   AstChebyMap *cm = make_cheby3();

   if( !astGetI( cm, "IterInverse" ) ) {
      fail( "iterative inverse: IterInverse is not on by default" );
   }
   fill( x, np, -BOX, BOX );
   fill( y, np, -BOX, BOX );
   astTranP( cm, np, 2, in, 1, 2, fout );
   check_agree( "iterative inverse", (AstMapping *) cm, np, 2, fin, 0, 2, out,
                7 );
   for( int i = 0; i < np; i++ ) {
      if( o1[ i ] == AST__BAD || o2[ i ] == AST__BAD ||
          fabs( o1[ i ] - x[ i ] ) > 1.0e-2 || fabs( o2[ i ] - y[ i ] ) > 1.0e-2 ) {
         fail( "iterative inverse: the inputs were not recovered" );
         break;
      }
   }
   cm = astAnnul( cm );
}

/* The iterative inverse gives the same bits after the ChebyMap has been used,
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
   AstChebyMap *map = make_cheby3();

   fill( x, np, -500.0, 500.0 );
   fill( y, np, -500.0, 500.0 );
   astTranP( map, np, 2, in, 0, 2, ref );
   for( int i = 0; i < 5; i++ ) {
      AstChebyMap *other = astClone( map );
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
   AstChebyMap *map = make_cheby3();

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
   for( int i = 0; i < np; i += 10 ) x[ i ] = 1.0e6;
   check_agree( "no solution", (AstMapping *) map, np, 2, in, 0, 2, out, 1 );
   for( int i = 0; i < np; i++ ) {
      if( ( o1[ i ] == AST__BAD ) != ( i % 10 == 0 ) ||
          ( o2[ i ] == AST__BAD ) != ( i % 10 == 0 ) ) {
         fail( "no solution: bad values are not where they should be" );
         break;
      }
   }
   map = astAnnul( map );
}

/* Either side of the threshold between the two loops. */
static void test_threshold( void ) {
   static double x[ 8 ], y[ 8 ], o1[ 8 ], o2[ 8 ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   AstChebyMap *cm = make_cheby3();

   fill( x, 8, -BOX, BOX );
   fill( y, 8, -BOX, BOX );
   check_agree( "eight points", (AstMapping *) cm, 8, 2, in, 1, 2, out, 1 );
   check_agree( "seven points", (AstMapping *) cm, 7, 2, in, 1, 2, out, 1 );
   cm = astAnnul( cm );
}

/* Transforming in place must give the same results as out of place. */
static void test_in_place( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   static double x2[ MAXPOINT ], y2[ MAXPOINT ];
   int np = 600;
   AstChebyMap *cm = make_cheby3();

   fill( x, np, -BOX, BOX );
   fill( y, np, -BOX, BOX );
   y[ 300 ] = AST__BAD;
   x[ 10 ] = 5000.0;
   memcpy( x2, x, sizeof x );
   memcpy( y2, y, sizeof y );
   astTran2( cm, np, x, y, 1, o1, o2 );
   astTran2( cm, np, x2, y2, 1, x2, y2 );
   if( !astOK ) {
      fail( "in place: transformation failed" );
      astClearStatus;
   } else if( !same_bits( x2, o1, np ) || !same_bits( y2, o2, np ) ) {
      fail( "in place: the results differ from the transformation out of "
            "place" );
   }
   cm = astAnnul( cm );
}

int main( void ) {
   int status = 0;

   astWatch( &status );
   astBegin;

   test_cheby3();
   test_outside_box();
   test_edges();
   test_quiet();
   test_flagged_blocks();
   test_dependence();
   test_shapes();
   test_legacy();
   test_inverse_coefficients();
   test_iterative_inverse();
   test_inverse_after_use();
   test_inverse_failures();
   test_threshold();
   test_in_place();

   if( !astOK ) {
      fail( "an AST error was left set" );
      astClearStatus;
   }

   astEnd;
   astFlushMemory( 1 );

   if( nfail == 0 ) {
      printf( " All ChebyMap block tests passed\n" );
   } else {
      printf( "%d ChebyMap block tests failed\n", nfail );
   }
   return nfail ? 1 : 0;
}
