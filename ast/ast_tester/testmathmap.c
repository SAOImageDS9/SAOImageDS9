/*
*  Name:
*     testmathmap

*  Purpose:
*     Check that a MathMap gives the same results in place as out of place,
*     and that it takes a NaN as a bad value.

*  Description:
*     A Mapping may be asked to transform an array of coordinates into the
*     same array (as in "astTran1( map, n, x, 1, x )"), and AST relies on
*     this itself.  This test transforms a set of positions with a MathMap
*     into separate output arrays, then transforms the same positions again
*     with output arrays that are the input arrays, and requires the two
*     results to be identical at every point.  It covers:
*
*       - a MathMap with one input and one output whose expressions hold
*         constants, in both directions, through astTran1;
*       - the MathMap that converts "deg deg" to "rad", obtained from
*         astConvert between two Frames whose units are active, in both
*         directions, through astTran1;
*       - a MathMap whose forward transformation computes an intermediate
*         result before an output that also reads the input, through
*         astTran1;
*       - a MathMap with two inputs and two outputs, each of which uses
*         both inputs, in both directions, through astTranN with the input
*         and output in the same array;
*       - the same MathMap through astTran2 with the first output array
*         being the second input array, and with the two output arrays
*         being the two input arrays in the opposite order.
*
*     It then evaluates a set of expressions at a finite value, at both
*     infinities, at a NaN and at AST__BAD.  A NaN is a bad value, whether
*     it is supplied as a coordinate or is the result of an operation that
*     has no value, such as the difference of two infinities, so:
*
*       - the result of an operation on a NaN, or that has no value, is
*         AST__BAD;
*       - the "isbad" function is true for a NaN;
*       - the boolean operators and the "qif", "min" and "max" functions
*         treat a NaN as they treat AST__BAD;
*       - an infinity is a good value, and as the mean of the "gauss"
*         function it does not make that function loop for ever.

*  Notes:
*     - This is a native C test with no Fortran original.
*     - Public C API only.
*/

#include <math.h>
#include <stdio.h>
#include <string.h>
#include "sae_par.h"
#include "ast.h"
#include "ast_err.h"

#define NPOINT 5

/* Report a difference between an in-place and an out-of-place result.
   Returns 1 if "inplace" and "outofplace" differ at any point, and 0
   otherwise. */
static int compare( const char *what, const double *outofplace,
                    const double *inplace, int npoint ) {
   int i;
   int nfail = 0;
   for ( i = 0; i < npoint; i++ ) {
      if ( inplace[ i ] != outofplace[ i ] ) {
         fprintf( stderr, "testmathmap: %s gave %.17g in place at point %d, "
                  "but %.17g out of place\n", what, inplace[ i ], i,
                  outofplace[ i ] );
         nfail = 1;
      }
   }
   return nfail;
}

/* Transform "in" with a Mapping that has one input and one output, both
   into a separate array and into itself, and compare the results.
   Returns 1 if they differ, and 0 otherwise. */
static int check_tran1( const char *what, AstMapping *map, int forward,
                        const double *in ) {
   double outofplace[ NPOINT ];
   double inplace[ NPOINT ];
   int nfail;

   memcpy( inplace, in, sizeof( inplace ) );
   astTran1( map, NPOINT, in, forward, outofplace );
   astTran1( map, NPOINT, inplace, forward, inplace );
   if ( !astOK ) {
      fprintf( stderr, "testmathmap: %s reported an error\n", what );
      astClearStatus;
      return 1;
   }
   nfail = compare( what, outofplace, inplace, NPOINT );
   return nfail;
}

/* Transform "in" with a Mapping that has two inputs and two outputs,
   both into a separate array and into itself through astTranN, and
   compare the results.  Returns 1 if they differ, and 0 otherwise. */
static int check_trann( const char *what, AstMapping *map, int forward,
                        const double in[ 2 ][ NPOINT ] ) {
   double outofplace[ 2 ][ NPOINT ];
   double inplace[ 2 ][ NPOINT ];
   int nfail;

   memcpy( inplace, in, sizeof( inplace ) );
   astTranN( map, NPOINT, 2, NPOINT, (const double *) in, forward, 2,
             NPOINT, (double *) outofplace );
   astTranN( map, NPOINT, 2, NPOINT, (const double *) inplace, forward, 2,
             NPOINT, (double *) inplace );
   if ( !astOK ) {
      fprintf( stderr, "testmathmap: %s reported an error\n", what );
      astClearStatus;
      return 1;
   }
   nfail = compare( what, outofplace[ 0 ], inplace[ 0 ], NPOINT );
   nfail |= compare( what, outofplace[ 1 ], inplace[ 1 ], NPOINT );
   return nfail;
}

/* Evaluate "expr", a function of "x", at a finite value (2.0), at both
   infinities, at a NaN and at AST__BAD, and compare the results with those
   expected. The results for a NaN and for AST__BAD must both be "bad".
   Returns 1 if any differ, and 0 otherwise. */
static int check_values( const char *expr, double finite, double plus,
                         double minus, double bad ) {
   const double in[ 5 ] = { 2.0, INFINITY, -INFINITY, NAN, AST__BAD };
   const char *name[ 5 ] = { "2", "+infinity", "-infinity", "NaN", "AST__BAD" };
   const char *fwd[ 1 ];
   const char *inv[] = { "x" };
   double want[ 5 ];
   double out[ 5 ];
   int i;
   int nfail = 0;
   AstMathMap *mm;

   want[ 0 ] = finite;
   want[ 1 ] = plus;
   want[ 2 ] = minus;
   want[ 3 ] = bad;
   want[ 4 ] = bad;

   fwd[ 0 ] = expr;
   mm = astMathMap( 1, 1, 1, fwd, 1, inv, " " );
   astTran1( mm, 5, in, 1, out );
   if ( !astOK ) {
      fprintf( stderr, "testmathmap: \"%s\" reported an error\n", expr );
      astClearStatus;
      return 1;
   }
   for ( i = 0; i < 5; i++ ) {

/* A NaN is not equal to anything, so it fails this test, as it should. */
      if ( !( out[ i ] == want[ i ] ) ) {
         fprintf( stderr, "testmathmap: \"%s\" gave %.17g for x = %s, "
                  "expected %.17g\n", expr, out[ i ], name[ i ], want[ i ] );
         nfail = 1;
      }
   }
   astAnnul( mm );
   return nfail;
}

int main( void ) {
   int status_value = SAI__OK;
   int *status = &status_value;
   int nfail = 0;

/* Positions to transform, including zero, a negative value and a point
   at which both inputs have the same value. */
   const double x1[ NPOINT ] = { 0.0, 90.0, 2.0, -7.5, 3.0 };
   const double x2[ 2 ][ NPOINT ] = {
      { 0.0, 90.0, 2.0, -7.5, 3.0 },
      { 1.0, -4.0, 0.5, 12.0, 3.0 }
   };

   astWatch( status );
   astBegin;

/* A MathMap with constants in its expressions. */
   {
      const char *fwd[] = { "y = 2*x + 3" };
      const char *inv[] = { "x = ( y - 3 )/2" };
      AstMathMap *mm = astMathMap( 1, 1, 1, fwd, 1, inv, " " );
      nfail += check_tran1( "the forward transformation of y = 2*x + 3",
                            (AstMapping *) mm, 1, x1 );
      nfail += check_tran1( "the inverse transformation of y = 2*x + 3",
                            (AstMapping *) mm, 0, x1 );
   }

/* The Mapping that converts "deg deg" to "rad", which is expected to be
   the MathMap "output_units=sqrt(0.00030461741978670857*input_units)".
   Only its class is checked here. */
   {
      AstFrame *from = astFrame( 1, "Unit(1)=deg deg" );
      AstFrame *to = astFrame( 1, "Unit(1)=rad" );
      AstFrameSet *fs;
      AstMapping *map;

      astSetActiveUnit( from, 1 );
      astSetActiveUnit( to, 1 );
      fs = astConvert( from, to, "" );
      map = fs ? astSimplify( astGetMapping( fs, AST__BASE, AST__CURRENT ) )
               : NULL;
      if ( !astOK || !map || !astIsAMathMap( map ) ) {
         fprintf( stderr, "testmathmap: the conversion from \"deg deg\" to "
                  "\"rad\" is not the MathMap it is expected to be\n" );
         if ( !astOK ) astClearStatus;
         nfail++;
      } else {
         nfail += check_tran1( "the conversion from \"deg deg\" to \"rad\"",
                               map, 1, x1 );
         nfail += check_tran1( "the conversion from \"rad\" to \"deg deg\"",
                               map, 0, x1 );
      }
   }

/* A MathMap whose forward transformation has an intermediate result,
   with an output that reads the input again after the intermediate
   result has been computed. */
   {
      const char *fwd[] = { "t = x + 1", "y = t*t - x" };
      const char *inv[] = { "x = y" };
      AstMathMap *mm = astMathMap( 1, 1, 2, fwd, 1, inv,
                                   "SimpFI=0,SimpIF=0" );
      nfail += check_tran1( "a forward transformation with an intermediate "
                            "result", (AstMapping *) mm, 1, x1 );
   }

/* A MathMap with two inputs and two outputs, each output using both
   inputs. */
   {
      const char *fwd[] = { "a = x + y", "b = x - 2*y" };
      const char *inv[] = { "x = ( 2*a + b )/3", "y = ( a - b )/3" };
      AstMathMap *mm = astMathMap( 2, 2, 2, fwd, 2, inv, " " );
      double outofplace[ 2 ][ NPOINT ];
      double inplace[ 2 ][ NPOINT ];
      double second[ NPOINT ];

      nfail += check_trann( "the forward transformation of a two-input "
                            "MathMap", (AstMapping *) mm, 1, x2 );
      nfail += check_trann( "the inverse transformation of a two-input "
                            "MathMap", (AstMapping *) mm, 0, x2 );

/* The first output array is the second input array, and the second
   output array is separate. */
      astTran2( mm, NPOINT, x2[ 0 ], x2[ 1 ], 1, outofplace[ 0 ],
                outofplace[ 1 ] );
      memcpy( inplace, x2, sizeof( inplace ) );
      astTran2( mm, NPOINT, inplace[ 0 ], inplace[ 1 ], 1, inplace[ 1 ],
                second );
      if ( !astOK ) {
         fprintf( stderr, "testmathmap: a first output in the second input "
                  "reported an error\n" );
         astClearStatus;
         nfail++;
      } else {
         nfail += compare( "a first output in the second input",
                           outofplace[ 0 ], inplace[ 1 ], NPOINT );
         nfail += compare( "a second output beside a first output in the "
                           "second input", outofplace[ 1 ], second, NPOINT );
      }

/* The two output arrays are the two input arrays, swapped. */
      astTran2( mm, NPOINT, x2[ 0 ], x2[ 1 ], 1, outofplace[ 0 ],
                outofplace[ 1 ] );
      memcpy( inplace, x2, sizeof( inplace ) );
      astTran2( mm, NPOINT, inplace[ 0 ], inplace[ 1 ], 1, inplace[ 1 ],
                inplace[ 0 ] );
      if ( !astOK ) {
         fprintf( stderr, "testmathmap: outputs in the swapped inputs "
                  "reported an error\n" );
         astClearStatus;
         nfail++;
      } else {
         nfail += compare( "the first output in the second input",
                           outofplace[ 0 ], inplace[ 1 ], NPOINT );
         nfail += compare( "the second output in the first input",
                           outofplace[ 1 ], inplace[ 0 ], NPOINT );
      }
   }

/* A NaN is a bad value. The arguments of check_values are the results
   expected at 2, at both infinities, and at a bad value.  First come
   operations that have no value for an infinity. */
   {
      const double bad = AST__BAD;
      const double inf = INFINITY;
      nfail += check_values( "y = x - x", 0.0, bad, bad, bad );
      nfail += check_values( "y = x*0", 0.0, bad, bad, bad );
      nfail += check_values( "y = x/x", 1.0, bad, bad, bad );
      nfail += check_values( "y = 0*sin(x)", 0.0, bad, bad, bad );
      nfail += check_values( "y = sin(x) - sin(x)", 0.0, bad, bad, bad );
      nfail += check_values( "y = x + x", 4.0, bad, bad, bad );

/* The result of such an operation, used by another. */
      nfail += check_values( "y = isbad(x - x)", 0.0, 1.0, 1.0, 1.0 );
      nfail += check_values( "y = isbad(x*0)", 0.0, 1.0, 1.0, 1.0 );
      nfail += check_values( "y = isbad(x/x)", 0.0, 1.0, 1.0, 1.0 );
      nfail += check_values( "y = isbad(sin(x))", 0.0, 1.0, 1.0, 1.0 );
      nfail += check_values( "y = isbad(x + x)", 0.0, 1.0, 1.0, 1.0 );
      nfail += check_values( "y = (x - x) == 0", 1.0, bad, bad, bad );
      nfail += check_values( "y = (x - x) != 0", 0.0, bad, bad, bad );
      nfail += check_values( "y = !(x - x)", 1.0, bad, bad, bad );
      nfail += check_values( "y = min(3, x - x)", 0.0, bad, bad, bad );
      nfail += check_values( "y = max(x - x, 3)", 3.0, bad, bad, bad );
      nfail += check_values( "y = 3*(x - x)", 0.0, bad, bad, bad );

/* The boolean operators, which can have a value when an argument is bad. */
      nfail += check_values( "y = (x - x) || 1", 1.0, 1.0, 1.0, 1.0 );
      nfail += check_values( "y = 1 || (x - x)", 1.0, 1.0, 1.0, 1.0 );
      nfail += check_values( "y = (x - x) || 0", 0.0, bad, bad, bad );
      nfail += check_values( "y = (x - x) || <bad>", bad, bad, bad, bad );
      nfail += check_values( "y = (x - x) && 1", 0.0, bad, bad, bad );
      nfail += check_values( "y = 1 && (x - x)", 0.0, bad, bad, bad );
      nfail += check_values( "y = (x - x) && 0", 0.0, 0.0, 0.0, 0.0 );
      nfail += check_values( "y = (x - x) ^^ 1", 1.0, bad, bad, bad );
      nfail += check_values( "y = qif(isbad(x - x), 7, 8)", 8.0, 7.0, 7.0,
                             7.0 );

/* A NaN or an infinity that is a coordinate. An infinity is a good value. */
      nfail += check_values( "y = x", 2.0, inf, -inf, bad );
      nfail += check_values( "y = isbad(x)", 0.0, 0.0, 0.0, 1.0 );
      nfail += check_values( "y = -x", -2.0, -inf, inf, bad );
      nfail += check_values( "y = 1/x", 0.5, 0.0, 0.0, bad );
      nfail += check_values( "y = x == x", 1.0, 1.0, 1.0, bad );
      nfail += check_values( "y = x > 0", 1.0, 1.0, 0.0, bad );
      nfail += check_values( "y = max(x, 3)", 3.0, inf, 3.0, bad );
      nfail += check_values( "y = gauss(x, 0)", 2.0, inf, -inf, bad );
   }

   astEnd;
   if ( !astOK ) {
      fprintf( stderr, "testmathmap: error on exit\n" );
      astClearStatus;
      nfail++;
   }

   if ( nfail == 0 ) {
      printf( " All MathMap tests passed\n" );
      return 0;
   }
   printf( "MathMap tests failed (%d)\n", nfail );
   return 1;
}
