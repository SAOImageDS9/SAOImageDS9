/*
*  Name:
*     testmatrixmapblock

*  Purpose:
*     Check that a MatrixMap gives the same results however many points it
*     transforms at once.

*  Description:
*     A MatrixMap with a full matrix applies it to sixteen or more points in
*     blocks, with the loop over points innermost, and to fewer points one
*     at a time. The two loops must agree bit for bit, so this test
*     transforms the same points in one call and in calls of fewer than
*     sixteen points and compares the results exactly. It covers:
*
*       - a full 2x2 matrix over several blocks, with a partial final block;
*       - the same with bad inputs scattered through the points, including
*         at the first and last point of a block;
*       - a matrix with a zero element, for which a bad input leaves alone
*         the output that does not depend on it, with the expected values;
*       - a row of zeros, whose output is zero with a positive sign;
*       - products that are negative zeros, which must not change the sign
*         of the output;
*       - an infinite input multiplied by a zero element, which gives NaN;
*       - a bad matrix element, which makes its output bad at every point;
*       - matrices with more inputs than outputs and more outputs than
*         inputs;
*       - the inverse matrix, through the inverse transformation and the
*         Invert attribute;
*       - diagonal and unit matrices, which are applied one axis at a time;
*       - a diagonal matrix with a bad element, and those with more inputs
*         than outputs and more outputs than inputs, whose extra outputs are
*         zero;
*       - exactly sixteen and fifteen points, either side of the threshold;
*       - a transformation in place, with the output arrays the same arrays
*         as the inputs, which must give what the per-point loop gives.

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

#define MAXPOINT 1100
#define MAXAXES 3

/* A rotation by about 37 degrees, with no zero element. */
static const double ROT[ 4 ] = { 0.8, -0.6, 0.6, 0.8 };

/* A matrix with a zero element: the first output depends on both inputs,
   the second on the second input only. */
static const double ZEL[ 4 ] = { 2.0, 1.0, 0.0, 3.0 };

/* A matrix whose second row is zero. */
static const double ZROW[ 4 ] = { 2.0, 1.0, 0.0, 0.0 };

/* A matrix with negative and positive elements, for the sign of zero. */
static const double SIGNS[ 4 ] = { -2.0, 1.0, 0.5, 1.0 };

/* A matrix with a bad element in its second row. */
static const double BADEL[ 4 ] = { 2.0, 1.0, AST__BAD, 3.0 };

/* Two outputs of three inputs, and three outputs of two inputs. */
static const double M23[ 6 ] = { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0 };
static const double M32[ 6 ] = { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0 };

/* A diagonal matrix. */
static const double DIAG[ 2 ] = { 2.0, 0.5 };

/* A diagonal matrix with a bad element. */
static const double DBAD[ 2 ] = { 2.0, AST__BAD };

static int nfail = 0;

static void fail( const char *what ) {
   fprintf( stderr, "testmatrixmapblock: %s\n", what );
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

/* The rotation over several blocks, then with bad inputs. */
static void test_rotation( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 1030;
   AstMatrixMap *mm = astMatrixMap( 2, 2, 0, ROT, " " );

   fill( x, np, -1000.0, 1000.0 );
   fill( y, np, -1000.0, 1000.0 );
   check_agree( "rotation", (AstMapping *) mm, np, 2, in, 1, 2, out, 13 );

/* Bad inputs scattered through the points and at the edges of the blocks
   of 256 points. Both elements of each row are non-zero, so a bad input
   makes both outputs bad. */
   for( int i = 0; i < np; i++ ) {
      if( i % 7 == 0 ) x[ i ] = AST__BAD;
      if( i % 11 == 0 ) y[ i ] = AST__BAD;
   }
   y[ 0 ] = AST__BAD;
   x[ 255 ] = AST__BAD;
   y[ 256 ] = AST__BAD;
   x[ 511 ] = AST__BAD;
   x[ np - 1 ] = AST__BAD;
   check_agree( "rotation with bad inputs", (AstMapping *) mm, np, 2, in, 1,
                2, out, 13 );
   for( int i = 0; i < np; i++ ) {
      int bad = ( x[ i ] == AST__BAD || y[ i ] == AST__BAD );
      if( ( o1[ i ] == AST__BAD ) != bad || ( o2[ i ] == AST__BAD ) != bad ) {
         fail( "rotation with bad inputs: an output is bad where no input "
               "is, or good where one is" );
         break;
      }
   }
   mm = astAnnul( mm );
}

/* The matrix with a zero element: a bad first input leaves the second
   output good. The expected values are checked at the first points of two
   blocks. */
static void test_zero_element( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   const double xin[ 4 ] = { 1.0, AST__BAD, 1.0, 3.0 };
   const double yin[ 4 ] = { 2.0, 2.0, AST__BAD, -1.0 };
   const double xexp[ 4 ] = { 4.0, AST__BAD, AST__BAD, 5.0 };
   const double yexp[ 4 ] = { 6.0, 6.0, AST__BAD, -3.0 };
   int np = 600;
   AstMatrixMap *mm = astMatrixMap( 2, 2, 0, ZEL, " " );

   fill( x, np, -10.0, 10.0 );
   fill( y, np, -10.0, 10.0 );
   for( int i = 0; i < 4; i++ ) {
      x[ i ] = x[ 300 + i ] = xin[ i ];
      y[ i ] = y[ 300 + i ] = yin[ i ];
   }
   x[ 100 ] = AST__BAD;
   check_agree( "zero element", (AstMapping *) mm, np, 2, in, 1, 2, out, 7 );
   for( int i = 0; i < 4; i++ ) {
      if( o1[ i ] != xexp[ i ] || o2[ i ] != yexp[ i ] ||
          o1[ 300 + i ] != xexp[ i ] || o2[ 300 + i ] != yexp[ i ] ) {
         fail( "zero element: unexpected output value" );
         break;
      }
   }
   if( o1[ 100 ] != AST__BAD || o2[ 100 ] == AST__BAD ) {
      fail( "zero element: a bad first input did not leave the second "
            "output good" );
   }
   mm = astAnnul( mm );
}

/* A zero row gives a positive zero at every point, and negative zero
   products do not change the sign of a zero output. */
static void test_zero_signs( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 300;
   AstMatrixMap *mm = astMatrixMap( 2, 2, 0, ZROW, " " );

   fill( x, np, -10.0, 10.0 );
   fill( y, np, -10.0, 10.0 );
   check_agree( "zero row", (AstMapping *) mm, np, 2, in, 1, 2, out, 9 );
   for( int i = 0; i < np; i++ ) {
      if( o2[ i ] != 0.0 || signbit( o2[ i ] ) ) {
         fail( "zero row: the output is not a positive zero" );
         break;
      }
   }
   mm = astAnnul( mm );

/* Every product is a zero, and the first is a negative zero. */
   mm = astMatrixMap( 2, 2, 0, SIGNS, " " );
   for( int i = 0; i < np; i++ ) {
      x[ i ] = 0.0;
      y[ i ] = -0.0;
   }
   check_agree( "negative zero products", (AstMapping *) mm, np, 2, in, 1, 2,
                out, 9 );
   for( int i = 0; i < np; i++ ) {
      if( o1[ i ] != 0.0 || signbit( o1[ i ] ) ||
          o2[ i ] != 0.0 || signbit( o2[ i ] ) ) {
         fail( "negative zero products: the output is not a positive zero" );
         break;
      }
   }
   mm = astAnnul( mm );
}

/* An infinite input times a zero element is NaN, as it is one point at a
   time. */
static void test_infinite( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 400;
   AstMatrixMap *mm = astMatrixMap( 2, 2, 0, ZEL, " " );

   fill( x, np, -10.0, 10.0 );
   fill( y, np, -10.0, 10.0 );
   x[ 5 ] = INFINITY;
   x[ 300 ] = -INFINITY;
   check_agree( "infinite input", (AstMapping *) mm, np, 2, in, 1, 2, out, 7 );
   if( !isinf( o1[ 5 ] ) || !isnan( o2[ 5 ] ) ||
       !isinf( o1[ 300 ] ) || !isnan( o2[ 300 ] ) ) {
      fail( "infinite input: expected an infinite first output and a NaN "
            "second output" );
   }
   mm = astAnnul( mm );
}

/* A bad matrix element makes its output bad at every point and leaves the
   other output alone. */
static void test_bad_element( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 500;
   AstMatrixMap *mm = astMatrixMap( 2, 2, 0, BADEL, " " );

   fill( x, np, -10.0, 10.0 );
   fill( y, np, -10.0, 10.0 );
   x[ 3 ] = AST__BAD;
   check_agree( "bad element", (AstMapping *) mm, np, 2, in, 1, 2, out, 7 );
   for( int i = 0; i < np; i++ ) {
      if( o2[ i ] != AST__BAD || ( o1[ i ] == AST__BAD ) != ( i == 3 ) ) {
         fail( "bad element: the second output is not bad everywhere, or "
               "the first is bad where its inputs are good" );
         break;
      }
   }
   mm = astAnnul( mm );
}

/* More inputs than outputs and more outputs than inputs, with bad inputs. */
static void test_shapes( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], z[ MAXPOINT ];
   static double o1[ MAXPOINT ], o2[ MAXPOINT ], o3[ MAXPOINT ];
   const double *in[ 3 ] = { x, y, z };
   double *out[ 3 ] = { o1, o2, o3 };
   int np = 530;
   AstMatrixMap *mm;

   fill( x, np, -10.0, 10.0 );
   fill( y, np, -10.0, 10.0 );
   fill( z, np, -10.0, 10.0 );
   for( int i = 0; i < np; i += 37 ) z[ i ] = AST__BAD;
   for( int i = 5; i < np; i += 41 ) x[ i ] = AST__BAD;

   mm = astMatrixMap( 3, 2, 0, M23, " " );
   check_agree( "three inputs, two outputs", (AstMapping *) mm, np, 3, in, 1,
                2, out, 11 );
   mm = astAnnul( mm );

   mm = astMatrixMap( 2, 3, 0, M32, " " );
   check_agree( "two inputs, three outputs", (AstMapping *) mm, np, 2, in, 1,
                3, out, 11 );
   mm = astAnnul( mm );
}

/* The inverse matrix, through the inverse transformation and through the
   Invert attribute. */
static void test_inverse( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   static double b1[ MAXPOINT ], b2[ MAXPOINT ], c1[ MAXPOINT ], c2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   const double *fwd[ 2 ] = { o1, o2 };
   double *out[ 2 ] = { o1, o2 };
   double *back[ 2 ] = { b1, b2 };
   double *inv[ 2 ] = { c1, c2 };
   int np = 700;
   AstMatrixMap *mm = astMatrixMap( 2, 2, 0, ROT, " " );

   fill( x, np, -1000.0, 1000.0 );
   fill( y, np, -1000.0, 1000.0 );
   x[ 17 ] = AST__BAD;
   check_agree( "rotation forward", (AstMapping *) mm, np, 2, in, 1, 2, out,
                13 );
   check_agree( "rotation inverse", (AstMapping *) mm, np, 2, fwd, 0, 2, back,
                13 );
   for( int i = 0; i < np; i++ ) {
      if( i == 17 ) {
         if( b1[ i ] != AST__BAD || b2[ i ] != AST__BAD ) {
            fail( "rotation inverse: a bad point came back good" );
         }
      } else if( fabs( b1[ i ] - x[ i ] ) > 1.0e-9 ||
                 fabs( b2[ i ] - y[ i ] ) > 1.0e-9 ) {
         fail( "rotation inverse: a point did not come back to where it "
               "started" );
         break;
      }
   }
   astInvert( mm );
   check_agree( "inverted rotation", (AstMapping *) mm, np, 2, fwd, 1, 2, inv,
                13 );
   if( !same_bits( c1, b1, np ) || !same_bits( c2, b2, np ) ) {
      fail( "inverted rotation: differs from the inverse transformation" );
   }
   mm = astAnnul( mm );
}

/* Diagonal and unit matrices. */
static void test_diag_unit( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 300;
   AstMatrixMap *mm;

   fill( x, np, -10.0, 10.0 );
   fill( y, np, -10.0, 10.0 );
   x[ 2 ] = AST__BAD;

   mm = astMatrixMap( 2, 2, 1, DIAG, " " );
   check_agree( "diagonal", (AstMapping *) mm, np, 2, in, 1, 2, out, 7 );
   if( o1[ 2 ] != AST__BAD || o2[ 2 ] == AST__BAD || o1[ 3 ] != 2.0*x[ 3 ] ) {
      fail( "diagonal: unexpected output value" );
   }
   mm = astAnnul( mm );

   mm = astMatrixMap( 2, 2, 2, NULL, " " );
   check_agree( "unit", (AstMapping *) mm, np, 2, in, 1, 2, out, 7 );
   if( !same_bits( o1, x, np ) || !same_bits( o2, y, np ) ) {
      fail( "unit: the outputs are not the inputs" );
   }
   mm = astAnnul( mm );
}

/* A bad diagonal element makes its output bad at every point, and leaves
   the other one alone. */
static void test_bad_diagonal( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   int np = 300;
   AstMatrixMap *mm = astMatrixMap( 2, 2, 1, DBAD, " " );

   fill( x, np, -10.0, 10.0 );
   fill( y, np, -10.0, 10.0 );
   x[ 2 ] = AST__BAD;
   check_agree( "bad diagonal", (AstMapping *) mm, np, 2, in, 1, 2, out, 7 );
   for( int i = 0; i < np; i++ ) {
      if( o2[ i ] != AST__BAD ||
          o1[ i ] != ( i == 2 ? AST__BAD : 2.0*x[ i ] ) ) {
         fail( "bad diagonal: unexpected output value" );
         break;
      }
   }
   mm = astAnnul( mm );
}

/* Diagonal matrices that are not square. An input with no output is not
   used, and an output with no input is zero, even where the inputs are
   bad. */
static void test_diag_shapes( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], z[ MAXPOINT ];
   static double o1[ MAXPOINT ], o2[ MAXPOINT ], o3[ MAXPOINT ];
   const double *in[ 3 ] = { x, y, z };
   double *out[ 3 ] = { o1, o2, o3 };
   int np = 300;
   AstMatrixMap *mm;

   fill( x, np, -10.0, 10.0 );
   fill( y, np, -10.0, 10.0 );
   fill( z, np, -10.0, 10.0 );
   x[ 2 ] = AST__BAD;
   z[ 4 ] = AST__BAD;

   mm = astMatrixMap( 2, 3, 1, DIAG, " " );
   check_agree( "diagonal, three outputs", (AstMapping *) mm, np, 2, in, 1,
                3, out, 7 );
   for( int i = 0; i < np; i++ ) {
      if( o1[ i ] != ( i == 2 ? AST__BAD : 2.0*x[ i ] ) ||
          o2[ i ] != 0.5*y[ i ] || o3[ i ] != 0.0 ) {
         fail( "diagonal, three outputs: unexpected output value" );
         break;
      }
   }
   mm = astAnnul( mm );

   mm = astMatrixMap( 3, 2, 1, DIAG, " " );
   check_agree( "diagonal, three inputs", (AstMapping *) mm, np, 3, in, 1, 2,
                out, 7 );
   for( int i = 0; i < np; i++ ) {
      if( o1[ i ] != ( i == 2 ? AST__BAD : 2.0*x[ i ] ) ||
          o2[ i ] != 0.5*y[ i ] ) {
         fail( "diagonal, three inputs: unexpected output value" );
         break;
      }
   }
   mm = astAnnul( mm );
}

/* Exactly sixteen points, the fewest that go through the blocked loop, and
   fifteen. */
static void test_threshold( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ], o1[ MAXPOINT ], o2[ MAXPOINT ];
   const double *in[ 2 ] = { x, y };
   double *out[ 2 ] = { o1, o2 };
   AstMatrixMap *mm = astMatrixMap( 2, 2, 0, ROT, " " );

   fill( x, 16, -1000.0, 1000.0 );
   fill( y, 16, -1000.0, 1000.0 );
   y[ 15 ] = AST__BAD;
   check_agree( "sixteen points", (AstMapping *) mm, 16, 2, in, 1, 2, out, 5 );
   check_agree( "fifteen points", (AstMapping *) mm, 15, 2, in, 1, 2, out, 5 );
   mm = astAnnul( mm );
}

/* A transformation in place, with the output arrays the same arrays as the
   inputs, must give what the per-point loop gives for the same points. */
static void test_in_place( void ) {
   static double x[ MAXPOINT ], y[ MAXPOINT ];
   static double a[ MAXPOINT ], b[ MAXPOINT ], c[ MAXPOINT ], d[ MAXPOINT ];
   int np = 100;
   AstMatrixMap *mm = astMatrixMap( 2, 2, 0, ROT, " " );

   fill( x, np, -1000.0, 1000.0 );
   fill( y, np, -1000.0, 1000.0 );
   x[ 40 ] = AST__BAD;

   memcpy( a, x, (size_t) np*sizeof( double ) );
   memcpy( b, y, (size_t) np*sizeof( double ) );
   astTran2( mm, np, a, b, 1, a, b );

   memcpy( c, x, (size_t) np*sizeof( double ) );
   memcpy( d, y, (size_t) np*sizeof( double ) );
   for( int start = 0; start < np; start += 7 ) {
      int n = np - start < 7 ? np - start : 7;
      astTran2( mm, n, c + start, d + start, 1, c + start, d + start );
   }

   if( !astOK ) {
      fail( "in place: transformation failed" );
      astClearStatus;
   } else if( !same_bits( a, c, np ) || !same_bits( b, d, np ) ) {
      fail( "in place: differs between one call and calls of seven points" );
   }
   mm = astAnnul( mm );
}

int main( void ) {
   int status = 0;
   astWatch( &status );
   astBegin;

   test_rotation();
   test_zero_element();
   test_zero_signs();
   test_infinite();
   test_bad_element();
   test_shapes();
   test_inverse();
   test_diag_unit();
   test_bad_diagonal();
   test_diag_shapes();
   test_threshold();
   test_in_place();

   astEnd;
   if( !astOK ) {
      fail( "AST error status set at end" );
   }
   if( nfail ) {
      fprintf( stderr, "testmatrixmapblock: %d failure(s)\n", nfail );
      return 1;
   }
   printf( "All MatrixMap blocked-evaluation tests passed\n" );
   return 0;
}
