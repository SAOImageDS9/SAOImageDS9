/*
*  Name:
*     testsphmap

*  Purpose:
*     Check the simplification of a rotation or reflection between two
*     SphMaps.

*  Description:
*     An inverted SphMap, a MatrixMap that changes the signs of some of the
*     Cartesian axes, and another SphMap are together equivalent to a change
*     of longitude and latitude that a ShiftMap or WinMap can describe. They
*     differ only at the poles, for which the second SphMap returns its
*     PolarLong value. So the simplification is right if the equivalent
*     change takes the PolarLong value of the first SphMap to that of the
*     second, and otherwise wrong.
*
*     This program tries every change of sign with many pairs of PolarLong
*     values, including those that differ by a whole number of turns. It
*     checks that the Mappings are simplified whenever they should be, and
*     only then, and that this does not change the results.

*  Notes:
*     - This is a native C test with no Fortran original.
*     - Public C API only.
*/

#include <math.h>
#include <stdio.h>
#include <string.h>
#include "ast.h"

#define DTOR 0.017453292519943295
#define NPOINT 5

/* The number of failed checks. */
static int nfail = 0;

/* The smallest difference between two angles that are equivalent if they
   differ by a whole number of turns. */
static double angdiff( double a, double b ) {
   return fabs( remainder( a - b, 360.0*DTOR ) );
}

/* Test one combination. "sx", "sy" and "sz" are the signs of the diagonal
   elements of the matrix. The PolarLong values are in degrees. */
static void test_signs( int sx, int sy, int sz, double polar1, double polar2 ) {
   static const double lon[ NPOINT ] = { 0.0, 20.0, -130.0, 95.0, 179.0 };
   static const double lat[ NPOINT ] = { 0.0, 35.0, -70.0, 89.0, -12.0 };
   AstCmpMap *map;
   AstMapping *smap;
   AstMatrixMap *matmap;
   AstSphMap *sphmap1;
   AstSphMap *sphmap2;
   const char *class;
   double diag[ 3 ];
   double lat1[ NPOINT ];
   double lat2[ NPOINT ];
   double lonin[ NPOINT ];
   double latin[ NPOINT ];
   double lon1[ NPOINT ];
   double lon2[ NPOINT ];
   double polar;
   int expect;
   int i;
   int simple;

   astBegin;
   diag[ 0 ] = sx;
   diag[ 1 ] = sy;
   diag[ 2 ] = sz;
   for( i = 0; i < NPOINT; i++ ) {
      lonin[ i ] = lon[ i ]*DTOR;
      latin[ i ] = lat[ i ]*DTOR;
   }

   sphmap1 = astSphMap( "UnitRadius=1" );
   astSetD( sphmap1, "PolarLong", polar1*DTOR );
   astInvert( sphmap1 );
   matmap = astMatrixMap( 3, 3, 1, diag, " " );
   sphmap2 = astSphMap( "UnitRadius=1" );
   astSetD( sphmap2, "PolarLong", polar2*DTOR );
   map = astCmpMap( astCmpMap( sphmap1, matmap, 1, " " ), sphmap2, 1, " " );
   smap = astSimplify( map );

/* A change of sign of both X and Y adds 180 degrees to the longitude, a
   change of Y negates it, and a change of X does both. */
   polar = ( sx*sy < 0 ) ? -polar1 : polar1;
   if( sx < 0 ) polar += 180.0;
   expect = ( angdiff( polar*DTOR, polar2*DTOR ) < 1.0E-10 );

   class = astOK ? astGetC( smap, "Class" ) : "";
   simple = !strcmp( class, "UnitMap" ) || !strcmp( class, "ShiftMap" ) ||
            !strcmp( class, "WinMap" ) || !strcmp( class, "ZoomMap" ) ||
            !strcmp( class, "MatrixMap" );
   if( astOK && simple != expect ) {
      fprintf( stderr, "testsphmap: signs (%d,%d,%d), PolarLong %g and %g: "
               "simplified to a %s\n", sx, sy, sz, polar1, polar2, class );
      nfail++;
   }

/* The results must be the same, other than by a whole number of turns. */
   astTran2( map, NPOINT, lonin, latin, 1, lon1, lat1 );
   astTran2( smap, NPOINT, lonin, latin, 1, lon2, lat2 );
   for( i = 0; i < NPOINT && astOK; i++ ) {
      if( angdiff( lon1[ i ], lon2[ i ] ) > 1.0E-12 ||
          fabs( lat1[ i ] - lat2[ i ] ) > 1.0E-12 ) {
         fprintf( stderr, "testsphmap: signs (%d,%d,%d), PolarLong %g and %g: "
                  "(%g,%g) is changed to (%.15g,%.15g) rather than "
                  "(%.15g,%.15g) by simplification\n", sx, sy, sz, polar1,
                  polar2, lon[ i ], lat[ i ], lon2[ i ]/DTOR, lat2[ i ]/DTOR,
                  lon1[ i ]/DTOR, lat1[ i ]/DTOR );
         nfail++;
      }
   }

   if( !astOK ) {
      fprintf( stderr, "testsphmap: signs (%d,%d,%d), PolarLong %g and %g: an "
               "AST error was reported\n", sx, sy, sz, polar1, polar2 );
      astClearStatus;
      nfail++;
   }
   astEnd;
}

int main( void ) {
   static const double polar[] = { 0.0, 90.0, 180.0, 270.0, -90.0, -180.0,
                                   30.0, 210.0, -150.0 };
   const int npolar = sizeof( polar )/sizeof( *polar );
   int i;
   int j;
   int signs;
   int status = 0;

   astWatch( &status );
   for( signs = 1; signs < 8; signs++ ) {
      for( i = 0; i < npolar; i++ ) {
         for( j = 0; j < npolar; j++ ) {
            test_signs( ( signs & 1 ) ? -1 : 1, ( signs & 2 ) ? -1 : 1,
                        ( signs & 4 ) ? -1 : 1, polar[ i ], polar[ j ] );
         }
      }
   }

   if( nfail ) {
      fprintf( stderr, "testsphmap: %d checks failed\n", nfail );
      return 1;
   }
   printf( "All SphMap tests passed\n" );
   return 0;
}
