/*
 * compare_dumps.c
 *
 * Compare two AST dumps, tolerating the last-bit variation that libm and
 * compiler differences produce across platforms.
 *
 * A byte-equal line passes.  Otherwise the two lines are split on whitespace and
 * compared token by token, and two tokens match when they are byte-equal or both
 * parse as a double within MAX_ULPS.
 *
 * The static single_space_tokens, set by --single-space or by a program that
 * includes this file (check_stcs_corpus.c does), splits a line on single
 * spaces instead, keeping empty tokens, so that a doubled or trailing space
 * is a difference and a tab stays inside its token: the licence for text
 * whose white space is part of what is checked.
 *
 * This is what lets a dump comparison stay a real gate on a platform whose last
 * bits differ, rather than being opted out of altogether.  A byte comparison
 * leaves no middle ground: a fixture whose trig values differ in the 17th digit
 * has to be excluded from string comparison entirely, and then nothing checks
 * the other several hundred lines of its dump either.
 *
 * Usage:
 *   compare_dumps [--astequal] [--single-space] <reference> <output>
 *
 * --astequal widens the tolerance to AST's own astEQUAL, which is the right
 * licence for a value amplified by cancellation -- OBSALT recovered from
 * OBSGEO-X/Y/Z is the case that motivates it -- and the wrong licence for
 * anything else.
 *
 * Exit status:
 *   0  equal within tolerance
 *   1  differ; the first differing line is reported on stderr
 *   2  usage or I/O error
 */

#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Four ULP absorbs cross-platform libm variation without absorbing a real
   algorithmic change, which shows up orders of magnitude larger. */
#define MAX_ULPS 4

/* AST's own value comparison, from src/object.h.in:
      astEQUALS(a,b,tol)  |a-b| <= max( tol*(|a|+|b|)*DBL_EPSILON, 1.0E-12 )
      astEQUAL(a,b)       astEQUALS(a,b,1.0E5)
   Reproduced rather than approximated: a tolerance invented here would be a
   different tolerance from the library's, and this comparator exists to say
   whether the library agrees with itself across platforms.

   The absolute term is the part that matters most, and the part a relative
   tolerance cannot supply.  A value that cancels to exactly zero on one build
   and to -1e-16 on another differs by every relative measure -- the sign
   changes -- while differing by nothing that means anything.  Every EQUAL macro
   in this library carries such a term for that reason. */
#define ASTEQUAL_TOL 1.0E5
#define ASTEQUAL_FLOOR 1.0E-12

static int use_astequal = 0;

/* Split lines on single spaces, keeping empty tokens, instead of on runs of
   white space. */
static int single_space_tokens = 0;

/* Number of representable doubles between a and b.  Values of opposite sign
   never match unless both are zero, so that a sign flip is always a difference
   however small the magnitudes.  An infinity or a NaN matches nothing but
   its byte-equal self, which tokens_match has already accepted. */
static int within_ulps( double a, double b ) {
   long long diff;
   long long ia;
   long long ib;

   if( a == b ) return 1;
   if( !isfinite( a ) || !isfinite( b ) ) return 0;

   if( use_astequal ) {
      /* The sum is scaled by DBL_EPSILON before the multiplier is applied,
         as the library does, since multiplying first overflows to infinity
         near the top of the range and then accepts anything. */
      double rel = ASTEQUAL_TOL * ( ( fabs( a ) + fabs( b ) ) * DBL_EPSILON );
      return fabs( a - b ) <= ( rel > ASTEQUAL_FLOOR ? rel : ASTEQUAL_FLOOR );
   }


   memcpy( &ia, &a, sizeof ia );
   memcpy( &ib, &b, sizeof ib );
   if( ( ia < 0 ) != ( ib < 0 ) ) return 0;
   diff = ia > ib ? ia - ib : ib - ia;
   return diff <= MAX_ULPS;
}

/* Do two whitespace-delimited tokens match?  Byte equality first, so a token
   that is not a number at all is compared exactly.  A token that starts with
   white space is not a number either: strtod would skip the white space,
   and a tab inside a token is part of what is compared. */
static int tokens_match( const char *a, const char *b ) {
   char *ea;
   char *eb;
   double va;
   double vb;

   if( !strcmp( a, b ) ) return 1;
   if( isspace( (unsigned char) *a ) || isspace( (unsigned char) *b ) ) return 0;

   va = strtod( a, &ea );
   vb = strtod( b, &eb );
   if( ea == a || eb == b || *ea || *eb ) return 0;

   return within_ulps( va, vb );
}

/* Split both lines on whitespace and compare token by token.  A differing token
   count is a difference, so a dropped or added value cannot pass.  With
   single_space_tokens set, the split is on each single space, so that the
   white space itself is compared as well. */
static int lines_match( const char *a, const char *b ) {
   char abuf[ 4096 ];
   char bbuf[ 4096 ];
   char *asave = NULL;
   char *bsave = NULL;
   char *at;
   char *bt;

   if( !strcmp( a, b ) ) return 1;
   if( strlen( a ) >= sizeof abuf || strlen( b ) >= sizeof bbuf ) return 0;
   strcpy( abuf, a );
   strcpy( bbuf, b );

   if( single_space_tokens ) {
      at = abuf;
      bt = bbuf;
      for( ;; ) {
         char *ae = strchr( at, ' ' );
         char *be = strchr( bt, ' ' );
         if( ae ) *ae = '\0';
         if( be ) *be = '\0';
         if( !tokens_match( at, bt ) ) return 0;
         if( !ae || !be ) return !ae && !be;
         at = ae + 1;
         bt = be + 1;
      }
   }

   at = strtok_r( abuf, " \t", &asave );
   bt = strtok_r( bbuf, " \t", &bsave );
   while( at && bt ) {
      if( !tokens_match( at, bt ) ) return 0;
      at = strtok_r( NULL, " \t", &asave );
      bt = strtok_r( NULL, " \t", &bsave );
   }
   return at == NULL && bt == NULL;
}

/* compare_dumps_selftest.c includes this file to test the static helpers
   above, and defines its own main. */
#ifndef COMPARE_DUMPS_NO_MAIN
int main( int argc, char *argv[] ) {
   FILE *fa;
   FILE *fb;
   char la[ 4096 ];
   char lb[ 4096 ];
   int argi = 1;
   int line = 0;

   while( argi < argc && argv[ argi ][ 0 ] == '-' ) {
      if( !strcmp( argv[ argi ], "--astequal" ) ) {
         use_astequal = 1;
      } else if( !strcmp( argv[ argi ], "--single-space" ) ) {
         single_space_tokens = 1;
      } else {
         break;
      }
      argi++;
   }
   if( argc - argi != 2 ) {
      fprintf( stderr, "usage: compare_dumps [--astequal] [--single-space] "
               "<reference> <output>\n" );
      return 2;
   }

   fa = fopen( argv[ argi ], "r" );
   if( !fa ) { fprintf( stderr, "cannot open %s\n", argv[ argi ] ); return 2; }
   fb = fopen( argv[ argi + 1 ], "r" );
   if( !fb ) { fprintf( stderr, "cannot open %s\n", argv[ argi + 1 ] ); return 2; }

   for( ;; ) {
      char *ra = fgets( la, sizeof la, fa );
      char *rb = fgets( lb, sizeof lb, fb );
      size_t n;

      line++;
      if( !ra && !rb ) break;
      if( !ra || !rb ) {
         fprintf( stderr, "compare_dumps: %s is longer\n",
                  ra ? argv[ argi ] : argv[ argi + 1 ] );
         fclose( fa );
         fclose( fb );
         return 1;
      }

      n = strlen( la );
      while( n && ( la[ n - 1 ] == '\n' || la[ n - 1 ] == '\r' ) ) la[ --n ] = 0;
      n = strlen( lb );
      while( n && ( lb[ n - 1 ] == '\n' || lb[ n - 1 ] == '\r' ) ) lb[ --n ] = 0;

      if( !lines_match( la, lb ) ) {
         fprintf( stderr, "compare_dumps: line %d differs\n", line );
         fprintf( stderr, "  --- %s\n  %s\n", argv[ argi ], la );
         fprintf( stderr, "  +++ %s\n  %s\n", argv[ argi + 1 ], lb );
         fclose( fa );
         fclose( fb );
         return 1;
      }
   }

   fclose( fa );
   fclose( fb );
   return 0;
}
#endif
