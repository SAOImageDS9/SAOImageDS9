/*
*  Name:
*     testgridgeom
*  Purpose:
*     Check the geometry of the grid that astGrid draws against the Mapping.
*  Usage:
*     testgridgeom NAME HEAD ATTR FATTR LEVEL [XLO YLO XHI YHI]
*  Description:
*     Draws a grid exactly as testgrid does for a row of
*     fixtures/plot/geometry.txt: the FITS cards in HEAD are read through a
*     FitsChan given the attributes FATTR, the Plot is given the attributes
*     ATTR, and the graphics box is the 0.1 to 0.9 square corrected for the
*     aspect ratio of the pixel box.  The Border attribute is then cleared
*     (the border follows the edge of the valid region, not a grid line), a
*     Line function is registered with astGrfSet to record every polyline,
*     and astGrid is called once.  The Plot's polyline buffer grows without
*     flushing, so each polyline received is one continuous piece of a
*     curve between a pen-down and a pen-up.
*
*     Check A: every drawn segment lies on a grid line.  Both ends of each
*     segment at least 0.25 Tol long are mapped into the current Frame.  For
*     each axis in turn the segment is assumed to lie on the line along
*     which that axis is constant; the line's value is read from the end
*     whose value agrees better with the value at the midpoint of the
*     segment (an end may sit on a coordinate singularity, and the midpoint
*     of a chord is itself off the curve by up to Tol, so neither is used
*     alone).  The line is sampled at NSUB+1 values of the other axis
*     between the ends, the samples are mapped back to graphics
*     coordinates, and the first and last must land within 0.25 Tol of the
*     ends or the hypothesis is dropped.  The residual is the distance from
*     the midpoint of the segment to the polyline through the samples.  A
*     sub-chord more than five times the median and longer than 0.25 Tol is
*     a jump in the mapping, such as the gap between two HPX facets: the
*     curve does not run along it, so the midpoint is measured to its ends
*     instead.  A bad sample breaks the polyline in the same way.  The
*     smaller residual of the two hypotheses must not exceed KRES Tol.
*
*     Tol is the Plot's Tol attribute times the larger side of the graphics
*     box.  Crv in plot.c accepts a lateral deviation of up to Tol/sqrt(2),
*     the largest legitimate residual seen over every projection WcsMap
*     supports is 0.46 Tol, and a straight line across a gap in the sky
*     scores from 0.8 Tol upwards, so KRES is 0.75.
*
*     Check B: every grid line is drawn where it is visible.  It runs only
*     when the Plot's Grid attribute is on.  The values found by check A
*     are clustered into lines on each axis; a cluster is a line when its
*     own segments within a single polyline add up to at least a couple of
*     major tick lengths (so tick marks are not lines) and, when the Plot's
*     Gap for the axis is known and its ticks are linear, when its value is
*     a multiple of that gap (so an interior-labelling axis is not a line).
*     Each line is sampled at NCOV values of the other axis over the range
*     seen in the plotting area, and every sample inside the graphics box
*     must have a segment of the same line within KCOV Tol of it.  Samples
*     next to a jump in the mapping, or on a boundary of the projection
*     where a point just either side of the line maps far apart or off the
*     valid region (a meridian on a cube-face edge, a line on the limb of an
*     orthographic projection), are not counted.  Consecutive uncovered
*     samples form a run; a run longer than KRUN Tol is reported.  KCOV is
*     2 Tol because the samples are exact and Crv keeps every drawn point
*     within Tol of the curve, so a line that is drawn always covers its
*     samples with room to spare; KRUN is 3 Tol because the only break a
*     correctly drawn line leaves in itself, where it stops at a
*     discontinuity, is shorter than the segments Crv checks against the
*     curve, about 1.4 Tol, so a longer run is a real gap.  Finally
*     every multiple of the gap strictly between the lowest and highest
*     line on an axis should also be a line: if it is not, and more than a
*     couple of tick lengths of it would be visible, it is reported missing.
*
*     LEVEL is gate, residual or report.  At gate either check fails the
*     test; at residual only check A does and check B is printed; at report
*     both are printed only.
*
*     Two environment variables help when developing the test.
*     GRIDGEOM_DEBUG prints the clusters found on each axis and the first
*     uncovered samples of the first line reported.  GRIDGEOM_DROP removes
*     the longest polyline from the record before the checks, which shows
*     that check B can see a missing piece of a line.  GRIDGEOM_HOP, set to
*     "lon0,lat0,lon1,lat1" in degrees of the current Frame, adds a straight
*     line between those two positions to the record, which shows that
*     check A fails a chord whose curve leaves the valid region between its
*     ends (two points on a parallel either side of the invalid cap of a
*     conic projection, for instance).
*  Exit Status:
*     0 if every check that can fail at this level passed; 1 if one failed;
*     2 if the arguments, the header or AST itself failed.
*  Notes:
*     - This is a native C test with no Fortran original.
*     - Public C API only.  The graphics functions other than Line are those
*       of the logging GRF module, grf_log.c, which writes nothing unless it
*       is initialised.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "ast.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Sub-samples of the true curve between the ends of a segment. */
#define NSUB 8

/* Largest acceptable residual, in units of Tol. */
#define KRES 0.75

/* Segments shorter than this, in units of Tol, are not checked. */
#define TINY 0.25

/* Largest acceptable round-trip error of a segment end, in units of Tol. */
#define RTRIP 0.25

/* Samples along each grid line in check B. */
#define NCOV 3000

/* A sample is covered by a segment of its line within this, in units of Tol. */
#define KCOV 2.0

/* A run of uncovered samples longer than this, in units of Tol, is reported. */
#define KRUN 3.0

/* A cluster is a line when one polyline of its own holds at least the larger
   of KLINE Tol and KTICK default major tick lengths (0.015 of the plot). */
#define KLINE 5.0
#define KTICK 2.5

/* Detail lines printed before the summary. */
#define MAXDETAIL 12

/* The polylines drawn, as the Line function receives them. */
typedef struct Record {
   double *x;              /* Vertex X coordinates */
   double *y;              /* Vertex Y coordinates */
   int nv;                 /* Number of vertices */
   int nvmax;              /* Vertices allocated */
   int *start;             /* Index of the first vertex of each polyline */
   int npoly;              /* Number of polylines */
   int npmax;              /* Polylines allocated (start has one more) */
} Record;

/* What is known about each segment after check A. */
typedef struct Classify {
   int nseg;               /* Number of segments */
   int *a;                 /* Index of the first vertex of each segment */
   int *b;                 /* Index of the second vertex */
   int *poly;              /* Index of the polyline holding the segment */
   int *axis;              /* Constant axis (0 or 1), or -1 if none */
   double *value;          /* Value of that axis on the line */
   double *residual;       /* Residual, or -1 if not classified */
   double *length;         /* Length in graphics coordinates */
} Classify;

/* Counts and extremes reported in the summary line. */
typedef struct Stats {
   double tol;             /* The Plot's Tol attribute */
   double tolg;            /* Tol in graphics coordinates */
   double linemin;         /* Least own-polyline support of a line */
   int nseg;               /* Segments recorded */
   int nclass;             /* Segments given a line */
   int ntiny;              /* Segments too short to check */
   int nunmap;             /* Segments with an end off the valid region */
   int nsing;              /* Segments whose ends do not round-trip */
   int namb;               /* Segments that fit neither axis clearly */
   int nflag;              /* Segments whose residual exceeds KRES Tol */
   double maxres;          /* Largest residual, in graphics coordinates */
   int grid;               /* Was the Grid attribute on? */
   int nlines[ 2 ];        /* Lines found on each axis */
   int ngap;               /* Lines with an uncovered run over KRUN Tol */
   double worst;           /* Longest uncovered run, in graphics coordinates */
   int nmissing;           /* Gap multiples between lines with no line */
   int ndetail;            /* Detail lines printed so far */
} Stats;

/* A bucket grid over the plotting area for finding nearby segments. */
typedef struct Buckets {
   int nx;                 /* Cells across */
   int ny;                 /* Cells up */
   double x0;              /* X of the left edge */
   double y0;              /* Y of the bottom edge */
   double cell;            /* Cell size */
   int *count;             /* Segments in each cell */
   int *first;             /* Index into items of each cell's first segment */
   int *items;             /* Segment indices, grouped by cell */
} Buckets;

static Record rec;
static int debug = 0;

/* Append a polyline to the record.  Registered with astGrfSet. */
static int RecordLine( AstKeyMap *grfcon, int n, const float *x, const float *y ) {
   int i;
   (void) grfcon;
   if ( n < 1 ) return 1;
   if ( rec.npoly + 2 > rec.npmax ) {
      rec.npmax = rec.npmax ? 2 * rec.npmax : 256;
      rec.start = realloc( rec.start, sizeof( int ) * rec.npmax );
   }
   if ( rec.nv + n > rec.nvmax ) {
      while ( rec.nv + n > rec.nvmax ) rec.nvmax = rec.nvmax ? 2 * rec.nvmax : 4096;
      rec.x = realloc( rec.x, sizeof( double ) * rec.nvmax );
      rec.y = realloc( rec.y, sizeof( double ) * rec.nvmax );
   }
   if ( !rec.start || !rec.x || !rec.y ) return 0;
   rec.start[ rec.npoly++ ] = rec.nv;
   for ( i = 0; i < n; i++ ) {
      rec.x[ rec.nv ] = x[ i ];
      rec.y[ rec.nv ] = y[ i ];
      rec.nv++;
   }
   rec.start[ rec.npoly ] = rec.nv;
   return 1;
}

/* Remove the longest polyline from the record (GRIDGEOM_DROP). */
static void DropLongest( const char *name, Record *r, double tolg ) {
   double best = -1.0;
   int p, k, drop = -1, from, to, n;
   for ( p = 0; p < r->npoly; p++ ) {
      double len = 0.0;
      for ( k = r->start[ p ]; k < r->start[ p + 1 ] - 1; k++ ) {
         len += hypot( r->x[ k + 1 ] - r->x[ k ], r->y[ k + 1 ] - r->y[ k ] );
      }
      if ( len > best ) {
         best = len;
         drop = p;
      }
   }
   if ( drop < 0 ) return;
   from = r->start[ drop ];
   to = r->start[ drop + 1 ];
   n = to - from;
   printf( "  %s self-test: dropping polyline %d (%d vertices, %.1f tol long)\n",
           name, drop, n, best / tolg );
   memmove( r->x + from, r->x + to, sizeof( double ) * ( r->nv - to ) );
   memmove( r->y + from, r->y + to, sizeof( double ) * ( r->nv - to ) );
   for ( p = drop; p < r->npoly; p++ ) r->start[ p ] = r->start[ p + 1 ] - n;
   r->npoly--;
   r->nv -= n;
}

/* Add a straight line between two current Frame positions, given in degrees
   as "lon0,lat0,lon1,lat1", to the record (GRIDGEOM_HOP). */
static void InjectHop( const char *name, AstPlot *plot, const char *spec ) {
   double w1[ 2 ], w2[ 2 ], gx[ 2 ], gy[ 2 ];
   float fx[ 2 ], fy[ 2 ];
   if ( sscanf( spec, "%lf,%lf,%lf,%lf", &w1[ 0 ], &w2[ 0 ], &w1[ 1 ], &w2[ 1 ] ) != 4 ) {
      fprintf( stderr, "testgridgeom: %s: GRIDGEOM_HOP must be lon0,lat0,lon1,lat1\n", name );
      return;
   }
   w1[ 0 ] *= AST__DD2R;
   w2[ 0 ] *= AST__DD2R;
   w1[ 1 ] *= AST__DD2R;
   w2[ 1 ] *= AST__DD2R;
   astTran2( plot, 2, w1, w2, 0, gx, gy );
   if ( gx[ 0 ] == AST__BAD || gx[ 1 ] == AST__BAD ) {
      printf( "  %s self-test: a GRIDGEOM_HOP end has no graphics position; nothing added\n", name );
      return;
   }
   fx[ 0 ] = (float) gx[ 0 ];
   fy[ 0 ] = (float) gy[ 0 ];
   fx[ 1 ] = (float) gx[ 1 ];
   fy[ 1 ] = (float) gy[ 1 ];
   RecordLine( NULL, 2, fx, fy );
   printf( "  %s self-test: added a chord (%.4f,%.4f)-(%.4f,%.4f)\n", name, gx[ 0 ], gy[ 0 ], gx[ 1 ], gy[ 1 ] );
}

/* Distance from a point to a chord, including its ends. */
static double ChordDist( double px, double py, double ax, double ay,
                         double bx, double by ) {
   double dx = bx - ax, dy = by - ay, len2 = dx * dx + dy * dy, t = 0.0;
   if ( len2 > 0.0 ) {
      t = ( ( px - ax ) * dx + ( py - ay ) * dy ) / len2;
      if ( t < 0.0 ) t = 0.0;
      if ( t > 1.0 ) t = 1.0;
   }
   return hypot( px - ( ax + t * dx ), py - ( ay + t * dy ) );
}

static int CompareDouble( const void *p, const void *q ) {
   double a = *(const double *) p, b = *(const double *) q;
   return ( a > b ) - ( a < b );
}

/* Read the header and make the Plot as testgrid does.  Returns NULL after
   printing a message if anything fails. */
static AstPlot *SetupPlot( const char *name, const char *head, const char *attr,
                           const char *fattr, int nbox, char **box, float gbox[ 4 ] ) {
   AstFitsChan *fc;
   AstFrameSet *fs;
   AstPlot *plot;
   FILE *fp;
   char card[ 256 ];
   double pbox[ 4 ];
   float asp, delta;
   int naxis1 = 100, naxis2 = 100, i;

   fc = astFitsChan( NULL, NULL, "%s", fattr );
   if ( !astOK || !fc ) {
      fprintf( stderr, "testgridgeom: %s: the FitsChan attributes \"%s\" are not valid\n", name, fattr );
      return NULL;
   }
   fp = fopen( head, "r" );
   if ( !fp ) {
      fprintf( stderr, "testgridgeom: %s: cannot open %s\n", name, head );
      return NULL;
   }
   while ( fgets( card, sizeof( card ), fp ) ) {
      size_t len = strlen( card );
      while ( len > 0 && ( card[ len - 1 ] == '\n' || card[ len - 1 ] == '\r' ) ) card[ --len ] = '\0';
      astPutFits( fc, card, 0 );
   }
   fclose( fp );

   if ( nbox == 4 ) {
      for ( i = 0; i < 4; i++ ) pbox[ i ] = atof( box[ i ] );
   } else {
      astClear( fc, "Card" );
      if ( astFindFits( fc, "NAXIS1", card, 1 ) ) sscanf( card + 10, "%d", &naxis1 );
      astClear( fc, "Card" );
      if ( astFindFits( fc, "NAXIS2", card, 1 ) ) sscanf( card + 10, "%d", &naxis2 );
      pbox[ 0 ] = 0.5;
      pbox[ 1 ] = 0.5;
      pbox[ 2 ] = naxis1 + 0.5;
      pbox[ 3 ] = naxis2 + 0.5;
   }
   astClear( fc, "Card" );
   fs = astRead( fc );
   if ( !astOK || !fs ) {
      fprintf( stderr, "testgridgeom: %s: no FrameSet could be read from %s\n", name, head );
      return NULL;
   }

/* The graphics box is inset from the unit square and corrected for the
   aspect ratio of the pixel box, as in testgrid. */
   gbox[ 0 ] = 0.1f;
   gbox[ 1 ] = 0.1f;
   gbox[ 2 ] = 0.9f;
   gbox[ 3 ] = 0.9f;
   asp = (float) ( ( pbox[ 3 ] - pbox[ 1 ] ) / ( pbox[ 2 ] - pbox[ 0 ] ) );
   if ( asp < 0.05f || asp > 20.0f ) asp = 1.0f;
   if ( asp > 1.0f ) {
      delta = 0.5f * ( ( gbox[ 2 ] - gbox[ 0 ] ) - ( gbox[ 3 ] - gbox[ 1 ] ) / asp );
      gbox[ 2 ] -= delta;
      gbox[ 0 ] += delta;
   } else {
      delta = 0.5f * ( ( gbox[ 3 ] - gbox[ 1 ] ) - asp * ( gbox[ 2 ] - gbox[ 0 ] ) );
      gbox[ 3 ] -= delta;
      gbox[ 1 ] += delta;
   }

   plot = astPlot( fs, gbox, pbox, "title=A FITS test" );
   astSet( plot, "%s", attr );
   astSet( plot, "Grf=1,Border=0" );
   astGrfSet( plot, "Line", (AstGrfFun) RecordLine );
   fs = astAnnul( fs );
   fc = astAnnul( fc );
   return astOK ? plot : NULL;
}

/* Check A.  Fills cls and st; prints detail lines for flagged segments. */
static int CheckResidual( const char *name, AstPlot *plot, AstFrame *frm,
                          const Record *r, Classify *cls, Stats *st ) {
   double *c1, *c2, *m1, *m2, *mx, *my;
   double *s1, *s2, *gx, *gy, *gcand;
   double tolg = st->tolg;
   double in[ 2 ];
   int per = 2 * ( NSUB + 1 );
   int p, k, s, i, hyp;

/* Segments: every pair of consecutive vertices within a polyline. */
   cls->nseg = 0;
   for ( p = 0; p < r->npoly; p++ ) cls->nseg += r->start[ p + 1 ] - r->start[ p ] - 1;
   cls->a = malloc( sizeof( int ) * ( cls->nseg + 1 ) );
   cls->b = malloc( sizeof( int ) * ( cls->nseg + 1 ) );
   cls->poly = malloc( sizeof( int ) * ( cls->nseg + 1 ) );
   cls->axis = malloc( sizeof( int ) * ( cls->nseg + 1 ) );
   cls->value = malloc( sizeof( double ) * ( cls->nseg + 1 ) );
   cls->residual = malloc( sizeof( double ) * ( cls->nseg + 1 ) );
   cls->length = malloc( sizeof( double ) * ( cls->nseg + 1 ) );
   s = 0;
   for ( p = 0; p < r->npoly; p++ ) {
      for ( k = r->start[ p ]; k < r->start[ p + 1 ] - 1; k++ ) {
         cls->a[ s ] = k;
         cls->b[ s ] = k + 1;
         cls->poly[ s ] = p;
         s++;
      }
   }
   st->nseg = cls->nseg;

/* Current Frame coordinates of every vertex and of every midpoint. */
   c1 = malloc( sizeof( double ) * ( r->nv + 1 ) );
   c2 = malloc( sizeof( double ) * ( r->nv + 1 ) );
   astTran2( plot, r->nv, r->x, r->y, 1, c1, c2 );
   mx = malloc( sizeof( double ) * ( cls->nseg + 1 ) );
   my = malloc( sizeof( double ) * ( cls->nseg + 1 ) );
   m1 = malloc( sizeof( double ) * ( cls->nseg + 1 ) );
   m2 = malloc( sizeof( double ) * ( cls->nseg + 1 ) );
   for ( s = 0; s < cls->nseg; s++ ) {
      mx[ s ] = 0.5 * ( r->x[ cls->a[ s ] ] + r->x[ cls->b[ s ] ] );
      my[ s ] = 0.5 * ( r->y[ cls->a[ s ] ] + r->y[ cls->b[ s ] ] );
   }
   astTran2( plot, cls->nseg, mx, my, 1, m1, m2 );

/* For each segment and each hypothesis, the samples of the true curve. */
   s1 = malloc( sizeof( double ) * ( cls->nseg * per + 1 ) );
   s2 = malloc( sizeof( double ) * ( cls->nseg * per + 1 ) );
   gx = malloc( sizeof( double ) * ( cls->nseg * per + 1 ) );
   gy = malloc( sizeof( double ) * ( cls->nseg * per + 1 ) );
   gcand = malloc( sizeof( double ) * ( 2 * cls->nseg + 1 ) );
   for ( s = 0; s < cls->nseg; s++ ) {
      int a = cls->a[ s ], b = cls->b[ s ], base;
      double c[ 2 ][ 2 ], g, gm, v0, dv;
      cls->axis[ s ] = -1;
      cls->residual[ s ] = -1.0;
      cls->length[ s ] = hypot( r->x[ b ] - r->x[ a ], r->y[ b ] - r->y[ a ] );
      for ( k = 0; k < per; k++ ) s1[ s * per + k ] = s2[ s * per + k ] = AST__BAD;
      if ( cls->length[ s ] < TINY * tolg ) {
         st->ntiny++;
         continue;
      }
      if ( c1[ a ] == AST__BAD || c2[ a ] == AST__BAD || c1[ b ] == AST__BAD || c2[ b ] == AST__BAD ) {
         st->nunmap++;
         continue;
      }
      c[ 0 ][ 0 ] = c1[ a ];
      c[ 1 ][ 0 ] = c2[ a ];
      c[ 0 ][ 1 ] = c1[ b ];
      c[ 1 ][ 1 ] = c2[ b ];
      for ( hyp = 0; hyp < 2; hyp++ ) {
         int cax = hyp, vax = 1 - hyp;
         gm = ( cax == 0 ) ? m1[ s ] : m2[ s ];
         if ( gm == AST__BAD ) {
            g = c[ cax ][ 0 ] + 0.5 * astAxDistance( frm, cax + 1, c[ cax ][ 0 ], c[ cax ][ 1 ] );
         } else if ( fabs( astAxDistance( frm, cax + 1, c[ cax ][ 0 ], gm ) ) <=
                     fabs( astAxDistance( frm, cax + 1, c[ cax ][ 1 ], gm ) ) ) {
            g = c[ cax ][ 0 ];
         } else {
            g = c[ cax ][ 1 ];
         }
         gcand[ 2 * s + hyp ] = g;
         v0 = c[ vax ][ 0 ];
         dv = astAxDistance( frm, vax + 1, c[ vax ][ 0 ], c[ vax ][ 1 ] );
         base = s * per + hyp * ( NSUB + 1 );
         for ( i = 0; i <= NSUB; i++ ) {
            in[ cax ] = g;
            in[ vax ] = v0 + dv * ( (double) i / NSUB );
            s1[ base + i ] = in[ 0 ];
            s2[ base + i ] = in[ 1 ];
         }
      }
   }
   astTran2( plot, cls->nseg * per, s1, s2, 0, gx, gy );

/* Judge each segment. */
   for ( s = 0; s < cls->nseg; s++ ) {
      int a = cls->a[ s ], b = cls->b[ s ], best, nvalid = 0;
      double res[ 2 ], da, db;
      if ( s1[ s * per ] == AST__BAD && s1[ s * per + NSUB + 1 ] == AST__BAD ) continue;
      for ( hyp = 0; hyp < 2; hyp++ ) {
         int base = s * per + hyp * ( NSUB + 1 ), nc = 0, bad = 0;
         double cl[ NSUB ], srt[ NSUB ], med, rt;
         res[ hyp ] = -1.0;

/* The ends must round-trip, or the frame coordinates there are degenerate. */
         if ( gx[ base ] == AST__BAD || gx[ base + NSUB ] == AST__BAD ) continue;
         rt = hypot( gx[ base ] - r->x[ a ], gy[ base ] - r->y[ a ] );
         if ( hypot( gx[ base + NSUB ] - r->x[ b ], gy[ base + NSUB ] - r->y[ b ] ) > rt ) {
            rt = hypot( gx[ base + NSUB ] - r->x[ b ], gy[ base + NSUB ] - r->y[ b ] );
         }
         if ( rt > RTRIP * tolg ) continue;
         nvalid++;

/* The sampled curve as a polyline; sub-chords that are jumps, or that end
   at a bad sample, are measured to their ends only. */
         for ( i = 0; i < NSUB; i++ ) {
            if ( gx[ base + i ] == AST__BAD || gx[ base + i + 1 ] == AST__BAD ) {
               cl[ i ] = -1.0;
            } else {
               cl[ i ] = hypot( gx[ base + i + 1 ] - gx[ base + i ], gy[ base + i + 1 ] - gy[ base + i ] );
               srt[ nc++ ] = cl[ i ];
            }
         }
/* With no good sub-chord at all the curve leaves the valid region right
   after each end, and the midpoint is measured to the ends below. */
         if ( nc > 0 ) {
            qsort( srt, nc, sizeof( double ), CompareDouble );
            med = srt[ nc / 2 ];
         } else {
            med = 0.0;
         }
         res[ hyp ] = 1.0e30;
         for ( i = 0; i < NSUB; i++ ) {
            double d;
            bad = ( cl[ i ] < 0.0 ) || ( cl[ i ] > 5.0 * med && cl[ i ] > TINY * tolg );
            if ( bad ) {
               if ( gx[ base + i ] != AST__BAD ) {
                  d = hypot( mx[ s ] - gx[ base + i ], my[ s ] - gy[ base + i ] );
                  if ( d < res[ hyp ] ) res[ hyp ] = d;
               }
               if ( gx[ base + i + 1 ] != AST__BAD ) {
                  d = hypot( mx[ s ] - gx[ base + i + 1 ], my[ s ] - gy[ base + i + 1 ] );
                  if ( d < res[ hyp ] ) res[ hyp ] = d;
               }
            } else {
               d = ChordDist( mx[ s ], my[ s ], gx[ base + i ], gy[ base + i ], gx[ base + i + 1 ], gy[ base + i + 1 ] );
               if ( d < res[ hyp ] ) res[ hyp ] = d;
            }
         }
      }
      if ( nvalid == 0 ) {
         st->nsing++;
         continue;
      }

/* The better hypothesis; when both fit, the axis that changes less. */
      if ( res[ 0 ] >= 0.0 && res[ 1 ] >= 0.0 && res[ 0 ] <= KRES * tolg && res[ 1 ] <= KRES * tolg ) {
         da = fabs( astAxDistance( frm, 1, c1[ a ], c1[ b ] ) );
         db = fabs( astAxDistance( frm, 2, c2[ a ], c2[ b ] ) );
         best = ( da <= db ) ? 0 : 1;
      } else if ( res[ 0 ] < 0.0 ) {
         best = 1;
      } else if ( res[ 1 ] < 0.0 ) {
         best = 0;
      } else {
         best = ( res[ 0 ] <= res[ 1 ] ) ? 0 : 1;
      }
      if ( res[ best ] < 0.0 ) {
         st->nsing++;
         continue;
      }
      st->nclass++;
      cls->residual[ s ] = res[ best ];
      cls->axis[ s ] = best;
      in[ 0 ] = in[ 1 ] = 0.0;
      in[ best ] = gcand[ 2 * s + best ];
      astNorm( frm, in );
      cls->value[ s ] = in[ best ];
      if ( res[ best ] > st->maxres ) st->maxres = res[ best ];

/* A segment along which both axes change comparably lies on neither line:
   its residual counts but it does not vote for a line. */
      da = fabs( astAxDistance( frm, best + 1, best == 0 ? c1[ a ] : c2[ a ], best == 0 ? c1[ b ] : c2[ b ] ) );
      db = fabs( astAxDistance( frm, 2 - best, best == 0 ? c2[ a ] : c1[ a ], best == 0 ? c2[ b ] : c1[ b ] ) );
      if ( da > 0.1 * db ) {
         st->namb++;
         cls->axis[ s ] = -1;
      }

      if ( res[ best ] > KRES * tolg ) {
         st->nflag++;
         if ( st->ndetail++ < MAXDETAIL ) {
            printf( "  %s seg (%.4f,%.4f)-(%.4f,%.4f) len=%.2f tol: residual %.2f tol (axis %d = %s)\n",
                    name, r->x[ a ], r->y[ a ], r->x[ b ], r->y[ b ], cls->length[ s ] / tolg,
                    res[ best ] / tolg, best + 1, astFormat( frm, best + 1, cls->value[ s ] ) );
         }
      }
   }

   free( c1 );
   free( c2 );
   free( m1 );
   free( m2 );
   free( mx );
   free( my );
   free( s1 );
   free( s2 );
   free( gx );
   free( gy );
   free( gcand );
   return astOK;
}

/* Give every segment without a line the line of the nearest segment with
   one in the same polyline, so that a whole drawn polyline counts towards
   its line's coverage. */
static void PropagateLines( Classify *cls ) {
   int s, q, lo, hi;
   for ( s = 0; s < cls->nseg; s++ ) {
      if ( cls->axis[ s ] >= 0 ) continue;

/* Search outwards from the segment until both directions have left its
   polyline, taking the first classified segment met. */
      lo = s - 1;
      hi = s + 1;
      while ( ( lo >= 0 && cls->poly[ lo ] == cls->poly[ s ] ) ||
              ( hi < cls->nseg && cls->poly[ hi ] == cls->poly[ s ] ) ) {
         q = -1;
         if ( lo >= 0 && cls->poly[ lo ] == cls->poly[ s ] ) {
            if ( cls->axis[ lo ] >= 0 ) q = lo;
            lo--;
         }
         if ( q < 0 && hi < cls->nseg && cls->poly[ hi ] == cls->poly[ s ] ) {
            if ( cls->axis[ hi ] >= 0 ) q = hi;
            hi++;
         }
         if ( q >= 0 ) {
            cls->axis[ s ] = cls->axis[ q ];
            cls->value[ s ] = cls->value[ q ];
            break;
         }
      }
   }
}

/* Sort every segment into the cells its bounding box overlaps. */
static void BuildBuckets( Buckets *bk, const Record *r, const Classify *cls,
                          double x0, double y0, double w, double h, double cell ) {
   int s, ix, iy, lim[ 4 ], total = 0, pass;
   bk->x0 = x0;
   bk->y0 = y0;
   bk->cell = cell;
   bk->nx = (int) ( w / cell ) + 2;
   bk->ny = (int) ( h / cell ) + 2;
   bk->count = calloc( bk->nx * bk->ny + 1, sizeof( int ) );
   bk->first = calloc( bk->nx * bk->ny + 1, sizeof( int ) );
   bk->items = NULL;
   for ( pass = 0; pass < 2; pass++ ) {
      for ( s = 0; s < cls->nseg; s++ ) {
         double ax = r->x[ cls->a[ s ] ], ay = r->y[ cls->a[ s ] ];
         double bx = r->x[ cls->b[ s ] ], by = r->y[ cls->b[ s ] ];
         lim[ 0 ] = (int) floor( ( fmin( ax, bx ) - x0 ) / cell );
         lim[ 1 ] = (int) floor( ( fmax( ax, bx ) - x0 ) / cell );
         lim[ 2 ] = (int) floor( ( fmin( ay, by ) - y0 ) / cell );
         lim[ 3 ] = (int) floor( ( fmax( ay, by ) - y0 ) / cell );
         if ( lim[ 0 ] < 0 ) lim[ 0 ] = 0;
         if ( lim[ 2 ] < 0 ) lim[ 2 ] = 0;
         if ( lim[ 1 ] >= bk->nx ) lim[ 1 ] = bk->nx - 1;
         if ( lim[ 3 ] >= bk->ny ) lim[ 3 ] = bk->ny - 1;
         for ( iy = lim[ 2 ]; iy <= lim[ 3 ]; iy++ ) {
            for ( ix = lim[ 0 ]; ix <= lim[ 1 ]; ix++ ) {
               int c = iy * bk->nx + ix;
               if ( pass == 0 ) {
                  bk->count[ c ]++;
                  total++;
               } else {
                  bk->items[ bk->first[ c ] + bk->count[ c ]++ ] = s;
               }
            }
         }
      }
      if ( pass == 0 ) {
         int c;
         for ( c = 1; c <= bk->nx * bk->ny; c++ ) bk->first[ c ] = bk->first[ c - 1 ] + bk->count[ c - 1 ];
         bk->items = malloc( sizeof( int ) * ( total + 1 ) );
         memset( bk->count, 0, sizeof( int ) * ( bk->nx * bk->ny + 1 ) );
      }
   }
}

/* Distance from a point to the nearest segment of the given line within
   "reach" of it, or reach itself if there is none. */
static double NearestOwn( const Buckets *bk, const Record *r, const Classify *cls,
                          AstFrame *frm, int axis, double value, double ctol,
                          double px, double py, double reach ) {
   double best = reach, d;
   int ix, iy, lim[ 4 ], q;
   lim[ 0 ] = (int) floor( ( px - reach - bk->x0 ) / bk->cell );
   lim[ 1 ] = (int) floor( ( px + reach - bk->x0 ) / bk->cell );
   lim[ 2 ] = (int) floor( ( py - reach - bk->y0 ) / bk->cell );
   lim[ 3 ] = (int) floor( ( py + reach - bk->y0 ) / bk->cell );
   if ( lim[ 0 ] < 0 ) lim[ 0 ] = 0;
   if ( lim[ 2 ] < 0 ) lim[ 2 ] = 0;
   if ( lim[ 1 ] >= bk->nx ) lim[ 1 ] = bk->nx - 1;
   if ( lim[ 3 ] >= bk->ny ) lim[ 3 ] = bk->ny - 1;
   for ( iy = lim[ 2 ]; iy <= lim[ 3 ]; iy++ ) {
      for ( ix = lim[ 0 ]; ix <= lim[ 1 ]; ix++ ) {
         int c = iy * bk->nx + ix;
         for ( q = bk->first[ c ]; q < bk->first[ c ] + bk->count[ c ]; q++ ) {
            int s = bk->items[ q ];
            if ( cls->axis[ s ] != axis ) continue;
            if ( fabs( astAxDistance( frm, axis + 1, cls->value[ s ], value ) ) > ctol ) continue;
            d = ChordDist( px, py, r->x[ cls->a[ s ] ], r->y[ cls->a[ s ] ], r->x[ cls->b[ s ] ], r->y[ cls->b[ s ] ] );
            if ( d < best ) best = d;
         }
      }
   }
   return best;
}

/* Is a sample inside the graphics box by a margin of 1.5 Tol? */
static int Inside( double x, double y, const float gbox[ 4 ], double tolg ) {
   return x != AST__BAD && y != AST__BAD &&
          x > gbox[ 0 ] + 1.5 * tolg && x < gbox[ 2 ] - 1.5 * tolg &&
          y > gbox[ 1 ] + 1.5 * tolg && y < gbox[ 3 ] - 1.5 * tolg;
}

/* Sample the line "axis = value" at NCOV values of the other axis between lo
   and hi, mapped to graphics coordinates. */
static void SampleLine( AstPlot *plot, int axis, double value, double lo, double hi,
                        double *w1, double *w2, double *gx, double *gy ) {
   double in[ 2 ];
   int k;
   for ( k = 0; k < NCOV; k++ ) {
      in[ axis ] = value;
      in[ 1 - axis ] = lo + ( hi - lo ) * ( k + 0.5 ) / NCOV;
      w1[ k ] = in[ 0 ];
      w2[ k ] = in[ 1 ];
   }
   astTran2( plot, NCOV, w1, w2, 0, gx, gy );
}

/* Check B.  Needs cls as left by CheckResidual. */
static int CheckCoverage( const char *name, AstPlot *plot, AstFrame *frm,
                          const Record *r, Classify *cls, Stats *st,
                          const float gbox[ 4 ] ) {
   Buckets bk;
   double tolg = st->tolg, linemin = st->linemin;
   double lo[ 2 ], hi[ 2 ];
   double *w1, *w2, *gx, *gy, *px1, *py1, *px2, *py2, *stp;
   int *good;
   int axis, k, s, i, j, p, issky, latax = 0;
   int dbg_done = 0;
   char attrib[ 32 ];
   double in[ 2 ];

   PropagateLines( cls );
   issky = astIsASkyFrame( frm );
   if ( issky ) latax = astGetI( frm, "LatAxis" );

/* The range of each axis over the plotting area. */
   {
      int ng = 61, n = ng * ng, q = 0;
      double *bx = malloc( sizeof( double ) * n ), *by = malloc( sizeof( double ) * n );
      double *a1 = malloc( sizeof( double ) * n ), *a2 = malloc( sizeof( double ) * n );
      for ( i = 0; i < ng; i++ ) {
         for ( j = 0; j < ng; j++ ) {
            bx[ q ] = gbox[ 0 ] + ( gbox[ 2 ] - gbox[ 0 ] ) * i / ( ng - 1.0 );
            by[ q ] = gbox[ 1 ] + ( gbox[ 3 ] - gbox[ 1 ] ) * j / ( ng - 1.0 );
            q++;
         }
      }
      astTran2( plot, n, bx, by, 1, a1, a2 );
      lo[ 0 ] = lo[ 1 ] = 1.0e300;
      hi[ 0 ] = hi[ 1 ] = -1.0e300;
      for ( q = 0; q < n; q++ ) {
         if ( a1[ q ] == AST__BAD || a2[ q ] == AST__BAD ) continue;
         in[ 0 ] = a1[ q ];
         in[ 1 ] = a2[ q ];
         if ( issky ) astNorm( frm, in );
         if ( in[ 0 ] < lo[ 0 ] ) lo[ 0 ] = in[ 0 ];
         if ( in[ 0 ] > hi[ 0 ] ) hi[ 0 ] = in[ 0 ];
         if ( in[ 1 ] < lo[ 1 ] ) lo[ 1 ] = in[ 1 ];
         if ( in[ 1 ] > hi[ 1 ] ) hi[ 1 ] = in[ 1 ];
      }
      if ( issky ) {
         int lonax = 3 - latax;
         if ( hi[ lonax - 1 ] - lo[ lonax - 1 ] > M_PI ) {
            lo[ lonax - 1 ] = 0.0;
            hi[ lonax - 1 ] = 2 * M_PI;
         }
         if ( lo[ latax - 1 ] < -M_PI / 2 ) lo[ latax - 1 ] = -M_PI / 2;
         if ( hi[ latax - 1 ] > M_PI / 2 ) hi[ latax - 1 ] = M_PI / 2;
      }
      free( bx );
      free( by );
      free( a1 );
      free( a2 );
   }

   BuildBuckets( &bk, r, cls, gbox[ 0 ] - 2 * tolg, gbox[ 1 ] - 2 * tolg,
                 gbox[ 2 ] - gbox[ 0 ] + 4 * tolg, gbox[ 3 ] - gbox[ 1 ] + 4 * tolg,
                 fmax( KCOV * tolg, ( gbox[ 2 ] - gbox[ 0 ] ) / 400.0 ) );
   w1 = malloc( sizeof( double ) * NCOV );
   w2 = malloc( sizeof( double ) * NCOV );
   gx = malloc( sizeof( double ) * NCOV );
   gy = malloc( sizeof( double ) * NCOV );
   px1 = malloc( sizeof( double ) * NCOV );
   py1 = malloc( sizeof( double ) * NCOV );
   px2 = malloc( sizeof( double ) * NCOV );
   py2 = malloc( sizeof( double ) * NCOV );
   stp = malloc( sizeof( double ) * NCOV );
   good = malloc( sizeof( int ) * NCOV );

   for ( axis = 0; axis < 2; axis++ ) {
      int other = 1 - axis, nvals = 0, nreps = 0;
      double *vals, *reps, *rlen, *rmax, *own;
      int *isline, *ci;
      double span, ctol, gap = 0.0, vmin = 1.0e300, vmax = -1.0e300;

/* Cluster the values of the segments on this axis into lines. */
      vals = malloc( sizeof( double ) * ( cls->nseg + 1 ) );
      for ( s = 0; s < cls->nseg; s++ ) if ( cls->axis[ s ] == axis ) vals[ nvals++ ] = cls->value[ s ];
      if ( nvals == 0 ) {
         free( vals );
         continue;
      }
      qsort( vals, nvals, sizeof( double ), CompareDouble );
      span = vals[ nvals - 1 ] - vals[ 0 ];
      ctol = span > 0.0 ? 1.0e-3 * span : 1.0;
      reps = malloc( sizeof( double ) * ( nvals + 1 ) );
      {
         int first = 0;
         for ( i = 1; i <= nvals; i++ ) {
            if ( i == nvals || vals[ i ] - vals[ i - 1 ] > ctol ) {
               reps[ nreps++ ] = vals[ ( first + i ) / 2 ];
               first = i;
            }
         }
      }
      for ( i = 0; i < nreps; i++ ) {
         for ( j = i + 1; j < nreps; j++ ) {
            if ( fabs( astAxDistance( frm, axis + 1, reps[ i ], reps[ j ] ) ) < ctol ) {
               reps[ j ] = reps[ --nreps ];
               j--;
            }
         }
      }

/* Support of each cluster: total, and the most within one polyline. */
      rlen = calloc( nreps + 1, sizeof( double ) );
      rmax = calloc( nreps + 1, sizeof( double ) );
      isline = calloc( nreps + 1, sizeof( int ) );
      ci = malloc( sizeof( int ) * ( cls->nseg + 1 ) );
      own = calloc( r->npoly + 1, sizeof( double ) );
      for ( s = 0; s < cls->nseg; s++ ) {
         ci[ s ] = -1;
         if ( cls->axis[ s ] != axis ) continue;
         for ( i = 0; i < nreps; i++ ) {
            if ( fabs( astAxDistance( frm, axis + 1, reps[ i ], cls->value[ s ] ) ) <= ctol ) {
               ci[ s ] = i;
               rlen[ i ] += cls->length[ s ];
               break;
            }
         }
      }
      for ( i = 0; i < nreps; i++ ) {
         memset( own, 0, sizeof( double ) * ( r->npoly + 1 ) );
         for ( s = 0; s < cls->nseg; s++ ) if ( ci[ s ] == i ) own[ cls->poly[ s ] ] += cls->length[ s ];
         for ( p = 0; p < r->npoly; p++ ) if ( own[ p ] > rmax[ i ] ) rmax[ i ] = own[ p ];
      }

/* The gap the Plot used, when its ticks on this axis are linear. */
      sprintf( attrib, "LogTicks(%d)", axis + 1 );
      if ( !astGetI( plot, attrib ) ) {
         sprintf( attrib, "Gap(%d)", axis + 1 );
         gap = astGetD( plot, attrib );
      }

/* A line has enough support within one polyline and sits at a multiple of
   the gap. */
      for ( i = 0; i < nreps; i++ ) {
         isline[ i ] = rmax[ i ] >= linemin;
         if ( gap > 0.0 ) {
            double ratio = reps[ i ] / gap;
            if ( fabs( ratio - floor( ratio + 0.5 ) ) * gap > ctol ) isline[ i ] = 0;
         }
         if ( isline[ i ] ) {
            st->nlines[ axis ]++;
            if ( reps[ i ] < vmin ) vmin = reps[ i ];
            if ( reps[ i ] > vmax ) vmax = reps[ i ];
         }
      }
      if ( debug ) {
         printf( "  %s debug: axis %d gap=%s clusters:", name, axis + 1,
                 gap > 0.0 ? astFormat( frm, axis + 1, gap ) : "none" );
         for ( i = 0; i < nreps; i++ ) {
            printf( " %s(%.0f/%.0ftol%s)", astFormat( frm, axis + 1, reps[ i ] ),
                    rlen[ i ] / tolg, rmax[ i ] / tolg, isline[ i ] ? "" : ",tick" );
         }
         printf( "\n" );
      }

/* Every multiple of the gap strictly between the outermost lines should be
   a line, if enough of it would be visible. */
      if ( gap > 0.0 && vmax > vmin && !( issky && axis + 1 != latax && vmax - vmin > M_PI ) ) {
         long n0 = (long) ceil( vmin / gap + 0.5 ), n1 = (long) floor( vmax / gap - 0.5 ), n;
         if ( n1 - n0 > 400 ) n1 = n0 + 400;
         for ( n = n0; n <= n1; n++ ) {
            double val = n * gap, vislen = 0.0;
            int found = 0, nvis = 0, prev = -1;
            for ( i = 0; i < nreps; i++ ) {
               if ( isline[ i ] && fabs( astAxDistance( frm, axis + 1, reps[ i ], val ) ) <= ctol ) {
                  found = 1;
                  break;
               }
            }
            if ( found ) continue;
            SampleLine( plot, axis, val, lo[ other ], hi[ other ], w1, w2, gx, gy );
            for ( k = 0; k < NCOV; k++ ) {
               if ( !Inside( gx[ k ], gy[ k ], gbox, tolg ) ) continue;
               nvis++;
               if ( prev >= 0 && prev == k - 1 ) vislen += hypot( gx[ k ] - gx[ prev ], gy[ k ] - gy[ prev ] );
               prev = k;
            }
            if ( nvis > 20 && vislen >= linemin ) {
               st->nmissing++;
               if ( st->ndetail++ < MAXDETAIL ) {
                  printf( "  %s line axis %d = %s lies between drawn lines and %.0f tol of it would be visible, but it is not drawn\n",
                          name, axis + 1, astFormat( frm, axis + 1, val ), vislen / tolg );
               }
            }
         }
      }

/* Coverage of each line by its own segments. */
      for ( i = 0; i < nreps; i++ ) {
         int nunc = 0, nin = 0, njump = 0, nst = 0, inrun = 0;
         double run = 0.0, lrun = 0.0, lx = 0.0, ly = 0.0, med = 0.0, eps2;
         if ( !isline[ i ] ) continue;
         SampleLine( plot, axis, reps[ i ], lo[ other ], hi[ other ], w1, w2, gx, gy );
         for ( k = 0; k < NCOV; k++ ) good[ k ] = gx[ k ] != AST__BAD && gy[ k ] != AST__BAD;
         for ( k = 1; k < NCOV; k++ ) {
            if ( good[ k ] && good[ k - 1 ] ) stp[ nst++ ] = hypot( gx[ k ] - gx[ k - 1 ], gy[ k ] - gy[ k - 1 ] );
         }
         if ( nst > 0 ) {
            qsort( stp, nst, sizeof( double ), CompareDouble );
            med = stp[ nst / 2 ];
         }

/* Samples on a boundary of the projection.  With a tiny offset either side
   of the line, the two points map far apart on a face edge (the Plot drew
   the line on whichever face its own samples fell) or one of them is bad.
   With an offset that moves about KCOV Tol, one of them is bad when the
   line runs along a limb, where the Plot can only draw fragments. */
         eps2 = ( med > 0.0 ) ? KCOV * tolg * ( ( hi[ other ] - lo[ other ] ) / NCOV ) / med : 0.0;
         for ( j = 0; j < 2; j++ ) {
            double eps = ( j == 0 ) ? 1.0e-6 : eps2;
            if ( eps <= 0.0 ) continue;
            SampleLine( plot, axis, reps[ i ] - eps, lo[ other ], hi[ other ], px1, py1, px1, py1 );
            SampleLine( plot, axis, reps[ i ] + eps, lo[ other ], hi[ other ], px2, py2, px2, py2 );
            for ( k = 0; k < NCOV; k++ ) {
               if ( !good[ k ] ) continue;
               if ( px1[ k ] == AST__BAD || px2[ k ] == AST__BAD ||
                    ( j == 0 && med > 0.0 && hypot( px1[ k ] - px2[ k ], py1[ k ] - py2[ k ] ) > 5.0 * med ) ) {
                  good[ k ] = 0;
                  njump++;
               }
            }
         }

         for ( k = 0; k < NCOV; k++ ) {
            int inside = good[ k ] && Inside( gx[ k ], gy[ k ], gbox, tolg );
            int jump = inside && med > 0.0 &&
                       ( ( k > 0 && good[ k - 1 ] && hypot( gx[ k ] - gx[ k - 1 ], gy[ k ] - gy[ k - 1 ] ) > 5.0 * med ) ||
                         ( k < NCOV - 1 && good[ k + 1 ] && hypot( gx[ k + 1 ] - gx[ k ], gy[ k + 1 ] - gy[ k ] ) > 5.0 * med ) );
            if ( jump ) {
               njump++;
               inside = 0;
            }
            if ( inside ) {
               double dmin = NearestOwn( &bk, r, cls, frm, axis, reps[ i ], ctol, gx[ k ], gy[ k ], 4.0 * KCOV * tolg );
               nin++;
               if ( dmin > KCOV * tolg ) {
                  nunc++;
                  if ( debug && !dbg_done && nunc <= 6 ) {
                     printf( "  %s debug: axis %d = %s sample %d at (%.5f,%.5f) [axis %d = %s]: nearest own segment %.2f tol\n",
                             name, axis + 1, astFormat( frm, axis + 1, reps[ i ] ), k, gx[ k ], gy[ k ],
                             other + 1, astFormat( frm, other + 1, other == 0 ? w1[ k ] : w2[ k ] ), dmin / tolg );
                  }
                  if ( inrun ) run += hypot( gx[ k ] - lx, gy[ k ] - ly );
                  inrun = 1;
                  lx = gx[ k ];
                  ly = gy[ k ];
                  continue;
               }
            }
            if ( inrun ) {
               if ( run > lrun ) lrun = run;
               run = 0.0;
               inrun = 0;
            }
         }
         if ( inrun && run > lrun ) lrun = run;
         if ( lrun > KRUN * tolg ) {
            st->ngap++;
            if ( debug ) dbg_done = 1;
            if ( lrun > st->worst ) st->worst = lrun;
            if ( st->ndetail++ < MAXDETAIL ) {
               printf( "  %s line axis %d = %s (drawn %.0f tol): %d of %d visible samples uncovered (%d at boundaries skipped), longest run %.1f tol\n",
                       name, axis + 1, astFormat( frm, axis + 1, reps[ i ] ), rlen[ i ] / tolg, nunc, nin, njump, lrun / tolg );
            }
         }
      }

      free( vals );
      free( reps );
      free( rlen );
      free( rmax );
      free( isline );
      free( ci );
      free( own );
   }

   free( w1 );
   free( w2 );
   free( gx );
   free( gy );
   free( px1 );
   free( py1 );
   free( px2 );
   free( py2 );
   free( stp );
   free( good );
   free( bk.count );
   free( bk.first );
   free( bk.items );
   return astOK;
}

static void PrintSummary( const char *name, const Stats *st ) {
   printf( "%s tol=%g seg=%d class=%d tiny=%d unmapped=%d singular=%d ambig=%d "
           "maxres=%.2ftol flagged=%d | grid=%d lines=%d/%d gaps=%d worst=%.1ftol missing=%d\n",
           name, st->tol, st->nseg, st->nclass, st->ntiny, st->nunmap, st->nsing,
           st->namb, st->maxres / st->tolg, st->nflag, st->grid, st->nlines[ 0 ],
           st->nlines[ 1 ], st->ngap, st->worst / st->tolg, st->nmissing );
}

static void Usage( void ) {
   fprintf( stderr, "usage: testgridgeom NAME HEAD ATTR FATTR LEVEL [XLO YLO XHI YHI]\n"
                    "       LEVEL is gate, residual or report\n" );
}

int main( int argc, char **argv ) {
   AstFrame *frm;
   AstPlot *plot;
   Classify cls;
   Stats st;
   const char *name, *head, *attr, *fattr, *level;
   float gbox[ 4 ];
   double w, h;
   int status = 0;
   int fail = 0;
   int level_gate, level_residual;

   if ( argc != 6 && argc != 10 ) {
      Usage();
      return 2;
   }
   name = argv[ 1 ];
   head = argv[ 2 ];
   attr = argv[ 3 ];
   fattr = argv[ 4 ];
   level = argv[ 5 ];
   level_gate = !strcmp( level, "gate" );
   level_residual = !strcmp( level, "residual" );
   if ( !level_gate && !level_residual && strcmp( level, "report" ) ) {
      Usage();
      return 2;
   }
   debug = getenv( "GRIDGEOM_DEBUG" ) != NULL;

   astWatch( &status );
   memset( &rec, 0, sizeof( rec ) );
   memset( &cls, 0, sizeof( cls ) );
   memset( &st, 0, sizeof( st ) );

   plot = SetupPlot( name, head, attr, fattr, argc - 6, argv + 6, gbox );
   if ( !plot ) return 2;
   astGrid( plot );
   if ( !astOK ) {
      fprintf( stderr, "testgridgeom: %s: AST reported an error while drawing the grid\n", name );
      return 2;
   }
   if ( rec.nv < 2 ) {
      fprintf( stderr, "testgridgeom: %s: astGrid drew nothing\n", name );
      return 2;
   }

   st.tol = astGetD( plot, "Tol" );
   w = gbox[ 2 ] - gbox[ 0 ];
   h = gbox[ 3 ] - gbox[ 1 ];
   st.tolg = st.tol * ( w > h ? w : h );
   st.linemin = KLINE * st.tolg;
   if ( KTICK * 0.015 * ( w > h ? w : h ) > st.linemin ) st.linemin = KTICK * 0.015 * ( w > h ? w : h );
   st.grid = astGetI( plot, "Grid" );
   frm = astGetFrame( plot, AST__CURRENT );

   if ( getenv( "GRIDGEOM_DROP" ) ) DropLongest( name, &rec, st.tolg );
   if ( getenv( "GRIDGEOM_HOP" ) ) InjectHop( name, plot, getenv( "GRIDGEOM_HOP" ) );

   CheckResidual( name, plot, frm, &rec, &cls, &st );
   if ( st.grid && astOK ) CheckCoverage( name, plot, frm, &rec, &cls, &st, gbox );
   PrintSummary( name, &st );
   if ( !astOK ) {
      fprintf( stderr, "testgridgeom: %s: AST reported an error while checking the grid\n", name );
      return 2;
   }
   if ( ( level_gate || level_residual ) && st.nflag > 0 ) fail = 1;
   if ( level_gate && ( st.ngap > 0 || st.nmissing > 0 ) ) fail = 1;

   frm = astAnnul( frm );
   plot = astAnnul( plot );
   free( cls.a );
   free( cls.b );
   free( cls.poly );
   free( cls.axis );
   free( cls.value );
   free( cls.residual );
   free( cls.length );
   free( rec.x );
   free( rec.y );
   free( rec.start );
   return fail;
}
