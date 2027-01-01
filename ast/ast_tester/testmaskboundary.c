/*
*  Name:
*     testmaskboundary

*  Purpose:
*     Verify that astMask<X> treats Region boundaries as the Closed
*     attribute requires.

*  Description:
*     The Closed attribute says whether points on the boundary of a Region
*     are inside it.  astMask<X> with "inside" non-zero should therefore
*     assign the mask value to exactly the grid points that the Region's
*     own Transform method (astTran2) reports as inside, and with "inside"
*     zero to exactly the remaining points, so that the two masks are
*     complements of each other.
*
*     Each Region below is defined in a 2-dimensional Frame that is used
*     directly as the grid coordinate system (no Mapping is supplied to
*     astMask), and is placed so that its boundary passes exactly through
*     several pixel centres.  Every combination of the Closed and Negated
*     attributes is tested, except for a PointList, on which Closed has no
*     effect (its GetClosed method returns the opposite of Negated), and a
*     CmpRegion whose components have different Closed values, since
*     setting Closed on a CmpRegion also sets it on both components.  For
*     those only the Negated attribute is varied.
*
*     At unit scale each Region is tested on a grid just larger than the
*     Region and on a much larger grid.  Each Region is also scaled up by a
*     factor of 10, so that its bounding box holds more than 1024 pixels.
*     astMask resamples only the bounding box, and astResample simplifies
*     the Region before using it when it resamples more than 1024 pixels,
*     so this exercises that path.  Finally the Box and the Circle are
*     scaled up by a factor of 180, so that their bounding boxes hold more
*     than 500000 pixels: astMask classifies the pixels in the bounding box
*     a chunk of at most 262144 at a time, so this masks each of them in
*     three chunks of about 240 rows, two of which end part way through
*     the Region.
*
*     At every scale the test checks that the inside and outside masks are
*     complements of each other, that the values astMask returns are the
*     numbers of pixels in each, and that astMask leaves the Closed and
*     Negated attributes of the supplied Region as it found them.  The
*     inside mask is also compared with the membership given by astTran2
*     on the original Region.  For a Polygon that comparison is confined to
*     the pixel centres within the bounding box of the Polygon, because the
*     Polygon Transform method counts the boundary crossings wrongly along
*     a line from the Polygon's interior reference point through a vertex
*     and can report points beyond the vertex as inside (see
*     docs/issues/2026-12-08-polygon-vertex-ray-crossing.md).  Which points
*     it misreports depends on rounding: with one compiler it is four pixel
*     centres beyond the vertex of the triangle at (55.5, 4.5), with others
*     it is the 20 pixel centres on a diagonal of the square beyond one of
*     its vertices at scale 10.  The vertices of both Polygons are at the
*     corners of their bounding boxes, so every such point is outside the
*     box, where astMask does not consult the Region at all.  The one
*     exception is the Ellipse at scale 10: simplifying it rounds its
*     parameters, so a pixel centre exactly on its boundary can lie on
*     either side of the boundary of the simplified Ellipse that astMask
*     uses, and its inside mask is not compared with astTran2 there.
*
*     The case reported in issue 125 is also tested: a Polygon in a
*     SkyFrame masked through the Mapping of a TAN projection with 0.1
*     arcsecond pixels.  The Polygon is a square whose edges lie 1.0E-4
*     pixels, about 4.8E-11 radians, outside the pixel centres at x and y
*     of 5 and 15.  A SkyFrame treats a point within 1.0E-10 radians of an
*     edge as on the edge, so those 40 pixel centres are inside the Polygon
*     only if it is closed, which the test confirms with astTran2 before
*     masking.  The grid is 20 by 20 pixels, small enough that astMask does
*     not simplify the Polygon, as in the report.  Here the inside mask is
*     compared with astTran2 applied to the pixel centres transformed on to
*     the sky.
*
*     This test has no Fortran original.
*/

#include <stdio.h>
#include "ast.h"

static int nfail = 0;

static void checkShapes( double s, int simplified, int ngrid,
                         const int lbnd[][ 2 ], const int ubnd[][ 2 ],
                         int *status );
static void checkChunks( double s, const int lbnd[ 2 ], const int ubnd[ 2 ],
                         int *status );
static void checkRegion( const char *name, double s, AstRegion *reg,
                         AstMapping *map, int setclosed, int usetran,
                         int ngrid, const int lbnd[][ 2 ],
                         const int ubnd[][ 2 ], int *status );
static void checkGrid( const char *label, AstRegion *reg, AstMapping *map,
                       int usetran, const int lbnd[ 2 ], const int ubnd[ 2 ],
                       int *status );
static void checkSky( int *status );

int main( void ) {

/* Grids for the Regions at unit scale: one just larger than the Regions,
   and one much larger. */
   const int lbnd1[ 2 ][ 2 ] = { { -1, -1 }, { -20, -20 } };
   const int ubnd1[ 2 ][ 2 ] = { { 7, 7 }, { 30, 30 } };

/* A grid for the Regions scaled up by a factor of 10, whose bounding boxes
   then hold more than 1024 pixels. */
   const int lbnd10[ 1 ][ 2 ] = { { -10, -10 } };
   const int ubnd10[ 1 ][ 2 ] = { { 70, 70 } };

/* A grid for the Box and Circle scaled up by a factor of 180, whose
   bounding boxes then hold more than 500000 pixels and are masked in
   several chunks. */
   const int lbnd180[ 2 ] = { -5, -5 };
   const int ubnd180[ 2 ] = { 905, 905 };

   int status_value = 0;
   int *status = &status_value;

   astWatch( status );
   astBegin;

   checkShapes( 1.0, 0, 2, lbnd1, ubnd1, status );
   checkShapes( 10.0, 1, 1, lbnd10, ubnd10, status );
   checkChunks( 180.0, lbnd180, ubnd180, status );
   checkSky( status );

   astEnd;

   if( *status == 0 && nfail == 0 ) {
      printf( "All mask boundary tests passed\n" );
   } else {
      printf( "Mask boundary tests failed (%d failures)\n", nfail );
   }
   return ( *status != 0 || nfail != 0 ) ? 1 : 0;
}

/*
*  Check the masks of each kind of Region, with every coordinate that
*  defines it multiplied by "s", on each of the "ngrid" grids given by
*  "lbnd" and "ubnd".  "simplified" should be non-zero if the bounding
*  boxes of the Regions hold more than 1024 pixels at this scale, so that
*  astMask uses simplified Regions; the inside mask of the Ellipse is then
*  not compared with astTran2 (see the Description).  The pixel centres
*  named below are those at unit scale.
*/
static void checkShapes( double s, int simplified, int ngrid,
                         const int lbnd[][ 2 ], const int ubnd[][ 2 ],
                         int *status ) {
   AstFrame *frm;
   AstRegion *box;
   AstRegion *circle;
   AstRegion *closed_box;
   AstRegion *open_circle;
   AstRegion *ellipse;
   AstRegion *interval;
   AstRegion *pointlist;
   AstRegion *square;
   AstRegion *triangle;

/* Corners of a box whose edges run through the pixel centres at x=1, x=5,
   y=1 and y=5. */
   const double c1[ 2 ] = { 1.0*s, 1.0*s };
   const double c2[ 2 ] = { 5.0*s, 5.0*s };

/* A circle of radius 2 centred on pixel (3,3), which passes through the
   pixel centres (1,3), (5,3), (3,1) and (3,5). */
   const double centre[ 2 ] = { 3.0*s, 3.0*s };
   const double radius[ 1 ] = { 2.0*s };

/* An ellipse centred on (3,3) with semi-axes of 2 along x and 1.5 along y,
   which passes through the pixel centres (1,3) and (5,3), and through 12
   pixel centres when scaled by 10. */
   const double axis1[ 2 ] = { 5.0*s, 3.0*s };
   const double axis2[ 2 ] = { 3.0*s, 4.5*s };

/* Polygon vertices, stored as [axis][vertex]: a square with the same edges
   as the box, and a triangle whose sloping edge (x+y=6) passes through the
   pixel centres (1,5), (2,4), (3,3), (4,2) and (5,1).  The vertices of
   both lie at the corners of their bounding boxes, so the points beyond a
   vertex on a line from the Polygon's interior reference point, along
   which the Polygon Transform method may count the boundary crossings
   wrongly, all lie outside the box (see the Description). */
   const double sq[ 2 ][ 4 ] = { { 1.0*s, 5.0*s, 5.0*s, 1.0*s },
                                 { 1.0*s, 1.0*s, 5.0*s, 5.0*s } };
   const double tri[ 2 ][ 3 ] = { { 0.75*s, 5.55*s, 0.75*s },
                                  { 0.45*s, 0.45*s, 5.25*s } };

/* Two points that coincide with the pixel centres (1,3) and (4,3). */
   const double pts[ 2 ][ 2 ] = { { 1.0*s, 4.0*s },
                                  { 3.0*s, 3.0*s } };

   if( *status != 0 ) return;

   astBegin;

   frm = astFrame( 2, "Domain=GRID" );

   box = (AstRegion *) astBox( frm, 1, c1, c2, NULL, " " );
   interval = (AstRegion *) astInterval( frm, c1, c2, NULL, " " );
   circle = (AstRegion *) astCircle( frm, 1, centre, radius, NULL, " " );
   ellipse = (AstRegion *) astEllipse( frm, 0, centre, axis1, axis2, NULL,
                                       " " );
   square = (AstRegion *) astPolygon( frm, 4, 4, (const double *) sq, NULL,
                                      " " );
   triangle = (AstRegion *) astPolygon( frm, 3, 3, (const double *) tri,
                                        NULL, " " );
   pointlist = (AstRegion *) astPointList( frm, 2, 2, 2,
                                           (const double *) pts, NULL, " " );

   checkRegion( "Box", s, box, NULL, 1, 1, ngrid, lbnd, ubnd, status );
   checkRegion( "Interval", s, interval, NULL, 1, 1, ngrid, lbnd, ubnd,
                status );
   checkRegion( "Circle", s, circle, NULL, 1, 1, ngrid, lbnd, ubnd, status );
   checkRegion( "Ellipse", s, ellipse, NULL, 1, !simplified, ngrid, lbnd,
                ubnd, status );
   checkRegion( "Polygon (square)", s, square, NULL, 1, 1, ngrid, lbnd, ubnd,
                status );
   checkRegion( "Polygon (triangle)", s, triangle, NULL, 1, 1, ngrid, lbnd,
                ubnd, status );

/* Closed has no effect on a PointList, so only Negated is varied. */
   checkRegion( "PointList", s, pointlist, NULL, 0, 1, ngrid, lbnd, ubnd,
                status );

/* A CmpRegion combining a closed Box with an open Circle. */
   closed_box = astCopy( box );
   astSet( closed_box, "Closed=1" );
   open_circle = astCopy( circle );
   astSet( open_circle, "Closed=0" );
   checkRegion( "CmpRegion (closed Box AND open Circle)", s,
                (AstRegion *) astCmpRegion( closed_box, open_circle, AST__AND,
                                            " " ), NULL, 0, 1, ngrid, lbnd,
                ubnd, status );
   checkRegion( "CmpRegion (closed Box OR open Circle)", s,
                (AstRegion *) astCmpRegion( closed_box, open_circle, AST__OR,
                                            " " ), NULL, 0, 1, ngrid, lbnd,
                ubnd, status );

   astEnd;
}

/*
*  Check the masks of the Box and the Circle, with every coordinate that
*  defines them multiplied by "s", on the single grid given by "lbnd" and
*  "ubnd".  At a large enough scale astMask classifies the pixels in the
*  bounding box of each Region in several chunks.
*/
static void checkChunks( double s, const int lbnd[ 2 ], const int ubnd[ 2 ],
                         int *status ) {
   AstFrame *frm;
   AstRegion *box;
   AstRegion *circle;
   const double c1[ 2 ] = { 1.0*s, 1.0*s };
   const double c2[ 2 ] = { 5.0*s, 5.0*s };
   const double centre[ 2 ] = { 3.0*s, 3.0*s };
   const double radius[ 1 ] = { 2.0*s };

   if( *status != 0 ) return;

   astBegin;

   frm = astFrame( 2, "Domain=GRID" );
   box = (AstRegion *) astBox( frm, 1, c1, c2, NULL, " " );
   circle = (AstRegion *) astCircle( frm, 1, centre, radius, NULL, " " );

   checkRegion( "Box", s, box, NULL, 1, 1, 1, (const int (*)[ 2 ]) lbnd,
                (const int (*)[ 2 ]) ubnd, status );
   checkRegion( "Circle", s, circle, NULL, 1, 1, 1, (const int (*)[ 2 ]) lbnd,
                (const int (*)[ 2 ]) ubnd, status );

   astEnd;
}

/*
*  Check the masks of a Polygon in a SkyFrame through the Mapping of a TAN
*  projection with 0.1 arcsecond pixels, on a 20 by 20 pixel grid.  The
*  Polygon is a square whose edges lie "eps" pixels outside the pixel
*  centres at x and y of 5 and 15, with "eps" small enough that those
*  centres are within the 1.0E-10 radian tolerance inside which a SkyFrame
*  treats a point as on an edge.
*/
static void checkSky( int *status ) {
   AstFitsChan *fc;
   AstFrame *sky;
   AstFrameSet *fs;
   AstMapping *sky2grid;
   AstRegion *copy;
   AstRegion *poly;
   const double eps = 1.0E-4;
   const int lbnd[ 1 ][ 2 ] = { { 1, 1 } };
   const int ubnd[ 1 ][ 2 ] = { { 20, 20 } };
   double gx[ 4 ];
   double gy[ 4 ];
   double px;
   double py;
   double sx[ 4 ];
   double sy[ 4 ];
   double tx;
   double ty;
   double v[ 2 ][ 4 ];
   int closed;
   int i;

   if( *status != 0 ) return;

   astBegin;

/* The TAN projection: the tangent point is at the centre of the grid. */
   fc = astFitsChan( NULL, NULL, " " );
   astPutFits( fc, "CTYPE1  = 'RA---TAN'", 0 );
   astPutFits( fc, "CTYPE2  = 'DEC--TAN'", 0 );
   astPutFits( fc, "CRPIX1  = 10.5", 0 );
   astPutFits( fc, "CRPIX2  = 10.5", 0 );
   astPutFits( fc, "CRVAL1  = 180.0", 0 );
   astPutFits( fc, "CRVAL2  = 30.0", 0 );
   astPutFits( fc, "CDELT1  = -2.7777777777778E-5", 0 );
   astPutFits( fc, "CDELT2  = 2.7777777777778E-5", 0 );
   astClear( fc, "Card" );
   fs = astRead( fc );
   sky = astGetFrame( fs, AST__CURRENT );
   sky2grid = astGetMapping( fs, AST__CURRENT, AST__BASE );

/* The vertices of the square, transformed from grid coordinates on to the
   sky. The interior of a Polygon in a SkyFrame is the smaller of the two
   areas its edges enclose, whatever the order of its vertices. */
   gx[ 0 ] = 5.0 - eps;
   gy[ 0 ] = 5.0 - eps;
   gx[ 1 ] = 15.0 + eps;
   gy[ 1 ] = 5.0 - eps;
   gx[ 2 ] = 15.0 + eps;
   gy[ 2 ] = 15.0 + eps;
   gx[ 3 ] = 5.0 - eps;
   gy[ 3 ] = 15.0 + eps;
   astTran2( sky2grid, 4, gx, gy, 0, sx, sy );
   for( i = 0; i < 4; i++ ) {
      v[ 0 ][ i ] = sx[ i ];
      v[ 1 ][ i ] = sy[ i ];
   }
   poly = (AstRegion *) astPolygon( sky, 4, 4, (const double *) v, NULL,
                                    " " );

/* Confirm that the pixel centre (5,10) is on an edge: inside the Polygon
   if it is closed, and outside if it is open. */
   px = 5.0;
   py = 10.0;
   astTran2( sky2grid, 1, &px, &py, 0, &sx[ 0 ], &sy[ 0 ] );
   for( closed = 0; closed < 2; closed++ ) {
      copy = astCopy( poly );
      astSet( copy, "Closed=%d", closed );
      astTran2( copy, 1, sx, sy, 1, &tx, &ty );
      if( astOK && ( tx != AST__BAD ) != closed ) {
         nfail++;
         printf( "Polygon in a SkyFrame, Closed=%d: pixel centre (5,10) is "
                 "%s the Polygon, so is not on its edge\n", closed,
                 ( tx != AST__BAD ) ? "inside" : "outside" );
      }
      copy = astAnnul( copy );
   }

   checkRegion( "Polygon in a SkyFrame through a TAN Mapping", 1.0, poly,
                sky2grid, 1, 1, 1, lbnd, ubnd, status );

   astEnd;
}

/*
*  Check the masks of a Region and its negation, with Closed set to zero and
*  to one if "setclosed" is non-zero, or left as supplied otherwise, on each
*  of the "ngrid" grids given by "lbnd" and "ubnd".  "map" is the Mapping
*  from the Frame of the Region to grid coordinates, or NULL if the Region
*  is defined in grid coordinates.
*/
static void checkRegion( const char *name, double s, AstRegion *reg,
                         AstMapping *map, int setclosed, int usetran,
                         int ngrid, const int lbnd[][ 2 ],
                         const int ubnd[][ 2 ], int *status ) {
   AstRegion *copy;
   char label[ 200 ];
   int closed;
   int igrid;
   int negated;
   int nclosed;

   if( *status != 0 ) return;

   nclosed = setclosed ? 2 : 1;
   for( closed = 0; closed < nclosed; closed++ ) {
      for( negated = 0; negated < 2; negated++ ) {
         copy = astCopy( reg );
         if( setclosed ) {
            astSet( copy, "Closed=%d", closed );
            snprintf( label, sizeof( label ),
                      "%s, scale %g, Closed=%d, Negated=%d", name, s, closed,
                      negated );
         } else {
            snprintf( label, sizeof( label ), "%s, scale %g, Negated=%d",
                      name, s, negated );
         }
         if( negated ) astNegate( copy );
         for( igrid = 0; igrid < ngrid; igrid++ ) {
            checkGrid( label, copy, map, usetran, lbnd[ igrid ],
                       ubnd[ igrid ], status );
         }
         copy = astAnnul( copy );
      }
   }
}

/*
*  Check that the inside and outside masks of a Region over the given grid
*  are complements of each other, and, if "usetran" is non-zero, that the
*  inside mask holds exactly the pixel centres that astTran2 reports as
*  inside the Region.  For a Polygon only the pixel centres within its
*  bounding box are compared with astTran2 (see the Description).  "map"
*  is the Mapping from the Frame of the Region to grid coordinates, or NULL
*  if the Region is defined in grid coordinates.
*/
static void checkGrid( const char *label, AstRegion *reg, AstMapping *map,
                       int usetran, const int lbnd[ 2 ], const int ubnd[ 2 ],
                       int *status ) {
   double *sx;
   double *sy;
   double *tx;
   double *ty;
   double *x;
   double *y;
   double px;
   double py;
   double rlbnd[ 2 ];
   double rubnd[ 2 ];
   double tol;
   AstFrame *frm;
   int *min;
   int *mout;
   int closed_before;
   int closed_set_before;
   int compare;
   int i;
   int inside;
   int ispoly;
   int ix;
   int iy;
   int j;
   int nboth;
   int ncompared;
   int negated_before;
   int nin;
   int nneither;
   int nout;
   int npix;
   int nset;
   int nsetout;
   int ntrue;
   int wrong;
   int wrongpix[ 5 ];

   if( *status != 0 ) return;

   npix = ( ubnd[ 0 ] - lbnd[ 0 ] + 1 )*( ubnd[ 1 ] - lbnd[ 1 ] + 1 );
   x = astMalloc( sizeof( double )*(size_t) npix );
   y = astMalloc( sizeof( double )*(size_t) npix );
   sx = astMalloc( sizeof( double )*(size_t) npix );
   sy = astMalloc( sizeof( double )*(size_t) npix );
   tx = astMalloc( sizeof( double )*(size_t) npix );
   ty = astMalloc( sizeof( double )*(size_t) npix );
   min = astMalloc( sizeof( int )*(size_t) npix );
   mout = astMalloc( sizeof( int )*(size_t) npix );
   frm = NULL;

   if( astOK ) {

/* The first grid axis varies fastest, as astMask expects. */
      i = 0;
      for( iy = lbnd[ 1 ]; iy <= ubnd[ 1 ]; iy++ ) {
         for( ix = lbnd[ 0 ]; ix <= ubnd[ 0 ]; ix++ ) {
            x[ i ] = (double) ix;
            y[ i ] = (double) iy;
            min[ i ] = 0;
            mout[ i ] = 0;
            i++;
         }
      }

/* The Region's Transform method defines membership: it leaves points inside
   the Region unchanged and sets points outside it to AST__BAD.  If the
   Region is not defined in grid coordinates, the pixel centres are first
   transformed into its Frame through the inverse of the Mapping. */
      if( usetran && map ) {
         astTran2( map, npix, x, y, 0, sx, sy );
         astTran2( reg, npix, sx, sy, 1, tx, ty );
      } else if( usetran ) {
         astTran2( reg, npix, x, y, 1, tx, ty );
      }

/* For a Polygon, compare only the pixel centres within its bounding box,
   where its Transform method is reliable (see the Description).  The
   bounds are those of the un-negated Region whatever its Negated
   attribute.  The tolerance admits a pixel centre on the edge of the box
   and excludes the next pixel centre beyond it, whether the box is in
   grid coordinates or in radians on the sky.  Distances along each axis
   are measured by the Region's Frame, so that a longitude near 180
   degrees compares correctly whichever side of it the Mapping places a
   value. */
      ispoly = astIsAPolygon( reg );
      rlbnd[ 0 ] = rlbnd[ 1 ] = rubnd[ 0 ] = rubnd[ 1 ] = 0.0;
      tol = 0.0;
      if( usetran && ispoly ) {
         astGetRegionBounds( reg, rlbnd, rubnd );
         frm = astGetRegionFrame( reg );
         tol = map ? 1.0E-9 : 1.0E-6;
      }

      closed_set_before = astTest( reg, "Closed" );
      closed_before = astGetI( reg, "Closed" );
      negated_before = astGetI( reg, "Negated" );

      nin = astMaskI( reg, map, 1, 2, lbnd, ubnd, min, 1 );
      nout = astMaskI( reg, map, 0, 2, lbnd, ubnd, mout, 1 );

      nset = 0;
      nsetout = 0;
      nboth = 0;
      nneither = 0;
      ncompared = 0;
      ntrue = 0;
      wrong = 0;
      for( i = 0; i < npix; i++ ) {
         if( min[ i ] ) nset++;
         if( mout[ i ] ) nsetout++;
         if( min[ i ] && mout[ i ] ) nboth++;
         if( !min[ i ] && !mout[ i ] ) nneither++;
         if( usetran ) {
            compare = 1;
            if( ispoly ) {
               px = map ? sx[ i ] : x[ i ];
               py = map ? sy[ i ] : y[ i ];
               if( astAxDistance( frm, 1, rlbnd[ 0 ], px ) < -tol ||
                   astAxDistance( frm, 1, px, rubnd[ 0 ] ) < -tol ||
                   astAxDistance( frm, 2, rlbnd[ 1 ], py ) < -tol ||
                   astAxDistance( frm, 2, py, rubnd[ 1 ] ) < -tol ) {
                  compare = 0;
               }
            }
            if( compare ) {
               ncompared++;
               inside = ( tx[ i ] != AST__BAD );
               if( inside ) ntrue++;
               if( ( min[ i ] != 0 ) != inside ) {
                  if( wrong < 5 ) wrongpix[ wrong ] = i;
                  wrong++;
               }
            }
         }
      }

      if( astOK ) {
         if( nboth || nneither ) {
            nfail++;
            printf( "%s, %d pixels: %d pixels in both masks, %d in "
                    "neither\n", label, npix, nboth, nneither );
         }
         if( wrong ) {
            nfail++;
            printf( "%s, %d pixels (%d compared): %d inside; inside mask "
                    "wrong at %d, the first at", label, npix, ncompared,
                    ntrue, wrong );
            for( j = 0; j < wrong && j < 5; j++ ) {
               printf( " (%g,%g)", x[ wrongpix[ j ] ], y[ wrongpix[ j ] ] );
            }
            printf( "\n" );
         }
         if( nin != nset || nout != nsetout ) {
            nfail++;
            printf( "%s, %d pixels: astMask returned %d and %d, expected %d "
                    "and %d\n", label, npix, nin, nout, nset, nsetout );
         }
         if( astTest( reg, "Closed" ) != closed_set_before ||
             astGetI( reg, "Closed" ) != closed_before ||
             astGetI( reg, "Negated" ) != negated_before ) {
            nfail++;
            printf( "%s: astMask changed the Closed or Negated attribute\n",
                    label );
         }
      }
   }

   if( frm ) frm = astAnnul( frm );
   x = astFree( x );
   y = astFree( y );
   sx = astFree( sx );
   sy = astFree( sy );
   tx = astFree( tx );
   ty = astFree( ty );
   min = astFree( min );
   mout = astFree( mout );
}
