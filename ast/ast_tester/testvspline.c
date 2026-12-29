/*
*  Name:
*     testvspline

*  Purpose:
*     Check the arithmetic of splines in src/vspline.c.

*  Description:
*     Values and derivatives are compared with those that come from the
*     definition of a B-spline, for all pairs of orders from one to six.
*     Blocks of many sizes are used, and each point must have the same bits
*     in all of them, and in every build that the processor can run. The
*     exception is a build without a fused multiply-add on a processor that
*     has one: its values may differ in the last digits, so it is checked by
*     itself.

*  Notes:
*     - This is a native C test with no Fortran original.
*     - Much of vspline.c is private, so this program includes that file
*     rather than linking with it. It must be compiled with the same options
*     as the library's own copy.
*     - If the compiler does not promise to follow the arithmetic exactly
*     (see VMATH_LIBM_ONLY in vmath_build.h), values need only agree to a
*     small tolerance.
*/

#include "vspline.c"

#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define MXCOEF 16                 /* Most coefficients on an axis */
#define MXPOINT 200               /* Points for each spline */
#define MARK -12345.678           /* Marks an element not to be written */

static int nfail = 0;

/* Report a failure, but only the first few of what may be many. */
static void fail( const char *test, const char *what, int point, double got,
                  double want ) {
   if( nfail++ < 20 ) {
      fprintf( stderr, "testvspline: %s: %s, point %d: %.17g, expected "
               "%.17g\n", test, what, point, got, want );
   }
}

/* Two values with the same bits, or both NaN. */
static int same( double a, double b ) {
#if VMATH_LIBM_ONLY
   return a == b || !( a - a == 0.0 ) || !( b - b == 0.0 ) ||
          fabs( a - b ) <= 1.0E-12*( 1.0 + fabs( a ) );
#else
   uint64_t ia, ib;
   memcpy( &ia, &a, sizeof( ia ) );
   memcpy( &ib, &b, sizeof( ib ) );
   return ia == ib || ( a != a && b != b );
#endif
}

/* A deterministic sequence of values in [0,1) (SplitMix64). */
static uint64_t seed = 1;
static double uniform( void ) {
   uint64_t z = ( seed += UINT64_C( 0x9e3779b97f4a7c15 ) );
   z = ( z ^ ( z >> 30 ) )*UINT64_C( 0xbf58476d1ce4e5b9 );
   z = ( z ^ ( z >> 27 ) )*UINT64_C( 0x94d049bb133111eb );
   z ^= z >> 31;
   return (double)( z >> 11 )/9007199254740992.0;
}

/* The names of the outputs, and the numbers of points in a block. */
static const char *names[ 6 ] = { "u", "v", "du/dx", "du/dy", "dv/dx",
                                  "dv/dy" };
static const int sizes[] = { 1, 2, 3, 7, 8, 15, 16, 17, 63, 64 };
#define NSIZE ( (int)( sizeof( sizes )/sizeof( sizes[ 0 ] ) ) )

/* The splines under test. */
/* ----------------------- */
typedef struct Spline {
   AstVspline s;
   double tx[ MXCOEF + MAXK ];
   double ty[ MXCOEF + MAXK ];
   double cu[ MXCOEF*MXCOEF ];
   double cv[ MXCOEF*MXCOEF ];
} Spline;

/* The arrangements of the knots on an axis. */
enum { UNEVEN, WIDE, REPEATED };

/* Fill "t" with the knots of a spline of order "k" with "n" coefficients.
   They are unevenly spaced. The first and last "k" coincide unless "style"
   is WIDE. If it is REPEATED, up to "k" of those between them coincide too,
   and the last interval has no width. */
static void make_knots( int k, int n, int style, double *t ) {
   double x = -3.0;
   int i;
   for( i = 0; i < n + k; i++ ) {
      t[ i ] = x;
      if( style == WIDE || ( i >= k - 1 && i < n ) ) {
         x += 0.3 + uniform();
      }
   }
   if( style == REPEATED ) {
      int first = k + 1;
      for( i = first; i < first + k && i < n; i++ ) t[ i ] = t[ first ];
      t[ n - 1 ] = t[ n ];
   }
}

static void make_spline( int kx, int ky, int nx, int ny, int style,
                         Spline *sp ) {
   int i;
   make_knots( kx, nx, style, sp->tx );
   make_knots( ky, ny, style, sp->ty );
   for( i = 0; i < nx*ny; i++ ) {
      sp->cu[ i ] = 20.0*uniform() - 10.0;
      sp->cv[ i ] = 1000.0*uniform();
   }
   sp->s.kx = kx;
   sp->s.ky = ky;
   sp->s.nx = nx;
   sp->s.ny = ny;
   sp->s.tx = sp->tx;
   sp->s.ty = sp->ty;
   sp->s.cu = sp->cu;
   sp->s.cv = sp->cv;
}

/* Fill "x" with positions on one axis of a spline: its knots, including both
   limits, and then random ones. The order of the points is different for
   each value of "step", which must share no factor with MXPOINT. */
static void make_points( const double *t, int k, int n, int step,
                         double *x ) {
   int i;
   for( i = 0; i < MXPOINT; i++ ) {
      int j = ( i*step )%MXPOINT;
      if( k - 1 + i <= n ) {
         x[ j ] = t[ k - 1 + i ];
      } else {
         x[ j ] = t[ k - 1 ] + uniform()*( t[ n ] - t[ k - 1 ] );
      }
   }
}

/* The reference evaluation. */
/* ------------------------- */

/* The interval that the definition uses for a position: the last one with a
   width that starts at or below it. */
static int ref_interval( const double *t, int k, int n, double x ) {
   int i;
   int result = -1;
   for( i = k - 1; i < n; i++ ) {
      if( t[ i ] < t[ i + 1 ] && t[ i ] <= x ) result = i;
   }
   return result;
}

/* B-spline "i" of order "k", with that interval given. */
static long double ref_basis( const double *t, int i, int k, double x,
                              int interval ) {
   long double sum = 0.0L;
   if( k == 1 ) return ( i == interval ) ? 1.0L : 0.0L;
   if( i > interval || i + k <= interval ) return 0.0L;
   if( t[ i + k - 1 ] > t[ i ] ) {
      sum += ( (long double) x - t[ i ] )/
             ( (long double) t[ i + k - 1 ] - t[ i ] )*
             ref_basis( t, i, k - 1, x, interval );
   }
   if( t[ i + k ] > t[ i + 1 ] ) {
      sum += ( (long double) t[ i + k ] - x )/
             ( (long double) t[ i + k ] - t[ i + 1 ] )*
             ref_basis( t, i + 1, k - 1, x, interval );
   }
   return sum;
}

/* Its derivative. */
static long double ref_slope( const double *t, int i, int k, double x,
                              int interval ) {
   long double sum = 0.0L;
   if( k == 1 ) return 0.0L;
   if( t[ i + k - 1 ] > t[ i ] ) {
      sum += ref_basis( t, i, k - 1, x, interval )/
             ( (long double) t[ i + k - 1 ] - t[ i ] );
   }
   if( t[ i + k ] > t[ i + 1 ] ) {
      sum -= ref_basis( t, i + 1, k - 1, x, interval )/
             ( (long double) t[ i + k ] - t[ i + 1 ] );
   }
   return ( k - 1 )*sum;
}

/* All six outputs at a point, and the limit on the error of each. */
static void ref_eval( const AstVspline *s, double x, double y, double *out,
                      double *limit ) {
   long double bx[ MXCOEF ], dx[ MXCOEF ], by[ MXCOEF ], dy[ MXCOEF ];
   long double sum[ 6 ] = { 0.0L, 0.0L, 0.0L, 0.0L, 0.0L, 0.0L };
   double most[ 2 ] = { 0.0, 0.0 };
   int ix = ref_interval( s->tx, s->kx, s->nx, x );
   int iy = ref_interval( s->ty, s->ky, s->ny, y );
   double fx = ( s->kx - 1 )/( s->tx[ ix + 1 ] - s->tx[ ix ] );
   double fy = ( s->ky - 1 )/( s->ty[ iy + 1 ] - s->ty[ iy ] );
   int i, j;

   for( i = 0; i < s->nx; i++ ) {
      bx[ i ] = ref_basis( s->tx, i, s->kx, x, ix );
      dx[ i ] = ref_slope( s->tx, i, s->kx, x, ix );
   }
   for( j = 0; j < s->ny; j++ ) {
      by[ j ] = ref_basis( s->ty, j, s->ky, y, iy );
      dy[ j ] = ref_slope( s->ty, j, s->ky, y, iy );
   }
   for( j = 0; j < s->ny; j++ ) {
      for( i = 0; i < s->nx; i++ ) {
         double cu = s->cu[ i + s->nx*j ];
         double cv = s->cv[ i + s->nx*j ];
         sum[ 0 ] += cu*bx[ i ]*by[ j ];
         sum[ 1 ] += cv*bx[ i ]*by[ j ];
         sum[ 2 ] += cu*dx[ i ]*by[ j ];
         sum[ 3 ] += cu*bx[ i ]*dy[ j ];
         sum[ 4 ] += cv*dx[ i ]*by[ j ];
         sum[ 5 ] += cv*bx[ i ]*dy[ j ];
         if( i <= ix && i > ix - s->kx && j <= iy && j > iy - s->ky ) {
            most[ 0 ] = fmax( most[ 0 ], fabs( cu ) );
            most[ 1 ] = fmax( most[ 1 ], fabs( cv ) );
         }
      }
   }
   for( i = 0; i < 6; i++ ) out[ i ] = (double) sum[ i ];
   limit[ 0 ] = 50.0*DBL_EPSILON*most[ 0 ];
   limit[ 1 ] = 50.0*DBL_EPSILON*most[ 1 ];
   limit[ 2 ] = limit[ 0 ]*fx;
   limit[ 3 ] = limit[ 0 ]*fy;
   limit[ 4 ] = limit[ 1 ]*fx;
   limit[ 5 ] = limit[ 1 ]*fy;
}

/* The tests. */
/* ---------- */

typedef void (*Eval)( const AstVspline *, int, const double *, const double *,
                      int, double *const * );

/* Evaluate all the points in blocks of "size", and check that nothing
   beyond a block is written. */
static void eval_blocks( const char *test, Eval eval, const Spline *sp,
                         const double *x, const double *y, int size,
                         int deriv, double (*result)[ MXPOINT ] ) {
   double block[ 6 ][ BLOCK + 1 ];
   double *out[ 6 ];
   int i, j, start;

   for( start = 0; start < MXPOINT; start += size ) {
      int n = MXPOINT - start < size ? MXPOINT - start : size;
      for( j = 0; j < 6; j++ ) {
         out[ j ] = block[ j ];
         for( i = 0; i <= BLOCK; i++ ) block[ j ][ i ] = MARK;
      }
      eval( &sp->s, n, x + start, y + start, deriv, out );
      for( j = 0; j < 6; j++ ) {
         int nset = ( deriv || j < 2 ) ? n : 0;
         for( i = 0; i < nset; i++ ) result[ j ][ start + i ] = block[ j ][ i ];
         for( i = nset; i <= BLOCK; i++ ) {
            if( block[ j ][ i ] != MARK ) {
               fail( test, "a value beyond the block", start + i,
                     block[ j ][ i ], MARK );
            }
         }
      }
   }
}

/* The builds of the library's own function, and whether this processor can
   run them. */
static int always( void ) { return 1; }
typedef struct Build {
   const char *name;
   int (*have)( void );
   Eval eval;
} Build;
static const Build builds[] = {
   { "any processor", always, EvalBase },
#if VMATH_USE_AVX2
   { "AVX2", HaveAvx2, EvalAvx2 },
#endif
#if VMATH_USE_AVX512
   { "AVX-512", HaveAvx512, EvalAvx512 },
#endif
   { "public function", always, astVsplineEval }
};
#define NBUILD ( (int)( sizeof( builds )/sizeof( builds[ 0 ] ) ) )

/* The build that the others are compared with. It must be one that has a fused
   multiply-add if any does, as those without it may give other results. */
static int first_build( void ) {
   int i = 0;
#if !VMATH_HAS_FMA
   for( i = 1; i < NBUILD - 1 && !builds[ i ].have(); i++ );
#endif
   return i;
}

/* Check one spline against the reference for build "first", and every size of
   block in it and the builds after it, up to but not including "last",
   against blocks of one. */
static void check_builds( const char *test, const Spline *sp, int first,
                          int last ) {
   static double x[ MXPOINT ], y[ MXPOINT ];
   static double one[ 6 ][ MXPOINT ], many[ 6 ][ MXPOINT ];
   const AstVspline *s = &sp->s;
   char what[ 100 ];
   int deriv, i, ib, j, k, order;

   for( order = 0; order < 2; order++ ) {

/* The points are in a random order, and then sorted on both axes. */
      make_points( s->tx, s->kx, s->nx, 7, x );
      make_points( s->ty, s->ky, s->ny, 11, y );
      if( order ) {
         for( i = 1; i < MXPOINT; i++ ) {
            double vx = x[ i ], vy = y[ i ];
            for( j = i; j > 0 && x[ j - 1 ] > vx; j-- ) x[ j ] = x[ j - 1 ];
            x[ j ] = vx;
            for( j = i; j > 0 && y[ j - 1 ] > vy; j-- ) y[ j ] = y[ j - 1 ];
            y[ j ] = vy;
         }
      }

      eval_blocks( test, builds[ first ].eval, sp, x, y, 1, 1, one );
      for( i = 0; i < MXPOINT; i++ ) {
         double want[ 6 ], limit[ 6 ];
         ref_eval( s, x[ i ], y[ i ], want, limit );
         for( j = 0; j < 6; j++ ) {
            if( !( fabs( one[ j ][ i ] - want[ j ] ) <= limit[ j ] ) ) {
               snprintf( what, sizeof( what ), "orders %d and %d, %s", s->kx,
                         s->ky, names[ j ] );
               fail( test, what, i, one[ j ][ i ], want[ j ] );
            }
         }
      }

      for( ib = first; ib < last; ib++ ) {
         if( !builds[ ib ].have() ) continue;
         for( k = 0; k < NSIZE; k++ ) {
            for( deriv = 0; deriv < 2; deriv++ ) {
               eval_blocks( test, builds[ ib ].eval, sp, x, y, sizes[ k ],
                            deriv, many );
               for( j = 0; j < ( deriv ? 6 : 2 ); j++ ) {
                  for( i = 0; i < MXPOINT; i++ ) {
                     if( !same( many[ j ][ i ], one[ j ][ i ] ) ) {
                        snprintf( what, sizeof( what ), "%s, orders %d and "
                                  "%d, blocks of %d, deriv=%d, %s",
                                  builds[ ib ].name, s->kx, s->ky, sizes[ k ],
                                  deriv, names[ j ] );
                        fail( test, what, i, many[ j ][ i ], one[ j ][ i ] );
                     }
                  }
               }
            }
         }
      }

/* The code for any order must give the bits of that for cubics. */
      if( s->kx == 4 && s->ky == 4 && first == 0 ) {
         for( deriv = 0; deriv < 2; deriv++ ) {
            eval_blocks( test, EvalAny, sp, x, y, BLOCK, deriv, many );
            for( j = 0; j < ( deriv ? 6 : 2 ); j++ ) {
               for( i = 0; i < MXPOINT; i++ ) {
                  if( !same( many[ j ][ i ], one[ j ][ i ] ) ) {
                     fail( test, "code for any order", i, many[ j ][ i ],
                           one[ j ][ i ] );
                  }
               }
            }
         }
      }
   }
}

/* Check one spline in every build. One that does not fuse, when others do, is
   checked by itself. */
static void check_spline( const char *test, const Spline *sp ) {
   int first = first_build();
   check_builds( test, sp, first, NBUILD );
   if( first > 0 ) check_builds( test, sp, 0, 1 );
}

/* The first estimate and the step of an inverse. */
static void test_step( void ) {
   double a[ BLOCK ], b[ BLOCK ], g[ BLOCK + 1 ];
   double f[ 6 ][ BLOCK ], dx[ BLOCK + 1 ], dy[ BLOCK + 1 ];
   const double *pf[ 6 ];
   int solved[ BLOCK + 1 ];
   int i, j, k;

   for( k = 0; k < NSIZE; k++ ) {
      int n = sizes[ k ];
      for( i = 0; i < n; i++ ) {
         a[ i ] = 100.0*uniform();
         b[ i ] = 100.0*uniform();
      }
      g[ n ] = MARK;
      astVsplineGuess( n, a, b, g );
      for( i = 0; i < n; i++ ) {
         double want = a[ i ] + a[ i ];
         if( !same( g[ i ], want - b[ i ] ) ) {
            fail( "guess", "value", i, g[ i ], want - b[ i ] );
         }
      }
      if( g[ n ] != MARK ) fail( "guess", "beyond the block", n, g[ n ], MARK );

      for( j = 0; j < 6; j++ ) {
         pf[ j ] = f[ j ];
         for( i = 0; i < n; i++ ) f[ j ][ i ] = 2.0*uniform() - 1.0;
      }

/* Every seventh is singular, and others are tiny, huge or infinite. */
      for( i = 0; i < n; i++ ) {
         double scale = 1.0;
         if( i%7 == 2 ) {
            f[ 4 ][ i ] = 2.0*f[ 2 ][ i ];
            f[ 5 ][ i ] = 2.0*f[ 3 ][ i ];
         }
         if( i%7 == 3 ) scale = 1.0E-101;
         if( i%7 == 4 ) scale = 1.0E101;
         if( i%7 == 5 ) scale = HUGE_VAL;
         for( j = 2; j < 6; j++ ) f[ j ][ i ] *= scale;
      }
      dx[ n ] = dy[ n ] = MARK;
      solved[ n ] = 99;
      astVsplineStep( n, pf, 16*DBL_EPSILON, 1.0E-200, 1.0E200, dx, dy,
                      solved );
      for( i = 0; i < n; i++ ) {
         int want = ( i%7 < 2 || i%7 == 6 );
         if( solved[ i ] != want ) {
            fail( "step", "solved", i, solved[ i ], want );
         } else if( want ) {
            double ru = f[ 2 ][ i ]*dx[ i ] + f[ 3 ][ i ]*dy[ i ];
            double rv = f[ 4 ][ i ]*dx[ i ] + f[ 5 ][ i ]*dy[ i ];
            double tol = 1.0E-14*( 1.0 + fabs( dx[ i ] ) + fabs( dy[ i ] ) );
            if( !( fabs( ru - f[ 0 ][ i ] ) <= tol ) ) {
               fail( "step", "u", i, ru, f[ 0 ][ i ] );
            }
            if( !( fabs( rv - f[ 1 ][ i ] ) <= tol ) ) {
               fail( "step", "v", i, rv, f[ 1 ][ i ] );
            }
         }
      }
      if( dx[ n ] != MARK || dy[ n ] != MARK || solved[ n ] != 99 ) {
         fail( "step", "beyond the block", n, dx[ n ], MARK );
      }
   }
}

int main( void ) {
   static Spline sp;
   int i, kx, ky;

   for( i = 0; i < NBUILD; i++ ) {
      printf( " testvspline: %s%s\n", builds[ i ].name,
              !builds[ i ].have() ? ": not on this processor" :
              i < first_build() ? ": does not fuse, so checked by itself" :
              "" );
   }

   for( kx = 1; kx <= MAXK; kx++ ) {
      for( ky = 1; ky <= MAXK; ky++ ) {
         make_spline( kx, ky, MXCOEF, MXCOEF - 2, UNEVEN, &sp );
         check_spline( "uneven knots", &sp );
         make_spline( kx, ky, MXCOEF - 1, MXCOEF, WIDE, &sp );
         check_spline( "wide knots", &sp );
         make_spline( kx, ky, MXCOEF, MXCOEF, REPEATED, &sp );
         check_spline( "repeated knots", &sp );
         make_spline( kx, ky, kx, ky, UNEVEN, &sp );
         check_spline( "one interval", &sp );
      }
   }
   test_step();

   if( nfail == 0 ) {
      printf( " All vspline tests passed\n" );
   } else {
      printf( "%d vspline tests failed\n", nfail );
   }
   return nfail ? 1 : 0;
}
