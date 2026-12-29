/*
 *  Name:
 *     testmatrixinv

 *  Purpose:
 *     Test that whether a matrix can be inverted does not depend on the
 *     units of its axes.

 *  Description:
 *     The elements of the matrix in a MatrixMap carry the units of the axes
 *     that it connects. A cube with a pixel of 0.2 arcseconds and a channel
 *     of 0.25 nanometres has elements of order 1.0E-6 (radians) and 2.5E-10
 *     (metres), so its determinant is of order 1.0E-22, yet its inverse is
 *     as well defined as that of the same cube described in nanometres.
 *
 *     These tests check that:
 *
 *     - a FITS header for a rotated cube has an inverse transformation, and
 *       that it recovers the pixel position, whatever the spectral unit;
 *     - so does a header in which the wavelength varies across the image;
 *     - such a cube can be written out as a FITS-WCS header that describes
 *       the same transformation, with any order of the axes, and with more
 *       WCS axes than pixel axes;
 *     - so can an integral-field image, whatever the spectral unit and the
 *       direction in which the spectral axis varies across the image;
 *     - so can the fixtures that have more WCS axes than pixel axes;
 *     - simplifying two MatrixMaps that both have an inverse does not lose
 *       the inverse;
 *     - a matrix cancels with its inverse, whatever the units of its axes;
 *     - a very small rotation is not lost when a MatrixMap is created or
 *       simplified;
 *     - simplifying a MatrixMap that is fed with a constant does not lose
 *       the contribution of the constant to the other axes;
 *     - a matrix whose inputs, rather than outputs, have very different
 *       units has an inverse;
 *     - rounding errors do not cause the inverse of a matrix to connect axes
 *       that do not depend on each other;
 *     - a singular matrix has no inverse, however large or small its
 *       elements are;
 *     - the iterative inverse of a PolyMap, SplineMap or ChebyMap does not
 *       depend on the units of its outputs;
 *     - neither does the factor by which astResample and astRebinSeq
 *       conserve flux, nor the fit made by astQuadApprox, which also does not
 *       depend on the origin of the inputs.
 */
#include "ast.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The greatest acceptable error in a recovered pixel position. */
#define PIXTOL 1.0E-6

/* The greatest acceptable error in a world coordinate found from a header
   that has been written and read back, as a fraction of the range of the
   axis. */
#define WORLDTOL 1.0E-7

/* The rounding error allowed in a world coordinate, as a fraction of its
   value. */
#define ROUNDTOL 1.0E-14

/* The most axes in any header used here. */
#define MXAX 4

static int failures = 0;

static void fail( const char *test, const char *message ) {
   fprintf( stderr, "%s: %s\n", test, message );
   failures++;
}

/* Read a FrameSet from a NULL-terminated list of cards. */
static AstFrameSet *readcards( const char *const cards[] ) {
   AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
   for( int i = 0; cards[ i ]; i++ ) astPutFits( fc, cards[ i ], 0 );
   astClear( fc, "Card" );
   return (AstFrameSet *) astRead( fc );
}

/* Check that a Mapping from pixels has an inverse and that it recovers a
   grid of pixel positions. */
static void checkinverse( const char *test, AstMapping *map ) {
   double in[ MXAX ], out[ MXAX ], back[ MXAX ], worst = 0.0;
   char message[ 100 ];
   int nin = astGetI( map, "Nin" );
   int nout = astGetI( map, "Nout" );

   if( !astGetI( map, "TranInverse" ) ) {
      fail( test, "there is no inverse transformation" );
      return;
   }
   for( int k = 0; k < 27; k++ ) {
      in[ 0 ] = 1.0 + 19.5*( k % 3 );
      in[ 1 ] = 1.0 + 9.5*( ( k/3 ) % 3 );
      in[ 2 ] = 1.0 + 49.5*( k/9 );
      in[ 3 ] = 1.0;
      astTranN( map, 1, nin, 1, in, 1, nout, 1, out );
      astTranN( map, 1, nout, 1, out, 0, nin, 1, back );
      for( int i = 0; i < nin; i++ ) {
         double error = fabs( back[ i ] - in[ i ] );
         if( !( error <= worst ) ) worst = error;
      }
   }
   if( !( worst <= PIXTOL ) ) {
      snprintf( message, sizeof( message ), "the inverse is wrong by %g pixels", worst );
      fail( test, message );
   }
}

/* Write a FrameSet as FITS-WCS, read it back, and check that the result
   gives the original world coordinates. Pixel axes that the original does
   not have are given the value 1.0. The difference on each WCS axis is
   compared with the range of values on that axis, or with the rounding error
   in the values if the axis is degenerate. */
static void checkwrite( const char *test, AstFrameSet *fs ) {
   AstFitsChan *fc = astFitsChan( NULL, NULL, "Encoding=FITS-WCS" );
   AstFrameSet *fs2;
   double in[ MXAX ], out[ MXAX ], out2[ MXAX ];
   double lo[ MXAX ], hi[ MXAX ], worst[ MXAX ];
   char message[ 100 ];
   int nin = astGetI( fs, "Nin" );
   int nout = astGetI( fs, "Nout" );

/* If either of these reports an error, clear it so that it does not affect
   later tests. */
   if( astWrite( fc, fs ) != 1 ) {
      astClearStatus;
      fail( test, "the FrameSet could not be written" );
      return;
   }
   astClear( fc, "Card" );
   fs2 = (AstFrameSet *) astRead( fc );
   if( !fs2 || astGetI( fs2, "Nin" ) != nout || astGetI( fs2, "Nout" ) != nout ) {
      astClearStatus;
      fail( test, "the header written cannot be read back" );
      return;
   }
   for( int k = 0; k < 27; k++ ) {
      in[ 0 ] = 1.0 + 19.5*( k % 3 );
      in[ 1 ] = 1.0 + 9.5*( ( k/3 ) % 3 );
      in[ 2 ] = 1.0 + 49.5*( k/9 );
      for( int i = nin; i < MXAX; i++ ) in[ i ] = 1.0;
      astTranN( fs, 1, nin, 1, in, 1, nout, 1, out );
      astTranN( fs2, 1, nout, 1, in, 1, nout, 1, out2 );
      for( int i = 0; i < nout; i++ ) {
         double error = fabs( out2[ i ] - out[ i ] );
         if( k == 0 || out[ i ] < lo[ i ] ) lo[ i ] = out[ i ];
         if( k == 0 || out[ i ] > hi[ i ] ) hi[ i ] = out[ i ];
         if( k == 0 || !( error <= worst[ i ] ) ) worst[ i ] = error;
      }
   }

/* CRPIX is written to the nearest millionth of a pixel, which is less than
   1.0E-7 of the range of any axis used here. */
   for( int i = 0; i < nout; i++ ) {
      if( !( worst[ i ] <= WORLDTOL*( hi[ i ] - lo[ i ] ) +
                           ROUNDTOL*fabs( hi[ i ] ) ) ) {
         snprintf( message, sizeof( message ), "the header written is wrong "
                   "by %.2g on axis %d, which has a range of %.2g",
                   worst[ i ], i + 1, hi[ i ] - lo[ i ] );
         fail( test, message );
      }
   }
}

/* A cube rotated by 30 degrees on the sky, with square pixels of the given
   size in degrees and the given spectral axis. The spectral axis is FITS
   axis "spec", and the sky axes are the other two. */
static AstFrameSet *cube( double pixel, int spec, const char *ctype,
                          const char *cunit, double crval, double cdelt ) {
   AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
   char card[ 81 ];
   int lon = ( spec == 1 ) ? 2 : 1;
   int lat = ( spec == 3 ) ? 2 : 3;

#define PUT(...) \
   ( snprintf( card, sizeof( card ), __VA_ARGS__ ), astPutFits( fc, card, 0 ) )
   PUT( "CTYPE%d  = 'RA---TAN'", lon );
   PUT( "CTYPE%d  = 'DEC--TAN'", lat );
   PUT( "CTYPE%d  = '%s'", spec, ctype );
   PUT( "CUNIT%d  = 'deg'", lon );
   PUT( "CUNIT%d  = 'deg'", lat );
   PUT( "CUNIT%d  = '%s'", spec, cunit );
   PUT( "CRPIX%d  = 20.5", lon );
   PUT( "CRPIX%d  = 10.5", lat );
   PUT( "CRPIX%d  = 50.0", spec );
   PUT( "CRVAL%d  = 150.125", lon );
   PUT( "CRVAL%d  = 2.2", lat );
   PUT( "CRVAL%d  = %.15G", spec, crval );
   PUT( "CDELT%d  = %.15G", lon, -pixel );
   PUT( "CDELT%d  = %.15G", lat, pixel );
   PUT( "CDELT%d  = %.15G", spec, cdelt );
   PUT( "PC%d_%d   = 0.866025403784439", lon, lon );
   PUT( "PC%d_%d   = -0.5", lon, lat );
   PUT( "PC%d_%d   = 0.5", lat, lon );
   PUT( "PC%d_%d   = 0.866025403784439", lat, lat );
   PUT( "RADESYS = 'ICRS'" );
   PUT( "SPECSYS = 'BARYCENT'" );
   PUT( "DATE-OBS= '2026-01-15T03:00:00'" );
#undef PUT
   astClear( fc, "Card" );
   return (AstFrameSet *) astRead( fc );
}

/* The same cube with its spectral axis in different units. The energies in
   joules are the photon energies of the wavelengths. */
static void testunits( void ) {
   static const struct {
      const char *ctype, *cunit;
      double crval, cdelt;
   } spec[] = { { "WAVE", "m", 6.563E-7, 2.5E-10 },
                { "WAVE", "nm", 656.3, 0.25 },
                { "FREQ", "Hz", 4.5679E+14, -1.74E+11 },
                { "ENER", "J", 3.02675E-19, -1.153E-22 } };
   static const double pixel[] = { 2.778E-4, 5.556E-5, 1.111E-6 };
   char test[ 100 ];

   for( int i = 0; i < 4; i++ ) {
      for( int j = 0; j < 3; j++ ) {
         for( int axis = 1; axis <= 3; axis++ ) {
            astBegin;
            AstFrameSet *fs = cube( pixel[ j ], axis, spec[ i ].ctype,
                                    spec[ i ].cunit, spec[ i ].crval,
                                    spec[ i ].cdelt );
            snprintf( test, sizeof( test ), "%s cube in %s on axis %d, pixel %g deg",
                     spec[ i ].ctype, spec[ i ].cunit, axis, pixel[ j ] );
            checkinverse( test, (AstMapping *) fs );
            checkwrite( test, fs );
            astEnd;
         }
      }
   }
}

/* Headers with more WCS axes than pixel axes. */
static void testextra( void ) {

/* An integral-field image: the wavelength depends on both pixel axes. */
   static const char *const ifu[] = {
      "WCSAXES = 3", "CTYPE1  = 'RA---TAN'", "CTYPE2  = 'DEC--TAN'",
      "CTYPE3  = 'WAVE'", "CUNIT3  = 'm'", "CRPIX1  = 20.5",
      "CRPIX2  = 10.5", "CRVAL1  = 150.125", "CRVAL2  = 2.2",
      "CRVAL3  = 6.563E-7", "CDELT1  = -5.556E-5", "CDELT2  = 5.556E-5",
      "CDELT3  = 2.5E-10", "PC3_1   = 1.0", "PC3_2   = 0.2",
      "RADESYS = 'ICRS'", "SPECSYS = 'BARYCENT'", NULL };

/* A cube with a fourth WCS axis that depends on the third pixel axis, so
   that the missing column of the matrix has to be found from the other
   three. */
   static const char *const four[] = {
      "WCSAXES = 4", "CTYPE1  = 'RA---TAN'", "CTYPE2  = 'DEC--TAN'",
      "CTYPE3  = 'WAVE'", "CTYPE4  = 'OFFSET'", "CUNIT3  = 'm'",
      "CUNIT4  = 'm'", "CRPIX1  = 20.5", "CRPIX2  = 10.5",
      "CRPIX3  = 50.0", "CRVAL1  = 150.125", "CRVAL2  = 2.2",
      "CRVAL3  = 6.563E-7", "CRVAL4  = 0.0", "CDELT1  = -1.111E-6",
      "CDELT2  = 1.111E-6", "CDELT3  = 2.5E-10", "CDELT4  = 1.0E-10",
      "PC4_3   = 1.0", "RADESYS = 'ICRS'", "SPECSYS = 'BARYCENT'", NULL };
   AstFrameSet *fs;

   astBegin;
   fs = readcards( ifu );
   checkinverse( "integral-field image", (AstMapping *) fs );
   checkwrite( "integral-field image", fs );
   fs = readcards( four );
   checkinverse( "cube with four WCS axes", (AstMapping *) fs );
   checkwrite( "cube with four WCS axes", fs );
   astEnd;
}

/* An integral-field image in which the spectral axis varies across the image
   at an angle to the pixel axes, with and without a rotation on the sky. The
   header written has a third pixel axis, and the matrix elements for that
   must not be so large that the others on the same row are lost. */
static void testtilted( void ) {
   static const struct {
      const char *ctype, *cunit;
      double crval, cdelt;
   } spec[] = { { "WAVE", "m", 6.563E-7, 2.5E-10 },
                { "WAVE", "nm", 656.3, 0.25 },
                { "FREQ", "Hz", 4.5679E+14, -1.74E+11 },
                { "FREQ", "Hz", 1.4E+9, 1.0E+4 },
                { "ENER", "J", 3.02675E-19, -1.153E-22 } };
   static const double pixel[] = { 2.778E-4, 5.556E-5, 1.111E-6 };
   static const double tilt[][ 2 ] = { { 1.0, 0.2 }, { 0.23, -0.028 },
                                       { -0.6, 1.3 }, { 0.0, 1.0 } };
   char card[ 81 ], test[ 100 ];

#define PUT(...) \
   ( snprintf( card, sizeof( card ), __VA_ARGS__ ), astPutFits( fc, card, 0 ) )
   for( int i = 0; i < 5; i++ ) {
      for( int j = 0; j < 3; j++ ) {
         for( int k = 0; k < 8; k++ ) {
            double c = ( k < 4 ) ? 1.0 : 0.8;
            double s = ( k < 4 ) ? 0.0 : 0.6;
            astBegin;
            AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
            PUT( "NAXIS   = 2" );
            PUT( "NAXIS1  = 40" );
            PUT( "NAXIS2  = 20" );
            PUT( "WCSAXES = 3" );
            PUT( "CTYPE1  = 'RA---TAN'" );
            PUT( "CTYPE2  = 'DEC--TAN'" );
            PUT( "CTYPE3  = '%s'", spec[ i ].ctype );
            PUT( "CUNIT3  = '%s'", spec[ i ].cunit );
            PUT( "CRPIX1  = 20.5" );
            PUT( "CRPIX2  = 10.5" );
            PUT( "CRVAL1  = 150.125" );
            PUT( "CRVAL2  = 2.2" );
            PUT( "CRVAL3  = %.15G", spec[ i ].crval );
            PUT( "CDELT1  = %.15G", -pixel[ j ] );
            PUT( "CDELT2  = %.15G", pixel[ j ] );
            PUT( "CDELT3  = %.15G", spec[ i ].cdelt );
            PUT( "PC1_1   = %.15G", c );
            PUT( "PC1_2   = %.15G", -s );
            PUT( "PC2_1   = %.15G", s );
            PUT( "PC2_2   = %.15G", c );
            PUT( "PC3_1   = %.15G", tilt[ k%4 ][ 0 ] );
            PUT( "PC3_2   = %.15G", tilt[ k%4 ][ 1 ] );
            PUT( "RADESYS = 'ICRS'" );
            PUT( "SPECSYS = 'BARYCENT'" );
            astClear( fc, "Card" );
            snprintf( test, sizeof( test ), "%s image in %s, pixel %g deg, "
                      "tilt (%g,%g), rotation %d", spec[ i ].ctype,
                      spec[ i ].cunit, pixel[ j ], tilt[ k%4 ][ 0 ],
                      tilt[ k%4 ][ 1 ], k/4 );
            checkwrite( test, (AstFrameSet *) astRead( fc ) );
            astEnd;
         }
      }
   }
#undef PUT
}

/* The fixtures that have more WCS axes than pixel axes. */
static void testfixtures( void ) {
   const char *srcdir = getenv( "srcdir" ) ? getenv( "srcdir" ) : ".";
   AstFitsChan *fc;
   AstChannel *ch;
   AstFrameSet *fs;

   astBegin;
   fc = astFitsChan( NULL, NULL, "SourceFile=%s/fixtures/ifu.head", srcdir );
   astClear( fc, "Card" );
   fs = (AstFrameSet *) astRead( fc );
   if( !fs ) {
      fail( "ifu.head", "the fixture cannot be read" );
   } else {
      checkwrite( "ifu.head", fs );
   }

   ch = astChannel( NULL, NULL,
                    "SourceFile=%s/fixtures/wcsconv/inputs/degen1.ast", srcdir );
   fs = (AstFrameSet *) astRead( ch );
   if( !fs ) {
      fail( "degen1.ast", "the fixture cannot be read" );
   } else {
      checkwrite( "degen1.ast", fs );
   }
   astEnd;
}

/* A rotation followed by a scaling into radians and metres. Both have an
   inverse, so the CmpMap does, and so must its simplification. */
static void testsimplify( void ) {
   static const double rot[ 9 ] = { 0.8, -0.6, 0.0, 0.6, 0.8, 0.0,
                                    0.0, 0.0, 1.0 };
   static const double scale[ 3 ] = { -9.7E-7, 9.7E-7, 2.5E-10 };
   AstMatrixMap *m1, *m2;
   AstMapping *map, *simp;

   astBegin;
   m1 = astMatrixMap( 3, 3, 0, rot, " " );
   m2 = astMatrixMap( 3, 3, 1, scale, " " );
   map = (AstMapping *) astCmpMap( m1, m2, 1, " " );
   checkinverse( "rotation and scaling", map );
   simp = astSimplify( map );
   if( !astIsAMatrixMap( simp ) ) {
      fail( "simplified rotation and scaling", "the MatrixMaps did not merge" );
   }
   checkinverse( "simplified rotation and scaling", simp );
   astEnd;
}

/* Multiplying a matrix by its inverse gives a unit matrix. The rounding
   error in an element of the product is a small fraction of the terms that are
   added to form it, and these may be many orders of magnitude larger than the
   diagonal elements if the axes have different units. The two matrices belong to
   different MatrixMaps, as they do when two arrays are aligned, and the elements
   of the second one may have been rounded, as in a FITS header. */
static void testcancel( void ) {
   static const double unit[] = { 1.0, 1.0E-3, 1.0E-6, 1.0E-9, 1.0E-12 };

   for( int i = 0; i < 100; i++ ) {
      double a = 0.1 + 0.37*( i/10 ), b = 0.2 + 0.41*( i/10 );
      double m1[] = { cos( a ), -sin( a ), 0.0,
                      sin( a )*cos( b ), cos( a )*cos( b ), -sin( b ),
                      sin( a )*sin( b ), cos( a )*sin( b ), cos( b ) };
      double m2[ 9 ];
      char text[ 50 ];

      astBegin;
      for( int j = 0; j < 9; j++ ) {
         if( j > 5 ) m1[ j ] *= unit[ ( i % 10 )/2 ];
         snprintf( text, sizeof( text ), "%.*G", ( i % 2 ) ? 14 : 17, m1[ j ] );
         m2[ j ] = atof( text );
      }
      AstMatrixMap *map1 = astMatrixMap( 3, 3, 0, m1, " " );
      AstMatrixMap *map2 = astMatrixMap( 3, 3, 0, m2, " " );
      astInvert( map2 );
      AstMapping *pixels = astSimplify( astCmpMap( map1, map2, 1, " " ) );
      AstMapping *world = astSimplify( astCmpMap( map2, map1, 1, " " ) );
      snprintf( text, sizeof( text ), "%smatrix %d with a unit of %g",
                ( i % 2 ) ? "rounded " : "", i/10, unit[ ( i % 10 )/2 ] );
      if( !astIsAUnitMap( pixels ) ) {
         fail( text, "it does not cancel when its inverse follows it" );
      }
      if( !astIsAUnitMap( world ) ) {
         fail( text, "it does not cancel when it follows its inverse" );
      }
      astEnd;
   }
}

/* A rotation of the sky by a few milliarcseconds may be a large part of a pixel,
   or many pixels, although it is only about 1.0E-8 radians. */
static void testrotation( void ) {
   static const double angle[] = { 1.0E-6, 1.0E-8, 1.0E-10, 1.0E-12 };
   static const char *const message[] = {
      "it is lost when the MatrixMap is created",
      "it is lost when the MatrixMap is simplified",
      "it is lost when two MatrixMaps are merged" };

   for( int i = 0; i < 4; i++ ) {
      double t = angle[ i ], a = 0.7;
      double m1[] = { cos( t ), -sin( t ), sin( t ), cos( t ) };
      double m2[] = { cos( a + t ), -sin( a + t ), sin( a + t ), cos( a + t ) };
      double m3[] = { cos( a ), sin( a ), -sin( a ), cos( a ) };
      AstMapping *map[ 3 ];
      char text[ 50 ];

      astBegin;
      map[ 0 ] = (AstMapping *) astMatrixMap( 2, 2, 0, m1, " " );
      map[ 1 ] = astSimplify( map[ 0 ] );
      map[ 2 ] = astSimplify( astCmpMap( astMatrixMap( 2, 2, 0, m2, " " ),
                                         astMatrixMap( 2, 2, 0, m3, " " ), 1,
                                         " " ) );
      snprintf( text, sizeof( text ), "rotation by %g radians", t );
      for( int j = 0; j < 3; j++ ) {
         double x = 0.0, y = 1.0, xout, yout;
         astTran2( map[ j ], 1, &x, &y, 1, &xout, &yout );
         if( !( fabs( xout + sin( t ) ) < 1.0E-15 ) ) fail( text, message[ j ] );
      }
      astEnd;
   }
}

/* A MatrixMap in which one axis is fed with a constant, and in which that
   axis contributes to another axis that has small units. Swapping the
   PermMap that supplies the constant with the MatrixMap would lose that
   contribution. The PermMap is used both before the MatrixMap and, when
   inverted, after it. */
static void testconstant( void ) {
   static const double scales[] = { 1.0, 1.0E-9, 1.0E-17, 1.0E-23, 1.0E-30 };
   static const int inperm[ 2 ] = { 1, 2 };
   static const int outperm[ 3 ] = { 1, 2, -1 };
   static const double constant = 4.7;
   static const double in[ 2 ] = { 12.0, 3.0 };
   char test[ 100 ];

   for( int k = 0; k < 10; k++ ) {
      double s = scales[ k%5 ];
      double matrix[ 9 ] = { 1.0, 0.0, 0.0, 0.0, -3.9*s, 1.7*s, 0.0, 0.0, 0.6 };
      double out[ 3 ], out2[ 3 ];
      int inverse = k/5;
      astBegin;
      AstMapping *perm = (AstMapping *) astPermMap( 2, inperm, 3, outperm,
                                                    &constant, " " );
      AstMapping *mm = (AstMapping *) astMatrixMap( 3, 3, 0, matrix, " " );
      AstMapping *map = (AstMapping *) astCmpMap( perm, mm, 1, " " );
      if( inverse ) {
         astInvert( perm );
         astInvert( mm );
         map = (AstMapping *) astCmpMap( mm, perm, 1, " " );
         astInvert( map );
      }
      astTranN( map, 1, 2, 1, in, 1, 3, 1, out );
      astTranN( astSimplify( map ), 1, 2, 1, in, 1, 3, 1, out2 );
      snprintf( test, sizeof( test ), "constant fed to a matrix scaled by %g%s",
                s, inverse ? ", inverted" : "" );
      for( int i = 0; i < 3; i++ ) {
         if( !( fabs( out2[ i ] - out[ i ] ) <= 1.0E-12*fabs( out[ i ] ) ) ) {
            fail( test, "simplification changed the output values" );
            break;
         }
      }
      astEnd;
   }
}

/* Matrices from world coordinates to pixels, in which the columns carry the
   units. In the first, the first row couples a sky axis in radians to an
   energy in joules. The others describe an image with pixels of 0.2
   arcseconds and 1 meV, in which the energy in joules is mixed with one sky
   axis, and the same image with the axes in another order. They contain
   zeros, so scaling each row and then each column by its largest element
   does not remove the units. */
static void testcolumns( void ) {
   static const double matrix[][ 9 ] = {
      { 1.0E+6, 0.0, 8.7E+21, 0.0, -1.0E+6, 0.0, 2.0E+5, 0.0, 8.7E+21 },
      { 6.2E+21, 1.0E+6, 0.0, 6.2E+21, -1.0E+6, 0.0, 0.0, 1.0E+6, 1.0E+6 },
      { 1.0E+6, 1.0E+6, 0.0, 0.0, -1.0E+6, 6.2E+21, 0.0, 1.0E+6, 6.2E+21 } };
   static const double in[][ 3 ] = { { 3.0E-6, 2.0E-6, 1.0E-21 },
                                     { 1.0E-21, 3.0E-6, 2.0E-6 },
                                     { 3.0E-6, 2.0E-6, 1.0E-21 } };
   double out[ 3 ], back[ 3 ];
   char test[ 100 ];

   for( int k = 0; k < 3; k++ ) {
      astBegin;
      AstMatrixMap *mm = astMatrixMap( 3, 3, 0, matrix[ k ], " " );
      snprintf( test, sizeof( test ), "world to pixel matrix %d", k + 1 );
      if( !astGetI( mm, "TranInverse" ) ) {
         fail( test, "there is no inverse transformation" );
      } else {
         astTranN( mm, 1, 3, 1, in[ k ], 1, 3, 1, out );
         astTranN( mm, 1, 3, 1, out, 0, 3, 1, back );
         for( int i = 0; i < 3; i++ ) {
            if( !( fabs( back[ i ] - in[ k ][ i ] ) <= 1.0E-9*in[ k ][ i ] ) ) {
               fail( test, "the inverse is wrong" );
            }
         }
      }
      astEnd;
   }
}

/* A matrix in which the first world axis depends only on the first pixel axis,
   so the position on that pixel axis must not depend on the second world axis.
   The values on the second world axis are 1.0E+15 times larger than its pixels,
   so a rounding error in the inverse matrix could be significant. */
static void testzeros( void ) {
   static const double matrix[ 4 ] = { 0.0011434105703382626, 0.0,
                                       -5.7443339402812361E-15, 5.7443339402812361E-15 };
   static const double world[ 2 ] = { 0.0, 4.4 };
   double pixel[ 2 ];

   astBegin;
   AstMatrixMap *mm = astMatrixMap( 2, 2, 0, matrix, " " );
   astTranN( mm, 1, 2, 1, world, 0, 2, 1, pixel );
   if( pixel[ 0 ] != 0.0 ) {
      fail( "matrix with a zero", "the inverse connects unrelated axes" );
   }
   astEnd;
}

/* Matrices that are singular, at several scales. */
static void testsingular( void ) {
   static const double matrix[][ 9 ] = {
      { 1.0, 2.0, 3.0, 2.0, 4.0, 6.0, 1.0, 0.0, 1.0 },
      { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0 },
      { 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9 },
      { 1.0, 2.0, 3.0, 0.0, 0.0, 0.0, 4.0, 5.0, 7.0 },
      { 1.0, 0.0, 3.0, 2.0, 0.0, 5.0, 4.0, 0.0, 7.0 },
      { 1.0, 3.0, 0.0, 1.0/3.0, 1.0, 0.0, 0.0, 1.0, 1.0 },
      { 0.1, 0.0, 0.0, 0.3, 0.0, 0.0, 0.7, 0.1, 0.3 } };
   static const double scale[] = { 1.0, 1.0E-3, 1.0E-6, 1.0E-20, 1.0E+20 };
   double scaled[ 9 ];
   char test[ 100 ];

   for( int i = 0; i < 7; i++ ) {
      for( int j = 0; j < 5; j++ ) {
         astBegin;
         for( int k = 0; k < 9; k++ ) scaled[ k ] = matrix[ i ][ k ]*scale[ j ];
         AstMatrixMap *mm = astMatrixMap( 3, 3, 0, scaled, " " );
         if( astGetI( mm, "TranInverse" ) ) {
            snprintf( test, sizeof( test ), "singular matrix %d, scale %g", i + 1, scale[ j ] );
            fail( test, "there is an inverse transformation" );
         }
         astEnd;
      }
   }
}

/* Multiplying the outputs of a PolyMap or SplineMap by a constant must not
   change its iterative inverse. */
static void testiterative( void ) {
   static const double scales[] = { 1.0, 1.0E-6, 1.0E-11, 1.0E-20, 1.0E-120,
                                    1.0E6, 1.0E120 };
   const char *options = "IterInverse=1,NiterInverse=20,TolInverse=1.0E-10";
   char test[ 100 ];
   double knotx[] = { 0.0, 0.0, 0.0, 0.0, 40.0, 40.0, 40.0, 40.0 };
   double knoty[] = { 0.0, 0.0, 0.0, 0.0, 20.0, 20.0, 20.0, 20.0 };

/* A distorted cube with sky axes in radians and wavelength in metres. */
   double cube[] = { 5.0E-6, 1.0, 1.0, 0.0, 0.0,
                     2.0E-6, 1.0, 0.0, 1.0, 0.0,
                     1.0E-9, 1.0, 2.0, 0.0, 0.0,
                    -2.0E-6, 2.0, 1.0, 0.0, 0.0,
                     5.0E-6, 2.0, 0.0, 1.0, 0.0,
                     6.0E-7, 3.0, 0.0, 0.0, 0.0,
                     1.0E-12, 3.0, 1.0, 0.0, 0.0,
                     5.0E-11, 3.0, 0.0, 0.0, 1.0 };
   checkinverse( "PolyMap in radians and metres",
                 (AstMapping *) astPolyMap( 3, 3, 8, cube, 0, NULL, "%s",
                                            options ) );

   for( size_t is = 0; is < sizeof( scales )/sizeof( scales[ 0 ] ); is++ ) {
      double s = scales[ is ];
      double coeffs[] = { s, 1.0, 1.0, 0.0,
                          0.3*s, 1.0, 0.0, 1.0,
                          1.0E-4*s, 1.0, 2.0, 0.0,
                         -0.3*s, 2.0, 1.0, 0.0,
                          s, 2.0, 0.0, 1.0,
                          2.0E-4*s, 2.0, 1.0, 1.0 };
      double cu[ 16 ], cv[ 16 ];
      double bad[ 2 ] = { AST__BAD, AST__BAD }, back[ 2 ];

      AstPolyMap *poly = astPolyMap( 2, 2, 6, coeffs, 0, NULL, "%s", options );
      snprintf( test, sizeof( test ), "PolyMap scaled by %g", s );
      checkinverse( test, (AstMapping *) poly );

/* A bad output position has no input position. */
      for( int i = 0; i < 2; i++ ) {
         bad[ 1 - i ] = 5.0*s;
         bad[ i ] = AST__BAD;
         astTranN( poly, 1, 2, 1, bad, 0, 2, 1, back );
         if( back[ 0 ] != AST__BAD || back[ 1 ] != AST__BAD ) {
            fail( test, "a bad output position gives a good input position" );
         }
      }

/* The first coefficients of each pair are those of a linear function. */
      for( int i = 0; i < 4; i++ ) {
         for( int j = 0; j < 4; j++ ) {
            double x = 40.0*i/3.0;
            double y = 20.0*j/3.0;
            cu[ i*4 + j ] = s*( x + 0.3*y + 1.0E-3*i*i );
            cv[ i*4 + j ] = s*( y - 0.3*x + 2.0E-3*i*j );
         }
      }
      snprintf( test, sizeof( test ), "SplineMap scaled by %g", s );
      checkinverse( test, (AstMapping *)
                    astSplineMap( 4, 4, 4, 4, knotx, knoty, cu, cv,
                                  "InvNiter=20,InvTol=1.0E-10" ) );
   }
}

/* If the outputs of a PolyMap are not independent, its Jacobian is singular
   everywhere, and no position has an inverse. */
static void testdependent( void ) {
   static const double scales[] = { 1.0, 1.0E-6, 1.0E-20, 1.0E-120, 1.0E120 };
   char test[ 100 ];

   for( int n = 2; n <= 4; n++ ) {
      for( size_t is = 0; is < sizeof( scales )/sizeof( scales[ 0 ] ); is++ ) {
         double coeffs[ 4*4*6 ], in[ 4 ], out[ 4 ], back[ 4 ];
         double *c = coeffs;
         int ngood = 0;

/* The last output is the sum of the others. */
         for( int i = 0; i < n; i++ ) {
            for( int j = 0; j < n; j++ ) {
               double v = ( j == i ) ? 0.7 : 0.1*( j + 1 );
               if( i == n - 1 ) {
                  v = 0.0;
                  for( int k = 0; k < n - 1; k++ ) {
                     v += ( j == k ) ? 0.7 : 0.1*( j + 1 );
                  }
               }
               *(c++) = v*scales[ is ];
               *(c++) = i + 1;
               for( int k = 0; k < n; k++ ) *(c++) = ( k == j );
            }
            in[ i ] = 3.0 + i;
         }
         AstPolyMap *map = astPolyMap( n, n, n*n, coeffs, 0, NULL,
                                       "IterInverse=1" );
         astTranN( map, 1, n, 1, in, 1, n, 1, out );
         astTranN( map, 1, n, 1, out, 0, n, 1, back );
         for( int i = 0; i < n; i++ ) if( back[ i ] != AST__BAD ) ngood++;
         if( ngood ) {
            snprintf( test, sizeof( test ), "Dependent %d-D PolyMap scaled by %g",
                      n, scales[ is ] );
            fail( test, "there is an inverse position" );
         }
      }
   }
}

/* The Jacobian of this ChebyMap is singular at the middle of its box, where
   the iterative inverse starts. That must be recognised whatever the ratio
   between the units of the two outputs. */
static void testchebymap( void ) {
   double lbnd[ 2 ] = { 0.0, 0.0 };
   double ubnd[ 2 ] = { 40.0, 20.0 };
   double in[ 2 ] = { 33.0, 17.0 };
   char test[ 100 ];

   for( int k = 1; k <= 12; k++ ) {
      double coeffs[] = { 0.3, 1.0, 1.0, 0.0,
                          0.7, 1.0, 0.0, 1.0,
                         -0.1, 1.0, 2.0, 0.0,
                          0.3*k, 2.0, 1.0, 0.0,
                          0.7*k, 2.0, 0.0, 1.0,
                         -0.1*k, 2.0, 0.0, 2.0 };
      double out[ 2 ], back[ 2 ], out2[ 2 ];
      AstChebyMap *map = astChebyMap( 2, 2, 6, coeffs, 0, NULL, lbnd, ubnd,
                                      NULL, NULL, "IterInverse=1,"
                                      "NiterInverse=50,TolInverse=1.0E-10" );
      astTranN( map, 1, 2, 1, in, 1, 2, 1, out );
      astTranN( map, 1, 2, 1, out, 0, 2, 1, back );
      astTranN( map, 1, 2, 1, back, 1, 2, 1, out2 );
      snprintf( test, sizeof( test ), "ChebyMap with output 2 scaled by %d", k );
      if( back[ 0 ] == AST__BAD || back[ 1 ] == AST__BAD ) {
         fail( test, "the inverse was not found" );
      } else if( !( fabs( out2[ 0 ] - out[ 0 ] ) <= 1.0E-8 ) ||
                 !( fabs( out2[ 1 ] - out[ 1 ] ) <= 1.0E-8*k ) ) {
         fail( test, "the inverse is wrong" );
      }
   }
}

/* Flux is conserved by multiplying by the determinant of the matrix that
   relates the two grids, which is tiny if one is much finer than the other. */
static void testflux( void ) {
   static const double scales[] = { 1.0, 1.0E-3, 1.0E-7, 1.0E-9 };
   enum { NFINE = 8*8*8, NCOARSE = 41*41*41 };
   int lfine[ 3 ] = { 1, 1, 1 };
   int ufine[ 3 ] = { 8, 8, 8 };
   int lcoarse[ 3 ] = { -20, -20, -20 };
   int ucoarse[ 3 ] = { 20, 20, 20 };
   static double fine[ NFINE ], coarse[ NCOARSE ], weights[ NCOARSE ];
   char test[ 100 ];

   for( size_t is = 0; is < sizeof( scales )/sizeof( scales[ 0 ] ); is++ ) {
      double s = scales[ is ];
      double matrix[ 9 ] = { 0.8*s, 0.6*s, 0.0, -0.6*s, 0.8*s, 0.0, 0.0, 0.0, s };
      double worst = 0.0;
      int64_t nused = 0;
      int ngood = 0;

/* The shift puts the fine pixels on both sides of a boundary between two
   coarse pixels. */
      double shift[ 3 ] = { 0.5, 0.5, 0.0 };
      AstCmpMap *map = astCmpMap( astMatrixMap( 3, 3, 0, matrix, " " ),
                                  astShiftMap( 3, shift, " " ), 1, " " );

/* A coarse pixel has the volume of 1/s**3 fine pixels, so has that many
   times the value of each. */
      snprintf( test, sizeof( test ), "astRebinSeq with a scale of %g", s );
      for( int i = 0; i < NFINE; i++ ) fine[ i ] = 1.0;
      astRebinSeqD( map, 0.0, 3, lfine, ufine, fine, NULL, AST__NEAREST, NULL,
                    AST__REBININIT | AST__REBINEND | AST__CONSERVEFLUX, 0.1,
                    100, AST__BAD, 3, lcoarse, ucoarse, lfine, ufine, coarse,
                    NULL, weights, &nused );
      if( !astOK ) {
         astClearStatus;
         fail( test, "flux could not be conserved" );
      } else {
         for( int i = 0; i < NCOARSE; i++ ) {
            if( coarse[ i ] != AST__BAD ) {
               double error = fabs( coarse[ i ]*s*s*s - 1.0 );
               if( !( error <= worst ) ) worst = error;
               ngood++;
            }
         }
         if( !ngood || !( worst <= 1.0E-6 ) ) fail( test, "flux is wrong" );
      }

/* In the other direction, a fine pixel has s**3 of the value of the coarse
   pixel that it falls in. */
      snprintf( test, sizeof( test ), "astResample with a scale of %g", s );
      for( int i = 0; i < NCOARSE; i++ ) coarse[ i ] = 1.0;
      astInvert( map );
      astResampleD( map, 3, lcoarse, ucoarse, coarse, NULL, AST__NEAREST, NULL,
                    NULL, AST__CONSERVEFLUX, 0.1, 100, AST__BAD, 3, lfine,
                    ufine, lfine, ufine, fine, NULL );
      if( !astOK ) {
         astClearStatus;
         fail( test, "flux could not be conserved" );
      } else {
         worst = 0.0;
         for( int i = 0; i < NFINE; i++ ) {
            double error = fabs( fine[ i ]/( s*s*s ) - 1.0 );
            if( !( error <= worst ) ) worst = error;
         }
         if( !( worst <= 1.0E-6 ) ) fail( test, "flux is wrong" );
      }
   }
}

/* A quadratic Mapping must be fitted exactly, whatever the size of the
   region and however far it is from the origin. */
static void testquadapprox( void ) {
   static const double sizes[] = { 10.0, 1.0E-3, 1.0E-6, 1.0E6 };
   static const double offsets[] = { 0.0, 10.0, 1.0E3, 1.0E4 };
   char test[ 100 ];

   for( int k = 0; k < 16; k++ ) {
      double h = sizes[ k/4 ];
      double x0 = h*offsets[ k % 4 ];
      double y0 = -0.5*x0;
      double lbnd[ 2 ] = { x0 - h, y0 - h };
      double ubnd[ 2 ] = { x0 + h, y0 + h };
      double shift[ 2 ] = { -x0, -y0 };
      double coeffs[] = { 1.0/h, 1.0, 1.0, 0.0,
                          0.2/h, 1.0, 0.0, 1.0,
                          0.1/( h*h ), 1.0, 2.0, 0.0,
                          1.0/h, 2.0, 0.0, 1.0,
                          0.1/( h*h ), 2.0, 1.0, 1.0,
                          0.3/( h*h ), 2.0, 0.0, 2.0 };
      double fit[ 12 ], rms, worst = 0.0;
      AstCmpMap *map = astCmpMap( astShiftMap( 2, shift, " " ),
                                  astPolyMap( 2, 2, 6, coeffs, 0, NULL, " " ),
                                  1, " " );

      snprintf( test, sizeof( test ), "astQuadApprox over %g at %g", h, x0 );
      if( !astQuadApprox( map, lbnd, ubnd, 10, 10, fit, &rms ) ) {
         fail( test, "there is no fit" );
         continue;
      }
      for( int i = 0; i < 25; i++ ) {
         double in[ 2 ], out[ 2 ];
         in[ 0 ] = x0 + 0.5*h*( i % 5 - 2 );
         in[ 1 ] = y0 + 0.5*h*( i/5 - 2 );
         astTranN( map, 1, 2, 1, in, 1, 2, 1, out );
         for( int j = 0; j < 2; j++ ) {
            const double *f = fit + 6*j;
            double error = fabs( f[ 0 ] + f[ 1 ]*in[ 0 ] + f[ 2 ]*in[ 1 ] +
                                 f[ 3 ]*in[ 0 ]*in[ 1 ] +
                                 f[ 4 ]*in[ 0 ]*in[ 0 ] +
                                 f[ 5 ]*in[ 1 ]*in[ 1 ] - out[ j ] );
            if( !( error <= worst ) ) worst = error;
         }
      }
      if( !( worst <= 1.0E-6 ) ) fail( test, "the fit is wrong" );
      if( !( rms <= 1.0E-6 ) ) fail( test, "the RMS residual is wrong" );
   }
}

int main( void ) {
   int status = 0;
   astWatch( &status );

   testunits();
   testextra();
   testtilted();
   testfixtures();
   testsimplify();
   testcancel();
   testrotation();
   testconstant();
   testcolumns();
   testzeros();
   testsingular();
   testiterative();
   testdependent();
   testchebymap();
   testflux();
   testquadapprox();

   if( !astOK ) {
      fprintf( stderr, "Unexpected AST error %d\n", status );
      failures++;
   }
   if( failures ) {
      fprintf( stderr, "%d matrix inversion tests failed\n", failures );
      return 1;
   }
   puts( "All matrix inversion tests passed" );
   return 0;
}
