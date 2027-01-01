/*
*  Purpose:
*     Check that a Moc made from a Region honours the Closed attribute of
*     the Region when the centre of a cell lies on the boundary of the
*     Region.
*
*     A Moc made from a Region holds the cells at its maximum order whose
*     centre is inside the Region.  A closed Region contains the points on
*     its boundary and an open Region does not, whether or not the Region is
*     negated, so a point on the boundary of a closed Region is inside both
*     the Region and its negation.  astAddRegion finds the cells of a Region
*     that covers most of the sky by finding the cells of the rest of the
*     sky, so the test uses Regions whose boundaries pass through the
*     centres of cells and covers both of the cases in which astAddRegion
*     does that:
*
*     - a negated Polygon, and a Polygon whose vertices are in clockwise
*       order (which AST stores as a negated Polygon covering the area
*       outside the vertices);
*     - a CmpRegion holding the sky outside two Polygons, which is not
*       negated but covers most of the sky.
*
*     A fourth Region, a Polygon ringing the north pole, has no cell centre
*     on its boundary but is searched in an XPH projection, whose gore
*     boundaries pass through the pole and cut the cells they cross in half.
*     Searching for the cells outside it tests points in the unused halves
*     of those cells, which are not on the sky and must not be collected.
*
*     Each Region is used with Closed set to 1 and to 0, both negated and
*     not negated, at HEALPix order 5 with MinOrder equal to MaxOrder and
*     with the default MinOrder.  For every cell centre on the sky, the Moc
*     must contain the centre if and only if astTran2 says that the Region
*     does.  astAddRegion must also leave the Closed and Negated attributes
*     of the Region unchanged.
*
*     Each Region is also used with MinOrder two orders above MaxOrder, when
*     astAddRegion tests the centres of the cells at MinOrder and coarsens
*     the result to MaxOrder.  The cells at MinOrder with a centre inside
*     the Region, and those with a centre inside its negation, are found
*     from Mocs at the finer order, whose cells are decided from their
*     centres.  The Moc at MaxOrder must hold every cell all of whose cells
*     at MinOrder have their centre inside the Region and no cell none of
*     which does, and likewise for the negated Region.  Whether it holds a
*     cell with some centres inside depends on how astAddRegion searched the
*     Region and is not checked (see
*     docs/issues/2026-12-08-moc-oversampled-complement.md).
*
*  Notes:
*     - Public C API only, with astWatch/astOK for error checking.
*     - The cell centres are found from the HEALPix ring formulae (Gorski
*       et al. 2005, ApJ 622, 759).  In the equatorial zone, ring i for
*       NSIDE <= i <= 3*NSIDE is at z = 4/3 - 2i/(3*NSIDE) and holds the
*       centres at longitudes (j + s/2)*PI/(2*NSIDE) for j = 0 to
*       4*NSIDE - 1, where s is 1 if i - NSIDE is even and 0 otherwise.  In
*       the north polar cap, ring i for 1 <= i < NSIDE is at
*       z = 1 - i*i/(3*NSIDE*NSIDE) and holds 4i centres at longitudes
*       (j + 1/2)*PI/(2i); the south polar cap is its mirror image.
*     - The first Polygon has an edge along the equator and edges along two
*       meridians that hold cell centres, so the centres of 11 cells lie on
*       its boundary.  A point within 1.0E-10 radians of an edge of a
*       Polygon in a SkyFrame is on the boundary, so the centres need not be
*       exact.
*     - The nested index of a cell at order N is the nested index of its
*       parent at order N-1 shifted left by two bits, so the parent at
*       MaxOrder of a cell that astGetCell returns at a higher order is its
*       index shifted right by twice the difference in order, and a cell
*       returned at MaxOrder or below covers every cell at MaxOrder whose
*       index it shifts left on to.
*/
#include "ast.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define ORDER 5
#define NSIDE ( 1 << ORDER )
#define NCELL ( 12*NSIDE*NSIDE )
#define OVERSAMPLE 2

/* The Regions used. */
enum { POLYGON, CLOCKWISE, CMPREGION, POLAR, NSHAPE };

static int status = 0;
static const double d2r = 0.017453292519943295;

/* The centres of the cells at order ORDER, in radians. */
static double cenlon[ NCELL ];
static double cenlat[ NCELL ];

/* The longitude and latitude ranges, in degrees, of the two Polygons. The
   first has its corners at cell centres. */
static const double box1[ 4 ] = { 7.03125, 18.28125, 0.0, 8.0 };
static const double box2[ 4 ] = { 200.0, 210.0, -30.0, -20.0 };

/* The latitude, in degrees, of the vertices of the Polygon ringing the
   north pole, and their number. */
#define RINGLAT 80.0
#define NRING 8

static void find_centres( void ) {
   double pi = 4.0*atan( 1.0 );
   double s;
   double z;
   int i;
   int j;
   int n = 0;

/* The north polar cap, then the equatorial zone, then the south polar
   cap. */
   for( i = 1; i < NSIDE; i++ ) {
      z = 1.0 - (double) i*i/( 3.0*NSIDE*NSIDE );
      for( j = 0; j < 4*i; j++ ) {
         cenlon[ n ] = ( j + 0.5 )*pi/( 2*i );
         cenlat[ n ] = asin( z );
         n++;
      }
   }
   for( i = NSIDE; i <= 3*NSIDE; i++ ) {
      z = 4.0/3.0 - 2.0*i/( 3.0*NSIDE );
      s = ( ( i - NSIDE ) % 2 == 0 ) ? 1.0 : 0.0;
      for( j = 0; j < 4*NSIDE; j++ ) {
         cenlon[ n ] = ( j + 0.5*s )*pi/( 2*NSIDE );
         cenlat[ n ] = asin( z );
         n++;
      }
   }
   for( i = NSIDE - 1; i >= 1; i-- ) {
      z = 1.0 - (double) i*i/( 3.0*NSIDE*NSIDE );
      for( j = 0; j < 4*i; j++ ) {
         cenlon[ n ] = ( j + 0.5 )*pi/( 2*i );
         cenlat[ n ] = -asin( z );
         n++;
      }
   }
   if( n != NCELL ) {
      printf( "Found %d cell centres, expected %d\n", n, NCELL );
      status = 1;
   }
}

/* A Polygon spanning the given ranges of longitude and latitude. Its
   vertices are anti-clockwise, so that it covers the area inside them,
   unless "clockwise" is non-zero. */
static AstRegion *polygon( const double box[ 4 ], int clockwise,
                           int closed ) {
   double lon[ 4 ] = { box[ 0 ], box[ 1 ], box[ 1 ], box[ 0 ] };
   double lat[ 4 ] = { box[ 3 ], box[ 3 ], box[ 2 ], box[ 2 ] };
   double pts[ 8 ];
   int i;
   int j;

   for( i = 0; i < 4; i++ ) {
      j = clockwise ? 3 - i : i;
      pts[ i ] = lon[ j ]*d2r;
      pts[ 4 + i ] = lat[ j ]*d2r;
   }
   return (AstRegion *) astPolygon( astSkyFrame( "System=ICRS" ), 4, 4,
                                    pts, NULL, "Closed=%d", closed );
}

/* A Polygon whose vertices ring the north pole at latitude RINGLAT, in
   order of decreasing longitude so that it covers the polar cap. */
static AstRegion *ring( int closed ) {
   double pts[ 2*NRING ];
   int i;

   for( i = 0; i < NRING; i++ ) {
      pts[ i ] = ( 360.0 - 360.0*i/NRING )*d2r;
      pts[ NRING + i ] = RINGLAT*d2r;
   }
   return (AstRegion *) astPolygon( astSkyFrame( "System=ICRS" ), NRING,
                                    NRING, pts, NULL, "Closed=%d", closed );
}

static AstRegion *make_region( int shape, int closed ) {
   AstRegion *hole;
   AstRegion *result;

   if( shape == CMPREGION ) {
      result = polygon( box1, 0, closed );
      astNegate( result );
      hole = polygon( box2, 0, closed );
      astNegate( hole );
      result = (AstRegion *) astCmpRegion( result, hole, AST__AND, " " );
   } else if( shape == POLAR ) {
      result = ring( closed );
   } else {
      result = polygon( box1, shape == CLOCKWISE, closed );
   }
   return result;
}

static const char *shape_name( int shape ) {
   static const char *name[ NSHAPE ] = { "Polygon", "clockwise Polygon",
                                         "sky outside two Polygons",
                                         "Polygon round the north pole" };
   return name[ shape ];
}

/* Check that the test has cell centres on the boundary of the first
   Polygon: inside it when it is closed and outside it when it is open.
   Also check that the Polygon round the pole covers the pole. */
static int check_boundary( void ) {
   static double xc[ NCELL ], yc[ NCELL ], xo[ NCELL ], yo[ NCELL ];
   double pole[ 1 ] = { 0.0 };
   double polelat[ 1 ] = { 90.0*d2r };
   int i;
   int nbound = 0;
   int nfail = 0;

   astBegin;
   astTran2( polygon( box1, 0, 1 ), NCELL, cenlon, cenlat, 1, xc, yc );
   astTran2( polygon( box1, 0, 0 ), NCELL, cenlon, cenlat, 1, xo, yo );
   for( i = 0; i < NCELL; i++ ) {
      if( xc[ i ] != AST__BAD && xo[ i ] == AST__BAD ) nbound++;
   }
   if( nbound != 11 ) {
      printf( "Expected 11 cell centres on the boundary of the Polygon, "
              "found %d\n", nbound );
      nfail++;
   }

   astTran2( ring( 1 ), 1, pole, polelat, 1, xc, yc );
   if( xc[ 0 ] == AST__BAD ) {
      printf( "The Polygon round the north pole does not contain the "
              "pole\n" );
      nfail++;
   }
   astEnd;

   if( !astOK ) {
      printf( "check_boundary: AST error\n" );
      astClearStatus;
      nfail++;
   }
   return nfail;
}

static int check( int shape, int closed, int negated, int minorder ) {
   static double xr[ NCELL ], yr[ NCELL ], xm[ NCELL ], ym[ NCELL ];
   AstMoc *moc;
   AstRegion *reg;
   int closed0;
   int i;
   int inreg;
   int nfail = 0;
   int nin = 0;
   int nwrong = 0;
   int negated0;

   astBegin;
   reg = make_region( shape, closed );
   if( negated ) astNegate( reg );
   closed0 = astGetI( reg, "Closed" );
   negated0 = astGetI( reg, "Negated" );

   if( minorder ) {
      moc = astMoc( "MaxOrder=%d,MinOrder=%d", ORDER, ORDER );
   } else {
      moc = astMoc( "MaxOrder=%d", ORDER );
   }
   astAddRegion( moc, AST__OR, reg );

   astTran2( reg, NCELL, cenlon, cenlat, 1, xr, yr );
   astTran2( moc, NCELL, cenlon, cenlat, 1, xm, ym );
   for( i = 0; i < NCELL; i++ ) {
      inreg = ( xr[ i ] != AST__BAD );
      nin += inreg;
      if( inreg != ( xm[ i ] != AST__BAD ) ) nwrong++;
   }

   if( nwrong ) {
      printf( "%s, Closed=%d, Negated=%d, %s MinOrder: the Moc disagrees "
              "with the Region at %d of the %d cell centres (%d inside the "
              "Region)\n", shape_name( shape ), closed, negated,
              minorder ? "MaxOrder as" : "default", nwrong, NCELL, nin );
      nfail++;
   }
   if( astGetI( reg, "Closed" ) != closed0 ||
       astGetI( reg, "Negated" ) != negated0 ) {
      printf( "%s, Closed=%d, Negated=%d, %s MinOrder: astAddRegion "
              "changed Closed or Negated\n", shape_name( shape ), closed,
              negated, minorder ? "MaxOrder as" : "default" );
      nfail++;
   }
   astEnd;

   if( !astOK ) {
      printf( "%s, Closed=%d, Negated=%d: AST error\n", shape_name( shape ),
              closed, negated );
      astClearStatus;
      nfail++;
   }
   return nfail;
}

/* Flag the cells at ORDER that hold any, and all, of the cells of a Moc
   at a higher order. A cell that astGetCell returns at ORDER or below
   covers all its descendants at ORDER. */
static void parents( AstMoc *fine, int *any, int *all ) {
   int64_t k;
   int64_t npix;
   int icell;
   int ncell;
   int order;
   int shift;

   memset( any, 0, NCELL*sizeof( *any ) );
   memset( all, 0, NCELL*sizeof( *all ) );
   ncell = astGetI( fine, "MocLength" );
   for( icell = 0; icell < ncell && astOK; icell++ ) {
      astGetCell( fine, icell, &order, &npix );
      if( order <= ORDER ) {
         shift = 2*( ORDER - order );
         for( k = npix << shift; k < ( npix + 1 ) << shift; k++ ) {
            any[ k ] = 1;
            all[ k ] = 1;
         }
      } else {
         any[ npix >> ( 2*( order - ORDER ) ) ] = 1;
      }
   }
}

/* Check a Moc made with MinOrder above MaxOrder against the cells at
   MinOrder whose centres are inside the Region, found from a Moc at
   MinOrder. The Moc must hold every cell at MaxOrder all of whose cells at
   MinOrder are inside and no cell none of whose cells are inside. */
static int check_coarse( const char *label, AstRegion *reg ) {
   static int any[ NCELL ];
   static int all[ NCELL ];
   AstMoc *coarse;
   AstMoc *fine;
   int64_t k;
   int incoarse;
   int nmiss = 0;
   int nspurious = 0;

   fine = astMoc( "MaxOrder=%d,MinOrder=%d", ORDER + OVERSAMPLE,
                  ORDER + OVERSAMPLE );
   astAddRegion( fine, AST__OR, reg );
   coarse = astMoc( "MaxOrder=%d,MinOrder=%d", ORDER, ORDER + OVERSAMPLE );
   astAddRegion( coarse, AST__OR, reg );

   parents( fine, any, all );
   for( k = 0; k < NCELL && astOK; k++ ) {
      incoarse = astTestCell( coarse, ORDER, k, 1 );
      if( all[ k ] && !incoarse ) nmiss++;
      if( !any[ k ] && incoarse ) nspurious++;
   }

   if( nmiss || nspurious ) {
      printf( "%s, MinOrder %d above MaxOrder: the Moc omits %d cells with "
              "every cell centre at MinOrder inside the Region and holds %d "
              "cells with none\n", label, OVERSAMPLE, nmiss, nspurious );
      return 1;
   }
   return 0;
}

/* Check the Mocs made with MinOrder above MaxOrder for a Region and for
   its negation. */
static int check_oversampled( int shape, int closed, int negated ) {
   AstRegion *reg;
   char label[ 80 ];
   int nfail = 0;

   astBegin;
   reg = make_region( shape, closed );
   if( negated ) astNegate( reg );

   sprintf( label, "%s, Closed=%d, Negated=%d", shape_name( shape ), closed,
            negated );
   nfail += check_coarse( label, reg );

   astNegate( reg );
   sprintf( label, "%s, Closed=%d, Negated=%d, negated again",
            shape_name( shape ), closed, negated );
   nfail += check_coarse( label, reg );
   astEnd;

   if( !astOK ) {
      printf( "%s, Closed=%d, Negated=%d, MinOrder above MaxOrder: AST "
              "error\n", shape_name( shape ), closed, negated );
      astClearStatus;
      nfail++;
   }
   return nfail;
}

int main( void ) {
   int closed;
   int minorder;
   int negated;
   int nfail = 0;
   int shape;

   astWatch( &status );
   find_centres();
   if( status ) return 1;
   nfail += check_boundary();

   for( shape = 0; shape < NSHAPE; shape++ ) {
      for( closed = 1; closed >= 0; closed-- ) {
         for( negated = 0; negated <= 1; negated++ ) {
            for( minorder = 1; minorder >= 0; minorder-- ) {
               nfail += check( shape, closed, negated, minorder );
            }
            nfail += check_oversampled( shape, closed, negated );
         }
      }
   }

   if( nfail ) {
      printf( "Moc boundary tests failed (%d failures)\n", nfail );
      return 1;
   }
   printf( "All Moc boundary tests passed\n" );
   return 0;
}
