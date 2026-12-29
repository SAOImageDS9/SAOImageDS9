/*
*  Name:
*     testunit.c
*
*  Purpose:
*     Check the dimensional analysis done by astUnitAnalyser, and the
*     handling of units strings that hold no units.
*
*  Description:
*     astUnitAnalyser returns one power for each of the ten basic units
*     (kilogramme, metre, second, radian, Kelvin, count, adu, photon,
*     magnitude and pixel).  The test passes an array of exactly ten
*     elements followed by a canary, so that a write of an eleventh power
*     or a failure to fill the tenth is caught.
*
*     A units string that holds only parentheses and spaces is not blank,
*     but has no units in it.  Every function that parses a units string
*     must report it as an invalid units string.
*
*     The protected interface is used, as in testresimp.c.
*/

#define astCLASS testunit

#include <stdio.h>
#include <string.h>

#include "ast_err.h"
#include "error.h"
#include "mapping.h"
#include "memory.h"
#include "object.h"
#include "unit.h"

void astBegin_( void );
void astEnd_( int * );

static int nfail = 0;

static void expect( int ok, const char *what ) {
   if( !ok ) {
      printf( "FAIL: %s\n", what );
      nfail++;
   }
}

/* Check that AST__BADUN has been reported, and clear it. */
static void expect_badun( const char *function, const char *units,
                          int *status ) {
   if( astStatus != AST__BADUN ) {
      printf( "FAIL: %s( \"%s\" ) gave status %d, not AST__BADUN\n",
              function, units, astStatus );
      nfail++;
   }
   astClearStatus;
}

/* Units strings that are not blank but cannot be parsed. */
static void test_no_units( int *status ) {
   const char *bad[] = { "()", "( )", " () ", "(())", "( ( ) )", "m()",
                         "()m", "sqrt()", "()**2" };
   const char *text;
   double powers[ 10 ];
   int i;
   int oldrep;

   oldrep = astReporting( 0 );
   for( i = 0; i < (int) ( sizeof( bad )/sizeof( bad[ 0 ] ) ); i++ ) {
      expect( !astUnitMapper( bad[ i ], "m", NULL, NULL ),
              "no Mapping from invalid units" );
      expect_badun( "astUnitMapper from", bad[ i ], status );

      expect( !astUnitMapper( "m", bad[ i ], NULL, NULL ),
              "no Mapping to invalid units" );
      expect_badun( "astUnitMapper to", bad[ i ], status );

      expect( !astUnitMapper( bad[ i ], "", NULL, NULL ),
              "no Mapping from invalid units to blank units" );
      expect_badun( "astUnitMapper to blank from", bad[ i ], status );

      (void) astUnitAnalyser( bad[ i ], powers );
      expect_badun( "astUnitAnalyser", bad[ i ], status );

      expect( !astUnitNormaliser( bad[ i ] ), "invalid units not normalised" );
      expect_badun( "astUnitNormaliser", bad[ i ], status );

/* astNormUnit returns a string it cannot parse unchanged. */
      text = astNormUnit( bad[ i ] );
      expect( astOK && text && !strcmp( text, bad[ i ] ),
              "astNormUnit returns invalid units unchanged" );
      text = astFree( (void *) text );
   }

/* There is no Mapping between blank and other units, but it is not an
   error to ask for one. */
   expect( !astUnitMapper( " ", "m", NULL, NULL ) && astOK,
           "blank units are not an error" );
   astReporting( oldrep );
}

int main( void ) {
   int status_value = 0;
   int *status = &status_value;
   struct {
      double powers[ 10 ];
      double canary;
   } buf;
   double scale;
   int i;

   astBegin_();

   buf.canary = 123456.5;
   for( i = 0; i < 10; i++ ) buf.powers[ i ] = -99.0;

   scale = astUnitAnalyser( "m/s**2", buf.powers );
   expect( astOK, "m/s**2 analysed without error" );
   expect( buf.powers[ 0 ] == 0.0 && buf.powers[ 1 ] == 1.0 &&
           buf.powers[ 2 ] == -2.0 && scale == 1.0, "m/s**2 powers" );
   for( i = 3; i < 10; i++ ) {
      expect( buf.powers[ i ] == 0.0, "m/s**2 has no other powers" );
   }

   scale = astUnitAnalyser( "pixel", buf.powers );
   expect( astOK, "pixel analysed without error" );
   expect( buf.powers[ 9 ] == 1.0, "pixel is the tenth power" );
   for( i = 0; i < 9; i++ ) {
      expect( buf.powers[ i ] == 0.0, "pixel has no other powers" );
   }
   expect( scale == 1.0, "pixel scale" );

   expect( buf.canary == 123456.5, "nothing written past ten powers" );

   test_no_units( status );

   astEnd_( status );

   if( nfail == 0 ) {
      printf( "All unit tests passed\n" );
      return 0;
   }
   printf( "%d unit test(s) failed\n", nfail );
   return 1;
}
