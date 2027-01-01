/*
*  Name:
*     testgridgap
*  Purpose:
*     Check that a grid line is not drawn across a gap in the sky.
*  Description:
*     Draws the grids of Starlink/ast issue 114: Galactic and FK5 over an
*     HPX image of the whole sky, FK5 over the CHIPASS HPX image, whose
*     facets are turned through 45 degrees, and FK5 over an Aitoff image
*     of the whole sky.  It also draws Galactic and FK5 grids over a
*     whole-sky HPX image with an oblique reference point, at Galactic
*     (120, 45), which moves the facet gaps relative to both grids so that
*     the grid lines cross them at angles and places where the hop across
*     the gap is about as long as the segments on either side.  Such a hop
*     passes the tests that compare a segment with its neighbours, and is
*     only rejected when the segment is checked against the curve itself.
*     Each straight line drawn is recorded through a Line function
*     registered with astGrfSet and must be a fair drawing of the curve it
*     stands for:
*     - its middle, or a point just round it, is on the sky (some lines run
*       along the edge of a facet).  A line across the gap between two HPX
*       facets has none of them on the sky.
*     - the sky distance from one end to the other by way of its middle is
*       close to the direct distance between the ends.  A line between the
*       two sides of the seam at the edge of an Aitoff ellipse lies inside
*       the ellipse, so every point on it is on the sky, but its ends are
*       close together on the sky, both being on the seam, while its middle
*       is far from both of them.
*     A line shorter than the length below which the library draws a
*     segment straight whatever lies under it (the square root of half of
*     the Tol attribute, as a fraction of the longer side of the graphics
*     box) is not checked: a curve that short is within the tolerance
*     already, so a gap narrower than that may be crossed by design.
*  Notes:
*     - This is a native C test with no Fortran original.
*     - Public C API only.  The other graphics functions are those of the
*       logging GRF module, grf_log.c, as for testgrid.
*     - The headers are read below $srcdir/fixtures.  The issue 114 images
*       are in wcsconv/inputs, so the grids checked are the ones whose
*       pictures are the hpxsky, chipass and aitsky references in
*       plot/expected; the oblique image is the HPX header of the
*       projection sweep in plot/proj, which gen_proj_heads writes.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "sae_par.h"
#include "ast.h"

#define MAXLINE 100000

/* A grid to draw: a header below fixtures/ and the System of the Plot. */
typedef struct {
   const char *head;
   const char *system;
} GridCase;

static const GridCase cases[] = {
   { "wcsconv/inputs/hpx-wholesky.head", "Galactic" },
   { "wcsconv/inputs/hpx-wholesky.head", "FK5" },
   { "wcsconv/inputs/hpx-chipass.head", "FK5" },
   { "wcsconv/inputs/ait-wholesky.head", "FK5" },
   { "plot/proj/hpx-oblique.head", "Galactic" },
   { "plot/proj/hpx-oblique.head", "FK5" },
};

/* The ends of each straight line drawn, in graphics coordinates. */
static double xa[ MAXLINE ], ya[ MAXLINE ], xb[ MAXLINE ], yb[ MAXLINE ];
static int nline = 0;

/* Record the ends of each straight line in a polyline. */
static int record_line( AstKeyMap *grfcon, int n, const float *x,
                        const float *y ) {
   int i;
   (void) grfcon;
   for ( i = 1; i < n && nline < MAXLINE; i++ ) {
      xa[ nline ] = x[ i - 1 ];
      ya[ nline ] = y[ i - 1 ];
      xb[ nline ] = x[ i ];
      yb[ nline ] = y[ i ];
      nline++;
   }
   return 1;
}

/* Read a header fixture into a FrameSet and return the pixel box of its
   image.  Returns NULL if the file cannot be read. */
static AstFrameSet *read_header( const char *head, double pbox[ 4 ] ) {
   const char *srcdir = getenv( "srcdir" ) ? getenv( "srcdir" ) : ".";
   char path[ 1024 ];
   char card[ 256 ];
   int naxis1 = 0;
   int naxis2 = 0;
   FILE *fp;
   AstFitsChan *fc;
   AstFrameSet *fs;

   snprintf( path, sizeof( path ), "%s/fixtures/%s", srcdir, head );
   fp = fopen( path, "r" );
   if ( !fp ) {
      fprintf( stderr, "testgridgap: cannot open %s\n", path );
      return NULL;
   }
   fc = astFitsChan( NULL, NULL, " " );
   while ( fgets( card, sizeof( card ), fp ) ) {
      size_t len = strlen( card );
      while ( len > 0 && ( card[ len - 1 ] == '\n' || card[ len - 1 ] == '\r' ) ) {
         card[ --len ] = '\0';
      }
      astPutFits( fc, card, 0 );
   }
   fclose( fp );

   astClear( fc, "Card" );
   astGetFitsI( fc, "NAXIS1", &naxis1 );
   astClear( fc, "Card" );
   astGetFitsI( fc, "NAXIS2", &naxis2 );
   astClear( fc, "Card" );
   fs = astRead( fc );
   fc = astAnnul( fc );

   pbox[ 0 ] = 0.5;
   pbox[ 1 ] = 0.5;
   pbox[ 2 ] = naxis1 + 0.5;
   pbox[ 3 ] = naxis2 + 0.5;
   return fs;
}

int main( void ) {
   static const double dx[ 5 ] = { 0.0, 0.002, -0.002, 0.0, 0.0 };
   static const double dy[ 5 ] = { 0.0, 0.0, 0.0, 0.002, -0.002 };
   static double x[ MAXLINE ], y[ MAXLINE ];
   static double lon[ MAXLINE ], lat[ MAXLINE ];
   static double lona[ MAXLINE ], lata[ MAXLINE ];
   static double lonb[ MAXLINE ], latb[ MAXLINE ];
   static double lonm[ MAXLINE ], latm[ MAXLINE ];
   static int on_sky[ MAXLINE ];
   const int ncase = sizeof( cases ) / sizeof( cases[ 0 ] );
   float gbox[ 4 ];
   double pbox[ 4 ];
   double asp;
   double limit;
   int status = SAI__OK;
   int nfail = 0;
   int i, j, k, ngap, nseam;
   AstFrameSet *fs;
   AstPlot *plot;

   astWatch( &status );

   for ( j = 0; j < ncase; j++ ) {
      fs = read_header( cases[ j ].head, pbox );
      if ( !fs ) {
         nfail++;
         continue;
      }

/* Give the graphics box the shape of the image, within the unit square,
   as testgrid does. */
      asp = ( pbox[ 3 ] - pbox[ 1 ] ) / ( pbox[ 2 ] - pbox[ 0 ] );
      if ( asp > 1.0 ) {
         gbox[ 0 ] = (float) ( 0.5 - 0.4 / asp );
         gbox[ 2 ] = (float) ( 0.5 + 0.4 / asp );
         gbox[ 1 ] = 0.1f;
         gbox[ 3 ] = 0.9f;
      } else {
         gbox[ 0 ] = 0.1f;
         gbox[ 2 ] = 0.9f;
         gbox[ 1 ] = (float) ( 0.5 - 0.4 * asp );
         gbox[ 3 ] = (float) ( 0.5 + 0.4 * asp );
      }

/* Draw only the grid lines, through the recording Line function. */
      plot = astPlot( fs, gbox, pbox, "System=%s, Border=0, NumLab=0, "
                      "TextLab=0, DrawTitle=0, MajTickLen=0, MinTickLen=0, "
                      "Grf=1", cases[ j ].system );
      astGrfSet( plot, "Line", (AstGrfFun) record_line );
      nline = 0;
      astGrid( plot );

/* The length below which a segment is drawn straight whatever lies under
   it, converted from the Tol attribute as the library converts it. */
      limit = sqrt( 0.5 ) * astGetD( plot, "Tol" ) *
              ( gbox[ 2 ] - gbox[ 0 ] > gbox[ 3 ] - gbox[ 1 ] ?
                gbox[ 2 ] - gbox[ 0 ] : gbox[ 3 ] - gbox[ 1 ] );

/* A line is on the sky if its middle, or a point just round its middle,
   transforms to a good sky position. */
      for ( i = 0; i < nline; i++ ) on_sky[ i ] = 0;
      for ( k = 0; k < 5; k++ ) {
         for ( i = 0; i < nline; i++ ) {
            x[ i ] = 0.5 * ( xa[ i ] + xb[ i ] ) + dx[ k ];
            y[ i ] = 0.5 * ( ya[ i ] + yb[ i ] ) + dy[ k ];
         }
         astTran2( plot, nline, x, y, 1, lon, lat );
         for ( i = 0; i < nline; i++ ) {
            if ( lon[ i ] != AST__BAD ) on_sky[ i ] = 1;
            if ( k == 0 ) {
               lonm[ i ] = lon[ i ];
               latm[ i ] = lat[ i ];
            }
         }
      }
      astTran2( plot, nline, xa, ya, 1, lona, lata );
      astTran2( plot, nline, xb, yb, 1, lonb, latb );

/* Count the lines across a gap, and the lines whose way round through the
   middle is far longer than the direct sky distance between the ends.  A
   fair straight line has its middle close to the curve between its ends,
   so the two distances are nearly equal; a line across a seam has ends
   that nearly coincide on the sky and a middle a long way from them. */
      ngap = 0;
      nseam = 0;
      for ( i = 0; i < nline; i++ ) {
         if ( hypot( xb[ i ] - xa[ i ], yb[ i ] - ya[ i ] ) < limit ) {
            continue;
         } else if ( !on_sky[ i ] ) {
            ngap++;
         } else if ( lona[ i ] != AST__BAD && lonb[ i ] != AST__BAD &&
                     lonm[ i ] != AST__BAD ) {
            double pa[ 2 ] = { lona[ i ], lata[ i ] };
            double pb[ 2 ] = { lonb[ i ], latb[ i ] };
            double pm[ 2 ] = { lonm[ i ], latm[ i ] };
            double direct = astDistance( plot, pa, pb );
            double via = astDistance( plot, pa, pm ) + astDistance( plot, pm, pb );
            if ( direct != AST__BAD && via != AST__BAD &&
                 via > 2.0 * direct + 0.01 ) nseam++;
         }
      }

      if ( !astOK ) {
         fprintf( stderr, "testgridgap: %s grid over %s: an error was "
                  "reported\n", cases[ j ].system, cases[ j ].head );
         astClearStatus;
         nfail++;
      } else if ( nline == 0 ) {
         fprintf( stderr, "testgridgap: %s grid over %s: no lines were "
                  "drawn\n", cases[ j ].system, cases[ j ].head );
         nfail++;
      } else if ( ngap > 0 || nseam > 0 ) {
         fprintf( stderr, "testgridgap: %s grid over %s: %d of the %d lines "
                  "cross a gap in the sky and %d cross a seam\n",
                  cases[ j ].system, cases[ j ].head, ngap, nline, nseam );
         nfail++;
      }
      plot = astAnnul( plot );
      fs = astAnnul( fs );
   }

   if ( !astOK ) {
      fprintf( stderr, "testgridgap: an error was reported\n" );
      astClearStatus;
      nfail++;
   }
   if ( nfail == 0 ) {
      printf( " All grid gap tests passed\n" );
      return 0;
   }
   printf( "Grid gap tests failed (%d)\n", nfail );
   return 1;
}
