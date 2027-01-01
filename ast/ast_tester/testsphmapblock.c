/*
*  Name:
*     testsphmapblock

*  Purpose:
*     Check that a SphMap gives the right results however many points it
*     transforms at once.

*  Description:
*     A SphMap transforms points in blocks of 256, using trigonometric
*     functions of its own that a compiler can vectorise. This test covers:
*
*       - results that are the same, bit for bit, as those of the Rust port
*         of AST, which shows that the library was compiled with the options
*         that the functions need, and that platforms agree. Processors with
*         a fused multiply-add have one set of results and others another;
*       - the same points transformed in one call and in calls of 1, 7 and
*         256 points, with special points at the edges of the blocks;
*       - bad values, poles, zeros of both signs, infinities and NaN, whose
*         results are those of the PAL functions used by earlier versions;
*       - a point with one coordinate that is zero, whose other coordinate
*         must be the same as that of its neighbours;
*       - angles too large for the vectorised functions;
*       - the PolarLong and Invert attributes in every block;
*       - transformations in place;
*       - floating-point exceptions from bad values.

*  Notes:
*     - This is a native C test with no Fortran original.
*     - Public C API only.
*/

#include <fenv.h>
#include <float.h>
#include <inttypes.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

#define NP 1100
#define PI 3.14159265358979323846
#define PIBY2 1.57079632679489661923

/* The floating-point exceptions that a program may choose to trap. */
#if defined(FE_OVERFLOW) && defined(FE_INVALID)
#define TRAPS ( FE_OVERFLOW | FE_INVALID )
#else
#define TRAPS 0
#endif

/* The library uses the platform's libm if its own functions could not be
   compiled as they need to be, which may be so if this program is compiled
   with options such as -ffast-math. The results are then those of the Rust
   port to a few ULP. */
#if defined( __FAST_MATH__ ) || \
    ( defined( FLT_EVAL_METHOD ) && FLT_EVAL_METHOD != 0 )
#define LIBM_ONLY 1
#else
#define LIBM_ONLY 0
#endif

static int nfail = 0;

static void fail( const char *test, const char *what, int i, double got,
                  double want ) {
   if( nfail++ < 20 ) {
      fprintf( stderr, "testsphmapblock: %s: %s (point %d) is %.17g, "
               "expected %.17g\n", test, what, i, got, want );
   }
}

/* Check for the same bits, or for two NaNs. */
static void expect( const char *test, const char *what, int i, double got,
                    double want ) {
   if( memcmp( &got, &want, sizeof( got ) ) &&
       !( got != got && want != want ) ) fail( test, what, i, got, want );
}

/* Check that a value is within a few ULP. */
static void expect_near( const char *test, const char *what, int i,
                         double got, double want, double nulp ) {
   if( !( fabs( got - want ) <= nulp*DBL_EPSILON*fabs( want ) ) ) {
      fail( test, what, i, got, want );
   }
}

/* Transform points in calls of at most "chunk" points each. */
static void tran( AstMapping *map, int np, int nin, double *const *in,
                  int forward, int nout, double *const *out, int chunk ) {
   const double *cin[ 3 ];
   double *cout[ 3 ];
   for( int start = 0; start < np; start += chunk ) {
      int n = np - start < chunk ? np - start : chunk;
      for( int i = 0; i < nin; i++ ) cin[ i ] = in[ i ] + start;
      for( int i = 0; i < nout; i++ ) cout[ i ] = out[ i ] + start;
      astTranP( map, n, nin, cin, forward, nout, cout );
   }
}

/* The test points. The vectors have several lengths. */
static double px[ NP ], py[ NP ], pz[ NP ], plon[ NP ], plat[ NP ];
static double *const cart[ 3 ] = { px, py, pz };
static double *const sph[ 2 ] = { plon, plat };

static void make_points( void ) {
   for( int i = 0; i < NP; i++ ) {
      double r = i % 3 == 0 ? 1.0 : i % 3 == 1 ? 1000.0 : 0.02;
      plon[ i ] = -3.1 + 6.2*( i + 0.5 )/NP;
      plat[ i ] = -1.55 + 3.1*( ( 37*i ) % NP + 0.5 )/NP;
      px[ i ] = r*cos( plon[ i ] )*cos( plat[ i ] );
      py[ i ] = r*sin( plon[ i ] )*cos( plat[ i ] );
      pz[ i ] = r*sin( plat[ i ] );
   }
}

/* Put special points at the edges of the blocks. */
static void add_special( void ) {
   px[ 0 ] = AST__BAD;
   px[ 255 ] = 0.0; py[ 255 ] = 0.0; pz[ 255 ] = -1.0;
   pz[ 256 ] = 0.0;
   py[ 1099 ] = AST__BAD;
   plon[ 0 ] = AST__BAD;
   plat[ 255 ] = 0.0;
   plon[ 256 ] = -0.0;
   plat[ 1099 ] = AST__BAD;
}

/* Compare a result with that of the Rust port. */
static void expect_rust( const char *what, int i, double got, double want ) {
#if LIBM_ONLY
   expect_near( "test_rust_bits", what, i, got, want, 4.0 );
#else
   expect( "test_rust_bits", what, i, got, want );
#endif
}

/* The values from the Rust port. There are two sets of them, one from
   arithmetic without fused multiply-adds and one with. A processor must give
   all of one set, and it must be the second if this program was compiled for
   processors that all have the instruction. */
static void test_rust_bits( AstMapping *map ) {
   const char *dir = getenv( "srcdir" );
   char path[ 1024 ], line[ 256 ], type;
   uint64_t u[ 8 ];
   double v[ 8 ];
   static double fin[ 3 ][ 300 ], fout[ 2 ][ 300 ], fwant[ 2 ][ 2 ][ 300 ];
   static double iin[ 2 ][ 300 ], iout[ 3 ][ 300 ], iwant[ 2 ][ 3 ][ 300 ];
   double *const f_in[ 3 ] = { fin[ 0 ], fin[ 1 ], fin[ 2 ] };
   double *const f_out[ 2 ] = { fout[ 0 ], fout[ 1 ] };
   double *const i_in[ 2 ] = { iin[ 0 ], iin[ 1 ] };
   double *const i_out[ 3 ] = { iout[ 0 ], iout[ 1 ], iout[ 2 ] };
   int nf = 0, ni = 0;

   snprintf( path, sizeof( path ), "%s/fixtures/vmath/sphmap.txt",
             dir ? dir : "." );
   FILE *fd = fopen( path, "r" );
   if( !fd ) {
      fprintf( stderr, "testsphmapblock: cannot open %s\n", path );
      nfail++;
      return;
   }
   while( fgets( line, sizeof( line ), fd ) ) {
      if( line[ 0 ] == '#' ) continue;
      int nv = sscanf( line, "%c %" SCNx64 " %" SCNx64 " %" SCNx64 " %" SCNx64
                       " %" SCNx64 " %" SCNx64 " %" SCNx64 " %" SCNx64, &type,
                       u, u + 1, u + 2, u + 3, u + 4, u + 5, u + 6, u + 7 );
      memcpy( v, u, sizeof( v ) );
      if( type == 'F' && nv == 8 && nf < 300 ) {
         for( int j = 0; j < 3; j++ ) fin[ j ][ nf ] = v[ j ];
         for( int j = 0; j < 4; j++ ) fwant[ j/2 ][ j%2 ][ nf ] = v[ 3 + j ];
         nf++;
      } else if( type == 'I' && nv == 9 && ni < 300 ) {
         for( int j = 0; j < 2; j++ ) iin[ j ][ ni ] = v[ j ];
         for( int j = 0; j < 6; j++ ) iwant[ j/3 ][ j%3 ][ ni ] = v[ 2 + j ];
         ni++;
      }
   }
   fclose( fd );
   if( nf != 300 || ni != 300 ) {
      fail( "test_rust_bits", "number of records", 0, nf + ni, 600.0 );
      return;
   }
   tran( map, 300, 3, f_in, 1, 2, f_out, 300 );
   tran( map, 300, 2, i_in, 0, 3, i_out, 300 );

/* Choose the set to compare with. */
#if defined( __aarch64__ ) || defined( __FMA__ )
   int set = 1;
#else
   int set = memcmp( fout, fwant[ 0 ], sizeof( fout ) ) ||
             memcmp( iout, iwant[ 0 ], sizeof( iout ) );
#endif
   for( int i = 0; i < 300; i++ ) {
      for( int j = 0; j < 2; j++ ) {
         expect_rust( j ? "latitude" : "longitude", i, fout[ j ][ i ],
                      fwant[ set ][ j ][ i ] );
      }
      for( int j = 0; j < 3; j++ ) {
         expect_rust( j == 0 ? "x" : j == 1 ? "y" : "z", i, iout[ j ][ i ],
                      iwant[ set ][ j ][ i ] );
      }
   }
}

/* Outputs of the tests, and a second set to compare them with. */
static double o1[ 3 ][ NP ], o2[ 3 ][ NP ];
static double *const out1[ 3 ] = { o1[ 0 ], o1[ 1 ], o1[ 2 ] };
static double *const out2[ 3 ] = { o2[ 0 ], o2[ 1 ], o2[ 2 ] };

static void test_any_count( AstMapping *map ) {
   static const int chunks[ 3 ] = { 1, 7, 256 };
   make_points();
   add_special();
   for( int fwd = 0; fwd < 2; fwd++ ) {
      int nin = fwd ? 3 : 2, nout = fwd ? 2 : 3;
      double *const *in = fwd ? cart : sph;
      tran( map, NP, nin, in, fwd, nout, out1, NP );
      for( int k = 0; k < 3; k++ ) {
         tran( map, NP, nin, in, fwd, nout, out2, chunks[ k ] );
         for( int j = 0; j < nout; j++ ) {
            for( int i = 0; i < NP; i++ ) {
               expect( "test_any_count", fwd ? "forward" : "inverse", i,
                       o1[ j ][ i ], o2[ j ][ i ] );
            }
         }
      }
   }
}

/* Points whose results do not depend on the accuracy of the arithmetic. The
   expected values are those of versions of AST that used PAL. */
static void test_special( AstMapping *map ) {
#define INF HUGE_VAL
   static const double fwd[][ 5 ] = {
      { AST__BAD, 1.0, 1.0, AST__BAD, AST__BAD },
      { 1.0, AST__BAD, 1.0, AST__BAD, AST__BAD },
      { 1.0, 1.0, AST__BAD, AST__BAD, AST__BAD },
      { 0.0, 0.0, 1.0, 0.25, PIBY2 },
      { 0.0, 0.0, -2.0, 0.25, -PIBY2 },
      { 1.0E-14, -1.0E-14, 1.0, 0.25, PIBY2 },
      { 0.0, 0.0, 0.0, 0.0, 0.0 },
      { -0.0, -0.0, -0.0, 0.0, 0.0 },
      { 1.0, 0.0, 0.0, 0.0, 0.0 },
      { 1.0, -0.0, -0.0, -0.0, 0.0 },
      { -1.0, 0.0, 0.0, PI, 0.0 },
      { -1.0, -0.0, 0.0, -PI, 0.0 },
      { 0.0, 1.0, 0.0, PIBY2, 0.0 },
      { -0.0, -1.0, 0.0, -PIBY2, 0.0 },
      { INF, 1.0, 1.0, 0.0, 0.0 },
      { -INF, 1.0, 1.0, PI, 0.0 },
      { 1.0, INF, 1.0, PIBY2, 0.0 },
      { 1.0, 1.0, INF, 0.25, PIBY2 },
      { NAN, 1.0, 1.0, NAN, NAN },
      { 1.0, NAN, 1.0, NAN, NAN } };
   static const double inv[][ 5 ] = {
      { AST__BAD, 1.0, AST__BAD, AST__BAD, AST__BAD },
      { 1.0, AST__BAD, AST__BAD, AST__BAD, AST__BAD },
      { 0.0, 0.0, 1.0, 0.0, 0.0 },
      { -0.0, 0.0, 1.0, -0.0, 0.0 },
      { 0.0, -0.0, 1.0, 0.0, -0.0 },
      { INF, 0.0, NAN, NAN, 0.0 },
      { 0.0, INF, NAN, NAN, NAN },
      { NAN, 0.0, NAN, NAN, 0.0 },
      { 0.0, NAN, NAN, NAN, NAN } };

   astSetD( map, "PolarLong", 0.25 );
   for( int dir = 0; dir < 2; dir++ ) {
      int n = dir ? (int)( sizeof( fwd )/sizeof( fwd[ 0 ] ) ) :
                    (int)( sizeof( inv )/sizeof( inv[ 0 ] ) );
      int nin = dir ? 3 : 2;
      const double (*rows)[ 5 ] = dir ? fwd : inv;
      make_points();
      for( int i = 0; i < n; i++ ) {
         for( int j = 0; j < nin; j++ ) {
            ( dir ? cart : sph )[ j ][ 250 + i ] =
               rows[ i ][ j ];
         }
      }
      tran( map, 300, nin, dir ? cart : sph, dir, 5 - nin, out1, 300 );
      for( int i = 0; i < n; i++ ) {
         for( int j = 0; j < 5 - nin; j++ ) {
            expect( "test_special", dir ? "forward" : "inverse", i,
                    o1[ j ][ 250 + i ],
                    rows[ i ][ nin + j ] );
         }
      }
   }
   astClear( map, "PolarLong" );
}

/* A zero coordinate must not change how the others are found. */
static void test_zero_coordinate( AstMapping *map ) {
   make_points();
   for( int i = 0; i < 200; i++ ) {
      px[ i + 200 ] = px[ i ];
      py[ i + 200 ] = py[ i ];
      pz[ i ] = 0.0;
      pz[ i + 200 ] = 0.5;
      plon[ i + 200 ] = plon[ i ];
      plat[ i ] = 0.0;

/* The cosine of this is exactly one. */
      plat[ i + 200 ] = 1.0E-20;
   }
   tran( map, 400, 3, cart, 1, 2, out1, 400 );
   tran( map, 400, 2, sph, 0, 3, out2, 400 );
   for( int i = 0; i < 200; i++ ) {
      expect( "test_zero_coordinate", "latitude", i, o1[ 1 ][ i ], 0.0 );
      expect( "test_zero_coordinate", "longitude", i, o1[ 0 ][ i ],
              o1[ 0 ][ i + 200 ] );
      expect( "test_zero_coordinate", "x", i, o2[ 0 ][ i ],
              o2[ 0 ][ i + 200 ] );
      expect( "test_zero_coordinate", "y", i, o2[ 1 ][ i ],
              o2[ 1 ][ i + 200 ] );
      expect( "test_zero_coordinate", "z", i, o2[ 2 ][ i ], 0.0 );
      expect_near( "test_zero_coordinate", "x and libm", i, o2[ 0 ][ i ],
                   cos( plon[ i ] ), 2.0 );
      expect_near( "test_zero_coordinate", "y and libm", i, o2[ 1 ][ i ],
                   sin( plon[ i ] ), 2.0 );
   }
}

static void test_large_angle( AstMapping *map ) {
   static const double angle[ 4 ] = { 1.0E7, -1.0E7, 1.0E9, 1000001.0 };
   for( int i = 0; i < 4; i++ ) {
      plon[ i ] = angle[ i ];
      plat[ i ] = 0.5;
   }
   tran( map, 4, 2, sph, 0, 3, out1, 4 );
   for( int i = 0; i < 4; i++ ) {
      expect_near( "test_large_angle", "x", i, o1[ 0 ][ i ],
                   cos( angle[ i ] )*cos( 0.5 ), 4.0 );
      expect_near( "test_large_angle", "y", i, o1[ 1 ][ i ],
                   sin( angle[ i ] )*cos( 0.5 ), 4.0 );
      expect_near( "test_large_angle", "z", i, o1[ 2 ][ i ], sin( 0.5 ),
                   4.0 );
   }
}

/* Attributes apply in every block. */
static void test_attributes( void ) {
   AstMapping *map = (AstMapping *) astSphMap( "PolarLong=1.5" );
   make_points();
   for( int i = 10; i < 600; i += 256 ) px[ i ] = py[ i ] = 0.0;
   tran( map, 600, 3, cart, 1, 2, out1, 600 );
   astInvert( map );
   tran( map, 600, 3, cart, 0, 2, out2, 600 );
   for( int i = 0; i < 600; i++ ) {
      int pole = i % 256 == 10;
      double lon = pole ? 1.5 : plon[ i ];
      double lat = !pole ? plat[ i ] : pz[ i ] > 0.0 ? PIBY2 : -PIBY2;
      if( fabs( o1[ 0 ][ i ] - lon ) > 1.0E-13 ) {
         fail( "test_attributes", "longitude", i, o1[ 0 ][ i ], lon );
      }
      if( fabs( o1[ 1 ][ i ] - lat ) > 1.0E-13 ) {
         fail( "test_attributes", "latitude", i, o1[ 1 ][ i ], lat );
      }
      expect( "test_attributes", "inverted longitude", i, o2[ 0 ][ i ],
              o1[ 0 ][ i ] );
      expect( "test_attributes", "inverted latitude", i, o2[ 1 ][ i ],
              o1[ 1 ][ i ] );
   }
   map = astAnnul( map );
}

/* The output arrays may be the input arrays, in any order. */
static void test_in_place( AstMapping *map ) {
   static double w[ 3 ][ NP ];
   for( int shift = 0; shift < 3; shift++ ) {
      for( int fwd = 0; fwd < 2; fwd++ ) {
         int nin = fwd ? 3 : 2, nout = fwd ? 2 : 3;
         double *in[ 3 ], *out[ 3 ];
         make_points();
         add_special();
         tran( map, NP, nin, fwd ? cart : sph, fwd, nout, out1, NP );
         for( int j = 0; j < 3; j++ ) {
            in[ j ] = w[ j ];
            out[ j ] = w[ ( j + shift ) % 3 ];
            if( j < nin ) {
               memcpy( w[ j ], ( fwd ? cart : sph )[ j ], sizeof( w[ j ] ) );
            }
         }
         tran( map, NP, nin, in, fwd, nout, out, NP );
         for( int j = 0; j < nout; j++ ) {
            for( int i = 0; i < NP; i++ ) {
               expect( "test_in_place", fwd ? "forward" : "inverse", i,
                       out[ j ][ i ], o1[ j ][ i ] );
            }
         }
      }
   }
}

/* Bad values raise no exception that a program may trap. */
static void test_quiet( AstMapping *map ) {
   make_points();
   for( int i = 0; i < 512; i += 5 ) {
      cart[ i % 3 ][ i ] = AST__BAD;
      sph[ i % 2 ][ i ] = AST__BAD;
   }
   feclearexcept( FE_ALL_EXCEPT );
   tran( map, 512, 3, cart, 1, 2, out1, 512 );
   if( fetestexcept( TRAPS ) ) {
      fail( "test_quiet", "forward exceptions", 0, 1.0, 0.0 );
   }
   feclearexcept( FE_ALL_EXCEPT );
   tran( map, 512, 2, sph, 0, 3, out1, 512 );
   if( fetestexcept( TRAPS ) ) {
      fail( "test_quiet", "inverse exceptions", 0, 1.0, 0.0 );
   }
}

int main( void ) {
   int status = 0;
   AstMapping *map;

   astWatch( &status );
   astBegin;

   map = (AstMapping *) astSphMap( " " );
   test_rust_bits( map );
   test_any_count( map );
   test_special( map );
   test_zero_coordinate( map );
   test_large_angle( map );
   test_attributes();
   test_in_place( map );
   test_quiet( map );

   if( !astOK ) {
      fprintf( stderr, "testsphmapblock: an AST error was left set\n" );
      nfail++;
      astClearStatus;
   }

   astEnd;
   astFlushMemory( 1 );

   if( nfail == 0 ) {
      printf( " All SphMap block tests passed\n" );
   } else {
      printf( "%d SphMap block tests failed\n", nfail );
   }
   return nfail ? 1 : 0;
}
