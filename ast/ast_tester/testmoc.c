/*
 *  Test the Moc class.
 *  Converted from the Fortran test testmoc.f.
 *
 *  The Fortran version uses psx_calloc/psx_free and %val(cnf_pval()) for
 *  dynamic memory; this C version uses astMalloc/astFree directly.
 *
 *  The Fortran astGetCell uses 1-based cell indices; the C API uses
 *  0-based indices.
 */
#include "ast.h"
#include "ast_err.h"
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>

extern int astRegPins_( AstRegion *, AstPointSet *, AstRegion *, int **, int * );
extern AstPointSet *astPointSet_( AstDim, int, const char *, int *, ... );
extern double **astGetPoints_( AstPointSet *, int * );

static void stopit( const char *text, int *status ) {
   if( *status != 0 ) return;
   *status = 1;
   printf( "%s\n", text );
}

/* Convert MOC to binary data and back, check equality. */
static void datacheck( AstMoc *moc, const char *text, int *status ) {
   int nb, ln;
   void *data;
   AstMoc *moc2;

   if( *status != 0 ) return;

   nb = astGetI( moc, "MocType" );
   ln = astGetI( moc, "MocLength" );
   data = astMalloc( (size_t)nb * ln );
   astGetMocData( moc, nb * ln, data );
   moc2 = astMoc( " " );
   astAddMocData( moc2, AST__OR, 0, -1, ln, nb, data );
   data = astFree( data );

   if( astOverlap( moc, moc2 ) != 5 ) {
      char msg[200];
      snprintf( msg, sizeof(msg), "%s 1", text );
      stopit( msg, status );
   }
   if( !astEqual( moc, moc2 ) && *status == 0 ) {
      char msg[200];
      snprintf( msg, sizeof(msg), "%s 2", text );
      stopit( msg, status );
   }
   astAnnul( moc2 );
}

/* Create a 100x100 test image with circular cone. */
static void makeimage( int dims[2], float **pdata, AstFrameSet **iwcs,
                       int *status ) {
   int i, j, nx = 100, ny = 100;
   float *data;
   double xc, yc;
   AstFitsChan *fc;

   if( *status != 0 ) return;

   dims[0] = nx;
   dims[1] = ny;
   data = astMalloc( (size_t)nx * ny * sizeof(float) );
   *pdata = data;

   xc = ( 1.0 + nx ) / 2.0;
   yc = ( 1.0 + ny ) / 2.0;
   for( j = 0; j < ny; j++ )
      for( i = 0; i < nx; i++ )
         data[i + nx*j] = (float)sqrt( (i+1-xc)*(i+1-xc) + (j+1-yc)*(j+1-yc) );

   fc = astFitsChan( NULL, NULL, " " );
   astSetFitsF( fc, "CRVAL1", 35.0, " ", 1 );
   astSetFitsF( fc, "CRVAL2", 55.0, " ", 1 );
   astSetFitsF( fc, "CRPIX1", 50.5, " ", 1 );
   astSetFitsF( fc, "CRPIX2", 50.5, " ", 1 );
   astSetFitsF( fc, "CDELT1", -0.01, " ", 1 );
   astSetFitsF( fc, "CDELT2", 0.01, " ", 1 );
   astSetFitsS( fc, "CTYPE1", "RA---TAN", " ", 1 );
   astSetFitsS( fc, "CTYPE2", "DEC--TAN", " ", 1 );
   astSetFitsF( fc, "CRVAL3", -22.9, " ", 1 );
   astSetFitsF( fc, "CRPIX3", 1.0, " ", 1 );
   astSetFitsF( fc, "CDELT3", 1.27, " ", 1 );
   astSetFitsS( fc, "CTYPE3", "VRAD    ", " ", 1 );
   astSetFitsS( fc, "CUNIT3", "km/s    ", " ", 1 );
   astClear( fc, "Card" );
   *iwcs = (AstFrameSet *)astRead( fc );
   astAnnul( fc );
}

/* An empty Moc and a Moc of the whole sky have bounds: none for the empty
   one (upper bounds below lower), and the whole sky for the other. */
static void checkEmptyBounds( int *status ) {
   AstMoc *moc;
   double lbnd[ 2 ], ubnd[ 2 ];
   int npix;

   if( *status != 0 ) return;
   moc = astMoc( " " );
   astGetRegionBounds( moc, lbnd, ubnd );
   if( !( ubnd[ 0 ] < lbnd[ 0 ] && ubnd[ 1 ] < lbnd[ 1 ] ) ) {
      stopit( "checkEmptyBounds: empty Moc has a bounding box", status );
   }
   for( npix = 0; npix < 12; npix++ ) astAddCell( moc, AST__OR, 0, npix );
   astGetRegionBounds( moc, lbnd, ubnd );
   if( lbnd[ 1 ] != -AST__DPIBY2 || ubnd[ 1 ] != AST__DPIBY2 ||
       ubnd[ 0 ] - lbnd[ 0 ] != 2*AST__DPI ) {
      stopit( "checkEmptyBounds: whole-sky Moc does not bound the sky", status );
   }
   moc = astAnnul( moc );
}

/* The mask astRegPins returns flags each point at its own index, whatever
   order the points come in. */
static void checkPinsMask( int *status ) {
   AstMoc *moc;
   AstPointSet *pins;
   double **ptr, *mesh;
   int *mask = NULL, npnt, i;

   if( *status != 0 ) return;
   moc = astMoc( " " );
   astAddCell( moc, AST__OR, 2, 37 );
   astGetRegionMesh( moc, 1, 0, 2, &npnt, NULL );
   mesh = astMalloc( sizeof( double )*2*npnt );
   astGetRegionMesh( moc, 1, npnt, 2, &npnt, mesh );

/* The mesh in reverse order, then one point far from the boundary. */
   pins = astPointSet_( npnt + 1, 2, " ", status );
   ptr = astGetPoints_( pins, status );
   for( i = 0; i < npnt; i++ ) {
      ptr[ 0 ][ i ] = mesh[ npnt - 1 - i ];
      ptr[ 1 ][ i ] = mesh[ 2*npnt - 1 - i ];
   }
   ptr[ 0 ][ npnt ] = 3.0;
   ptr[ 1 ][ npnt ] = -1.4;
   (void) astRegPins_( astMakePointer( moc ), pins, NULL, &mask, status );
   if( mask && ( mask[ npnt ] || !mask[ 0 ] ) ) {
      stopit( "checkPinsMask: mask flags the wrong points", status );
   }
   mask = astFree( mask );
   mesh = astFree( mesh );
   moc = astAnnul( moc );
}

/* Corners that the boundary mesh merges are sorted by Dec then RA, and
   two with the same RA and nearly the same Dec are ordered by Dec, so the
   corner kept, and so the mesh, does not depend on the platform's qsort.
   For these cells the kept corner is the one with the lower Dec. */
static void checkMeshTieBreak( int *status ) {
   AstMoc *moc;
   double *mesh;
   int npnt, i, found = 0;

   if( *status != 0 ) return;
   moc = astMoc( " " );
   astAddCell( moc, AST__OR, 2, 37 );
   astAddCell( moc, AST__OR, 1, 3 );
   astAddCell( moc, AST__OR, 2, 100 );
   astAddCell( moc, AST__XOR, 1, 25 );
   astAddCell( moc, AST__XOR, 2, 101 );
   astAddCell( moc, AST__AND, 2, 13 );
   astAddCell( moc, AST__OR, 0, 7 );
   astAddCell( moc, AST__AND, 2, 30 );
   astGetRegionMesh( moc, 1, 0, 2, &npnt, NULL );
   mesh = astMalloc( sizeof( double )*2*npnt );
   astGetRegionMesh( moc, 1, npnt, 2, &npnt, mesh );
   for( i = 0; i < npnt; i++ ) {
      if( fabs( mesh[ npnt + i ] - 0.5235949266007811 ) < 1.0E-14 ) found = 1;
      if( fabs( mesh[ npnt + i ] - 0.5236026246043699 ) < 1.0E-14 ) {
         stopit( "checkMeshTieBreak: mesh kept the higher of two tied corners",
                 status );
      }
   }
   if( !found ) stopit( "checkMeshTieBreak: expected mesh corner missing", status );
   mesh = astFree( mesh );
   moc = astAnnul( moc );
}

/* An empty Moc, which has no MaxOrder, contains no position, and its
   negation every position. */
static void checkEmptyTransform( int *status ) {
   AstMoc *moc;
   double x[ 2 ] = { 1.0, 4.0 }, y[ 2 ] = { 0.5, -0.5 }, xo[ 2 ], yo[ 2 ];

   if( *status != 0 ) return;
   moc = astMoc( " " );
   astTran2( moc, 2, x, y, 1, xo, yo );
   if( xo[ 0 ] != AST__BAD || yo[ 1 ] != AST__BAD ) {
      stopit( "checkEmptyTransform: empty Moc contains a position", status );
   }
   astNegate( moc );
   astTran2( moc, 2, x, y, 1, xo, yo );
   if( xo[ 0 ] != x[ 0 ] || yo[ 1 ] != y[ 1 ] ) {
      stopit( "checkEmptyTransform: negated empty Moc excludes a position",
              status );
   }
   moc = astAnnul( moc );
}

/* Check that a Moc holds the cells given by a string MOC. */
static void checkCells( AstMoc *moc, const char *expected, const char *text,
                        int *status ) {
   AstMoc *want;
   int json;

   if( *status != 0 ) return;
   want = astMoc( "MaxOrder=%d", astGetI( moc, "MaxOrder" ) );
   astAddMocString( want, AST__OR, 0, -1, strlen( expected ), expected,
                    &json );
   if( !astOK ) {
      astClearStatus;
      stopit( text, status );
   } else if( !astEqual( moc, want ) ) {
      stopit( text, status );
   }
   want = astAnnul( want );
}

/* Make the Moc of a Region at a given MaxOrder. A negative minorder
   leaves MinOrder unset; MinOrder equal to MaxOrder tests every cell of
   the bounding box at its centre and is the oracle the other searches
   are compared with. */
static AstMoc *mocOfRegion( AstRegion *region, int maxorder, int minorder,
                            int *status ) {
   AstMoc *moc;
   if( *status != 0 ) return NULL;
   if( minorder < 0 ) {
      moc = astMoc( "MaxOrder=%d", maxorder );
   } else {
      moc = astMoc( "MaxOrder=%d,MinOrder=%d", maxorder, minorder );
   }
   astAddRegion( moc, AST__OR, region );
   return moc;
}

/* Two Mocs must hold the same cells. */
static void checkSameCells( AstMoc *a, AstMoc *b, const char *text,
                            int *status ) {
   AstMoc *diff;
   if( *status != 0 ) return;
   if( astOK && astGetI( a, "MocLength" ) == 0 ) {
      printf( "%s: the first Moc is empty, so the comparison proves "
              "nothing\n", text );
      stopit( text, status );
      return;
   }
   diff = astCopy( a );
   astAddRegion( diff, AST__XOR, b );
   if( astOK && astGetI( diff, "MocLength" ) != 0 ) {
      printf( "%s: the Mocs differ in %d normalised cells\n", text,
              astGetI( diff, "MocLength" ) );
      stopit( text, status );
   }
   diff = astAnnul( diff );
}

/* A Moc of the whole sky contains every position. These are on the
   meridians that divide the polar facets of the HEALPix grid and at the
   poles, where the cell that holds a position is easily taken to be one
   that is off the sky. */
static void checkEdgePositions( int *status ) {
   static const int orders[ 4 ] = { 0, 3, 13, 27 };
   static const double lon[ 6 ] = { 90.0, 225.0, 0.0, 180.0, 270.0, 0.0 };
   static const double lat[ 6 ] = { 60.0, 90.0, -75.0, 89.9999999, -60.0,
                                    -90.0 };
   const double d2r = AST__DPI/180.0;
   AstMoc *moc;
   double x[ 6 ], y[ 6 ], xout[ 6 ], yout[ 6 ];
   int i, io, json;

   for( io = 0; io < 4 && *status == 0; io++ ) {
      moc = astMoc( "MaxOrder=%d", orders[ io ] );
      astAddMocString( moc, AST__OR, 0, -1, 6, "0/0-11", &json );
      for( i = 0; i < 6; i++ ) {
         x[ i ] = lon[ i ]*d2r;
         y[ i ] = lat[ i ]*d2r;
      }
      astTran2( moc, 6, x, y, 1, xout, yout );
      for( i = 0; i < 6 && astOK; i++ ) {
         if( xout[ i ] == AST__BAD || yout[ i ] == AST__BAD ) {
            printf( "Order %d: (%g,%g) is outside a Moc of the whole sky\n",
                    orders[ io ], lon[ i ], lat[ i ] );
            stopit( "checkEdgePositions: position not in the Moc", status );
         }
      }
      if( !astOK ) {
         astClearStatus;
         stopit( "checkEdgePositions: error testing positions", status );
      }
      moc = astAnnul( moc );
   }
}

/* A Region that covers more than half the sky is the area outside its
   boundary in every projection that could be used to look for its cells.
   The expected cells of this Circle, of radius 150 degrees about the south
   pole, are those with centres south of Dec +60, as given by the CDS
   HEALPix library. */
static void checkLargeRegion( int *status ) {
   AstMoc *moc;
   AstCircle *circle;
   const double d2r = AST__DPI/180.0;
   double centre[ 2 ], radius;

   if( *status != 0 ) return;
   centre[ 0 ] = 0.0;
   centre[ 1 ] = -90.0*d2r;
   radius = 150.0*d2r;
   circle = astCircle( astSkyFrame( "System=ICRS" ), 1, centre, &radius,
                       NULL, " " );
   moc = astMoc( "MaxOrder=2,MinOrder=2" );
   astAddRegion( moc, AST__OR, circle );
   if( !astOK ) {
      astClearStatus;
      stopit( "checkLargeRegion: error making the Moc", status );
   }
   checkCells( moc, "0/4-11 1/0-2 4-6 8-10 12-14 2/12 28 44 60",
               "checkLargeRegion: wrong cells", status );
   moc = astAnnul( moc );
   circle = astAnnul( circle );
}

/* The cells of a Region that is the area outside its boundary are found by
   searching for the cells of its complement and negating them, so the
   search covers only the box round the boundary, however large the Region
   is and however fine the grid at MinOrder. This Circle of radius 170
   degrees has the same cells as the complement of the Circle of radius 10
   degrees about the opposite point, except where a cell centre is so close
   to the shared boundary that rounding puts it on different sides in the
   two calculations. Before the search of the complement, this Moc needed
   the whole grid at order 11, which is a hundred million cells. */
static void checkLargeRegionHighOrder( int *status ) {
   AstMoc *moc, *moc2;
   AstCircle *circle;
   const double d2r = AST__DPI/180.0;
   double centre[ 2 ], radius, cell, area;
   int json;

   if( *status != 0 ) return;

   centre[ 0 ] = 20.0*d2r;
   centre[ 1 ] = 30.0*d2r;
   radius = 170.0*d2r;
   circle = astCircle( astSkyFrame( "System=ICRS" ), 1, centre, &radius,
                       NULL, " " );
   moc = astMoc( "MaxOrder=16" );
   astAddRegion( moc, AST__OR, circle );
   circle = astAnnul( circle );

   centre[ 0 ] = 200.0*d2r;
   centre[ 1 ] = -30.0*d2r;
   radius = 10.0*d2r;
   circle = astCircle( astSkyFrame( "System=ICRS" ), 1, centre, &radius,
                       NULL, " " );
   moc2 = astMoc( "MaxOrder=16" );
   astAddMocString( moc2, AST__OR, 0, -1, 6, "0/0-11", &json );
   astAddRegion( moc2, AST__XOR, circle );
   circle = astAnnul( circle );

/* The area of the symmetric difference of the two Mocs, in cells at order
   16, must be no more than a handful of the cells along the boundary. */
   astAddRegion( moc, AST__XOR, moc2 );
   cell = 4.0*AST__DPI*AST__DR2D*AST__DR2D*3600.0*3600.0/
          ( 12.0*pow( 4.0, 16.0 ) );
   area = astGetD( moc, "MocArea" )/cell;
   if( !astOK ) {
      astClearStatus;
      stopit( "checkLargeRegionHighOrder: error making the Mocs", status );
   } else if( area > 100.0 ) {
      printf( "checkLargeRegionHighOrder: the Mocs differ by %g cells\n",
              area );
      stopit( "checkLargeRegionHighOrder: wrong cells", status );
   }
   moc = astAnnul( moc );
   moc2 = astAnnul( moc2 );
}

/* When MinOrder has not been set, astAddRegion starts at a lower order
   than the default if the bounding box of the Region would hold too many
   cells at the default order, and the cells of the initial grid are
   tested in chunks whatever its size. The search finds exactly the cells
   whose centres are inside the Region whatever the starting order, so
   this Circle of radius 80 degrees must give identical cells at MaxOrder
   10 from the default initial grid, from a grid at MinOrder 5 and from a
   grid at order 9 that holds about a million cells and so is tested in
   many chunks. The MinOrder attribute must report its default whatever
   order the search started at. */
static void checkLargeRegionMinOrder( int *status ) {
   AstMoc *moc, *moc2, *moc3, *diff;
   AstCircle *circle;
   const double d2r = AST__DPI/180.0;
   double centre[ 2 ], radius, cell;

   if( *status != 0 ) return;

   centre[ 0 ] = 20.0*d2r;
   centre[ 1 ] = 30.0*d2r;
   radius = 80.0*d2r;
   circle = astCircle( astSkyFrame( "System=ICRS" ), 1, centre, &radius,
                       NULL, " " );

   moc = astMoc( "MaxOrder=10" );
   astAddRegion( moc, AST__OR, circle );
   if( astOK && astGetI( moc, "MinOrder" ) != 5 ) {
      stopit( "checkLargeRegionMinOrder: the default MinOrder was changed",
              status );
   }
   if( astOK && astTest( moc, "MinOrder" ) ) {
      stopit( "checkLargeRegionMinOrder: MinOrder was set", status );
   }

   moc2 = astMoc( "MaxOrder=10,MinOrder=5" );
   astAddRegion( moc2, AST__OR, circle );

   moc3 = astMoc( "MaxOrder=10,MinOrder=9" );
   astAddRegion( moc3, AST__OR, circle );

/* The area of a cell at order 10, in square arc-seconds. */
   cell = 4.0*AST__DPI*AST__DR2D*AST__DR2D*3600.0*3600.0/
          ( 12.0*pow( 4.0, 10.0 ) );

   diff = astCopy( moc );
   astAddRegion( diff, AST__XOR, moc2 );
   if( astOK && astGetI( diff, "MocLength" ) != 0 ) {
      printf( "checkLargeRegionMinOrder: %g cells differ\n",
              astGetD( diff, "MocArea" )/cell );
      stopit( "checkLargeRegionMinOrder: the default initial grid gives "
              "different cells from a grid at order 5", status );
   }
   diff = astAnnul( diff );

   diff = astCopy( moc );
   astAddRegion( diff, AST__XOR, moc3 );
   if( astOK && astGetI( diff, "MocLength" ) != 0 ) {
      printf( "checkLargeRegionMinOrder: %g cells differ\n",
              astGetD( diff, "MocArea" )/cell );
      stopit( "checkLargeRegionMinOrder: a grid at order 9 gives different "
              "cells from the default initial grid", status );
   }
   diff = astAnnul( diff );

   if( !astOK ) {
      astClearStatus;
      stopit( "checkLargeRegionMinOrder: error making the Mocs", status );
   } else if( astGetI( moc, "MocLength" ) < 1000 ) {
      stopit( "checkLargeRegionMinOrder: the Moc is too small to be a test",
              status );
   }

   moc = astAnnul( moc );
   moc2 = astAnnul( moc2 );
   moc3 = astAnnul( moc3 );
   circle = astAnnul( circle );
}

/* A Moc can have a MaxOrder of zero, which leaves no lower order at which
   to start looking for the cells of a Region or pixel mask. Each of the
   twelve cells is then in the Moc if its centre is in the Region or on a
   selected pixel. The centre of cell zero is at RA 45 degrees, Dec
   arcsin(2/3). */
static void checkOrderZero( int *status ) {
   AstFitsChan *fc;
   AstFrameSet *iwcs;
   AstMoc *moc;
   AstCircle *circle;
   AstDim dims[ 2 ] = { 20, 20 };
   const double d2r = AST__DPI/180.0;
   double centre[ 2 ], radius;
   float data[ 400 ];
   int i;

   if( *status != 0 ) return;

/* A Circle that holds only the centre of cell zero. */
   centre[ 0 ] = 45.0*d2r;
   centre[ 1 ] = asin( 2.0/3.0 );
   radius = 30.0*d2r;
   circle = astCircle( astSkyFrame( "System=ICRS" ), 1, centre, &radius,
                       NULL, " " );
   moc = astMoc( "MaxOrder=0" );
   astAddRegion( moc, AST__OR, circle );
   checkCells( moc, "0/0", "checkOrderZero: wrong cells for a small Circle",
               status );
   moc = astAnnul( moc );
   circle = astAnnul( circle );

/* A Circle about the north pole that holds the centres of the four cells
   around that pole and the four on the equator. */
   centre[ 0 ] = 0.0;
   centre[ 1 ] = 90.0*d2r;
   radius = 100.0*d2r;
   circle = astCircle( astSkyFrame( "System=ICRS" ), 1, centre, &radius,
                       NULL, " " );
   moc = astMoc( "MaxOrder=0" );
   astAddRegion( moc, AST__OR, circle );
   checkCells( moc, "0/0-7", "checkOrderZero: wrong cells for a large Circle",
               status );
   moc = astAnnul( moc );
   circle = astAnnul( circle );

/* An image two degrees across, centred on the centre of cell zero, with
   every pixel selected. */
   fc = astFitsChan( NULL, NULL, " " );
   astSetFitsF( fc, "CRVAL1", 45.0, " ", 1 );
   astSetFitsF( fc, "CRVAL2", asin( 2.0/3.0 )/d2r, " ", 1 );
   astSetFitsF( fc, "CRPIX1", 10.5, " ", 1 );
   astSetFitsF( fc, "CRPIX2", 10.5, " ", 1 );
   astSetFitsF( fc, "CDELT1", -0.1, " ", 1 );
   astSetFitsF( fc, "CDELT2", 0.1, " ", 1 );
   astSetFitsS( fc, "CTYPE1", "RA---TAN", " ", 1 );
   astSetFitsS( fc, "CTYPE2", "DEC--TAN", " ", 1 );
   astClear( fc, "Card" );
   iwcs = (AstFrameSet *) astRead( fc );
   for( i = 0; i < 400; i++ ) data[ i ] = 1.0f;
   moc = astMoc( "MaxOrder=0" );
   astAddPixelMask8F( moc, AST__OR, iwcs, 0.0f, AST__GT, 0, 0.0f, data,
                      dims );
   checkCells( moc, "0/0", "checkOrderZero: wrong cells for a pixel mask",
               status );
   moc = astAnnul( moc );
   iwcs = astAnnul( iwcs );
   fc = astAnnul( fc );

   if( !astOK ) {
      astClearStatus;
      stopit( "checkOrderZero: error making a Moc of order zero", status );
   }
}

/* A range in a string MOC is read as a range, however many cells it
   holds: this one is the whole sky at the largest order. */
static void checkLargeRange( int *status ) {
   const char *text = "27/0-216172782113783807";
   AstMoc *moc;
   int json;

   if( *status != 0 ) return;
   moc = astMoc( " " );
   astAddMocString( moc, AST__OR, 0, -1, strlen( text ), text, &json );
   if( !astOK ) {
      astClearStatus;
      stopit( "checkLargeRange: could not read a large range", status );
   }
   checkCells( moc, "0/0-11 27/", "checkLargeRange: wrong cells", status );
   moc = astAnnul( moc );
}

/* A negated Region added to a Moc whose MinOrder exceeds its MaxOrder
   covers no more than the whole sky. */
static void checkOversampleNegate( int *status ) {
   AstMoc *over;
   AstCircle *circle;
   double centre[ 2 ] = { 1.2, 0.3 }, radius = 0.2, sky;

   if( *status != 0 ) return;
   circle = astCircle( astSkyFrame( "System=ICRS" ), 1, centre, &radius,
                       NULL, " " );
   astNegate( circle );
   over = astMoc( "MaxOrder=5,MinOrder=6" );
   astAddRegion( over, AST__OR, circle );
   sky = 4.0*AST__DPI*pow( 180.0*60.0/AST__DPI, 2 );
   if( astGetD( over, "MocArea" ) > sky ) {
      stopit( "checkOversampleNegate: Moc covers more than the sky", status );
   }
   over = astAnnul( over );
   circle = astAnnul( circle );
}

/* With MinOrder equal to MaxOrder every cell of the bounding box is tested
   at its centre. A Circle of radius two arc-minutes about the centre of a
   cell at order 8 (cells are about 13.7 arc-minutes across) contains that
   centre and no corner of any cell, so the Moc is exactly that one cell.
   The nine-point test one order below used to find no corner inside and
   drop the cell without testing its centre. The cell is a diamond in the
   equatorial zone, symmetric in RA and in sin(Dec), so the midpoint of its
   bounding box is within an arc-second of its centre. */
static void checkBruteForceCentre( int *status ) {
   AstMoc *one, *moc;
   AstCircle *circle;
   AstSkyFrame *sf;
   const int64_t npix = 340025;
   double centre[ 2 ], radius, lbnd[ 2 ], ubnd[ 2 ];

   if( *status != 0 ) return;
   one = astMoc( "MaxOrder=8" );
   astAddCell( one, AST__OR, 8, npix );
   astGetRegionBounds( one, lbnd, ubnd );
   centre[ 0 ] = 0.5*( lbnd[ 0 ] + ubnd[ 0 ] );
   centre[ 1 ] = 0.5*( lbnd[ 1 ] + ubnd[ 1 ] );

   sf = astSkyFrame( "System=ICRS" );
   radius = 2.0*AST__DPI/( 180.0*60.0 );
   circle = astCircle( sf, 1, centre, &radius, NULL, " " );
   moc = mocOfRegion( (AstRegion *) circle, 8, 8, status );

   if( astOK && astGetI( moc, "MocLength" ) != 1 ) {
      printf( "checkBruteForceCentre: MocLength %d\n",
              astGetI( moc, "MocLength" ) );
      stopit( "checkBruteForceCentre: the Moc is not the one cell whose "
              "centre is in the Circle", status );
   }
   if( astOK && !astTestCell( moc, 8, npix, 0 ) ) {
      stopit( "checkBruteForceCentre: the cell whose centre is in the "
              "Circle is missing", status );
   }
   if( !astOK ) {
      astClearStatus;
      stopit( "checkBruteForceCentre: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   circle = astAnnul( circle );
   sf = astAnnul( sf );
   one = astAnnul( one );
}

/* The default search used to miss any Region smaller than the nine test
   points of a cell at the starting order: a Circle of radius 0.3 degrees
   at MaxOrder 8 starts at order 3, where the test points are 3.7 degrees
   apart, and gave an empty Moc. */
static void checkSmallCircleDefault( int *status ) {
   AstMoc *moc, *oracle;
   AstCircle *circle;
   AstSkyFrame *sf;
   const double d2r = AST__DPI/180.0;
   double centre[ 2 ] = { 30.0*d2r, 20.0*d2r }, radius = 0.3*d2r;

   if( *status != 0 ) return;
   sf = astSkyFrame( "System=ICRS" );
   circle = astCircle( sf, 1, centre, &radius, NULL, " " );
   moc = mocOfRegion( (AstRegion *) circle, 8, -1, status );
   oracle = mocOfRegion( (AstRegion *) circle, 8, 8, status );
   if( astOK && astGetI( moc, "MocLength" ) == 0 ) {
      stopit( "checkSmallCircleDefault: the default search gives an empty "
              "Moc", status );
   }
   checkSameCells( moc, oracle, "checkSmallCircleDefault: the default "
                   "search differs from the oracle", status );
   if( !astOK ) {
      astClearStatus;
      stopit( "checkSmallCircleDefault: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   oracle = astAnnul( oracle );
   circle = astAnnul( circle );
   sf = astAnnul( sf );
}

/* A hole and an island of radius 0.1 degrees, far smaller than the 1.8
   degree cells of the default starting grid at MaxOrder 10, used to be
   filled in and missed. Positions are tested through the Moc as a Region:
   a position outside it transforms to AST__BAD. */
static void checkHoleAndIsland( int *status ) {
   AstMoc *moc, *oracle;
   AstCircle *big, *hole, *island;
   AstCmpRegion *cut, *shape;
   AstSkyFrame *sf;
   const double d2r = AST__DPI/180.0;
   double c1[ 2 ] = { 100.0*d2r, -20.0*d2r };
   double c2[ 2 ] = { 107.0*d2r, -20.0*d2r };
   double rbig = 5.0*d2r, rsmall = 0.1*d2r;
   double x[ 2 ], y[ 2 ], xout[ 2 ], yout[ 2 ];

   if( *status != 0 ) return;
   sf = astSkyFrame( "System=ICRS" );
   big = astCircle( sf, 1, c1, &rbig, NULL, " " );
   hole = astCircle( sf, 1, c1, &rsmall, NULL, " " );
   astNegate( hole );
   island = astCircle( sf, 1, c2, &rsmall, NULL, " " );
   cut = astCmpRegion( big, hole, AST__AND, " " );
   shape = astCmpRegion( cut, island, AST__OR, " " );

   moc = mocOfRegion( (AstRegion *) shape, 10, -1, status );
   oracle = mocOfRegion( (AstRegion *) shape, 10, 10, status );
   checkSameCells( moc, oracle, "checkHoleAndIsland: the default search "
                   "differs from the oracle", status );

   x[ 0 ] = c1[ 0 ]; y[ 0 ] = c1[ 1 ];
   x[ 1 ] = c2[ 0 ]; y[ 1 ] = c2[ 1 ];
   astTran2( moc, 2, x, y, 1, xout, yout );
   if( astOK && xout[ 0 ] != AST__BAD ) {
      stopit( "checkHoleAndIsland: the hole is filled in", status );
   }
   if( astOK && xout[ 1 ] == AST__BAD ) {
      stopit( "checkHoleAndIsland: the island is missing", status );
   }
   if( !astOK ) {
      astClearStatus;
      stopit( "checkHoleAndIsland: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   oracle = astAnnul( oracle );
   shape = astAnnul( shape );
   cut = astAnnul( cut );
   island = astAnnul( island );
   hole = astAnnul( hole );
   big = astAnnul( big );
   sf = astAnnul( sf );
}

/* A Polygon 2 degrees long and 0.04 degrees wide, thinner than a cell at
   MaxOrder 10, is found cell by cell from its centres. The vertices run
   anti-clockwise as seen from inside the sphere, so the inside is the
   strip; the first assertion guards that orientation. */
static void checkThinPolygon( int *status ) {
   AstMoc *moc, *oracle;
   AstPolygon *spike;
   AstSkyFrame *sf;
   const double d2r = AST__DPI/180.0;
   double points[ 8 ] = { 202.0*d2r, 200.0*d2r, 200.0*d2r, 202.0*d2r,
                          9.98*d2r, 9.98*d2r, 10.02*d2r, 10.02*d2r };
   double x = 201.0*d2r, y = 10.0*d2r, xout, yout;

   if( *status != 0 ) return;
   sf = astSkyFrame( "System=ICRS" );
   spike = astPolygon( sf, 4, 4, points, NULL, " " );
   astTran2( spike, 1, &x, &y, 1, &xout, &yout );
   if( astOK && xout == AST__BAD ) {
      stopit( "checkThinPolygon: the Polygon's inside is not the strip",
              status );
   }
   moc = mocOfRegion( (AstRegion *) spike, 10, -1, status );
   oracle = mocOfRegion( (AstRegion *) spike, 10, 10, status );
   if( astOK && astGetI( oracle, "MocLength" ) == 0 ) {
      stopit( "checkThinPolygon: the oracle finds no cell", status );
   }
   checkSameCells( moc, oracle, "checkThinPolygon: the default search "
                   "differs from the oracle", status );
   if( !astOK ) {
      astClearStatus;
      stopit( "checkThinPolygon: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   oracle = astAnnul( oracle );
   spike = astAnnul( spike );
   sf = astAnnul( sf );
}

/* A Circle centred on RA 0, Dec 0: its boundary mesh may touch a facet
   seam of the projection chosen for the search. */
static void checkCircleOnSeam( int *status ) {
   AstMoc *moc, *oracle;
   AstCircle *circle;
   AstSkyFrame *sf;
   const double d2r = AST__DPI/180.0;
   double centre[ 2 ] = { 0.0, 0.0 }, radius = 10.0*d2r;

   if( *status != 0 ) return;
   sf = astSkyFrame( "System=ICRS" );
   circle = astCircle( sf, 1, centre, &radius, NULL, " " );
   moc = mocOfRegion( (AstRegion *) circle, 9, -1, status );
   oracle = mocOfRegion( (AstRegion *) circle, 9, 9, status );
   checkSameCells( moc, oracle, "checkCircleOnSeam: the default search "
                   "differs from the oracle", status );
   if( !astOK ) {
      astClearStatus;
      stopit( "checkCircleOnSeam: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   oracle = astAnnul( oracle );
   circle = astAnnul( circle );
   sf = astAnnul( sf );
}

/* A negated Circle gives the cells of its complement, and keeps its
   Negated attribute. */
static void checkNegatedDefault( int *status ) {
   AstMoc *moc, *oracle;
   AstCircle *circle;
   AstSkyFrame *sf;
   const double d2r = AST__DPI/180.0;
   double centre[ 2 ] = { 250.0*d2r, -40.0*d2r }, radius = 10.0*d2r;

   if( *status != 0 ) return;
   sf = astSkyFrame( "System=ICRS" );
   circle = astCircle( sf, 1, centre, &radius, NULL, " " );
   astNegate( circle );
   moc = mocOfRegion( (AstRegion *) circle, 8, -1, status );
   oracle = mocOfRegion( (AstRegion *) circle, 8, 8, status );
   checkSameCells( moc, oracle, "checkNegatedDefault: the default search "
                   "differs from the oracle", status );
   if( astOK && !astGetI( circle, "Negated" ) ) {
      stopit( "checkNegatedDefault: the Region's Negated attribute was "
              "cleared", status );
   }
   if( !astOK ) {
      astClearStatus;
      stopit( "checkNegatedDefault: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   oracle = astAnnul( oracle );
   circle = astAnnul( circle );
   sf = astAnnul( sf );
}

/* The search sets MeshSize on its own copy of the Region, never on the
   caller's. */
static void checkCallerMeshSize( int *status ) {
   AstMoc *moc, *oracle;
   AstCircle *circle;
   AstSkyFrame *sf;
   const double d2r = AST__DPI/180.0;
   double centre[ 2 ] = { 300.0*d2r, 60.0*d2r }, radius = 4.0*d2r;

   if( *status != 0 ) return;
   sf = astSkyFrame( "System=ICRS" );
   circle = astCircle( sf, 1, centre, &radius, NULL, "MeshSize=20" );
   moc = mocOfRegion( (AstRegion *) circle, 9, -1, status );
   oracle = mocOfRegion( (AstRegion *) circle, 9, 9, status );
   checkSameCells( moc, oracle, "checkCallerMeshSize: the default search "
                   "differs from the oracle", status );
   if( astOK && astGetI( circle, "MeshSize" ) != 20 ) {
      stopit( "checkCallerMeshSize: the caller's MeshSize was changed",
              status );
   }
   if( !astOK ) {
      astClearStatus;
      stopit( "checkCallerMeshSize: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   oracle = astAnnul( oracle );
   circle = astAnnul( circle );
   sf = astAnnul( sf );
}

/* At MaxOrder 2 the default MinOrder is 0, so the search starts from the
   twelve base cells. */
static void checkLowOrderDefault( int *status ) {
   AstMoc *moc, *oracle;
   AstCircle *circle;
   AstSkyFrame *sf;
   const double d2r = AST__DPI/180.0;
   double centre[ 2 ] = { 80.0*d2r, 10.0*d2r }, radius = 40.0*d2r;

   if( *status != 0 ) return;
   sf = astSkyFrame( "System=ICRS" );
   circle = astCircle( sf, 1, centre, &radius, NULL, " " );
   moc = mocOfRegion( (AstRegion *) circle, 2, -1, status );
   oracle = mocOfRegion( (AstRegion *) circle, 2, 2, status );
   checkSameCells( moc, oracle, "checkLowOrderDefault: the default search "
                   "differs from the oracle", status );
   if( !astOK ) {
      astClearStatus;
      stopit( "checkLowOrderDefault: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   oracle = astAnnul( oracle );
   circle = astAnnul( circle );
   sf = astAnnul( sf );
}

/* A NullRegion has no usable boundary mesh, so the search falls back to
   the nine-point classification and still gives an empty Moc without
   error. */
static void checkNullRegionMoc( int *status ) {
   AstMoc *moc;
   AstNullRegion *null;
   AstSkyFrame *sf;

   if( *status != 0 ) return;
   sf = astSkyFrame( "System=ICRS" );
   null = astNullRegion( sf, NULL, " " );
   moc = mocOfRegion( (AstRegion *) null, 6, -1, status );
   if( astOK && astGetI( moc, "MocLength" ) != 0 ) {
      stopit( "checkNullRegionMoc: a NullRegion gives a non-empty Moc",
              status );
   }
   if( !astOK ) {
      astClearStatus;
      stopit( "checkNullRegionMoc: error adding a NullRegion", status );
   }
   moc = astAnnul( moc );
   null = astAnnul( null );
   sf = astAnnul( sf );
}

/* The STC-S document of figure 1 of the ADASS 2010 paper on the Moc
   class, as in the corpus (adass2010-figure1.stcs): a union of Circles,
   an intersection with a hole and a notch, and a Box. At MaxOrder 12 the
   default search used to miss 51 of its 37009 cells. */
static const char *stcs_figure[] = {
   "Union ICRS GEOCENTER ( Circle 180 10 20  Circle 190 10 20",
   "Intersection ( Circle 120 -10 20  Difference ( Circle 130 -10 20",
   "Circle 125 -10 2 )  Not (Circle 118 -8 3) )  Box 165 -30 30 60 )",
   NULL };
static int stcs_line = 0;
static const char *stcsSource( void ) {
   return stcs_figure[ stcs_line ] ? stcs_figure[ stcs_line++ ] : NULL;
}

static AstRegion *readStcsFigure( int *status ) {
   AstStcsChan *ch;
   AstObject *obj;
   if( *status != 0 ) return NULL;
   stcs_line = 0;
   ch = astStcsChan( stcsSource, NULL,
                     "StcsArea=1,StcsCoords=0,StcsProps=0" );
   obj = astRead( ch );
   ch = astAnnul( ch );
   if( astOK && ( !obj || !astIsARegion( obj ) ) ) {
      stopit( "readStcsFigure: the STC-S document did not read as a Region",
              status );
   }
   return (AstRegion *) obj;
}

static void checkStcsFigure( int *status ) {
   AstMoc *moc, *oracle;
   AstRegion *figure;

   if( *status != 0 ) return;
   figure = readStcsFigure( status );
   moc = mocOfRegion( figure, 10, -1, status );
   oracle = mocOfRegion( figure, 10, 10, status );
   if( astOK && astGetI( oracle, "MocLength" ) < 1000 ) {
      stopit( "checkStcsFigure: the Moc is too small to be a test", status );
   }
   checkSameCells( moc, oracle, "checkStcsFigure: the default search "
                   "differs from the oracle at MaxOrder 10", status );
   if( !astOK ) {
      astClearStatus;
      stopit( "checkStcsFigure: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   oracle = astAnnul( oracle );

/* At MaxOrder 12 the default search must give the cell count that the
   oracle (MinOrder equal to MaxOrder) gave on 2026-12-05, 37009. The oracle
   takes minutes at this order, so the count is pinned instead. The old
   search found 36958. */
   moc = mocOfRegion( figure, 12, -1, status );
   if( astOK && astGetI( moc, "MocLength" ) != 37009 ) {
      printf( "checkStcsFigure: MocLength at MaxOrder 12 is %d, not 37009\n",
              astGetI( moc, "MocLength" ) );
      stopit( "checkStcsFigure: the default search at MaxOrder 12 does not "
              "give the pinned cell count", status );
   }
   if( !astOK ) {
      astClearStatus;
      stopit( "checkStcsFigure: error making the MaxOrder 12 Moc", status );
   }
   moc = astAnnul( moc );
   figure = astAnnul( figure );
}

/* A Box of 3 by 2 degrees clipped by a Circle of radius 60 degrees keeps
   only a 2 degree arc of the Circle's 312 degree boundary. The Circle must
   still be sampled at one point per cell along that arc, which needs its
   mesh size to follow its own length, not the length of the kept boundary. */
static void checkCompoundKeepsSmallPiece( int *status ) {
   AstMoc *moc, *oracle;
   AstBox *box;
   AstCircle *circle;
   AstCmpRegion *piece;
   AstSkyFrame *sf;
   const double d2r = AST__DPI/180.0;
   double c1[ 2 ] = { 180.0*d2r, 0.0 }, radius = 60.0*d2r;
   double c2[ 2 ] = { 239.5*d2r, 0.0 }, corner[ 2 ] = { 241.0*d2r, 1.0*d2r };

   if( *status != 0 ) return;
   sf = astSkyFrame( "System=ICRS" );
   circle = astCircle( sf, 1, c1, &radius, NULL, " " );
   box = astBox( sf, 0, c2, corner, NULL, " " );
   piece = astCmpRegion( circle, box, AST__AND, " " );
   moc = mocOfRegion( (AstRegion *) piece, 10, -1, status );
   oracle = mocOfRegion( (AstRegion *) piece, 10, 10, status );
   checkSameCells( moc, oracle, "checkCompoundKeepsSmallPiece: the default "
                   "search differs from the oracle", status );
   if( !astOK ) {
      astClearStatus;
      stopit( "checkCompoundKeepsSmallPiece: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   oracle = astAnnul( oracle );
   piece = astAnnul( piece );
   box = astAnnul( box );
   circle = astAnnul( circle );
   sf = astAnnul( sf );
}

/* A Moc used as a component of a CmpRegion has a mesh of its boundary cell
   corners at its own order, eight cells apart at MaxOrder 10 for a Moc of
   order 7, whatever MeshSize says. */
static void checkCompoundWithMoc( int *status ) {
   AstMoc *moc, *oracle, *part;
   AstCircle *c7, *c10;
   AstCmpRegion *shape;
   AstSkyFrame *sf;
   const double d2r = AST__DPI/180.0;
   double c1[ 2 ] = { 50.0*d2r, 40.0*d2r }, r1 = 3.0*d2r;
   double c2[ 2 ] = { 54.0*d2r, 40.0*d2r }, r2 = 2.0*d2r;

   if( *status != 0 ) return;
   sf = astSkyFrame( "System=ICRS" );
   c7 = astCircle( sf, 1, c1, &r1, NULL, " " );
   part = mocOfRegion( (AstRegion *) c7, 7, 7, status );
   c10 = astCircle( sf, 1, c2, &r2, NULL, " " );
   shape = astCmpRegion( part, c10, AST__OR, " " );
   moc = mocOfRegion( (AstRegion *) shape, 10, -1, status );
   oracle = mocOfRegion( (AstRegion *) shape, 10, 10, status );
   checkSameCells( moc, oracle, "checkCompoundWithMoc: the default search "
                   "differs from the oracle", status );
   if( !astOK ) {
      astClearStatus;
      stopit( "checkCompoundWithMoc: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   oracle = astAnnul( oracle );
   shape = astAnnul( shape );
   c10 = astAnnul( c10 );
   part = astAnnul( part );
   c7 = astAnnul( c7 );
   sf = astAnnul( sf );
}

/* The same clipped Circle wrapped in an Stc and joined to a small Circle
   nearby: the 60 degree Circle must still be found and sampled densely
   when it sits inside an Stc inside a CmpRegion. (astAddRegion replaces
   an Stc at any depth by the Region it encapsulates when it picks the
   sky axes, so this pins that behaviour rather than a branch of the walk
   down the Region tree.) */
static void checkStcCompound( int *status ) {
   AstMoc *moc, *oracle;
   AstBox *box;
   AstCircle *circle, *small;
   AstCmpRegion *piece, *shape;
   AstSkyFrame *sf;
   AstStcResourceProfile *stc;
   const double d2r = AST__DPI/180.0;
   double c1[ 2 ] = { 180.0*d2r, 0.0 }, radius = 60.0*d2r;
   double c2[ 2 ] = { 239.5*d2r, 0.0 }, corner[ 2 ] = { 241.0*d2r, 1.0*d2r };
   double c3[ 2 ] = { 240.0*d2r, 3.0*d2r }, r3 = 0.5*d2r;

   if( *status != 0 ) return;
   sf = astSkyFrame( "System=ICRS" );
   circle = astCircle( sf, 1, c1, &radius, NULL, " " );
   box = astBox( sf, 0, c2, corner, NULL, " " );
   piece = astCmpRegion( circle, box, AST__AND, " " );
   stc = astStcResourceProfile( piece, 0, NULL, " " );
   small = astCircle( sf, 1, c3, &r3, NULL, " " );
   shape = astCmpRegion( stc, small, AST__OR, " " );
   moc = mocOfRegion( (AstRegion *) shape, 10, -1, status );
   oracle = mocOfRegion( (AstRegion *) shape, 10, 10, status );
   checkSameCells( moc, oracle, "checkStcCompound: the default search "
                   "differs from the oracle", status );
   if( !astOK ) {
      astClearStatus;
      stopit( "checkStcCompound: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   oracle = astAnnul( oracle );
   shape = astAnnul( shape );
   small = astAnnul( small );
   stc = astAnnul( stc );
   piece = astAnnul( piece );
   box = astAnnul( box );
   circle = astAnnul( circle );
   sf = astAnnul( sf );
}

/* A CmpRegion built in FK5 and mapped into Galactic coordinates, then
   joined to a Galactic Circle. The mapped CmpRegion carries its own Mapping
   inside the outer CmpRegion, and the leaves below it must be measured
   through that Mapping, or the search falls back to the nine-point test
   and fills in the 0.1 degree hole. (A CmpRegion whose components are in
   different Frames maps one of them in the same way.) */
static void checkMappedNestedCompound( int *status ) {
   AstMoc *moc, *oracle;
   AstCircle *disc, *hole, *other;
   AstCmpRegion *piece, *shape;
   AstFrameSet *fs;
   AstRegion *mapped;
   AstSkyFrame *fk5, *gal;
   const double d2r = AST__DPI/180.0;
   double c1[ 2 ] = { 100.0*d2r, -20.0*d2r }, r1 = 5.0*d2r, r2 = 0.1*d2r;
   double gc[ 2 ], c3[ 2 ], r3 = 2.0*d2r;

   if( *status != 0 ) return;
   fk5 = astSkyFrame( "System=FK5" );
   gal = astSkyFrame( "System=Galactic" );
   disc = astCircle( fk5, 1, c1, &r1, NULL, " " );
   hole = astCircle( fk5, 1, c1, &r2, NULL, " " );
   astNegate( hole );
   piece = astCmpRegion( disc, hole, AST__AND, " " );
   fs = astConvert( fk5, gal, " " );
   mapped = astMapRegion( piece, fs, gal );
   astTran2( fs, 1, c1, c1 + 1, 1, gc, gc + 1 );
   c3[ 0 ] = gc[ 0 ] + 3.0*d2r;
   c3[ 1 ] = gc[ 1 ];
   other = astCircle( gal, 1, c3, &r3, NULL, " " );
   shape = astCmpRegion( mapped, other, AST__OR, " " );
   moc = mocOfRegion( (AstRegion *) shape, 10, -1, status );
   oracle = mocOfRegion( (AstRegion *) shape, 10, 10, status );
   checkSameCells( moc, oracle, "checkMappedNestedCompound: the default "
                   "search differs from the oracle", status );
   if( !astOK ) {
      astClearStatus;
      stopit( "checkMappedNestedCompound: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   oracle = astAnnul( oracle );
   shape = astAnnul( shape );
   other = astAnnul( other );
   mapped = astAnnul( mapped );
   fs = astAnnul( fs );
   piece = astAnnul( piece );
   hole = astAnnul( hole );
   disc = astAnnul( disc );
   gal = astAnnul( gal );
   fk5 = astAnnul( fk5 );
}

/* A coarse MeshSize set by the caller must not shrink the bounding box of
   the search: a 60 degree Circle whose mesh has only five points is a
   pentagon to astGetRegionBounds, and a box that misses part of the Region
   makes the search take the complement of the Region beyond the box. Both
   the default search and the exhaustive search must give the cells that
   the same Circle gives with the default MeshSize. */
static void checkCoarseMeshSizeBox( int *status ) {
   AstMoc *moc, *oracle, *plain;
   AstCircle *circle, *coarse;
   AstSkyFrame *sf;
   const double d2r = AST__DPI/180.0;
   double centre[ 2 ] = { 100.0*d2r, -20.0*d2r }, radius = 60.0*d2r;

   if( *status != 0 ) return;
   sf = astSkyFrame( "System=ICRS" );
   circle = astCircle( sf, 1, centre, &radius, NULL, " " );
   coarse = astCircle( sf, 1, centre, &radius, NULL, "MeshSize=5" );
   plain = mocOfRegion( (AstRegion *) circle, 8, -1, status );
   moc = mocOfRegion( (AstRegion *) coarse, 8, -1, status );
   oracle = mocOfRegion( (AstRegion *) coarse, 8, 8, status );
   checkSameCells( moc, plain, "checkCoarseMeshSizeBox: the default search "
                   "with MeshSize 5 differs from the default MeshSize", status );
   checkSameCells( oracle, plain, "checkCoarseMeshSizeBox: the exhaustive "
                   "search with MeshSize 5 differs from the default MeshSize",
                   status );
   if( astOK && astGetI( coarse, "MeshSize" ) != 5 ) {
      stopit( "checkCoarseMeshSizeBox: the caller's MeshSize was changed",
              status );
   }
   if( !astOK ) {
      astClearStatus;
      stopit( "checkCoarseMeshSizeBox: error making the Mocs", status );
   }
   moc = astAnnul( moc );
   oracle = astAnnul( oracle );
   plain = astAnnul( plain );
   coarse = astAnnul( coarse );
   circle = astAnnul( circle );
   sf = astAnnul( sf );
}

/* Malformed MOC text is reported: a string MOC with no order, at the end
   of the text or before more of it; one whose final range ends before it
   starts; an order that is too large only once narrowed to an int; an
   NPIX value beyond the cells at its order, in either serialisation; and
   a value too large for an int64_t, which would wrap to a valid one. */
static void checkMocStringErrors( int *status ) {
   const char *bad[] = { "5", "5 6", "3/10-5", "4294967301/1", "0/12",
                         "{\"0\":[12]}", "3/18446744073709551621" };
   AstMoc *moc;
   int i, json;

   for( i = 0; i < 7 && *status == 0; i++ ) {
      moc = astMoc( " " );
      astAddMocString( moc, AST__OR, 0, -1, strlen( bad[ i ] ), bad[ i ],
                       &json );
      if( astStatus == AST__INMOC ) {
         astClearStatus;
      } else {
         stopit( "checkMocStringErrors: no AST__INMOC error", status );
      }
      moc = astAnnul( moc );
   }
}

/* A SkyFrame whose System is Unknown has no conversion to ICRS, so neither
   a Region nor a pixel mask in such a Frame can be added to a Moc. Both
   methods report AST__NOCNV and leave the Moc as it was. */
static void checkUnknownSystemError( int *status ) {
   AstFrame *grid;
   AstFrameSet *wcs;
   AstMapping *zoom;
   AstMoc *before;
   AstMoc *moc;
   AstRegion *circle;
   AstSkyFrame *sf;
   double centre[ 2 ] = { 0.2, 0.3 };
   double point[ 2 ] = { 0.2, 0.32 };
   float data[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
   int dims[ 2 ] = { 2, 2 };

   if( *status != 0 ) return;
   sf = astSkyFrame( "System=Unknown" );
   circle = (AstRegion *) astCircle( sf, 0, centre, point, NULL, " " );
   moc = astMoc( "MaxOrder=8" );
   astAddCell( moc, AST__OR, 2, 7 );
   before = astCopy( moc );

   astAddRegion( moc, AST__OR, circle );
   if( astStatus == AST__NOCNV ) {
      astClearStatus;
   } else {
      stopit( "checkUnknownSystemError: astAddRegion did not report "
              "AST__NOCNV", status );
   }
   if( astOK && !astEqual( moc, before ) ) {
      stopit( "checkUnknownSystemError: astAddRegion changed the Moc",
              status );
   }

   grid = astFrame( 2, "Domain=GRID" );
   wcs = astFrameSet( grid, " " );
   zoom = (AstMapping *) astZoomMap( 2, 0.001, " " );
   astAddFrame( wcs, AST__BASE, zoom, sf );
   astAddPixelMaskF( moc, AST__OR, wcs, 0.0f, AST__GT, 0, 0.0f, data, dims );
   if( astStatus == AST__NOCNV ) {
      astClearStatus;
   } else {
      stopit( "checkUnknownSystemError: astAddPixelMaskF did not report "
              "AST__NOCNV", status );
   }
   if( astOK && !astEqual( moc, before ) ) {
      stopit( "checkUnknownSystemError: astAddPixelMaskF changed the Moc",
              status );
   }

   zoom = astAnnul( zoom );
   wcs = astAnnul( wcs );
   grid = astAnnul( grid );
   circle = astAnnul( circle );
   sf = astAnnul( sf );
   before = astAnnul( before );
   moc = astAnnul( moc );
}

/* An invalid operation code given to astAddPixelMask is reported, and the
   Moc is left as it was, even when combining with AST__AND. */
static void checkInvalidOperLeavesMoc( int *status ) {
   AstFrameSet *iwcs;
   AstMoc *before;
   AstMoc *moc;
   float *data;
   int dims[ 2 ];

   if( *status != 0 ) return;
   makeimage( dims, &data, &iwcs, status );
   moc = astMoc( "MaxOrder=8" );
   astAddCell( moc, AST__OR, 2, 7 );
   before = astCopy( moc );

   astAddPixelMaskF( moc, AST__AND, iwcs, 10.0f, 99, 0, 0.0f, data, dims );
   if( astStatus == AST__OPRIN ) {
      astClearStatus;
   } else {
      stopit( "checkInvalidOperLeavesMoc: astAddPixelMaskF did not report "
              "AST__OPRIN", status );
   }
   if( astOK && !astEqual( moc, before ) ) {
      stopit( "checkInvalidOperLeavesMoc: astAddPixelMaskF changed the Moc",
              status );
   }

   data = astFree( data );
   iwcs = astAnnul( iwcs );
   before = astAnnul( before );
   moc = astAnnul( moc );
}

/* MOC text that cannot be read leaves the Moc as it was. */
static void checkParseErrorLeavesMoc( int *status ) {
   const char *text = "{\"1\":[3]";
   AstMoc *moc, *before;
   int json;

   if( *status != 0 ) return;
   moc = astMoc( "MaxOrder=3" );
   astAddCell( moc, AST__OR, 2, 7 );
   before = astCopy( moc );
   astAddMocString( moc, AST__OR, 0, -1, strlen( text ), text, &json );
   if( astStatus == AST__INMOC ) {
      astClearStatus;
   } else {
      stopit( "checkParseErrorLeavesMoc: no AST__INMOC error", status );
   }
   if( astOK && !astEqual( moc, before ) ) {
      stopit( "checkParseErrorLeavesMoc: the Moc changed", status );
   }
   moc = astAnnul( moc );
   before = astAnnul( before );
}

/* An empty Moc with no MaxOrder is written as an empty JSON object, which
   can be read back. */
static void checkEmptyJson( int *status ) {
   AstMoc *moc;
   char buf[ 10 ];
   size_t size;
   int json;

   if( *status != 0 ) return;
   moc = astMoc( " " );
   astGetMocString( moc, 1, sizeof( buf ), buf, &size );
   if( size != 2 || strncmp( buf, "{}", 2 ) ) {
      stopit( "checkEmptyJson: empty Moc not written as {}", status );
   }
   moc = astAnnul( moc );
   moc = astMoc( "MaxOrder=3" );
   astAddMocString( moc, AST__OR, 0, -1, 2, "{}", &json );
   if( astOK && ( !json || astGetI( moc, "MocLength" ) != 0 ) ) {
      stopit( "checkEmptyJson: {} not read as an empty JSON MOC", status );
   }
   moc = astAnnul( moc );
}

/* NUNIQ values below 4 encode no cell, and are reported before any value
   is used, so the Moc is left as it was. */
static void checkBadNuniq( int *status ) {
   AstMoc *moc;
   int64_t kdata[ 2 ] = { 20, 0 };
   int idata[ 2 ] = { 20, -5 };

   if( *status != 0 ) return;
   moc = astMoc( "MaxOrder=5" );
   astAddMocData( moc, AST__OR, 0, -1, 2, 8, kdata );
   if( astStatus == AST__INMOC ) {
      astClearStatus;
   } else {
      stopit( "checkBadNuniq: no AST__INMOC error for 8 byte data", status );
   }
   astAddMocData( moc, AST__OR, 0, -1, 2, 4, idata );
   if( astStatus == AST__INMOC ) {
      astClearStatus;
   } else {
      stopit( "checkBadNuniq: no AST__INMOC error for 4 byte data", status );
   }
   if( astOK && astGetI( moc, "MocLength" ) != 0 ) {
      stopit( "checkBadNuniq: invalid data changed the Moc", status );
   }
   moc = astAnnul( moc );
}

int main( void ) {
   int status_value = 0;
   int *status = &status_value;
   AstMoc *moc, *moc2, *moc3;
   AstFitsChan *fc;
   AstSkyFrame *sf;
   AstRegion *reg1, *reg2;
   double centre[2], point[2], lbnd[2], ubnd[2], d;
   int ival, npoint, i, nb, ln, order;
   int64_t npix;
   size_t size;
   char *cval, buf[100];
   int json;
   int dims[2];
   float *ipdata;
   AstFrameSet *iwcs;
   void *mocdata;

   /* Expected mesh sizes and resolutions. */
   const int szmesh1 = 868, szmesh2 = 294;
   const double mxres1 = 824.5167, mxres2 = 12.883;
   double mesh1[868 * 2], mesh2[294 * 2];

   astWatch( status );
   astBegin;

   moc = astMoc( "maxorder=18,minorder=11" );
   if( !astIsAMoc( moc ) ) stopit( "Error 1", status );
   if( !astIsARegion( moc ) ) stopit( "Error 2", status );
   if( strcmp( astGetC( moc, "System" ), "ICRS" ) )
      stopit( "Error 3", status );

   sf = astSkyFrame( "system=icrs" );

   centre[0] = 1.0; centre[1] = 1.0;
   point[0] = 0.0002;
   reg1 = (AstRegion *)astCircle( sf, 1, centre, point, NULL, " " );
   astAddRegion( moc, AST__OR, reg1 );

   if( fabs( astGetD( moc, "MocArea" ) - 1.485 ) > 1.0e-3 )
      stopit( "Error 3b", status );

   datacheck( moc, "Error 3A", status );

   /* Larger circle */
   moc = astMoc( "maxorder=8,minorder=4" );
   centre[0] = 3.1415927; centre[1] = 0.75;
   point[0] = 0.5;
   reg1 = (AstRegion *)astCircle( sf, 1, centre, point, NULL, " " );
   astAddRegion( moc, AST__OR, reg1 );

   if( fabs( astGetD( moc, "MaxRes" ) - mxres1 ) > 1.0e-4 )
      stopit( "Error 4", status );

   astGetRegionBounds( moc, lbnd, ubnd );
   if( fabs( lbnd[0] - 2.4235144 ) > 1.0e-6 ||
       fabs( ubnd[0] - 3.8596708 ) > 1.0e-6 ||
       fabs( lbnd[1] - 0.2499916 ) > 1.0e-6 ||
       fabs( ubnd[1] - 1.2504847 ) > 1.0e-6 )
      stopit( "Error 5", status );

   astGetRegionMesh( moc, 1, 0, 2, &npoint, NULL );
   if( npoint != szmesh1 ) stopit( "Error 6", status );

   astGetRegionMesh( moc, 1, szmesh1, 2, &npoint, mesh1 );
   for( i = 0; i < szmesh1 && *status == 0; i++ ) {
      point[0] = mesh1[i];
      point[1] = mesh1[i + szmesh1];
      d = astDistance( sf, centre, point );
      if( fabs( d - 0.5 ) > 0.7 * AST__DD2R * mxres1 / 3600.0 )
         stopit( "Error 7", status );
   }

   nb = astGetI( moc, "MocType" );
   if( nb != 4 ) stopit( "Error 8", status );

   ln = astGetI( moc, "MocLength" );
   if( ln != 832 ) stopit( "Error 9", status );

   fc = astGetMocHeader( moc );
   astGetFitsI( fc, "NAXIS1", &ival );
   if( ival != 4 ) stopit( "Error 10", status );
   astGetFitsI( fc, "NAXIS2", &ival );
   if( ival != ln ) stopit( "Error 11", status );
   astGetFitsS( fc, "TFORM1", &cval );
   if( strcmp( cval, "1J" ) ) stopit( "Error 12", status );
   astGetFitsI( fc, "MOCORDER", &ival );
   if( ival != 8 ) stopit( "Error 13", status );

   datacheck( moc, "Error 13A", status );

   moc2 = astCopy( moc );
   if( !astEqual( moc, moc2 ) ) stopit( "Error 14", status );

   if( astOverlap( moc, reg1 ) != 5 ) stopit( "Error 15", status );

   centre[0] = 3.1415927; centre[1] = 0.5;
   point[0] = 0.5;
   reg1 = (AstRegion *)astCircle( sf, 1, centre, point, NULL, " " );
   if( astOverlap( moc, reg1 ) != 4 ) stopit( "Error 16", status );

   centre[0] = 3.1415927; centre[1] = -0.5;
   point[0] = 0.5;
   reg1 = (AstRegion *)astCircle( sf, 1, centre, point, NULL, " " );
   if( astOverlap( moc, reg1 ) != 1 ) stopit( "Error 17", status );

   centre[0] = 3.1415927; centre[1] = 0.75;
   point[0] = 0.3;
   reg1 = (AstRegion *)astCircle( sf, 1, centre, point, NULL, " " );
   if( astOverlap( moc, reg1 ) != 3 ) stopit( "Error 18", status );
   if( astOverlap( reg1, moc ) != 2 ) stopit( "Error 19", status );

   /* Annular region via AND with negated circle. */
   moc = astMoc( "maxorder=8,minorder=4" );
   centre[0] = 0.0; centre[1] = 1.57;
   point[0] = 0.3;
   reg1 = (AstRegion *)astCircle( sf, 1, centre, point, NULL, " " );
   astAddRegion( moc, AST__OR, reg1 );

   centre[0] = 0.0; centre[1] = 1.57;
   point[0] = 0.2;
   reg2 = (AstRegion *)astCircle( sf, 1, centre, point, NULL, " " );
   astNegate( reg2 );
   astAddRegion( moc, AST__AND, reg2 );

   if( fabs( astGetD( moc, "MocArea" ) - 1.826e6 ) > 0.001e6 )
      stopit( "Error 20", status );

   /* AddMocData: equivalent to AND with negated region. */
   moc2 = astMoc( "maxorder=8,minorder=4" );
   astAddRegion( moc2, AST__OR, reg1 );

   moc3 = astMoc( "maxorder=8,minorder=4" );
   astAddRegion( moc3, AST__OR, reg2 );

   nb = astGetI( moc3, "MocType" );
   ln = astGetI( moc3, "MocLength" );
   mocdata = astMalloc( (size_t)nb * ln );
   astGetMocData( moc3, nb * ln, mocdata );
   astAddMocData( moc2, AST__AND, 0, -1, ln, nb, mocdata );
   mocdata = astFree( mocdata );

   if( astOverlap( moc, moc2 ) != 5 ) stopit( "Error 21", status );
   if( !astEqual( moc, moc2 ) ) stopit( "Error 22", status );

   /* Image pixel mask test. */
   makeimage( dims, &ipdata, &iwcs, status );
   moc = astMoc( " " );
   astAddPixelMaskF( moc, AST__OR, iwcs, 10.0f, AST__LT, 0, 0.0f,
                     ipdata, dims );
   ipdata = astFree( ipdata );

   if( strcmp( astGetC( moc, "System" ), "ICRS" ) )
      stopit( "Error 23A", status );

   if( fabs( astGetD( moc, "MaxRes" ) - mxres2 ) > 1.0e-3 )
      stopit( "Error 23", status );

   astGetRegionMesh( moc, 1, 0, 2, &npoint, NULL );
   if( npoint != szmesh2 ) stopit( "Error 24", status );

   astGetRegionMesh( moc, 1, szmesh2, 2, &npoint, mesh2 );
   centre[0] = 35.0 * AST__DD2R;
   centre[1] = 55.0 * AST__DD2R;
   for( i = 0; i < szmesh2 && *status == 0; i++ ) {
      point[0] = mesh2[i];
      point[1] = mesh2[i + szmesh2];
      d = astDistance( sf, centre, point );
      if( fabs( d - 1.745e-3 ) > AST__DD2R * 0.01 )
         stopit( "Error 25", status );
   }

   /* MOC from region, copy, compare. */
   centre[0] = 0.0; centre[1] = 1.57;
   point[0] = 0.3;
   reg1 = (AstRegion *)astCircle( sf, 1, centre, point, NULL, " " );
   moc = astMoc( "maxorder=8,minorder=4" );
   astAddRegion( moc, AST__OR, reg1 );

   moc2 = astMoc( " " );
   astAddRegion( moc2, AST__OR, moc );
   if( !astEqual( moc, moc2 ) ) stopit( "Error 26", status );
   if( astOverlap( moc, moc2 ) != 5 ) stopit( "Error 27", status );

   /* AND with different orders. */
   centre[0] = 0.0; centre[1] = 1.57;
   point[0] = 0.2;
   reg2 = (AstRegion *)astCircle( sf, 1, centre, point, NULL, " " );
   astNegate( reg2 );
   moc2 = astMoc( "maxorder=9,minorder=4" );
   astAddRegion( moc2, AST__OR, reg2 );
   astAddRegion( moc, AST__AND, moc2 );
   if( fabs( astGetD( moc, "MocArea" ) - 1.843466e6 ) > 1.0 )
      stopit( "Error 28", status );

   moc2 = astMoc( "maxorder=7,minorder=4" );
   astAddRegion( moc2, AST__OR, reg2 );
   astAddRegion( moc, AST__AND, moc2 );
   if( fabs( astGetD( moc, "MocArea" ) - 1.803054e6 ) > 1.0 )
      stopit( "Error 29", status );

   /* GetCell / TestCell / AddCell round-trip. */
   moc3 = astMoc( " " );
   astSetI( moc3, "MaxOrder", astGetI( moc, "MaxOrder" ) );
   for( i = 0; i < astGetI( moc, "MocLength" ); i++ ) {
      astGetCell( moc, i, &order, &npix );
      if( !astTestCell( moc, order, npix, 0 ) && *status == 0 )
         stopit( "Error 29B", status );
      astAddCell( moc3, AST__OR, order, npix );
   }
   if( !astEqual( moc, moc3 ) ) stopit( "Error 30", status );
   if( astOverlap( moc, moc3 ) != 5 ) stopit( "Error 31", status );

   if( astTestCell( moc, 8, (int64_t)123456, 0 ) )
      stopit( "Error 32", status );

   /* String MOC round-trip. The cells of a string MOC are separated by
      spaces when written, as the MOC recommendation requires, and may be
      separated by spaces or commas when read. */
   {  const char *mocstr1 = "1/1-2 4 2/12-14 21 23 25 8/";
      const char *mocstr2 = " 1/1,2,4   2/12-14, 21,23,25 8/ ";
      moc = astMoc( " " );
      astAddMocString( moc, AST__OR, 0, -1, strlen(mocstr1), mocstr1, &json );
      astGetMocString( moc, 0, 0, NULL, &size );
      if( size != 27 ) stopit( "Error 33", status );
      astGetMocString( moc, 0, sizeof(buf), buf, &size );
      if( size != 27 ) stopit( "Error 34", status );
      if( strncmp( buf, mocstr1, size ) ) stopit( "Error 35", status );

      moc2 = astMoc( " " );
      astAddMocString( moc2, AST__OR, 0, -1, strlen(mocstr2), mocstr2, &json );
      if( !astEqual( moc, moc2 ) ) stopit( "Error 36", status );
      if( astGetI( moc, "MaxOrder" ) != 8 ) stopit( "Error 37", status );
   }

   /* JSON MOC round-trip. */
   {  const char *mocjson1 = "{\"1\":[1,2,4], \"2\":[12,13,14,21,23,25],\"8\":[]}";
      const char *mocjson2 = "{\"1\":[1,2,4],\"2\":[12,13,14,21,23,25],\"8\":[]}";
      moc = astMoc( " " );
      astAddMocString( moc, AST__OR, 0, -1, strlen(mocjson1), mocjson1, &json );
      if( !json ) stopit( "Error 38", status );
      astGetMocString( moc, 1, 0, NULL, &size );
      if( size != 44 ) stopit( "Error 39", status );
      astGetMocString( moc, 1, sizeof(buf), buf, &size );
      if( size != 44 ) stopit( "Error 40", status );
      if( strncmp( buf, mocjson2, size ) ) stopit( "Error 41", status );
   }

   /* Normalisation at various maxorder values. */
   {  const char *expected[] = {
         "0/", "1/", "2/", "3/", "4/1", "4/1 5/1-2",
         "4/1 5/1-2 6/", "4/1 5/1-2 7/", "4/1 5/1-2 8/",
         "4/1 5/1-2 9/", "4/1 5/1-2 10/", NULL };
      for( i = 0; i <= 10; i++ ) {
         moc = astMoc( " " );
         astAddMocString( moc, AST__OR, 0, i, 100, "4/0-1", &json );
         astAddMocString( moc, AST__AND, 1, -1, 100, "5/0,3", &json );
         astGetMocString( moc, 0, sizeof(buf), buf, &size );
         buf[size] = '\0';
         if( expected[i] && strcmp( buf, expected[i] ) )
            stopit( "Error 42", status );
         astAnnul( moc );
      }
   }

   checkEmptyBounds( status );
   checkPinsMask( status );
   checkMeshTieBreak( status );
   checkEmptyTransform( status );
   checkEdgePositions( status );
   checkOrderZero( status );
   checkLargeRegion( status );
   checkLargeRegionHighOrder( status );
   checkLargeRegionMinOrder( status );
   checkLargeRange( status );
   checkOversampleNegate( status );
   checkBruteForceCentre( status );
   checkSmallCircleDefault( status );
   checkHoleAndIsland( status );
   checkThinPolygon( status );
   checkCircleOnSeam( status );
   checkNegatedDefault( status );
   checkCallerMeshSize( status );
   checkCoarseMeshSizeBox( status );
   checkLowOrderDefault( status );
   checkNullRegionMoc( status );
   checkStcsFigure( status );
   checkCompoundKeepsSmallPiece( status );
   checkCompoundWithMoc( status );
   checkStcCompound( status );
   checkMappedNestedCompound( status );
   checkUnknownSystemError( status );
   checkInvalidOperLeavesMoc( status );
   checkMocStringErrors( status );
   checkEmptyJson( status );
   checkParseErrorLeavesMoc( status );
   checkBadNuniq( status );

   astEnd;
   astFlushMemory( 1 );

   if( *status == 0 ) {
      printf( " All Moc tests passed\n" );
   } else {
      printf( "Moc tests failed\n" );
   }
   return *status;
}
