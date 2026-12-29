/*
 * testspecmap: SpecMap regression tests (C only; no Fortran original).
 *
 * astSpecAdd must read only the arguments the caller supplies.  The
 * conversions to and from heliocentric frequency store one argument more
 * than the caller passes, so an implementation that copies the stored
 * length reads past the end of the caller's array; AddressSanitizer reports
 * that as a stack-buffer-overflow in the call below.
 *
 * astRate must be exact for every conversion, in either direction and in
 * any combination, since it gives the scale of a FITS spectral axis that is
 * not linear.  It is compared with an estimate made from astTran1, and
 * headers read by a FitsChan are checked against values worked out by hand.
 */
#include "ast.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static int status = 0;
static int failed = 0;

/* Topocentric to heliocentric frequency, with the six documented TPF2HL
   arguments in an array of exactly that size. */
static void check_topocentric_frequency( void ) {
   AstSpecMap *map;
   double args[ 6 ] = { -2.71, 0.34, 4200.0, 60000.0, 1.570796326794896,
                        0.1 };
   double in = 1.0E9, out;
   const double want = 1000085270.7870382;

   astBegin;
   map = astSpecMap( 1, 0, " " );
   astSpecAdd( map, "TPF2HL", 6, args );
   astTran1( map, 1, &in, 1, &out );
   if( !astOK ) {
      astClearStatus;
      printf( "Error: TPF2HL transformation failed\n" );
      failed = 1;
   } else if( fabs( out - want ) > 2.0E-6 ) {
      printf( "Error: TPF2HL gives %.17g Hz, expected %.17g\n", out, want );
      failed = 1;
   }
   astEnd;
}

/* Speed of light (m/s), and the rest frequency used below (Hz). */
#define C 2.99792458E8
#define F0 1.42E9

/* A step of a SpecMap. */
typedef struct Step {
   const char *cvt;
   int narg;
   double args[ 7 ];
} Step;

/* Estimate the rate of change of a one-dimensional Mapping from its values
   at eight points around "x". The error is of order h^8 for a step "h" that
   is small compared with the scale on which the function changes. */
static double estimate( AstMapping *map, double x, double h ) {
   const double c[ 4 ] = { 4.0/5.0, -1.0/5.0, 4.0/105.0, -1.0/280.0 };
   double in[ 8 ], out[ 8 ], sum = 0.0;
   int i;
   for( i = 0; i < 4; i++ ) {
      in[ 2*i ] = x + ( i + 1 )*h;
      in[ 2*i + 1 ] = x - ( i + 1 )*h;
   }
   astTran1( map, 8, in, 1, out );
   for( i = 0; i < 4; i++ ) sum += c[ i ]*( out[ 2*i ] - out[ 2*i + 1 ] );
   return sum/h;
}

/* Check astRate for a SpecMap made of the given steps, at "x" and, for the
   inverted SpecMap, at the corresponding output value. "h" is the step to
   use for the estimate. */
static void check_rate( int nstep, const Step *steps, double x, double h ) {
   AstSpecMap *map;
   char name[ 60 ] = "";
   double got, rate, want, y;
   int i, inv;

   astBegin;
   map = astSpecMap( 1, 0, " " );
   for( i = 0; i < nstep; i++ ) {
      astSpecAdd( map, steps[ i ].cvt, steps[ i ].narg, steps[ i ].args );
      if( i ) strcat( name, "+" );
      strcat( name, steps[ i ].cvt );
   }
   astTran1( map, 1, &x, 1, &y );
   rate = astRate( map, &x, 1, 1 );

   for( inv = 0; inv < 2 && astOK; inv++ ) {
      if( inv ) {
         astInvert( map );
         got = astRate( map, &y, 1, 1 );
         want = estimate( (AstMapping *) map, y, fabs( h*rate ) );
      } else {
         got = rate;
         want = estimate( (AstMapping *) map, x, h );
      }
/* Written so that a NaN fails. */
      if( got == AST__BAD || !( fabs( got - want ) <= 2.0E-11*fabs( want ) ) ) {
         printf( "Error: %s%s: rate is %.17g, expected %.17g\n", name,
                 inv ? " inverted" : "", got, want );
         failed = 1;
      }
   }
   if( !astOK ) {
      astClearStatus;
      printf( "Error: %s: AST reported an error\n", name );
      failed = 1;
   }
   astEnd;
}

static void check_rates( void ) {
   static const struct { Step step; double x; double h; } one[] = {
      { { "FRTOVL", 1, { F0 } }, 1.40E9, 2.0E7 },
      { { "VLTOFR", 1, { F0 } }, 0.0, 3.0E6 },
      { { "VLTOFR", 1, { F0 } }, -1.0E8, 2.0E6 },
      { { "ENTOFR", 0, { 0.0 } }, 9.4E-25, 1.0E-26 },
      { { "FRTOEN", 0, { 0.0 } }, 1.4E9, 1.0E7 },
      { { "WNTOFR", 0, { 0.0 } }, 5.0, 0.1 },
      { { "FRTOWN", 0, { 0.0 } }, 1.4E9, 1.0E7 },
      { { "WVTOFR", 0, { 0.0 } }, 5.0E-7, 1.0E-8 },
      { { "FRTOWV", 0, { 0.0 } }, 6.0E14, 1.0E13 },
      { { "AWTOFR", 0, { 0.0 } }, 5.0E-7, 1.0E-8 },
      { { "FRTOAW", 0, { 0.0 } }, 6.0E14, 1.0E13 },
      { { "VRTOVL", 0, { 0.0 } }, 0.0, 3.0E6 },
      { { "VLTOVR", 0, { 0.0 } }, 1.0E8, 2.0E6 },
      { { "VOTOVL", 0, { 0.0 } }, 0.0, 3.0E6 },
      { { "VLTOVO", 0, { 0.0 } }, -1.0E8, 2.0E6 },
      { { "ZOTOVL", 0, { 0.0 } }, 0.5, 0.02 },
      { { "VLTOZO", 0, { 0.0 } }, 1.0E8, 2.0E6 },
      { { "BTTOVL", 0, { 0.0 } }, 0.1, 0.01 },
      { { "VLTOBT", 0, { 0.0 } }, 1.0E7, 1.0E6 },
      { { "USF2HL", 3, { 3.0E4, 1.5, 0.1 } }, 1.4E9, 1.0E7 },
      { { "TPF2HL", 6, { -2.71, 0.34, 4200.0, 60000.0, 1.5, 0.1 } },
        1.4E9, 1.0E7 },
      { { "GEF2HL", 3, { 60000.0, 1.5, 0.1 } }, 1.4E9, 1.0E7 },
      { { "BYF2HL", 3, { 60000.0, 1.5, 0.1 } }, 1.4E9, 1.0E7 },
      { { "LKF2HL", 2, { 1.5, 0.1 } }, 1.4E9, 1.0E7 },
      { { "LDF2HL", 2, { 1.5, 0.1 } }, 1.4E9, 1.0E7 },
      { { "LGF2HL", 2, { 1.5, 0.1 } }, 1.4E9, 1.0E7 },
      { { "GLF2HL", 2, { 1.5, 0.1 } }, 1.4E9, 1.0E7 } };
/* Optical velocity to radio velocity in another rest frame, and wavelength
   in air to redshift. */
   static const Step vopt[] = {
      { "VOTOVL", 0, { 0.0 } }, { "VLTOFR", 1, { F0 } },
      { "LKF2HL", 2, { 1.5, 0.1 } }, { "FRTOVL", 1, { F0 } },
      { "VLTOVR", 0, { 0.0 } } };
   static const Step awav[] = {
      { "AWTOFR", 0, { 0.0 } }, { "FRTOVL", 1, { 4.6E14 } },
      { "VLTOZO", 0, { 0.0 } } };
   int i;

   for( i = 0; i < (int) ( sizeof( one )/sizeof( *one ) ); i++ ) {
      check_rate( 1, &one[ i ].step, one[ i ].x, one[ i ].h );
   }
   check_rate( 5, vopt, 0.0, 3.0E6 );
   check_rate( 5, vopt, 5.0E7, 3.0E6 );
   check_rate( 3, awav, 7.0E-7, 1.0E-8 );
}

/* The rate is bad where the output value is bad or the rate is infinite. */
static void check_no_rate( void ) {
   static const struct { Step step; double x; } none[] = {
      { { "WVTOFR", 0, { 0.0 } }, 0.0 },
      { { "VLTOFR", 1, { F0 } }, C },
      { { "VLTOFR", 1, { F0 } }, -C },
      { { "VLTOFR", 1, { F0 } }, 2.0*C },
      { { "VLTOVO", 0, { 0.0 } }, C },
      { { "VLTOVR", 0, { 0.0 } }, -C },
      { { "FRTOVL", 1, { F0 } }, AST__BAD },
      { { "BTTOVL", 0, { 0.0 } }, AST__BAD } };
   AstSpecMap *map;
   double rate;
   int i;

   for( i = 0; i < (int) ( sizeof( none )/sizeof( *none ) ); i++ ) {
      map = astSpecMap( 1, 0, " " );
      astSpecAdd( map, none[ i ].step.cvt, none[ i ].step.narg,
                  none[ i ].step.args );
      rate = astRate( map, (double *) &none[ i ].x, 1, 1 );
      map = astAnnul( map );
      if( !astOK || rate != AST__BAD ) {
         astClearStatus;
         printf( "Error: %s at %g: rate is %g, expected AST__BAD\n",
                 none[ i ].step.cvt, none[ i ].x, rate );
         failed = 1;
      }
   }
}

/* A SpecMap with three axes copies the sky position, and uses it to find the
   change of rest frame. */
static void check_rate_3d( void ) {
   AstSpecMap *map;
   double args[ 6 ] = { -2.71, 0.34, 4200.0, 60000.0, 0.5, 0.2 };
   double at[ 3 ] = { 1.4E9, 1.5, 0.1 }, out[ 3 ], rate, want;
   int i, inv, j;

   for( j = 0; j < 2; j++ ) {
      map = astSpecMap( 3, 0, " " );
      if( j ) astSpecAdd( map, "TPF2HL", 6, args );
      for( inv = 0; inv < 2; inv++ ) {
         astTranN( map, 1, 3, 1, at, 1, 3, 1, out );
         rate = astRate( map, at, 1, 1 );
         if( !astOK || !( fabs( rate - out[ 0 ]/at[ 0 ] ) <= 1.0E-15 ) ) {
            printf( "Error: 3D rate is %.17g, expected %.17g\n", rate,
                    out[ 0 ]/at[ 0 ] );
            failed = 1;
         }
         for( i = 0; i < 9; i++ ) {
            if( i == 0 || ( j && i < 3 ) ) continue;
            rate = astRate( map, at, i/3 + 1, i%3 + 1 );
            want = ( i/3 == i%3 ) ? 1.0 : 0.0;
            if( !astOK || rate != want ) {
               printf( "Error: 3D rate of output %d with input %d is %.17g, "
                       "expected %g\n", i/3 + 1, i%3 + 1, rate, want );
               failed = 1;
            }
         }
         astInvert( map );
      }

/* The frequency also depends on the sky position. */
      if( j ) {
         rate = astRate( map, at, 1, 2 );
         if( !astOK || rate == AST__BAD || rate == 0.0 ) {
            printf( "Error: 3D rate with RA is %g\n", rate );
            failed = 1;
         }
      }
      map = astAnnul( map );
   }
}

/* Read a header with one spectral axis and check the value of a pixel. */
static void check_header( const char *ctype, const char *cunit, double crval,
                          double cdelt, double pixel, double want,
                          double tol ) {
   AstFitsChan *fc;
   AstFrameSet *fs;
   double out = AST__BAD;

   astBegin;
   fc = astFitsChan( NULL, NULL, " " );
   astSetFitsI( fc, "NAXIS", 1, " ", 0 );
   astSetFitsI( fc, "NAXIS1", 1024, " ", 0 );
   astSetFitsS( fc, "CTYPE1", ctype, " ", 0 );
   astSetFitsS( fc, "CUNIT1", cunit, " ", 0 );
   astSetFitsF( fc, "CRVAL1", crval, " ", 0 );
   astSetFitsF( fc, "CRPIX1", 512.5, " ", 0 );
   astSetFitsF( fc, "CDELT1", cdelt, " ", 0 );
   astSetFitsF( fc, "RESTFRQ", 1.4204E9, " ", 0 );
   astSetFitsS( fc, "SPECSYS", "LSRK", " ", 0 );
   astClear( fc, "Card" );
   fs = astRead( fc );
   if( fs ) astTran1( fs, 1, &pixel, 1, &out );
   if( !astOK || !( fabs( out - want ) <= tol ) ) {
      astClearStatus;
      printf( "Error: %s in %s is %.15g, expected %.15g\n", ctype, cunit,
              out, want );
      failed = 1;
   }
   astEnd;
}

/* The axis is linear in "X", and its rate of change at the reference point
   is CDELT, so X is easily found at any pixel. At zero velocity the rate of
   change of any type of velocity with any other is one. */
static void check_headers( void ) {
   const double v = -511.5*1.0E3;
   const double vrad = C*( 1.0 - sqrt( ( C - v )/( C + v ) ) );
/* The frequency, as a fraction of the rest frequency. */
   const double f = 1.0 + 511.5*1.0E6/C;
   const double vopt = C*( 1.0/f - 1.0 );

   check_header( "VRAD-V2F", "m/s", 0.0, 1000.0, 1.0, vrad, 1.0E-6 );
   check_header( "VRAD-V2F", "km/s", 0.0, 1.0, 1.0, vrad/1000.0, 1.0E-9 );
   check_header( "VOPT-F2W", "m/s", 0.0, 1.0E6, 1.0, vopt, 1.0E-3 );
   check_header( "VOPT-F2W", "km/s", 0.0, 1.0E3, 1.0, vopt/1000.0, 1.0E-6 );
}

int main( void ) {
   astWatch( &status );

   check_topocentric_frequency();
   check_rates();
   check_no_rate();
   check_rate_3d();
   check_headers();

   if( !failed && astOK ) {
      printf( " All SpecMap tests passed\n" );
      return 0;
   }
   printf( "SpecMap tests failed\n" );
   return 1;
}
