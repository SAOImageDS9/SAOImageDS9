/*
*  Name:
*     testvmath

*  Purpose:
*     Check the vectorisable trigonometric kernels in src/vmath.c.

*  Description:
*     The kernels are compared bit for bit with results from the Rust port
*     of AST, from which they were translated, and with the exact values of
*     the functions, found with double-double arithmetic. The arguments that
*     each kernel accepts are checked at their limits.

*  Notes:
*     - This is a native C test with no Fortran original.
*     - The kernels are private to vmath.c, so this program includes that
*     file rather than linking with it. It must be compiled with the same
*     options as the library's own copy, since both need the compiler to
*     follow the arithmetic exactly as written.
*     - If the build cannot support the kernels (see VMATH_LIBM_ONLY in
*     vmath.c), only the use of the platform's libm is checked.
*/

#include "vmath.c"

#include <fenv.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PI 3.14159265358979323846
#define PIBY2 1.57079632679489661923

/* The floating-point exceptions that a program may choose to trap. */
#if defined(FE_OVERFLOW) && defined(FE_INVALID)
#define TRAPS ( FE_OVERFLOW | FE_INVALID )
#else
#define TRAPS 0
#endif

static int nfail = 0;

/* Report a failure, but only the first few of what may be many. */
static void fail( const char *test, const char *what, double a, double b,
                  double got, double want ) {
   if( nfail++ < 20 ) {
      fprintf( stderr, "testvmath: %s: %s(%.17g,%.17g) = %.17g, expected "
               "%.17g\n", test, what, a, b, got, want );
   }
}

static uint64_t bits( double v ) {
   uint64_t u;
   memcpy( &u, &v, sizeof( u ) );
   return u;
}

static double from_bits( uint64_t u ) {
   double v;
   memcpy( &v, &u, sizeof( v ) );
   return v;
}

/* Two values with the same bits, or both NaN. */
static int same( double a, double b ) {
   return bits( a ) == bits( b ) || ( a != a && b != b );
}

#if !VMATH_LIBM_ONLY

/* The double "k" places along from "v", away from zero if "k" is positive. */
static double step( double v, int k ) {
   return from_bits( bits( v ) + (uint64_t)(int64_t) k );
}

/* The number of doubles between two finite values. */
static double ulps( double a, double b ) {
   int64_t ia = (int64_t)( bits( a ) & INT64_MAX );
   int64_t ib = (int64_t)( bits( b ) & INT64_MAX );
   if( signbit( a ) ) ia = -ia;
   if( signbit( b ) ) ib = -ib;
   return fabs( (double) ia - (double) ib ) < 1.0E15 ?
          (double)( ia > ib ? ia - ib : ib - ia ) : 1.0E15;
}

/* A deterministic sequence of values in [0,1) (SplitMix64). */
static uint64_t seed;
static double uniform( void ) {
   uint64_t z = ( seed += UINT64_C( 0x9e3779b97f4a7c15 ) );
   z = ( z ^ ( z >> 30 ) )*UINT64_C( 0xbf58476d1ce4e5b9 );
   z = ( z ^ ( z >> 27 ) )*UINT64_C( 0x94d049bb133111eb );
   z ^= z >> 31;
   return (double)( z >> 11 )/9007199254740992.0;
}

/* A value of either sign whose magnitude is from 2^-40 to 2^40. */
static double spread( void ) {
   double v = ldexp( 1.0 + uniform(), (int)( uniform()*80.0 ) - 40 );
   return uniform() < 0.5 ? -v : v;
}

/* Double-double arithmetic: a value is hi + lo, with lo no more than half an
   ULP of hi. */
typedef struct Dd { double hi, lo; } Dd;

static Dd dd( double hi, double lo ) {
   Dd r;
   r.hi = hi;
   r.lo = lo;
   return r;
}

static Dd dd_two_sum( double a, double b ) {
   double s = a + b;
   double bb = s - a;
   return dd( s, ( a - ( s - bb ) ) + ( b - bb ) );
}

static Dd dd_quick_sum( double a, double b ) {
   double s = a + b;
   return dd( s, b - ( s - a ) );
}

static Dd dd_two_prod( double a, double b ) {
   double ca = 134217729.0*a, cb = 134217729.0*b;
   double ah = ca - ( ca - a ), bh = cb - ( cb - b );
   double al = a - ah, bl = b - bh;
   double p = a*b;
   return dd( p, ( ( ah*bh - p ) + ah*bl + al*bh ) + al*bl );
}

static Dd dd_neg( Dd a ) { return dd( -a.hi, -a.lo ); }

static Dd dd_add( Dd a, Dd b ) {
   Dd s = dd_two_sum( a.hi, b.hi );
   return dd_quick_sum( s.hi, s.lo + ( a.lo + b.lo ) );
}

static Dd dd_mul( Dd a, Dd b ) {
   Dd p = dd_two_prod( a.hi, b.hi );
   return dd_quick_sum( p.hi, p.lo + ( a.hi*b.lo + a.lo*b.hi ) );
}

static Dd dd_div( Dd a, double d ) {
   double q = a.hi/d;
   Dd p = dd_two_prod( q, d );
   return dd_quick_sum( q, ( ( ( a.hi - p.hi ) - p.lo ) + a.lo )/d );
}

static double dd_round( Dd v ) {
   return v.lo == 0.0 ? v.hi : v.hi + v.lo;
}

/* The Taylor series of a sine or cosine, from its first term, the square of
   the argument, and the power of the argument in the first term. */
static Dd series( Dd first, Dd r2, double n ) {
   Dd sum = first, term = first;
   for( int i = 0; i < 40; i++, n += 2.0 ) {
      term = dd_div( dd_mul( term, r2 ), -( n + 1.0 )*( n + 2.0 ) );
      sum = dd_add( sum, term );
      if( fabs( term.hi ) < fabs( sum.hi )*1.0E-40 ) break;
   }
   return sum;
}

/* The sine and cosine of "x" as double-doubles, for |x| up to 2^30. The
   argument is reduced by a multiple of pi/2, held as four doubles, with the
   products summed exactly as a non-overlapping expansion. */
static void sincos_dd( double x, Dd *s, Dd *c ) {
   static const double pio2[ 4 ] = { PIBY2, 6.123233995736766E-17,
                                     -1.4973849048591698E-33,
                                     5.562271104316826E-50 };
   double terms[ 9 ], part[ 10 ];
   int npart = 0;

   if( fabs( x ) < 1.0/67108864.0 ) {
      *s = dd( x, -x*x*x/6.0 );
      *c = dd( 1.0, -x*x/2.0 );
      return;
   }

   double k = floor( x*0.63661977236758134308 + 0.5 );
   terms[ 0 ] = x;
   for( int i = 0; i < 4; i++ ) {
      Dd p = dd_two_prod( k, pio2[ i ] );
      terms[ 2*i + 1 ] = -p.hi;
      terms[ 2*i + 2 ] = -p.lo;
   }
   for( int i = 0; i < 9; i++ ) {
      double t = terms[ i ];
      int nkept = 0;
      for( int j = 0; j < npart; j++ ) {
         Dd sum = dd_two_sum( t, part[ j ] );
         if( sum.lo != 0.0 ) part[ nkept++ ] = sum.lo;
         t = sum.hi;
      }
      part[ nkept++ ] = t;
      npart = nkept;
   }
   Dd r = dd( 0.0, 0.0 );
   for( int j = npart - 1; j >= 0; j-- ) r = dd_add( r, dd( part[ j ], 0.0 ) );

   Dd r2 = dd_mul( r, r );
   Dd sr = series( r, r2, 1.0 );
   Dd cr = series( dd( 1.0, 0.0 ), r2, 0.0 );
   switch( ( (int64_t) k ) & 3 ) {
      case 0: *s = sr; *c = cr; break;
      case 1: *s = cr; *c = dd_neg( sr ); break;
      case 2: *s = dd_neg( sr ); *c = dd_neg( cr ); break;
      default: *s = dd_neg( cr ); *c = sr;
   }
}

/* The arctangent of y/x, rounded once. The platform's libm supplies only a
   starting value, which is corrected in double-double arithmetic. */
static double atan2_ref( double y, double x ) {
   int e;
   Dd s, c;
   (void) frexp( fabs( y ) > fabs( x ) ? y : x, &e );
   y = ldexp( y, -e );
   x = ldexp( x, -e );
   double t = atan2( y, x );
   sincos_dd( t, &s, &c );
   Dd num = dd_add( dd_mul( dd( y, 0.0 ), c ),
                    dd_neg( dd_mul( dd( x, 0.0 ), s ) ) );
   Dd den = dd_add( dd_mul( dd( x, 0.0 ), c ), dd_mul( dd( y, 0.0 ), s ) );
   return dd_round( dd_add( dd( t, 0.0 ), dd( num.hi/den.hi, 0.0 ) ) );
}

/* The kernels give the bits that the Rust port gives, both with and without
   fused arithmetic. */
static void test_rust_bits( void ) {
   const char *dir = getenv( "srcdir" );
   char path[ 1024 ], line[ 256 ];
   uint64_t a, b, w[ 4 ];
   double s, c;
   int n = 0;

   snprintf( path, sizeof( path ), "%s/fixtures/vmath/kernels.txt",
             dir ? dir : "." );
   FILE *fd = fopen( path, "r" );
   if( !fd ) {
      fprintf( stderr, "testvmath: cannot open %s\n", path );
      nfail++;
      return;
   }
   while( fgets( line, sizeof( line ), fd ) ) {
      if( sscanf( line, "A %" SCNx64 " %" SCNx64 " %" SCNx64 " %" SCNx64,
                  &a, &b, w, w + 1 ) == 4 ) {
         double y = from_bits( a ), x = from_bits( b );
         for( int fused = 0; fused < 2; fused++ ) {
            double want = from_bits( w[ fused ] );
            double got = Atan2Kernel( y, x, fused );
            if( !same( got, want ) ) {
               fail( "test_rust_bits", fused ? "atan2 (fused)" : "atan2", y,
                     x, got, want );
            }
         }
         if( !Atan2Covers( y, x ) ) {
            fail( "test_rust_bits", "Atan2Covers", y, x, 0.0, 1.0 );
         }
         n++;
      } else if( sscanf( line, "S %" SCNx64 " %" SCNx64 " %" SCNx64 " %"
                         SCNx64 " %" SCNx64, &a, w, w + 1, w + 2, w + 3 )
                 == 5 ) {
         double x = from_bits( a );
         for( int fused = 0; fused < 2; fused++ ) {
            double ws = from_bits( w[ 2*fused ] );
            double wc = from_bits( w[ 2*fused + 1 ] );
            SinCosKernel( x, &s, &c, fused );
            if( !same( s, ws ) ) {
               fail( "test_rust_bits", fused ? "sin (fused)" : "sin", x, 0.0,
                     s, ws );
            }
            if( !same( c, wc ) ) {
               fail( "test_rust_bits", fused ? "cos (fused)" : "cos", x, 0.0,
                     c, wc );
            }
         }
         if( !SinCosCovers( x ) ) {
            fail( "test_rust_bits", "SinCosCovers", x, 0.0, 0.0, 1.0 );
         }
         n++;
      }
   }
   fclose( fd );
   if( n != 3000 ) {
      fail( "test_rust_bits", "records read", 0.0, 0.0, n, 3000.0 );
   }
}

static double check_atan2( double y, double x ) {
   double want = atan2_ref( y, x ), total = 0.0;
   for( int fused = 0; fused < 2; fused++ ) {
      double got = Atan2Kernel( y, x, fused );
      double d = ulps( got, want );
      if( d > 1.0 ) fail( "test_atan2_ulp", "atan2", y, x, got, want );
      total += d;
   }
   return total;
}

/* The arctangent is within one ULP of the exact value. */
static void test_atan2_ulp( void ) {
   static const double edge[ 5 ] = { 7.0/16.0, 11.0/16.0, 19.0/16.0,
                                     39.0/16.0, 1.0 };
   double worst = 0.0;

   seed = 1;
   for( int i = 0; i < 500000; i++ ) {
      double lon = 2.0*PI*uniform(), lat = PI*( uniform() - 0.5 );
      worst += check_atan2( lat, lon );
      double y = spread(), x = spread();
      worst += check_atan2( y, x );
   }
   for( int i = 0; i < 5; i++ ) {
      for( int k = -3; k <= 3; k++ ) {
         double r = step( edge[ i ], k );
         for( int q = 0; q < 4; q++ ) {
            double sy = ( q & 1 ) ? -1.0 : 1.0, sx = ( q & 2 ) ? -1.0 : 1.0;
            worst += check_atan2( sy*r, sx );
            worst += check_atan2( sy*r*3.5, sx*3.5 );
         }
      }
   }

/* A kernel that is never rounded the other way is not the kernel. */
   if( worst == 0.0 ) {
      fail( "test_atan2_ulp", "total difference", 0.0, 0.0, 0.0, 1.0 );
   }
}

static double check_sincos( double x ) {
   double s, c, total = 0.0;
   Dd sd, cd;
   sincos_dd( x, &sd, &cd );
   double ws = dd_round( sd ), wc = dd_round( cd );
   for( int fused = 0; fused < 2; fused++ ) {
      SinCosKernel( x, &s, &c, fused );
      double ds = ulps( s, ws ), dc = ulps( c, wc );
      if( ds > 1.0 ) fail( "test_sincos_ulp", "sin", x, 0.0, s, ws );
      if( dc > 1.0 ) fail( "test_sincos_ulp", "cos", x, 0.0, c, wc );
      total += ds + dc;
   }
   return total;
}

/* The sine and cosine are within one ULP of the exact values. */
static void test_sincos_ulp( void ) {
   double worst = 0.0;

   seed = 2;
   for( int i = 0; i < 500000; i++ ) {
      worst += check_sincos( 4.0*PI*( uniform() - 0.5 ) );
      double x = spread();
      if( fabs( x ) <= 1.0E6 ) worst += check_sincos( x );
   }
   for( int k = -40; k <= 40; k++ ) {
      if( k == 0 ) continue;
      for( int d = -2; d <= 2; d++ ) {
         worst += check_sincos( step( k*( PIBY2/2.0 ), d ) );
      }
   }

/* Large multiples of pi/2, where the reduction cancels most heavily. */
   for( int i = 0; i < 100000; i++ ) {
      int k = 1 + (int)( 636000.0*uniform() );
      worst += check_sincos( step( k*PIBY2, i % 5 - 2 ) );
   }
   if( worst == 0.0 ) {
      fail( "test_sincos_ulp", "total difference", 0.0, 0.0, 0.0, 1.0 );
   }
}

/* The arguments accepted for an arctangent, at each limit, in every
   quadrant. Where they are accepted, the residual found with a fused
   multiply-add and without one must give the same result. */
static void test_atan2_limits( void ) {
   double big = ldexp( 1.0, 511 ), least = ldexp( 1.0, -967 );
   double p55 = ldexp( 1.0, 55 ), p62 = ldexp( 1.0, 62 );
   double m960 = ldexp( 1.0, -960 ), p510 = ldexp( 1.0, 510 );
   struct { double y, x; int ok; } cases[] = {
      { big, 1.0, 0 }, { 1.0, big, 0 },
      { step( big, -1 ), 1.0, 1 }, { 1.0, step( big, -1 ), 1 },
      { least, 1.0, 1 }, { step( least, -1 ), 1.0, 0 },

/* The quotient at 2^511. */
      { p510, 0.5, 0 }, { step( p510, -1 ), 0.5, 1 },

/* The quotient at the least normal double. */
      { least, p55, 1 }, { least, step( p55, -1 ), 1 },
      { least, step( p55, 1 ), 0 }, { m960, p62, 1 },
      { m960, step( p62, 1 ), 0 },

      { 1.0E-300, -1.0E300, 0 }, { 1.0E-300, 1.0, 0 }, { 1.0, 1.0E300, 0 },
      { 1.0E300, 1.0, 0 }, { 1.0E-280, -1.0E10, 1 }, { 1.0E150, 1.0E-3, 1 },
      { 0.0, 1.0, 0 }, { 1.0, 0.0, 0 }, { HUGE_VAL, 1.0, 0 },
      { 1.0, HUGE_VAL, 0 }, { NAN, 1.0, 0 }, { 1.0, NAN, 0 } };

   for( size_t i = 0; i < sizeof( cases )/sizeof( cases[ 0 ] ); i++ ) {
      for( int q = 0; q < 4; q++ ) {
         double y = ( q & 1 ) ? -cases[ i ].y : cases[ i ].y;
         double x = ( q & 2 ) ? -cases[ i ].x : cases[ i ].x;
         if( Atan2Covers( y, x ) != cases[ i ].ok ) {
            fail( "test_atan2_limits", "Atan2Covers", y, x, !cases[ i ].ok,
                  cases[ i ].ok );
         }
         if( cases[ i ].ok ) {
            double a = Residual( y, y/x, x, 0 ), b = Residual( y, y/x, x, 1 );
            if( !same( a, b ) ) {
               fail( "test_atan2_limits", "residual (fused or not)", y, x, a,
                     b );
            }
         }
      }
   }
}

/* The arguments accepted for a sine and cosine. */
static void test_sincos_limits( void ) {
   static const double no[] = { 0.0, NAN, HUGE_VAL, 1.0E7, DBL_MAX };
   static const double yes[] = { 5.0E-324, 1.0E-300, 1.0, 1.0E6 };
   for( size_t i = 0; i < sizeof( no )/sizeof( no[ 0 ] ); i++ ) {
      if( SinCosCovers( no[ i ] ) || SinCosCovers( -no[ i ] ) ) {
         fail( "test_sincos_limits", "SinCosCovers", no[ i ], 0.0, 1.0, 0.0 );
      }
   }
   for( size_t i = 0; i < sizeof( yes )/sizeof( yes[ 0 ] ); i++ ) {
      if( !SinCosCovers( yes[ i ] ) || !SinCosCovers( -yes[ i ] ) ) {
         fail( "test_sincos_limits", "SinCosCovers", yes[ i ], 0.0, 0.0, 1.0 );
      }
   }
}

/* Asking whether arguments are accepted raises no exception that a program
   may trap. (test_block_bad checks bad values, which are never given to
   Atan2Covers.) */
static void test_covers_quiet( void ) {
   volatile double pairs[ 2 ][ 2 ] = { { 1000.0, 1000.0 }, { 0.0, 0.0 } };
   pairs[ 1 ][ 0 ] = ldexp( 1.0, 510 );
   pairs[ 1 ][ 1 ] = ldexp( 1.0, -900 );
   for( int i = 0; i < 2; i++ ) {
      feclearexcept( FE_ALL_EXCEPT );
      volatile int covers = Atan2Covers( pairs[ i ][ 0 ], pairs[ i ][ 1 ] );
      (void) covers;
      if( fetestexcept( TRAPS ) ) {
         fail( "test_covers_quiet", "exceptions from Atan2Covers",
               pairs[ i ][ 0 ], pairs[ i ][ 1 ], 1.0, 0.0 );
      }
   }
}
#endif

/* The functions for a single value use the kernel where it accepts the
   arguments, and the platform's libm elsewhere. */
static void test_single_value( void ) {
   static const double v[] = { 0.0, -0.0, 1.0, -1.0, 0.3, -2.5, 1.0E7, -1.0E7,
                               1.0E-310, 1.0E200, HUGE_VAL, -HUGE_VAL, NAN };
   int nv = (int)( sizeof( v )/sizeof( v[ 0 ] ) );
   double s, c;

   for( int fused = 0; fused < 2; fused++ ) {
      for( int i = 0; i < nv; i++ ) {
         for( int j = 0; j < nv; j++ ) {
            double want = atan2( v[ i ], v[ j ] );
#if !VMATH_LIBM_ONLY
            if( Atan2Covers( v[ i ], v[ j ] ) ) {
               want = Atan2Kernel( v[ i ], v[ j ], fused );
            }
#endif
            double got = Atan2Value( v[ i ], v[ j ], fused );
            if( !same( got, want ) ) {
               fail( "test_single_value", "atan2", v[ i ], v[ j ], got, want );
            }
         }

         double ws = sin( v[ i ] ), wc = cos( v[ i ] );
#if !VMATH_LIBM_ONLY
         if( SinCosCovers( v[ i ] ) ) {
            SinCosKernel( v[ i ], &ws, &wc, fused );
         }
#endif

/* The sine of a zero has its sign. That is not left to libm, since a compiler
   may replace calls of sin and cos by one of a function that loses it. */
         if( v[ i ] == 0.0 ) {
            ws = v[ i ];
            wc = 1.0;
         }
         SinCosValue( v[ i ], &s, &c, fused );
         if( !same( s, ws ) ) {
            fail( "test_single_value", "sin", v[ i ], 0.0, s, ws );
         }
         if( !same( c, wc ) ) {
            fail( "test_single_value", "cos", v[ i ], 0.0, c, wc );
         }
      }
   }
}

/* Whether the block functions use fused arithmetic on this processor. */
static int fused_blocks( void ) {
#if VMATH_USE_AVX512
   if( HaveAvx512() ) return 1;
#endif
#if VMATH_USE_AVX2
   return VMATH_HAS_FMA || HaveAvx2();
#else
   return VMATH_HAS_FMA;
#endif
}

#define BAD ( -DBL_MAX )
#define NB AST__VMATH_BLOCK

/* What a point with no bad values, away from the poles, should give. */
static void one_forward( double x, double y, double z, double *lon,
                         double *lat ) {
   double d2 = x*x + y*y;
   int fused = fused_blocks();
   *lon = d2 == 0.0 ? 0.0 : Atan2Value( y, x, fused );
   *lat = z == 0.0 ? 0.0 : Atan2Value( z, sqrt( d2 ), fused );
}

static void one_inverse( double lon, double lat, double *x, double *y,
                         double *z ) {
   double sa, ca, sb, cb;
   int fused = fused_blocks();
   SinCosValue( lon, &sa, &ca, fused );
   SinCosValue( lat, &sb, &cb, fused );
   *x = ca*cb;
   *y = sa*cb;
   *z = sb;
}

/* Fill arrays with directions, with vectors of several lengths. */
static double bx[ NB ], by[ NB ], bz[ NB ], blon[ NB ], blat[ NB ];
static void fill_block( void ) {
   for( int i = 0; i < NB; i++ ) {
      blon[ i ] = -3.0 + 6.1*i/NB;
      blat[ i ] = -1.5 + 3.02*( ( 37*i ) % NB )/NB;
      double r = i % 3 == 0 ? 1.0 : i % 3 == 1 ? 1000.0 : 0.02;
      bx[ i ] = r*cos( blon[ i ] )*cos( blat[ i ] );
      by[ i ] = r*sin( blon[ i ] )*cos( blat[ i ] );
      bz[ i ] = r*sin( blat[ i ] );
   }
}

static void expect( const char *test, const char *what, int n, int i,
                    double got, double want ) {
   if( !same( got, want ) ) fail( test, what, n, i, got, want );
}

/* Each point of a block, of whatever size, has the value that the functions
   for a single value give, including points with a zero coordinate. */
static void test_block_values( void ) {
   static const int sizes[] = { 1, 2, 3, 7, 255, 256 };
   double a[ NB ], b[ NB ], c[ NB ], x, y, z;

   fill_block();
   by[ 2 ] = 0.0;
   bz[ 5 ] = 0.0;
   bx[ 6 ] = 0.0;
   blat[ 1 ] = 0.0;
   blon[ 4 ] = -0.0;
   blon[ 100 ] = 1.0E7;
   for( int k = 0; k < 6; k++ ) {
      int n = sizes[ k ];
      for( int i = 0; i < NB; i++ ) a[ i ] = b[ i ] = c[ i ] = 99.0;
      astVmathCartToSph( n, BAD, 1.5, bx, by, bz, a, b );
      for( int i = 0; i < NB; i++ ) {
         x = y = 99.0;
         if( i < n ) one_forward( bx[ i ], by[ i ], bz[ i ], &x, &y );
         expect( "test_block_values", "longitude", n, i, a[ i ], x );
         expect( "test_block_values", "latitude", n, i, b[ i ], y );
      }
      for( int i = 0; i < NB; i++ ) a[ i ] = b[ i ] = c[ i ] = 99.0;
      astVmathSphToCart( n, BAD, blon, blat, a, b, c );
      for( int i = 0; i < NB; i++ ) {
         x = y = z = 99.0;
         if( i < n ) one_inverse( blon[ i ], blat[ i ], &x, &y, &z );
         expect( "test_block_values", "x", n, i, a[ i ], x );
         expect( "test_block_values", "y", n, i, b[ i ], y );
         expect( "test_block_values", "z", n, i, c[ i ], z );
      }
   }
}

/* A bad coordinate makes its own point bad, leaves the others alone, and
   raises no exception that a program may trap. */
static void test_block_bad( void ) {
   static const int where[] = { 0, 1, 254, 255 };
   double a[ NB ], b[ NB ], c[ NB ], a0[ NB ], b0[ NB ], c0[ NB ];

   fill_block();
   for( int axis = 0; axis < 5; axis++ ) {
      double *in = axis == 0 ? bx : axis == 1 ? by : axis == 2 ? bz :
                   axis == 3 ? blon : blat;
      int fwd = axis < 3;
      for( int k = 0; k < 4; k++ ) {
         int bad = where[ k ];
         double save = in[ bad ];
         if( fwd ) {
            astVmathCartToSph( NB, BAD, 1.5, bx, by, bz, a0, b0 );
         } else {
            astVmathSphToCart( NB, BAD, blon, blat, a0, b0, c0 );
         }
         in[ bad ] = BAD;
         feclearexcept( FE_ALL_EXCEPT );
         if( fwd ) {
            astVmathCartToSph( NB, BAD, 1.5, bx, by, bz, a, b );
         } else {
            astVmathSphToCart( NB, BAD, blon, blat, a, b, c );
         }
         if( fetestexcept( TRAPS ) ) {
            fail( "test_block_bad", "exceptions", axis, bad, 1.0, 0.0 );
         }
         in[ bad ] = save;
         a0[ bad ] = b0[ bad ] = c0[ bad ] = BAD;
         for( int i = 0; i < NB; i++ ) {
            expect( "test_block_bad", "output 1", axis, i, a[ i ], a0[ i ] );
            expect( "test_block_bad", "output 2", axis, i, b[ i ], b0[ i ] );
            if( !fwd ) {
               expect( "test_block_bad", "output 3", axis, i, c[ i ],
                       c0[ i ] );
            }
         }
      }
   }
}

/* Good points raise no exception that a program may trap, however large the
   ratio of their coordinates. */
static void test_block_quiet( void ) {
   static const double v[ 7 ] = { 0.0, 5.0E-324, 1.0E-300, 1.0E-160, 0.5, 1.0,
                                  1.0E150 };
   for( int i = 0; i < 7*7*7; i++ ) {
      volatile double x = v[ i % 7 ], y = v[ ( i/7 ) % 7 ], z = v[ i/49 ];
      double vx = x, vy = y, vz = z, lon, lat;
      feclearexcept( FE_ALL_EXCEPT );
      astVmathCartToSph( 1, BAD, 1.5, &vx, &vy, &vz, &lon, &lat );
      if( fetestexcept( TRAPS ) ) {
         fail( "test_block_quiet", "exceptions", vx, vy, 1.0, 0.0 );
      }
   }
}

/* The poles have the supplied longitude. The zero vector is at (0,0). */
static void test_block_poles( void ) {
   double x[ 4 ] = { 0.0, 1.0E-14, 0.0, 0.0 }, y[ 4 ] = { 0.0 };
   double z[ 4 ] = { 1.0, 1.0, -1.0, 0.0 }, a[ 4 ], b[ 4 ];
   static const double lon[ 4 ] = { 1.5, 1.5, 1.5, 0.0 };
   static const double lat[ 4 ] = { PIBY2, PIBY2, -PIBY2, 0.0 };

   astVmathCartToSph( 4, BAD, 1.5, x, y, z, a, b );
   for( int i = 0; i < 4; i++ ) {
      expect( "test_block_poles", "longitude", 4, i, a[ i ], lon[ i ] );
      expect( "test_block_poles", "latitude", 4, i, b[ i ], lat[ i ] );
   }
}

#if !VMATH_LIBM_ONLY

/* A build of the block functions for some x86-64 processors. */
typedef struct Build {
   const char *name;
   int (*have)( void );
   void (*fwd)( int, double, double, const double *, const double *,
                const double *, double *, double * );
   void (*inv)( int, double, const double *, const double *, double *,
                double *, double * );
} Build;

/* All of them that this program holds, ending with a null name. */
static const Build builds[] = {
#if VMATH_USE_AVX2
   { "AVX2", HaveAvx2, CartToSphAvx2, SphToCartAvx2 },
#endif
#if VMATH_USE_AVX512
   { "AVX-512", HaveAvx512, CartToSphAvx512, SphToCartAvx512 },
#endif
   { NULL, NULL, NULL, NULL }
};

/* The block functions give results with and without fused arithmetic that
   differ by no more than a few ULP, and the builds for particular x86-64
   processors give the same bits as fused arithmetic on any other. */
static void test_builds( void ) {
   static double p[ 3 ][ NB ], a[ 3 ][ NB ], b[ 3 ][ NB ];
   static const double limit[ 5 ] = { 1.0, 1.0, 3.0, 3.0, 1.0 };
   static const char *name[ 5 ] = { "longitude", "latitude", "x", "y", "z" };
   static double c[ 3 ][ NB ];
   int ndiff = 0;

   for( const Build *build = builds; build->name; build++ ) {
      printf( build->have() ? " The %s build was tested\n" :
              " The %s build was not tested, as this processor cannot run "
              "it\n", build->name );
   }

   seed = 3;
   for( int k = 0; k < 4000; k++ ) {
      for( int j = 0; j < 3; j++ ) {
         for( int i = 0; i < NB; i++ ) {
            p[ j ][ i ] = ( k & 1 ) ? spread() : 6.0*( uniform() - 0.5 );
         }
      }

/* Include some special points. */
      p[ k % 3 ][ k % NB ] = BAD;
      p[ ( k + 1 ) % 3 ][ ( k + 100 ) % NB ] = 0.0;
      for( int fwd = 0; fwd < 2; fwd++ ) {
         int nout = fwd ? 2 : 3;
         if( fwd ) {
            CartToSph( NB, BAD, 1.5, p[ 0 ], p[ 1 ], p[ 2 ], a[ 0 ], a[ 1 ],
                       0 );
            CartToSph( NB, BAD, 1.5, p[ 0 ], p[ 1 ], p[ 2 ], b[ 0 ], b[ 1 ],
                       1 );
         } else {
            SphToCart( NB, BAD, p[ 0 ], p[ 1 ], a[ 0 ], a[ 1 ], a[ 2 ], 0 );
            SphToCart( NB, BAD, p[ 0 ], p[ 1 ], b[ 0 ], b[ 1 ], b[ 2 ], 1 );
         }
         for( int j = 0; j < nout; j++ ) {
            int m = fwd ? j : 2 + j;
            for( int i = 0; i < NB; i++ ) {
               if( same( a[ j ][ i ], b[ j ][ i ] ) ) continue;
               ndiff++;
               if( !( ulps( a[ j ][ i ], b[ j ][ i ] ) <= limit[ m ] ) ) {
                  fail( "test_builds", name[ m ], k, i, b[ j ][ i ],
                        a[ j ][ i ] );
               }
            }
         }
         for( const Build *build = builds; build->name; build++ ) {
            if( !build->have() ) continue;
            if( fwd ) {
               build->fwd( NB, BAD, 1.5, p[ 0 ], p[ 1 ], p[ 2 ], c[ 0 ],
                           c[ 1 ] );
            } else {
               build->inv( NB, BAD, p[ 0 ], p[ 1 ], c[ 0 ], c[ 1 ], c[ 2 ] );
            }
            for( int j = 0; j < nout; j++ ) {
               for( int i = 0; i < NB; i++ ) {
                  expect( build->name, name[ fwd ? j : 2 + j ], k, i,
                          c[ j ][ i ], b[ j ][ i ] );
               }
            }
         }
      }
   }

/* The two would be the same if "use_fma" were ignored. */
   if( ndiff == 0 ) fail( "test_builds", "differences", 0.0, 0.0, 0.0, 1.0 );
}
#endif

int main( void ) {
#if !VMATH_LIBM_ONLY
   test_rust_bits();
   test_atan2_ulp();
   test_sincos_ulp();
   test_atan2_limits();
   test_sincos_limits();
   test_covers_quiet();
   test_builds();
#else
   printf( " This build uses the platform's libm in place of the kernels\n" );
#endif
   test_single_value();
   test_block_values();
   test_block_bad();
   test_block_quiet();
   test_block_poles();

   if( nfail == 0 ) {
      printf( " All vmath tests passed\n" );
   } else {
      printf( "%d vmath tests failed\n", nfail );
   }
   return nfail ? 1 : 0;
}
