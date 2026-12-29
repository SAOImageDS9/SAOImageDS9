/*
*  Name:
*     testsplinemapblock

*  Purpose:
*     Check that a SplineMap gives the same results however many points it
*     transforms at once.

*  Description:
*     Each case transforms the same positions in one call, in calls of seven
*     points and in calls of one, and requires the same bits from all. It
*     then does so with the input arrays as the output arrays, and with
*     arrays that overlap in part. The cases are:
*
*       - a cubic spline, in both directions;
*       - splines of other orders, and of different orders on the two axes;
*       - bad, NaN and infinite positions, and positions outside the area
*         that the spline covers, in among good ones, with the OutUnit
*         attribute set and clear;
*       - calls in which no position is good;
*       - knots that extend beyond the area covered, with positions between
*         the edge of that area and the last knot;
*       - inverses that end just outside the area covered, that do not
*         converge, that are given no iterations, and whose targets are
*         too large to square;
*       - rates of change, which must not depend on what has been
*         transformed, and must agree with finite differences.
*
*     The splines are close to a unit Mapping, so that they have an inverse.

*  Notes:
*     - This is a native C test with no Fortran original.
*     - Public C API only.
*/

#include <math.h>
#include <stdio.h>
#include <string.h>
#include "ast.h"

#define MAXPOINT 1030
#define MAXCOEF 40

/* The splines cover this range on each axis, in either direction from
   zero. */
#define HALF 2048.0

static int nfail = 0;

static void fail( const char *what, const char *why ) {
   fprintf( stderr, "testsplinemapblock: %s: %s\n", what, why );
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

/* Return 1 if two arrays hold the same bits, or NaNs in the same places. */
static int same_bits( const double *a, const double *b, int n ) {
   for( int i = 0; i < n; i++ ) {
      if( memcmp( a + i, b + i, sizeof( double ) ) != 0 &&
          !( isnan( a[ i ] ) && isnan( b[ i ] ) ) ) return 0;
   }
   return 1;
}

/* Fill "t" with the "n" + "k" knots of a spline of order "k" that covers
   (-HALF:HALF). They are evenly spaced over that range. At each end the
   others coincide with its limit, or are spaced out beyond it if "wide" is
   non-zero. Fill "g" with the coefficients that reproduce the position. */
static void make_axis( int k, int n, int wide, double *t, double *g ) {
   double step = 2.0*HALF/( n - k + 1 );
   for( int i = 0; i < n + k; i++ ) {
      int j = i - k + 1;
      if( !wide && j < 0 ) j = 0;
      if( !wide && j > n - k + 1 ) j = n - k + 1;
      t[ i ] = -HALF + j*step;
      if( j == n - k + 1 ) t[ i ] = HALF;
   }
   for( int i = 0; i < n; i++ ) {
      g[ i ] = 0.0;
      for( int j = 1; j < k; j++ ) g[ i ] += t[ i + j ]/( k - 1 );
      if( k == 1 ) g[ i ] = 0.5*( t[ i ] + t[ i + 1 ] );
   }
}

/* Make a SplineMap that differs from a unit Mapping by about "amp". */
static AstSplineMap *make_spline( int kx, int ky, int nx, int ny, int wide,
                                  double amp, const char *options ) {
   static double cu[ MAXCOEF*MAXCOEF ];
   static double cv[ MAXCOEF*MAXCOEF ];
   double tx[ MAXCOEF + 6 ];
   double ty[ MAXCOEF + 6 ];
   double gx[ MAXCOEF ];
   double gy[ MAXCOEF ];

   make_axis( kx, nx, wide, tx, gx );
   make_axis( ky, ny, wide, ty, gy );
   for( int i = 0; i < nx; i++ ) {
      for( int j = 0; j < ny; j++ ) {
         double a = gx[ i ]/HALF;
         double b = gy[ j ]/HALF;
         cu[ j + ny*i ] = gx[ i ] + amp*sin( 2.0*a + 1.5*b );
         cv[ j + ny*i ] = gy[ j ] + amp*cos( 1.2*a - 2.2*b );
      }
   }
   return astSplineMap( kx, ky, nx, ny, tx, ty, cu, cv, "%s", options );
}

/* Transform "npoint" positions in calls of at most "chunk" points. */
static void tran_chunked( AstMapping *map, int npoint, const double *x,
                          const double *y, int forward, double *u, double *v,
                          int chunk ) {
   for( int i = 0; i < npoint; i += chunk ) {
      int n = npoint - i < chunk ? npoint - i : chunk;
      astTran2( map, n, x + i, y + i, forward, u + i, v + i );
   }
}

/* Check that the results for "npoint" positions do not depend on how they
   are divided into calls, or on whether the output arrays are the input
   arrays, in the same order or the other. The results are left in "u" and
   "v". */
static double u[ MAXPOINT ];
static double v[ MAXPOINT ];
static void check_agree( const char *what, AstMapping *map, int npoint,
                         const double *x, const double *y, int forward ) {
   static double u2[ MAXPOINT + 1 ];
   static double v2[ MAXPOINT + 1 ];
   size_t size = (size_t) npoint*sizeof( double );
   char why[ 100 ];
   int chunk;

   astTran2( map, npoint, x, y, forward, u, v );
   for( chunk = 1; chunk < 8; chunk += 6 ) {
      tran_chunked( map, npoint, x, y, forward, u2, v2, chunk );
      if( !same_bits( u, u2, npoint ) || !same_bits( v, v2, npoint ) ) {
         sprintf( why, "one call and calls of %d differ (forward=%d)", chunk,
                  forward );
         fail( what, why );
      }
   }

   for( int i = 0; i < 2; i++ ) {
      double *px = i ? v2 : u2;
      double *py = i ? u2 : v2;
      memcpy( u2, x, size );
      memcpy( v2, y, size );
      astTran2( map, npoint, u2, v2, forward, px, py );
      if( !same_bits( u, px, npoint ) || !same_bits( v, py, npoint ) ) {
         sprintf( why, "the results in place%s differ (forward=%d)",
                  i ? ", with the arrays swapped," : "", forward );
         fail( what, why );
      }
   }

   memcpy( u2, x, size );
   memcpy( v2, y, size );
   astTran2( map, npoint, u2, v2, forward, u2 + 1, v2 + 1 );
   if( !same_bits( u, u2 + 1, npoint ) || !same_bits( v, v2 + 1, npoint ) ) {
      sprintf( why, "the results with arrays that overlap differ "
               "(forward=%d)", forward );
      fail( what, why );
   }

   if( !astOK ) {
      fail( what, "an error was reported" );
      astClearStatus;
   }
}

/* Splines of many orders. */
static void test_orders( void ) {
   static const int orders[ 8 ][ 2 ] = { { 4, 4 }, { 1, 1 }, { 1, 4 },
                                         { 4, 1 }, { 2, 3 }, { 3, 2 },
                                         { 5, 6 }, { 6, 6 } };
   static double x[ MAXPOINT ];
   static double y[ MAXPOINT ];
   char what[ 40 ];

   fill( x, MAXPOINT, -HALF, HALF );
   fill( y, MAXPOINT, -HALF, HALF );
   for( int i = 0; i < 8; i++ ) {
      int kx = orders[ i ][ 0 ];
      int ky = orders[ i ][ 1 ];
      AstSplineMap *map = make_spline( kx, ky, 30, i ? 17 : 30, 0, 5.0, " " );
      sprintf( what, "orders %d and %d", kx, ky );
      check_agree( what, (AstMapping *) map, MAXPOINT, x, y, 1 );

/* The inverse finds the positions again, for a spline with derivatives. */
      if( kx > 1 && ky > 1 ) {
         static double pu[ MAXPOINT ];
         static double pv[ MAXPOINT ];
         memcpy( pu, u, sizeof( pu ) );
         memcpy( pv, v, sizeof( pv ) );
         check_agree( what, (AstMapping *) map, MAXPOINT, pu, pv, 0 );
         for( int j = 0; j < MAXPOINT; j++ ) {
            if( !( fabs( u[ j ] - x[ j ] ) < 0.01 &&
                   fabs( v[ j ] - y[ j ] ) < 0.01 ) ) {
               fail( what, "the inverse does not find the position" );
               break;
            }
         }
      }
      map = astAnnul( map );
   }
}

/* Positions without a value, in among others. */
static void test_mixed( void ) {
   static double x[ MAXPOINT ];
   static double y[ MAXPOINT ];
   AstSplineMap *map = make_spline( 4, 4, 30, 30, 0, 5.0, " " );

   fill( x, MAXPOINT, -HALF, HALF );
   fill( y, MAXPOINT, -HALF, HALF );
   for( int i = 0; i < MAXPOINT; i++ ) {
      if( i%13 == 5 ) x[ i ] = ( i%2 ) ? 2100.0 : -5000.0;
      if( i%7 == 3 ) x[ i ] = AST__BAD;
      if( i%11 == 6 ) y[ i ] = AST__BAD;
   }
   x[ 100 ] = NAN;
   y[ 100 ] = 1.0;
   x[ 103 ] = HUGE_VAL;
   y[ 103 ] = 1.0;
   x[ 107 ] = 1.0;
   y[ 107 ] = -HUGE_VAL;

   for( int outunit = 0; outunit < 2; outunit++ ) {
      const char *what = outunit ? "mixed positions with OutUnit" :
                                   "mixed positions";
      astSetI( map, "OutUnit", outunit );
      check_agree( what, (AstMapping *) map, MAXPOINT, x, y, 1 );
      for( int i = 0; i < MAXPOINT; i++ ) {
         int bad = ( x[ i ] == AST__BAD || y[ i ] == AST__BAD );
         int in = ( fabs( x[ i ] ) <= HALF && fabs( y[ i ] ) <= HALF );
         int ok;
         if( bad || ( !in && !outunit ) ) {
            ok = ( u[ i ] == AST__BAD && v[ i ] == AST__BAD );
         } else if( !in ) {
            ok = same_bits( u + i, x + i, 1 ) && same_bits( v + i, y + i, 1 );
         } else {
            ok = ( fabs( u[ i ] - x[ i ] ) < 10.0 &&
                   fabs( v[ i ] - y[ i ] ) < 10.0 );
         }
         if( !ok ) {
            fprintf( stderr, "(%g,%g) gave (%g,%g)\n", x[ i ], y[ i ],
                     u[ i ], v[ i ] );
            fail( what, "a value is wrong" );
            break;
         }
      }
      check_agree( what, (AstMapping *) map, MAXPOINT, x, y, 0 );
   }
   map = astAnnul( map );
}

/* Calls in which no position is good. */
static void test_hopeless( void ) {
   static double x[ MAXPOINT ];
   static double y[ MAXPOINT ];
   AstSplineMap *map = make_spline( 4, 4, 30, 30, 0, 5.0, " " );

   for( int k = 0; k < 2; k++ ) {
      const char *what = k ? "all outside" : "all bad";
      for( int i = 0; i < 300; i++ ) x[ i ] = y[ i ] = k ? 1.0E4 : AST__BAD;
      for( int forward = 0; forward < 2; forward++ ) {
         check_agree( what, (AstMapping *) map, 300, x, y, forward );
         for( int i = 0; i < 300; i++ ) {
            if( forward && ( u[ i ] != AST__BAD || v[ i ] != AST__BAD ) ) {
               fail( what, "a value is not bad" );
               break;
            }
         }
      }
   }
   map = astAnnul( map );
}

/* Knots beyond the area that the spline covers. */
static void test_wide( void ) {
   static double x[ MAXPOINT ];
   static double y[ MAXPOINT ];
   AstSplineMap *map = make_spline( 4, 4, 30, 30, 1, 5.0, " " );

   fill( x, MAXPOINT, -1.3*HALF, 1.3*HALF );
   fill( y, MAXPOINT, -1.3*HALF, 1.3*HALF );
   for( int outunit = 0; outunit < 2; outunit++ ) {
      const char *what = outunit ? "wide knots with OutUnit" : "wide knots";
      astSetI( map, "OutUnit", outunit );
      check_agree( what, (AstMapping *) map, MAXPOINT, x, y, 1 );
      check_agree( what, (AstMapping *) map, MAXPOINT, x, y, 0 );
   }
   map = astAnnul( map );
}

/* Targets whose inverse is just beyond the edge of the area covered. */
static void test_edge( void ) {
   static double x[ MAXPOINT ];
   static double y[ MAXPOINT ];
   AstSplineMap *map = make_spline( 4, 4, 30, 30, 0, 5.0, "InvTol=1.0E-3" );

/* Step across the edge in small amounts, with other points between that take
   more iterations. */
   for( int i = 0; i < 300; i++ ) {
      x[ i ] = HALF;
      y[ i ] = -HALF + 13.0*i;
   }
   astTran2( map, 300, x, y, 1, u, v );
   for( int i = 0; i < 300; i++ ) {
      x[ i ] = u[ i ] + ( i%2 ? 0.01*( i%50 ) : -500.0 );
      y[ i ] = v[ i ];
   }
   check_agree( "edge", (AstMapping *) map, 300, x, y, 0 );
   for( int i = 0; i < 300; i++ ) {
      if( u[ i ] != AST__BAD && !( fabs( u[ i ] ) <= HALF &&
                                   fabs( v[ i ] ) <= HALF ) ) {
         fail( "edge", "a position is outside the area covered" );
         break;
      }
   }
   map = astAnnul( map );
}

/* The attributes that limit the inverse, and a point that has none. */
static void test_limits( void ) {
   static double x[ 300 ];
   static double y[ 300 ];
   AstSplineMap *map = make_spline( 4, 4, 30, 30, 0, 5.0, " " );

   fill( x, 300, -0.9*HALF, 0.9*HALF );
   fill( y, 300, -0.9*HALF, 0.9*HALF );
   for( int niter = 0; niter < 2; niter++ ) {
      astSetI( map, "InvNiter", niter );
      astSetD( map, "InvTol", 0.0 );
      check_agree( "limits", (AstMapping *) map, 300, x, y, 0 );
      for( int i = 0; i < 300; i++ ) {
         if( u[ i ] != AST__BAD || v[ i ] != AST__BAD ) {
            fail( "limits", "a point that has not converged is not bad" );
            break;
         }
      }
   }
   astClear( map, "InvNiter,InvTol" );
   x[ 150 ] = 1.0E6;
   check_agree( "one hopeless point", (AstMapping *) map, 300, x, y, 0 );
   for( int i = 0; i < 300; i++ ) {
      if( ( u[ i ] == AST__BAD ) != ( i == 150 ) ) {
         fail( "one hopeless point", "the wrong points are bad" );
         break;
      }
   }

/* Values that are far too large, or infinite, have no position. The squares
   of some of these overflow. */
   for( int outunit = 0; outunit < 2; outunit++ ) {
      const double far[ 6 ] = { 1.0E6, 1.0E153, 1.0E155, -1.0E200, HUGE_VAL,
                                -HUGE_VAL };
      astSetI( map, "OutUnit", outunit );
      fill( x, 300, -0.9*HALF, 0.9*HALF );
      for( int i = 0; i < 6; i++ ) {
         x[ 20 + 40*i ] = far[ i ];
         y[ 40 + 40*i ] = far[ i ];
      }
      check_agree( "far values", (AstMapping *) map, 300, x, y, 0 );
      for( int i = 0; i < 300; i++ ) {
         int isfar = ( i >= 20 && i <= 240 && i%20 == 0 );
         if( ( u[ i ] == AST__BAD ) != isfar ||
             ( v[ i ] == AST__BAD ) != isfar ) {
            fail( "far values", "the wrong points are bad" );
            break;
         }
      }
      for( int i = 0; i < 6; i++ ) y[ 40 + 40*i ] = 0.0;
   }
   map = astAnnul( map );
}

/* The rates of change. */
static void test_rate( void ) {
   static double x[ 300 ];
   static double y[ 300 ];
   static double before[ 300 ][ 4 ];
   const double same[ 6 ] = { 1.0, 1.0, 1.0, 1.0, 1.0, 1.0 };
   const double knots[ 6 ] = { 0.0, 1.0, 2.0, 3.0, 4.0, 5.0 };
   const double coeffs[ 25 ] = { 0.0 };
   double at[ 2 ];
   AstSplineMap *map = make_spline( 4, 4, 30, 30, 0, 5.0, " " );

   fill( x, 300, -0.99*HALF, 0.99*HALF );
   fill( y, 300, -0.99*HALF, 0.99*HALF );
   for( int pass = 0; pass < 2; pass++ ) {
      for( int i = 0; i < 300; i++ ) {
         at[ 0 ] = x[ i ];
         at[ 1 ] = y[ i ];
         for( int j = 0; j < 4; j++ ) {
            double rate = astRate( map, at, 1 + j/2, 1 + j%2 );
            if( pass == 0 ) {
               double px[ 2 ] = { x[ i ], x[ i ] };
               double py[ 2 ] = { y[ i ], y[ i ] };
               double pu[ 2 ], pv[ 2 ], diff;
               double *p = ( j%2 ) ? py : px;
               p[ 0 ] -= 0.05;
               p[ 1 ] += 0.05;
               astTran2( map, 2, px, py, 1, pu, pv );
               diff = ( j < 2 ) ? pu[ 1 ] - pu[ 0 ] : pv[ 1 ] - pv[ 0 ];
               before[ i ][ j ] = rate;
               if( !( fabs( rate - diff/( p[ 1 ] - p[ 0 ] ) ) < 1.0E-6 ) ) {
                  fail( "rate", "it is not that of finite differences" );
                  j = 4;
                  i = 300;
               }
            } else if( !same_bits( &rate, before[ i ] + j, 1 ) ) {
               fail( "rate", "it depends on earlier transformations" );
            }
         }
      }
      if( pass == 0 ) astTran2( map, 300, y, x, 1, u, v );
   }
   map = astAnnul( map );

/* If the knots of an axis all coincide, there is no value or derivative
   anywhere. */
   map = astSplineMap( 1, 1, 5, 5, same, knots, coeffs, coeffs, " " );
   at[ 0 ] = 1.0;
   at[ 1 ] = 1.0;
   if( astRate( map, at, 1, 1 ) != AST__BAD ) {
      fail( "rate", "it is not bad where no knot interval has a width" );
   }
   map = astAnnul( map );
}

int main( void ) {
   int status = 0;

   astWatch( &status );
   astBegin;

   test_orders();
   test_mixed();
   test_hopeless();
   test_wide();
   test_edge();
   test_limits();
   test_rate();

   astEnd;
   if( !astOK ) {
      fail( "exit", "an AST error was left set" );
      astClearStatus;
   }
   astFlushMemory( 1 );

   if( nfail == 0 ) printf( " All SplineMap block tests passed\n" );
   return nfail ? 1 : 0;
}
