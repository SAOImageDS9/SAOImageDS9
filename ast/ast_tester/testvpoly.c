/*
*  Name:
*     testvpoly

*  Purpose:
*     Check the arithmetic of polynomials in src/vpoly.c.

*  Description:
*     Each function is compared bit for bit with a plain evaluation of one
*     point at a time, which rounds every product and every sum.
*     Blocks of many sizes are used, so that the points left over from a
*     whole number of vectors are checked too.

*  Notes:
*     - This is a native C test with no Fortran original.
*     - Much of vpoly.c is private, so this program includes that file rather
*     than linking with it. It must be compiled with the same options as the
*     library's own copy, since both need the compiler to follow the
*     arithmetic exactly as written.
*     - If the compiler does not promise to do that (see VMATH_LIBM_ONLY in
*     vmath_build.h), values need only agree to a small tolerance.
*/

#include "vpoly.c"

#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MXCOORD 6                 /* Most inputs */
#define MXPOW 9                   /* Highest power */
#define MXTERM 64                 /* Most terms in an output */
#define MXSTRIDE 261              /* Greatest distance between rows */
#define MARK -12345.678           /* Marks an element not to be written */

static int nfail = 0;

/* Report a failure, but only the first few of what may be many. */
static void fail( const char *test, const char *what, int n, int point,
                  double got, double want ) {
   if( nfail++ < 20 ) {
      fprintf( stderr, "testvpoly: %s: %s, point %d of %d: %.17g, expected "
               "%.17g\n", test, what, point, n, got, want );
   }
}

/* Two values with the same bits, or both NaN. */
static int same( double a, double b ) {
#if VMATH_LIBM_ONLY
   return a == b || !( a - a == 0.0 ) || !( b - b == 0.0 ) ||
          fabs( a - b ) <= 1.0E-13*( 1.0 + fabs( a ) );
#else
   uint64_t ia, ib;
   memcpy( &ia, &a, sizeof( ia ) );
   memcpy( &ib, &b, sizeof( ib ) );
   return ia == ib || ( a != a && b != b );
#endif
}

static void check( const char *test, const char *what, int n, int point,
                   double got, double want ) {
   if( !same( got, want ) ) fail( test, what, n, point, got, want );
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

/* The numbers of points in a block. */
static const int sizes[] = { 1, 2, 3, 7, 15, 16, 17, 255, 256 };
#define NSIZE ( (int)( sizeof( sizes )/sizeof( sizes[ 0 ] ) ) )

/* The highest powers. */
static const int maxima[] = { 0, 1, 2, 3, MXPOW };
#define NMAX ( (int)( sizeof( maxima )/sizeof( maxima[ 0 ] ) ) )

/* The reference evaluations, of one point. */
/* ---------------------------------------- */

/* a*b + c, rounded twice. The product is volatile so that no compiler can
   fuse it with the addition. */
static double ref_ma( double a, double b, double c ) {
   volatile double p;
   p = a*b;
   return p + c;
}

static void ref_powers( int mxpow, double x, double *p ) {
   int ip;
   p[ 0 ] = 1.0;
   p[ 1 ] = x;
   for( ip = 2; ip <= mxpow; ip++ ) p[ ip ] = p[ ip - 1 ]*x;
}

static void ref_cheby( int mxpow, double x, double *t ) {
   int ip;
   t[ 0 ] = 1.0;
   t[ 1 ] = x;
   for( ip = 2; ip <= mxpow; ip++ ) {
      t[ ip ] = ref_ma( 2.0*x, t[ ip - 1 ], -t[ ip - 2 ] );
   }
}

/* The powers of input i start at p[i]. */
static double ref_sum( int ncoord, int nterm, const double *coeff,
                       int *const *power, double (*p)[ MXPOW + 1 ] ) {
   double sum = 0.0;
   int i, j, k;
   for( k = 0; k < nterm; k++ ) {
      double f[ MXCOORD ];
      int nf = 0;
      for( i = 0; i < ncoord; i++ ) {
         if( power[ k ][ i ] > 0 ) f[ nf++ ] = p[ i ][ power[ k ][ i ] ];
      }
      if( nf == 0 ) {
         sum += coeff[ k ];
      } else {
         double t = coeff[ k ];
         for( j = 0; j < nf - 1; j++ ) t *= f[ j ];
         sum = ref_ma( t, f[ nf - 1 ], sum );
      }
   }
   return sum;
}

/* The functions under test. */
/* ------------------------- */
typedef struct Build {
   const char *name;
   int (*have)( void );                /* Can this processor run it? */
   void (*powers)( int, int, int, double * );
   void (*cheby)( int, int, int, double * );
   void (*scale)( int, double, double, double * );
   void (*sum)( int, int, int, const double *, int *const *,
                double *const *, int, double * );
   void (*powers1)( int, double * );
   void (*cheby1)( int, double * );
   double (*scale1)( double, double, double );
   double (*sum1)( int, int, const double *, int *const *, double *const * );
} Build;

/* The kernels as compiled for any processor, whatever the public functions
   choose. */
static void powers_base( int n, int mxpow, int stride, double *rows ) {
   PowersKernel( n, mxpow, stride, rows );
}
static void cheby_base( int n, int mxpow, int stride, double *rows ) {
   ChebyKernel( n, mxpow, stride, rows );
}
static void scale_base( int n, double scale, double offset, double *x ) {
   ScaleKernel( n, scale, offset, x );
}
static void sum_base( int n, int ncoord, int nterm, const double *coeff,
                      int *const *power, double *const *rows, int stride,
                      double *out ) {
   SumKernel( n, ncoord, nterm, coeff, power, rows, stride, out );
}

static int yes( void ) { return 1; }

static const Build builds[] = {
   { "any processor", yes, powers_base, cheby_base, scale_base, sum_base,
     astVpolyPowers1, astVpolyCheby1, astVpolyScale1, astVpolySum1 },
#if VMATH_USE_AVX2
   { "AVX2", HaveAvx2, PowersAvx2, ChebyAvx2, ScaleAvx2, SumAvx2,
     astVpolyPowers1, astVpolyCheby1, astVpolyScale1, astVpolySum1 },
#endif
#if VMATH_USE_AVX512
   { "AVX-512", HaveAvx512, PowersAvx512, ChebyAvx512, ScaleAvx512,
     SumAvx512, astVpolyPowers1, astVpolyCheby1, astVpolyScale1,
     astVpolySum1 },
#endif
   { "public functions", yes, astVpolyPowers, astVpolyCheby, astVpolyScale,
     astVpolySum, astVpolyPowers1, astVpolyCheby1, astVpolyScale1,
     astVpolySum1 }
};
#define NBUILD ( (int)( sizeof( builds )/sizeof( builds[ 0 ] ) ) )

/* The tests. */
/* ---------- */

/* Rows of powers or Chebyshev values, for a block and for one point. */
static void check_rows( const char *test, const Build *b, int cheby, int n,
                        int stride, int mxpow, const double *x ) {
   static double rows[ ( MXPOW + 2 )*MXSTRIDE ];
   double one[ MXPOW + 2 ];
   double want[ MXPOW + 1 ];
   int ip, point;

/* One more row than is needed, to see that it is not touched. Elements that
   should not change hold a marker. */
   for( ip = 0; ip < ( MXPOW + 2 )*stride; ip++ ) rows[ ip ] = MARK;
   for( point = 0; point < n; point++ ) {
      rows[ point ] = 1.0;
      rows[ stride + point ] = x[ point ];
   }
   ( cheby ? b->cheby : b->powers )( n, mxpow, stride, rows );

   for( point = 0; point < n; point++ ) {
      if( cheby ) {
         ref_cheby( mxpow, x[ point ], want );
      } else {
         ref_powers( mxpow, x[ point ], want );
      }
      for( ip = 0; ip < MXPOW + 2; ip++ ) one[ ip ] = MARK;
      one[ 0 ] = 1.0;
      one[ 1 ] = x[ point ];
      ( cheby ? b->cheby1 : b->powers1 )( mxpow, one );
      for( ip = 0; ip < MXPOW + 2; ip++ ) {
         double w = ( ip <= mxpow || ip < 2 ) ? want[ ip ] : MARK;
         check( test, b->name, n, point, rows[ ip*stride + point ], w );
         check( test, "one point", n, point, one[ ip ], w );
      }
   }
   for( ip = 0; ip < MXPOW + 2; ip++ ) {
      for( point = n; point < stride; point++ ) {
         check( test, "beyond the block", n, point, rows[ ip*stride + point ],
                MARK );
      }
   }
}

static void test_rows( const Build *b ) {
   double x[ AST__VPOLY_BLOCK ];
   int is, im, point, cheby;
   for( cheby = 0; cheby < 2; cheby++ ) {
      const char *test = cheby ? "test_cheby" : "test_powers";
      for( is = 0; is < NSIZE; is++ ) {
         for( im = 0; im < NMAX; im++ ) {
            for( point = 0; point < sizes[ is ]; point++ ) {
               x[ point ] = 2.0*uniform() - 1.0;
               if( !cheby ) x[ point ] *= 1.0E3;
            }
            check_rows( test, b, cheby, sizes[ is ], sizes[ is ],
                        maxima[ im ], x );
            check_rows( test, b, cheby, sizes[ is ], sizes[ is ] + 5,
                        maxima[ im ], x );
         }
      }
   }
}

static void test_scale( const Build *b ) {
   double x[ AST__VPOLY_BLOCK + 1 ], x0[ AST__VPOLY_BLOCK + 1 ];
   int is, point;
   for( is = 0; is < NSIZE; is++ ) {
      int n = sizes[ is ];
      double scale = 2.0/( 0.1 + uniform() );
      double offset = -scale*uniform();
      for( point = 0; point <= n; point++ ) x0[ point ] = uniform();
      if( n > 2 ) x0[ 1 ] = HUGE_VAL;
      memcpy( x, x0, sizeof( x[ 0 ] )*(size_t)( n + 1 ) );
      b->scale( n, scale, offset, x );
      for( point = 0; point < n; point++ ) {
         double want = ref_ma( x0[ point ], scale, offset );
         check( "test_scale", b->name, n, point, x[ point ], want );
         check( "test_scale", "one point", n, point,
                b->scale1( x0[ point ], scale, offset ), want );
      }
      check( "test_scale", "beyond the block", n, n, x[ n ], x0[ n ] );
   }
}

/* The sum of terms at points whose inputs are x[i][point]. */
static void check_sum( const char *test, const Build *b, int n, int stride,
                       int ncoord, int nterm, const double *coeff,
                       int *const *power,
                       double (*x)[ AST__VPOLY_BLOCK ] ) {
   static double buf[ MXCOORD ][ ( MXPOW + 1 )*MXSTRIDE ];
   double out[ AST__VPOLY_BLOCK + 1 ];
   double p[ MXCOORD ][ MXPOW + 1 ];
   double *rows[ MXCOORD ], *powers[ MXCOORD ];
   int i, ip, point;

   for( i = 0; i < ncoord; i++ ) {
      rows[ i ] = buf[ i ];
      powers[ i ] = p[ i ];
      for( point = 0; point < n; point++ ) {
         ref_powers( MXPOW, x[ i ][ point ], p[ i ] );
         for( ip = 0; ip <= MXPOW; ip++ ) {
            buf[ i ][ ip*stride + point ] = p[ i ][ ip ];
         }
      }
   }
   for( point = 0; point <= n; point++ ) out[ point ] = MARK;
   b->sum( n, ncoord, nterm, coeff, power, rows, stride, out );
   for( point = 0; point < n; point++ ) {
      double want;
      for( i = 0; i < ncoord; i++ ) ref_powers( MXPOW, x[ i ][ point ], p[ i ] );
      want = ref_sum( ncoord, nterm, coeff, power, p );
      check( test, b->name, n, point, out[ point ], want );
      check( test, "one point", n, point,
             b->sum1( ncoord, nterm, coeff, power, powers ), want );
   }
   check( test, "beyond the block", n, n, out[ n ], MARK );
}

/* The terms use every combination of inputs: bit i of the number of a term
   says whether it uses input i. So zero powers come in every position. */
static void test_sum( const Build *b ) {
   static double x[ MXCOORD ][ AST__VPOLY_BLOCK ];
   double coeff[ MXTERM ];
   int pw[ MXTERM ][ MXCOORD ];
   int *power[ MXTERM ];
   int ncoord, is, i, k, point;

   for( k = 0; k < MXTERM; k++ ) power[ k ] = pw[ k ];
   for( ncoord = 1; ncoord <= MXCOORD; ncoord++ ) {
      int all = 1 << ncoord;
      for( k = 0; k < all; k++ ) {
         coeff[ k ] = 2.0*uniform() - 1.0;
         for( i = 0; i < ncoord; i++ ) {
            pw[ k ][ i ] = ( k >> i ) & 1 ?
                           1 + (int)( uniform()*MXPOW ) : 0;
         }
      }
      for( i = 0; i < ncoord; i++ ) {
         for( point = 0; point < AST__VPOLY_BLOCK; point++ ) {
            x[ i ][ point ] = 3.0*uniform() - 1.5;
         }
      }
      for( is = 0; is < NSIZE; is++ ) {
         int n = sizes[ is ];
         check_sum( "test_sum", b, n, n, ncoord, all, coeff, power, x );
         check_sum( "test_sum", b, n, n + 5, ncoord, all, coeff, power, x );
      }

/* Each term by itself, and each pair of neighbours. */
      for( k = 0; k < all; k++ ) {
         check_sum( "test_sum", b, 17, 17, ncoord, 1, coeff + k, power + k,
                    x );
         if( k + 1 < all ) {
            check_sum( "test_sum", b, 17, 17, ncoord, 2, coeff + k,
                       power + k, x );
         }
      }
   }
}

/* Values that overflow, are not finite, or are negative zero. */
static void test_special( const Build *b ) {
   static double x[ MXCOORD ][ AST__VPOLY_BLOCK ];
   double special[ 8 ];
   double coeff[ 5 ] = { -0.0, 1.0, -1.0, 1.0E200, 0.5 };
   int pw[ 5 ][ 2 ] = { { 0, 0 }, { 1, 0 }, { 0, 3 }, { 3, 1 }, { 1, 1 } };
   int *power[ 5 ];
   int k, point;

   special[ 0 ] = HUGE_VAL;
   special[ 1 ] = -HUGE_VAL;
   special[ 2 ] = HUGE_VAL - HUGE_VAL;
   special[ 3 ] = 1.0E200;
   special[ 4 ] = -1.0E200;
   special[ 5 ] = -0.0;
   special[ 6 ] = 0.0;
   special[ 7 ] = 5.0E-324;
   for( k = 0; k < 5; k++ ) power[ k ] = pw[ k ];
   for( point = 0; point < 64; point++ ) {
      x[ 0 ][ point ] = special[ point % 8 ];
      x[ 1 ][ point ] = special[ point/8 ];
   }
   for( k = 0; k < 5; k++ ) {
      check_sum( "test_special", b, 64, 64, 2, 1, coeff + k, power + k, x );
   }
   check_sum( "test_special", b, 64, 64, 2, 5, coeff, power, x );
   check_rows( "test_special", b, 0, 64, 64, MXPOW, x[ 0 ] );
   check_rows( "test_special", b, 1, 64, 64, MXPOW, x[ 0 ] );

/* A sum of no terms is +0.0. */
   check_sum( "test_special", b, 64, 64, 2, 0, coeff, power, x );
}

int main( void ) {
   int ib;
   for( ib = 0; ib < NBUILD; ib++ ) {
      if( !builds[ ib ].have() ) {
         printf( " testvpoly: %s: not on this processor\n",
                 builds[ ib ].name );
         continue;
      }
      test_rows( builds + ib );
      test_scale( builds + ib );
      test_sum( builds + ib );
      test_special( builds + ib );
      printf( " testvpoly: %s\n", builds[ ib ].name );
   }
   if( nfail ) {
      printf( " testvpoly: %d failures\n", nfail );
      return 1;
   }
   printf( " All vpoly tests passed\n" );
   return 0;
}
