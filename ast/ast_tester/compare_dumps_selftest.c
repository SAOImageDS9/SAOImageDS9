/*
 * compare_dumps_selftest.c
 *
 * Tests the tolerance compare_dumps applies, rather than assuming it.  A
 * comparator nobody checks is how a gate quietly stops being one.
 *
 * compare_dumps.c is included rather than linked so that its helpers can stay
 * static.  COMPARE_DUMPS_NO_MAIN leaves out its main, so that each program's
 * main is in its own source file.
 */
#define COMPARE_DUMPS_NO_MAIN
#include "compare_dumps.c"

static int check( int expect, int got, const char *what ) {
   if( expect != got ) {
      printf( "compare_dumps selftest: %s -- expected %d, got %d\n",
              what, expect, got );
      return 1;
   }
   return 0;
}

int main( void ) {
   double up = 1.0;
   int fails = 0;
   int i;

   fails += check( 1, within_ulps( 1.0, 1.0 ), "exact equality matches" );
   fails += check( 1, within_ulps( 1.0, nextafter( 1.0, 2.0 ) ),
                   "one ULP matches" );

   for( i = 0; i < 5; i++ ) up = nextafter( up, 2.0 );
   fails += check( 0, within_ulps( 1.0, up ), "five ULP does not match" );

   fails += check( 0, within_ulps( nextafter( 0.0, 1.0 ), nextafter( 0.0, -1.0 ) ),
                   "opposite signs never match" );
   fails += check( 0, within_ulps( 1.0, 1.0000001 ),
                   "a real change does not match" );

   /* Token comparison: a non-numeric token is compared exactly, and a differing
      token count is a difference. */
   fails += check( 1, tokens_match( "\"FK5\"", "\"FK5\"" ), "string token matches" );
   fails += check( 0, tokens_match( "\"FK5\"", "\"ICRS\"" ),
                   "differing string tokens do not match" );
   fails += check( 0, tokens_match( "1.0x", "1.0" ),
                   "a partly numeric token is not a number" );
   fails += check( 0, lines_match( "Zoom = 2", "Zoom = 2 2" ),
                   "a dropped value is a difference" );
   fails += check( 1, lines_match( "   Zoom = 1", "   Zoom = 1" ),
                   "identical lines match" );

   /* astequal widens the tolerance, but only when asked. */
   use_astequal = 1;
   /* astEQUAL is |a-b| <= max( 1e5*(|a|+|b|)*DBL_EPSILON, 1e-12 ), so at 1e6
      it reaches about 4.4e-5 and at 1.0 about 4.4e-11. */
   fails += check( 1, within_ulps( 1.0e6, 1.0e6 + 1.0e-5 ),
                   "astequal absorbs a cancellation-scale difference" );
   fails += check( 0, within_ulps( 1.0e6, 1.0e6 + 1.0 ),
                   "astequal still rejects a real change" );
   fails += check( 1, within_ulps( 1.0, 1.0 + 1.0e-11 ),
                   "astequal reaches 1e-11 at unit magnitude" );
   fails += check( 0, within_ulps( 1.0, 1.0 + 1.0e-6 ),
                   "astequal stops well below 1e-6" );
   use_astequal = 0;
   fails += check( 0, within_ulps( 1.0e6, 1.0e6 + 1.0e-5 ),
                   "without astequal that difference is rejected" );

   /* The astequal mode through tokens_match, with the differences the STC-S
      corpus met between glibc 2.34 and 2.39, and a change it must reject. */
   use_astequal = 1;
   fails += check( 1, tokens_match( "-0.20069734795308758", "-0.20069734795279143" ),
                   "astEQUAL accepts the CI's 1.5e-12 relative drift" );
   fails += check( 1, tokens_match( "3.779603e-16", "7.930447e-16" ),
                   "astEQUAL's floor accepts noise either side of zero" );
   fails += check( 0, tokens_match( "1.0", "1.000000001" ),
                   "astEQUAL rejects a relative 1e-9" );
   fails += check( 0, tokens_match( "nan", "1" ), "nan matches no number" );
   fails += check( 1, tokens_match( "<bad>", "<bad>" ),
                   "a non-number matches itself" );
   fails += check( 1, tokens_match( "100.0", "100.0000000002" ),
                   "astEQUAL's relative term accepts 2e-12 at 100" );
   fails += check( 0, tokens_match( "inf", "1" ),
                   "an infinity matches no finite number" );
   fails += check( 0, tokens_match( "1e304", "-1e304" ),
                   "huge values of opposite sign do not match" );
   fails += check( 0, tokens_match( "-1.7976931348623157e+308", "0" ),
                   "the tolerance does not overflow at DBL_MAX" );
   fails += check( 0, tokens_match( "\t1", "1" ),
                   "white space before a number is part of the token" );
   use_astequal = 0;

   /* The single-space mode sees every space; the default mode splits on
      any white space. */
   fails += check( 1, lines_match( "Circle 1 2 3 ", "Circle 1 2 3" ),
                   "default mode ignores a trailing space" );
   single_space_tokens = 1;
   fails += check( 0, lines_match( "Circle 1 2 3 ", "Circle 1 2 3" ),
                   "single-space mode sees a trailing space" );
   fails += check( 0, lines_match( "Circle 1  2", "Circle 1 2" ),
                   "single-space mode sees a doubled space" );
   fails += check( 1, lines_match( "   MapSz = 16 \t# Size", "   MapSz = 16 \t# Size" ),
                   "single-space mode keeps a tab inside its token" );
   fails += check( 1, lines_match( "X = 1.0000000000000002", "X = 1.0" ),
                   "single-space mode still compares numbers by tolerance" );
   fails += check( 0, lines_match( "X = \t1", "X = 1" ),
                   "single-space mode sees a tab before a number" );
   fails += check( 0, lines_match( " a", "a" ),
                   "single-space mode sees a leading space" );
   fails += check( 0, lines_match( "a b", "a" ),
                   "single-space mode sees a dropped token" );
   single_space_tokens = 0;

   if( fails ) {
      printf( "compare_dumps selftest: %d failures\n", fails );
      return 1;
   }
   printf( "compare_dumps selftest: all checks passed\n" );
   return 0;
}
