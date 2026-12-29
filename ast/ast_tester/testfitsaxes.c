/*
*  Name:
*     testfitsaxes

*  Purpose:
*     Check that a FITS-WCS header gives the right world coordinates,
*     whatever the number, order and units of the axes.

*  Description:
*     A FITS-WCS header has as many pixel axes as world axes. A FrameSet
*     may have fewer: an image of a slit has two pixel axes and three world
*     axes, and any pixel axis may feed any number of the world axes. This
*     program creates FrameSets of this and other kinds, writes each one to a
*     FITS-WCS header, reads the header back, and checks that this gives the
*     world coordinates that the original FrameSet gives, at positions spread
*     over the array. It also checks that the world coordinates give the
*     original positions. The cases are:
*
*       - Images, slits and spectra that are slices through a cube, and
*         arrays that have an axis with a single pixel. The world coordinate
*         axes may each depend on several pixel axes, or be constant. In some
*         cases, the values of keywords in the header are also checked.
*       - Images from two real slit spectrometers, and the example files that
*         describe an array with fewer pixel axes than world axes.
*       - Axes on which the change in value from one pixel to the next is not
*         much larger than the rounding error in the value.
*       - Spectral axes that are linear in the quantity described or in
*         another one, with values that are very small or very large in the
*         units used, a spectral axis that is not quite linear, and spectra
*         in which the number of channels is not known.
*       - Axes that can only be described by a look-up table ("-TAB"), with
*         every order of the pixel and world coordinate axes.
*       - A logarithmic axis.
*       - Mappings that are linear along each pixel axis, but in which the
*         effect of one axis depends on the position on another. These must
*         not be written, unless the effect is too small to matter.
*       - Maps of the whole sky in which the coordinate system has been
*         changed. The celestial coordinates at one edge of the map are also
*         those at another edge.
*       - Maps of the whole sky in the HPX projection, in which the edges of
*         the polar facets pass through many of the pixel positions, with and
*         without the size of the map.
*       - Images in every projection, with the reference point at a pole or
*         elsewhere, that cover 20 degrees or the whole sky. The LONPOLE and
*         LATPOLE keywords must be written only if they are needed.
*       - Images with the reference point very close to a pole, in projections
*         that are not symmetrical about it. The orientation can then only be
*         described by LONPOLE.
*       - Images in which projection parameters shift the fiducial point, whose
*         celestial coordinates are the CRVAL values.
*       - Arrays with a pixel axis that has no effect on the world
*         coordinates. These must not be written, since the matrix in the
*         header would be singular, unless the header shows that the axis has
*         a single pixel.
*
*     Finally, it checks the positions given by the header of an image with a
*     CAR projection that has a distant reference pixel, and so has to be
*     moved into the valid range of longitude, and of an image of the whole
*     sky, which must not be moved even if the header does not give its size.

*  Usage:
*     testfitsaxes [directory]
*
*     If a directory is given, each header is saved there in a file with type
*     ".head", with any look-up tables that it uses in a file with type
*     ".tab". The world coordinates that the headers should give are saved in
*     "headers.oracle", in the format of the transform oracles. The program
*     wcsdiff.py can then check that wcslib finds the same values.

*  Notes:
*     - This is a native C test with no Fortran original.
*     - Public C API only.
*/

#include <float.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "transform_oracle.h"

/* The most axes in any FrameSet used here, and the number of positions at
   which each one is checked. */
#define MXAX 4
#define NPOS 24

/* The largest acceptable error in a world coordinate value, as a fraction of
   the range of values in the array. A CRPIX value is written to the nearest
   millionth of a pixel, and most arrays have at least 30 pixels on an axis. */
#define TOL 1.0E-7

/* The same for a look-up table, which is accurate to about a tenth of a
   pixel. */
#define TABTOL 4.0E-3

/* The largest acceptable error in a pixel position found from the world
   coordinates, in pixels. The second value is for look-up tables. */
#define PIXTOL 1.0E-4
#define TABPIXTOL 1.0

/* The same two limits for the CSC projection. It is defined by one polynomial
   for each direction, and they are not exactly the inverse of each other. */
#define CSCTOL 1.0E-3
#define CSCPIXTOL 0.1

/* The rounding error allowed in a celestial position, in radians, and in any
   other value, as a fraction of the value. */
#define SKYERR 1.0E-12
#define ROUNDERR 1.0E-14

#define PI 3.1415926535897932

static int failures = 0;

/* The directory in which to save headers, and the file that holds the world
   coordinates that they should give. NULL if they are not to be saved. */
static const char *savedir = NULL;
static FILE *oracle = NULL;

static void fail( const char *test, const char *fmt, ... )
   __attribute__((format(printf, 2, 3)));
static void put( AstFitsChan *fc, const char *fmt, ... )
   __attribute__((format(printf, 2, 3)));

/* Report a failed test. */
static void fail( const char *test, const char *fmt, ... ) {
   va_list args;
   fprintf( stderr, "%s: ", test );
   va_start( args, fmt );
   vfprintf( stderr, fmt, args );
   va_end( args );
   fputc( '\n', stderr );
   failures++;
}

/* Append a card to a FitsChan. */
static void put( AstFitsChan *fc, const char *fmt, ... ) {
   char card[ 81 ];
   va_list args;
   va_start( args, fmt );
   vsnprintf( card, sizeof( card ), fmt, args );
   va_end( args );
   astPutFits( fc, card, 0 );
}

/* Read a FrameSet from a list of cards that ends with a NULL pointer. */
static AstFrameSet *readcards( const char *const cards[] ) {
   AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
   for( int i = 0; cards[ i ]; i++ ) astPutFits( fc, cards[ i ], 0 );
   astClear( fc, "Card" );
   return (AstFrameSet *) astRead( fc );
}

/* The Mapping from pixel to world coordinates. */
static AstMapping *mapping( AstFrameSet *fs ) {
   return astGetMapping( fs, AST__BASE, AST__CURRENT );
}

/* A FrameSet in which "map" goes from pixel coordinates to "frame". */
static AstFrameSet *frameset( AstMapping *map, AstFrame *frame ) {
   AstFrameSet *fs = astFrameSet( astFrame( astGetI( map, "Nin" ),
                                            "Domain=GRID" ), " " );
   astAddFrame( fs, AST__BASE, map, frame );
   return fs;
}

/* Create an array with "nax" axes from one that has "nin" axes. Axis
   "source[j]" of the new array (one based) is used as axis "j" of the original
   array (zero based). If that is zero, the original array is at position
   "pixel[j]" on the axis. An axis of the new array that is not used has no
   effect on the world coordinates. */
static AstFrameSet *slice( AstFrameSet *fs, int nax, const int source[],
                           const double pixel[] ) {
   int nin = astGetI( fs, "Nin" );
   int inperm[ MXAX ], outperm[ MXAX ];
   for( int i = 0; i < nax; i++ ) inperm[ i ] = -1;
   for( int j = nin - 1; j >= 0; j-- ) {
      outperm[ j ] = source[ j ] ? source[ j ] : -( j + 1 );
      if( source[ j ] ) inperm[ source[ j ] - 1 ] = j + 1;
   }
   AstPermMap *pm = astPermMap( nax, inperm, nin, outperm, pixel, " " );
   return frameset( (AstMapping *) astCmpMap( pm, mapping( fs ), 1, " " ),
                    astGetFrame( fs, AST__CURRENT ) );
}

/* Find the dimensions of an array created by "slice". An axis that is not
   used has a single pixel. */
static void slicedim( int nax, int nin, const int source[], const int full[],
                      int dim[] ) {
   for( int i = 0; i < nax; i++ ) dim[ i ] = 1;
   for( int j = 0; j < nin; j++ ) {
      if( source[ j ] ) dim[ source[ j ] - 1 ] = full[ j ];
   }
}

/* The rounding error to allow in the values on an axis, none of which are
   larger than "value". A velocity is found from the ratio of two frequencies,
   so its error depends on the speed of light. */
static double rounding( AstFrame *frame, int axis, double value ) {
   char attr[ 20 ];
   snprintf( attr, sizeof( attr ), "Domain(%d)", axis );
   const char *domain = astGetC( frame, attr );
   if( !strcmp( domain, "SKY" ) ) return SKYERR;
   if( !strcmp( domain, "SPECTRUM" ) ) {
      snprintf( attr, sizeof( attr ), "Unit(%d)", axis );
      const char *unit = astGetC( frame, attr );
      if( !strcmp( unit, "" ) ) value += 1.0;
      if( !strcmp( unit, "m/s" ) ) value += 3.0E8;
      if( !strcmp( unit, "km/s" ) ) value += 3.0E5;
   }
   return ROUNDERR*value;
}

/* Write a FrameSet that describes an array with the given dimensions to a
   FITS-WCS header. A negative dimension is not included in the header, so that
   the length of the axis is not known. If a dimension is zero, the array has
   only the axes before that one: the header gives the number of them as the
   value of NAXIS, and has no NAXISi keywords for the others. Return NULL if
   the FrameSet is not written. */
static AstFitsChan *writeheader( const char *test, AstFrameSet *fs,
                                 const int dim[], int table ) {
   AstFitsChan *fc = astFitsChan( NULL, NULL, "Encoding=FITS-WCS,TabOK=%d",
                                  table );
   int nin = astGetI( fs, "Nin" );
   int naxis = 0;
   while( naxis < nin && dim[ naxis ] ) naxis++;
   if( naxis < nin ) put( fc, "NAXIS   = %d", naxis );
   for( int i = 0; i < naxis; i++ ) {
      if( dim[ i ] > 0 ) put( fc, "NAXIS%d  = %d", i + 1, dim[ i ] );
   }
   int nwrite = astWrite( fc, fs );
   if( !astOK ) {
      astClearStatus;
      fail( test, "astWrite reported an error" );
      return NULL;
   }
   return nwrite ? fc : NULL;
}

/* Open a file in the directory in which headers are saved. */
static FILE *savefile( const char *name, const char *type ) {
   char path[ 512 ];
   snprintf( path, sizeof( path ), "%s/%s.%s", savedir, name, type );
   FILE *fd = fopen( path, "w" );
   if( !fd ) fail( name, "cannot write the file %s", path );
   return fd;
}

/* Save a header in a file. */
static void saveheader( const char *test, AstFitsChan *fc ) {
   char card[ 81 ];
   FILE *fd = savefile( test, "head" );
   if( !fd ) return;
   astClear( fc, "Card" );
   while( astFindFits( fc, "%f", card, 1 ) ) fprintf( fd, "%s\n", card );
   fprintf( fd, "END\n" );
   fclose( fd );
}

/* Save the look-up tables used by a header in a file. They are all in one FITS
   extension. The first line is the name of the extension. After that there are
   two lines for each column of the table. The first holds the name of the
   column and the dimensions of the array in it (the one that varies fastest is
   first), and the second holds the values in the array. */
static void savetables( const char *test, AstKeyMap *tables ) {
   AstFitsTable *table = NULL;
   char text[ 40 ];
   FILE *fd = savefile( test, "tab" );
   if( !fd ) return;
   astMapGet0A( tables, astMapKey( tables, 0 ), &table );
   fprintf( fd, "%s\n", astMapKey( tables, 0 ) );
   for( int i = 1; i <= astGetI( table, "Ncolumn" ); i++ ) {
      int ndim, dims[ 3 ], nval = 1;
      const char *name = astColumnName( table, i );
      astColumnShape( table, name, 3, &ndim, dims );
      fprintf( fd, "%s", name );
      for( int j = 0; j < ndim; j++ ) {
         fprintf( fd, " %d", dims[ j ] );
         nval *= dims[ j ];
      }
      double *values = astMalloc( sizeof( *values )*(size_t) nval );
      astGetColumnData( table, name, AST__NANF, AST__NAN,
                        sizeof( *values )*(size_t) nval, values, &nval );
      for( int j = 0; j < nval; j++ ) {
         oracle_format_double( text, sizeof( text ), values[ j ] );
         fprintf( fd, "%c%s", j ? ' ' : '\n', text );
      }
      fputc( '\n', fd );
      values = astFree( values );
   }
   fclose( fd );
}

/* Save the world coordinates that a header should give. */
static void savevalues( const char *test, AstFrame *frame, int nax,
                        double in[][ NPOS ], double out[][ NPOS ] ) {
   char text[ 512 ];
   fprintf( oracle, "[%s.head  nin=%d nout=%d dir=forward]\n", test, nax,
            nax );
   if( !oracle_axes_line( frame, text, sizeof( text ) ) ) {
      fail( test, "cannot describe the axes" );
   }
   fprintf( oracle, "%s\n", text );
   for( int k = 0; k < NPOS; k++ ) {
      for( int i = 0; i < 2*nax; i++ ) {
         oracle_format_double( text, sizeof( text ),
                               ( i < nax ) ? in[ i ][ k ]
                                           : out[ i - nax ][ k ] );
         fprintf( oracle, " %s", text );
      }
      fprintf( oracle, "\n" );
   }
   fprintf( oracle, "\n" );
}

/* Check that the algorithm code in every CTYPE keyword is one that the
   FITS-WCS standard defines. In a code such as "-F2W", the two letters must be
   different. */
static void checkcodes( const char *test, AstFitsChan *fc, int nax ) {
   char keyword[ 20 ], *value;
   for( int i = 1; i <= nax; i++ ) {
      snprintf( keyword, sizeof( keyword ), "CTYPE%d", i );
      if( !astGetFitsS( fc, keyword, &value ) ) {
         fail( test, "there is no %s keyword", keyword );
      } else if( strlen( value ) == 8 && value[ 6 ] == '2' &&
                 value[ 5 ] == value[ 7 ] ) {
         fail( test, "%s has the value '%s'", keyword, value );
      }
   }
}

/* Write a FrameSet that describes an array with the given dimensions to a
   FITS-WCS header, read it back, and check that it gives the original world
   coordinates, and that they give the original pixel positions. The header may
   have the axes in a different order. Any pixel axis that the FrameSet does not
   have is given the value one. A look-up table is only used if "table" is
   non-zero. The largest acceptable error in a world coordinate is "tol" times
   the range of values on the axis, and in a pixel position it is "pixtol". A
   header that is only accurate to a small fraction of a pixel is not saved. */
static void checkwrite( const char *test, AstFrameSet *fs, const int dim[],
                        int table, double tol, double pixtol ) {
   double in[ MXAX ][ NPOS ], world[ MXAX ][ NPOS ];
   double want[ MXAX ][ NPOS ], got[ MXAX ][ NPOS ], pixel[ MXAX ][ NPOS ];
   double lo[ MXAX ], hi[ MXAX ], *ptr[ MXAX ];
   int nin = astGetI( fs, "Nin" );
   int nout = astGetI( fs, "Nout" );

   int nfail = failures;
   AstFitsChan *fc = writeheader( test, fs, dim, table );
   if( !fc ) {
      if( failures == nfail ) fail( test, "the FrameSet was not written" );
      return;
   }

/* Read the header, together with any tables. Reading removes the cards. */
   checkcodes( test, fc, nout );
   int saving = oracle && ( table || tol == TOL );
   if( saving ) saveheader( test, fc );
   AstKeyMap *tables = table ? astGetTables( fc ) : NULL;
   if( tables ) {
      if( saving ) savetables( test, tables );
      astPutTables( fc, tables );
   }
   astClear( fc, "Card" );
   AstFrameSet *fs2 = (AstFrameSet *) astRead( fc );
   if( !astOK || !fs2 || astGetI( fs2, "Nin" ) != nout ||
       astGetI( fs2, "Nout" ) != nout ) {
      astClearStatus;
      fail( test, "the header written cannot be read back" );
      return;
   }

/* Find the original world coordinates at a set of positions, and put them
   into the coordinate system and axis order that the header describes. */
   for( int i = 0; i < nout; i++ ) {
      lo[ i ] = 1.0;
      hi[ i ] = ( i < nin && dim[ i ] ) ? abs( dim[ i ] ) : 1.0;
      ptr[ i ] = in[ i ];
   }
   oracle_sample_points( nout, lo, hi, NPOS, ptr );
   astTranN( fs, NPOS, nin, NPOS, in[ 0 ], 1, nout, NPOS, world[ 0 ] );
   AstFrame *frame = astGetFrame( fs2, AST__CURRENT );
   AstFrameSet *cvt = astConvert( astGetFrame( fs, AST__CURRENT ), frame,
                                  " " );
   if( !cvt ) {
      fail( test, "the header describes a different coordinate system" );
      return;
   }
   astTranN( cvt, NPOS, nout, NPOS, world[ 0 ], 1, nout, NPOS, want[ 0 ] );

/* Compare them with the world coordinates found from the header, using the
   Mapping as it was read and then after it has been simplified. A header that
   uses a look-up table should give the values in the table, not the original
   ones, so save the values that AST finds from it. */
   AstMapping *map = mapping( fs2 );
   for( int simple = 0; simple < 2; simple++ ) {
      const char *form = simple ? " (simplified)" : "";
      if( simple ) map = astSimplify( map );
      astTranN( map, NPOS, nout, NPOS, in[ 0 ], 1, nout, NPOS, got[ 0 ] );
      if( saving && !simple ) {
         savevalues( test, frame, nout, in, table ? got : want );
      }
      for( int i = 0; i < nout; i++ ) {
         double worst = 0.0, big = 0.0;
         lo[ i ] = DBL_MAX;
         hi[ i ] = -DBL_MAX;
         for( int k = 0; k < NPOS; k++ ) {

/* A position that is undefined in the FrameSet, such as one in the corner of a
   map of the whole sky, must also be undefined in the header. */
            if( want[ i ][ k ] == AST__BAD && got[ i ][ k ] == AST__BAD ) {
               continue;
            }
            double error = fabs( astAxDistance( frame, i + 1, want[ i ][ k ],
                                                got[ i ][ k ] ) );
            if( !( error <= worst ) ) worst = error;
            lo[ i ] = fmin( lo[ i ], want[ i ][ k ] );
            hi[ i ] = fmax( hi[ i ], want[ i ][ k ] );
            big = fmax( big, fabs( want[ i ][ k ] ) );
         }
         if( !( worst <= tol*( hi[ i ] - lo[ i ] ) +
                         rounding( frame, i + 1, big ) ) ) {
            fail( test, "the header%s is wrong by %.2g on axis %d, which has a "
                  "range of %.2g", form, worst, i + 1, hi[ i ] - lo[ i ] );
         }
      }

/* The original world coordinates should give the original pixel positions. */
      if( !astGetI( map, "TranInverse" ) ) {
         fail( test, "the header%s has no inverse", form );
         continue;
      }
      astTranN( map, NPOS, nout, NPOS, want[ 0 ], 0, nout, NPOS, pixel[ 0 ] );
      for( int i = 0; i < nout; i++ ) {
         double worst = 0.0;
         for( int k = 0; k < NPOS; k++ ) {
            if( want[ 0 ][ k ] == AST__BAD ) continue;
            double error = fabs( pixel[ i ][ k ] - in[ i ][ k ] );
            if( !( error <= worst ) ) worst = error;
         }
         if( !( worst <= pixtol ) ) {
            fail( test, "the inverse of the header%s is wrong by %.2g pixels on "
                  "axis %d", form, worst, i + 1 );
         }
      }
   }
}

/* Check that a FrameSet is not written. */
static void checkrefused( const char *test, AstFrameSet *fs, const int dim[] ) {
   if( writeheader( test, fs, dim, 0 ) ) {
      fail( test, "a header was written, which must be wrong" );
   }
}

/* A cube with celestial axes, a spectral axis and (if "nax" is 4) an axis for
   the Stokes parameters. If "tilted" is non-zero, the celestial axes are
   rotated and the spectral axis also varies along the first two pixel
   axes. */
static AstFrameSet *cube( int nax, int tilted, const char *ctype,
                          const char *cunit, double crval, double cdelt ) {
   AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
   put( fc, "CTYPE1  = 'RA---TAN'" );
   put( fc, "CTYPE2  = 'DEC--TAN'" );
   put( fc, "CTYPE3  = '%s'", ctype );
   put( fc, "CUNIT3  = '%s'", cunit );
   put( fc, "CRPIX1  = 20.5" );
   put( fc, "CRPIX2  = 15.5" );
   put( fc, "CRPIX3  = 5.0" );
   put( fc, "CRVAL1  = 150.125" );
   put( fc, "CRVAL2  = 32.25" );
   put( fc, "CRVAL3  = %.15G", crval );
   put( fc, "CDELT1  = -5.0E-5" );
   put( fc, "CDELT2  = 5.0E-5" );
   put( fc, "CDELT3  = %.15G", cdelt );
   if( tilted ) {
      put( fc, "PC1_1   = 0.8" );
      put( fc, "PC1_2   = -0.6" );
      put( fc, "PC2_1   = 0.6" );
      put( fc, "PC2_2   = 0.8" );
      put( fc, "PC3_1   = 0.5" );
      put( fc, "PC3_2   = 0.25" );
   }
   if( nax == 4 ) {
      put( fc, "CTYPE4  = 'STOKES'" );
      put( fc, "CRPIX4  = 1.0" );
      put( fc, "CRVAL4  = 1.0" );
      put( fc, "CDELT4  = 1.0" );
   }
   put( fc, "RADESYS = 'ICRS'" );
   put( fc, "SPECSYS = 'BARYCENT'" );
   put( fc, "RESTFRQ = 1.420405752E+09" );
   astClear( fc, "Card" );
   return (AstFrameSet *) astRead( fc );
}

/* Slices through a cube, some of which have an axis with a single pixel. The
   values on some world axes are constant, except for rounding errors. */
static void testslices( void ) {
   static const struct {
      const char *ctype, *cunit;
      double crval, cdelt;
   } spec[ 5 ] = { { "WAVE", "m", 6.563E-7, 2.5E-10 },
                   { "WAVE", "m", 1.2E-10, 1.0E-13 },
                   { "FREQ", "Hz", 1.42E9, 1.0E4 },
                   { "ENER", "J", 3.02675E-19, -1.153E-22 },
                   { "VRAD", "m/s", 7000.0, 500.0 } };
   static const struct {
      const char *name;
      int nax, source[ 4 ];
   } slices[ 14 ] = { { "cube", 3, { 1, 2, 3, 0 } },
                      { "image", 2, { 1, 2, 0, 0 } },
                      { "transposed-image", 2, { 2, 1, 0, 0 } },
                      { "long-slit", 2, { 1, 0, 2, 0 } },
                      { "long-slit-north", 2, { 0, 2, 1, 0 } },
                      { "slit", 1, { 1, 0, 0, 0 } },
                      { "slit-north", 1, { 0, 1, 0, 0 } },
                      { "spectrum", 1, { 0, 0, 1, 0 } },
                      { "image-unit3", 3, { 1, 2, 0, 0 } },
                      { "image-unit2", 3, { 1, 3, 0, 0 } },
                      { "image-unit1", 3, { 2, 3, 0, 0 } },
                      { "slit-unit2", 2, { 1, 0, 0, 0 } },
                      { "spectrum-unit1", 2, { 0, 0, 2, 0 } },
                      { "long-slit-unit34", 4, { 0, 2, 1, 0 } } };
   static const int cubedim[] = { 40, 30, 50 };
   static const double pixel[] = { 7.123, 12.456, 1.0, 1.0 };
   char test[ 100 ];

/* Use each spectral axis in a cube with three axes, and the first one in a
   cube with four. */
   for( int i = 0; i < 12; i++ ) {
      int n = i/2, tilted = i%2, nax = 3;
      if( n == 5 ) {
         n = 0;
         nax = 4;
      }
      astBegin;
      AstFrameSet *whole = cube( nax, tilted, spec[ n ].ctype, spec[ n ].cunit,
                                 spec[ n ].crval, spec[ n ].cdelt );

/* Take each slice, with the world axes in the original order and reversed. */
      for( int j = 0; j < 28; j++ ) {
         int reversed = j%2, dim[ MXAX ];
         const int *source = slices[ j/2 ].source;
         if( slices[ j/2 ].nax > nax ) continue;
         astBegin;
         AstFrameSet *fs = slice( whole, slices[ j/2 ].nax, source, pixel );
         slicedim( slices[ j/2 ].nax, 3, source, cubedim, dim );
         if( reversed ) {
            int perm[ 4 ];
            for( int k = 0; k < nax; k++ ) perm[ k ] = nax - k;
            astPermAxes( fs, perm );
         }
         snprintf( test, sizeof( test ), "%s-%s%d-%daxes%s%s",
                   slices[ j/2 ].name, spec[ n ].ctype, n, nax,
                   tilted ? "-tilted" : "", reversed ? "-reversed" : "" );
         checkwrite( test, fs, dim, 0, TOL, PIXTOL );
         astEnd;
      }
      astEnd;
   }
}

/* The headers of two slit spectrometers. Each describes three world axes, of
   which two change along the slit and one along the spectrum. */
static void testslits( void ) {

/* UIST on the United Kingdom Infrared Telescope. */
   static const char *const uist[] = {
      "CTYPE1  = 'WAVE    '", "CUNIT1  = 'um      '",
      "CTYPE2  = 'RA---TAN'", "CTYPE3  = 'DEC--TAN'",
      "CRVAL1  = 1.5225", "CDELT1  = -0.0002", "CRPIX1  = 512.5",
      "CRVAL2  = 145.7189803", "CDELT2  = 0.00003339", "CRPIX2  = 480.5",
      "CRVAL3  = 31.8414684", "CDELT3  = -0.00003339", "CRPIX3  = 480.5",
      "PC2_2   = -0.707107", "PC2_3   = -0.707107",
      "PC3_2   = 0.707107", "PC3_3   = -0.707107",
      "RADESYS = 'FK5     '", "EQUINOX = 2000.0", NULL };
   static const int uistdim[] = { 1024, 1024 };

/* ViSP on the Daniel K. Inouye Solar Telescope. */
   static const char *const visp[] = {
      "CTYPE1  = 'DEC--TAN'", "CTYPE2  = 'AWAV    '", "CTYPE3  = 'RA---TAN'",
      "CUNIT2  = 'nm      '",
      "CRVAL1  = -11.84301419340401", "CDELT1  = 8.27777777777777E-06",
      "CRPIX1  = 1177.644487725673",
      "CRVAL2  = 630.2051", "CDELT2  = 0.00162511509639976",
      "CRPIX2  = -23.0",
      "CRVAL3  = 209.0605605703389", "CDELT3  = 1.48372329380796E-05",
      "CRPIX3  = 538.5158798322228",
      "PC1_1   = 0.8902837701898194", "PC1_3   = 0.771966600043408",
      "PC3_1   = 0.2400175993721449", "PC3_3   = -0.8915165773587704",
      "LONPOLE = 180.0", "RADESYS = 'ICRS    '", NULL };
   static const int vispdim[] = { 2555, 976, 1 };

   static const int source[] = { 1, 2, 0 };
   static const double pixel[] = { 1.0, 1.0, 1.0 };

   astBegin;
   checkwrite( "uist", slice( readcards( uist ), 2, source, pixel ), uistdim,
               0, TOL, PIXTOL );
   checkwrite( "visp", slice( readcards( visp ), 2, source, pixel ), vispdim,
               0, TOL, PIXTOL );
   checkwrite( "visp-unit3", readcards( visp ), vispdim, 0, TOL, PIXTOL );
   astEnd;
}

/* The example files that describe an array with fewer pixel axes than world
   axes. AST adds the missing pixel axes when it reads the header of a spectrum
   that has WCSAXES = 3 and NAXIS = 1, so also check that FrameSet with only the
   pixel axis that the spectrum has. In degen1.ast, the symbol of the wavelength
   axis is a CTYPE value from a draft of FITS-WCS paper III. It is replaced here
   by the standard value, since wcslib does not accept it. */
static void testexamples( void ) {
   static const struct {
      const char *name, *file, *attributes;
      int dim[ 3 ];
   } example[ 3 ] = {
      { "ifu", "ifu.head", "", { 40, 20, 1 } },
      { "degen1", "wcsconv/inputs/degen1.ast", "Symbol(1)=WAVE",
        { 40, 20, 1 } },
      { "degen-wcsaxes", "wcsconv/inputs/degen-wcsaxes.head", "",
        { 1024, 1, 1 } } };
   static const int source[] = { 1, 0, 0 };
   static const double pixel[] = { 1.0, 1.0, 1.0 };
   const char *srcdir = getenv( "srcdir" ) ? getenv( "srcdir" ) : ".";

   for( int i = 0; i < 3; i++ ) {
      const char *test = example[ i ].name;
      AstChannel *ch;
      astBegin;
      if( strstr( example[ i ].file, ".head" ) ) {
         ch = (AstChannel *) astFitsChan( NULL, NULL,
                                          "SourceFile=%s/fixtures/%s", srcdir,
                                          example[ i ].file );
         astClear( ch, "Card" );
      } else {
         ch = astChannel( NULL, NULL, "SourceFile=%s/fixtures/%s", srcdir,
                          example[ i ].file );
      }
      AstFrameSet *fs = (AstFrameSet *) astRead( ch );
      if( fs ) {
         astSet( fs, "%s", example[ i ].attributes );
         checkwrite( test, fs, example[ i ].dim, 0, TOL, PIXTOL );
         if( astGetI( fs, "Nin" ) == 3 ) {
            checkwrite( "degen-wcsaxes-spectrum",
                        slice( fs, 1, source, pixel ), example[ i ].dim, 0,
                        TOL, PIXTOL );
         }
      } else {
         astClearStatus;
         fail( test, "the file cannot be read" );
      }
      astEnd;
   }
}

/* Check that a header has the values given by a list of cards. An element of
   the PC matrix may be missing if it has the default value. */
static void checkcards( const char *test, AstFitsChan *fc,
                        const char *const want[] ) {
   for( int i = 0; want[ i ]; i++ ) {
      char name[ 9 ];
      sscanf( want[ i ], "%8s", name );
      astClear( fc, "Card" );
      if( strchr( want[ i ], '\'' ) ) {
         char *text = " ", value[ 70 ] = "", target[ 70 ] = "";
         astGetFitsS( fc, name, &text );
         sscanf( text, "%69s", value );
         sscanf( strchr( want[ i ], '\'' ), "'%69[^ ']", target );
         if( strcmp( value, target ) ) {
            fail( test, "%s is '%s', but should be: %s", name, value, want[ i ] );
         }
      } else {
         double value, target;
         int row, col;
         sscanf( strchr( want[ i ], '=' ) + 1, "%lf", &target );
         if( !astGetFitsF( fc, name, &value ) ) {
            value = AST__BAD;
            if( sscanf( name, "PC%d_%d", &row, &col ) == 2 ) value = ( row == col );
         }
         if( !( fabs( value - target ) <= 1.0E-6*fabs( target ) + 1.0E-12 ) ) {
            fail( test, "%s is %.10G, but should be: %s", name, value, want[ i ] );
         }
      }
   }
}

/* The way in which a header describes the axes. There are several headers that
   give the right world coordinates for an array that has fewer pixel axes than
   world axes. These should be the ones that are easiest to use. */
static void testkeywords( void ) {

/* The wavelength varies across the sky, slowly and then rapidly. */
   static const char *const tilted[] = {
      "CTYPE1  = 'RA---TAN'", "CTYPE2  = 'DEC--TAN'", "CTYPE3  = 'WAVE    '",
      "CUNIT3  = 'nm      '",
      "CRPIX1  = 20.5", "CRPIX2  = 15.5", "CRPIX3  = 5.0",
      "CRVAL1  = 150.125", "CRVAL2  = 32.25", "CRVAL3  = 656.3",
      "CDELT1  = -5.0E-5", "CDELT2  = 5.0E-5", "CDELT3  = 0.25",
      "PC3_1   = 0.5", "PC3_2   = 0.25", NULL };
   static const char *const steep[] = {
      "CTYPE1  = 'WAVE    '", "CTYPE2  = 'RA---TAN'", "CTYPE3  = 'DEC--TAN'",
      "CUNIT1  = 'nm      '",
      "CRPIX1  = 20.5", "CRPIX2  = 15.5", "CRPIX3  = 5.0",
      "CRVAL1  = 656.3", "CRVAL2  = 150.125", "CRVAL3  = 32.25",
      "CDELT1  = 0.25", "CDELT2  = -5.0E-5", "CDELT3  = 5.0E-5",
      "PC1_1   = 5.0", "PC1_2   = 2.5", "PC1_3   = 1.0",
      "PC2_1   = 1.0", "PC2_2   = 0.0", "PC3_2   = 1.0", "PC3_3   = 0.0", NULL };

/* The energy is in joules, so its values are very small. The position at the
   middle pixel is equivalent to a tiny fraction of a pixel, so it should be
   written as zero. */
   static const char *const energy[] = {
      "CTYPE1  = 'POS     '", "CTYPE2  = 'ENER    '", "CUNIT2  = 'J       '",
      "CRPIX1  = 20.0", "CRPIX2  = 1.0",
      "CRVAL1  = 1.0E-10", "CRVAL2  = 3.0E-19",
      "CDELT1  = 0.5", "CDELT2  = -1.0E-22", NULL };

/* No axis depends on more than one other. */
   static const char *const plain[] = {
      "CTYPE1  = 'RA---TAN'", "CTYPE2  = 'DEC--TAN'", "CTYPE3  = 'FREQ    '",
      "CUNIT3  = 'Hz      '",
      "CRPIX1  = 20.5", "CRPIX2  = 15.5", "CRPIX3  = 5.0",
      "CRVAL1  = 150.125", "CRVAL2  = 32.25", "CRVAL3  = 1.42E+09",
      "CDELT1  = -5.0E-5", "CDELT2  = 5.0E-5", "CDELT3  = 1.0E+04", NULL };

/* The first pixel axis is a slit that is ten degrees or so from north, and is
   not quite perpendicular to the spectra. Refraction moves the spectra to the
   east as the wavelength increases. */
   static const char *const refraction[] = {
      "CTYPE1  = 'RA---TAN'", "CTYPE2  = 'DEC--TAN'", "CTYPE3  = 'WAVE    '",
      "CUNIT3  = 'nm      '",
      "CRPIX1  = 20.5", "CRPIX2  = 15.5", "CRPIX3  = 5.0",
      "CRVAL1  = 150.125", "CRVAL2  = 32.25", "CRVAL3  = 656.3",
      "CDELT1  = -5.0E-5", "CDELT2  = 5.0E-5", "CDELT3  = 0.25",
      "PC1_1   = 0.1", "PC1_2   = 0.05", "PC1_3   = 1.0",
      "PC2_1   = 1.0", "PC2_2   = 0.0", "PC2_3   = -0.1",
      "PC3_1   = 0.5", "PC3_2   = 1.0", "PC3_3   = 0.0", NULL };

/* The wavelength and position are slightly tilted. */
   static const char *const distance[] = {
      "CTYPE1  = 'WAVE    '", "CTYPE2  = 'POS     '", "CTYPE3  = 'DIST    '",
      "CUNIT1  = 'um      '",
      "CRPIX1  = 20.0", "CRPIX2  = 15.0", "CRPIX3  = 1.0",
      "CRVAL1  = 1.5", "CRVAL2  = 0.0", "CRVAL3  = 1.0",
      "CDELT1  = 4.0E-4", "CDELT2  = 0.5", "CDELT3  = 100.0",
      "PC1_3   = 2.0E-5", "PC2_1   = 1.0E-4", NULL };

   static const struct {
      const char *name;
      const char *const *cards;
      int nax, source[ 3 ];
      const char *want[ 8 ];
   } array[] = {

/* Only the wavelength changes along this spectrum, so it should be the first
   axis. No other world coordinate can be changed on its own without changing
   the position in the spectrum. */
      { "keys-spectrum", tilted, 1, { 0, 0, 1 },
        { "CTYPE1  = 'WAVE    '", "CTYPE2  = 'RA---TAN'",
          "CTYPE3  = 'DEC--TAN'", NULL } },
      { "keys-spectrum-unit13", tilted, 3, { 0, 0, 2 },
        { "CTYPE1  = 'RA---TAN'", "CTYPE2  = 'WAVE    '",
          "CTYPE3  = 'DEC--TAN'", NULL } },

/* A change in distance is exactly parallel to the first pixel axis of this
   image, but is equivalent to much less than a millionth of a pixel. */
      { "keys-distance", distance, 2, { 1, 2, 0 },
        { "CTYPE1  = 'WAVE    '", "CTYPE2  = 'POS     '",
          "CTYPE3  = 'DIST    '", NULL } },

/* The position on the sky should not depend on the third pixel axis, since the
   image does not have one. */
      { "keys-image", steep, 2, { 1, 2, 0 },
        { "CTYPE1  = 'RA---TAN'", "CTYPE2  = 'DEC--TAN'",
          "CTYPE3  = 'WAVE    '", "PC1_3   = 0.0", "PC2_3   = 0.0", NULL } },

/* The size of a pixel on an axis with a constant value is arbitrary. It should
   be simple, but the value must not be lost to rounding errors when the value
   at pixel zero is found. */
      { "keys-constant", plain, 2, { 1, 2, 0 },
        { "CTYPE3  = 'FREQ    '", "CRPIX3  = 1.0", "CRVAL3  = 1.41996E+09",
          "CDELT3  = 1.0", NULL } },
      { "keys-energy", energy, 1, { 1, 0 },
        { "CTYPE2  = 'ENER    '", "CRPIX1  = 20.0", "CRPIX2  = 1.0",
          "CRVAL1  = 0.0", "CRVAL2  = 3.0E-19", "CDELT2  = 3.0E-19", NULL } },

/* The pixel axis that is missing from the image of a slit is perpendicular to
   the slit, with the same pixel size. Right ascension increases to the left. */
      { "keys-slit-east", plain, 2, { 1, 0, 2 },
        { "CTYPE1  = 'RA---TAN'", "CTYPE3  = 'DEC--TAN'", "CDELT1  = -5.0E-5",
          "CDELT3  = 5.0E-5", NULL } },
      { "keys-slit-north", plain, 2, { 0, 1, 2 },
        { "CTYPE1  = 'DEC--TAN'", "CTYPE3  = 'RA---TAN'", "CDELT1  = 5.0E-5",
          "CDELT3  = -5.0E-5", NULL } },
      { "keys-refraction", refraction, 2, { 1, 2, 0 },
        { "CTYPE1  = 'DEC--TAN'", "CTYPE2  = 'WAVE    '",
          "CTYPE3  = 'RA---TAN'", "PC1_1   = 0.9950371902",
          "PC1_2   = 0.0", "PC1_3   = -0.09950371902", NULL } } };
   static const int full[] = { 40, 30, 50 };
   static const double pixel[] = { 7.123, 12.456, 1.0 };

   for( size_t i = 0; i < sizeof( array )/sizeof( *array ); i++ ) {
      const char *test = array[ i ].name;
      int dim[ 3 ];
      astBegin;
      AstFrameSet *fs = readcards( array[ i ].cards );
      slicedim( array[ i ].nax, astGetI( fs, "Nin" ), array[ i ].source, full,
                dim );
      fs = slice( fs, array[ i ].nax, array[ i ].source, pixel );
      checkwrite( test, fs, dim, 0, TOL, PIXTOL );
      AstFitsChan *fc = writeheader( test, fs, dim, 0 );
      if( fc ) checkcards( test, fc, array[ i ].want );
      astEnd;
   }
}

/* Arrays in which the change along a world axis from one pixel to the next is
   not much larger than the rounding errors in its values. */
static void testsmall( void ) {

/* The radio velocity, which is found from a frequency that changes by a few
   times its rounding error over the whole image. */
   static const char *const velocity[] = {
      "CTYPE1  = 'FREQ    '", "CTYPE2  = 'RA---TAN'", "CTYPE3  = 'DEC--TAN'",
      "CUNIT1  = 'Hz      '", "RESTFRQ = 1.420405752E+09",
      "CRPIX1  = 1.0", "CRPIX2  = 20.5", "CRPIX3  = 15.5",
      "CRVAL1  = 1.42E+09", "CRVAL2  = 150.125", "CRVAL3  = 32.25",
      "CDELT1  = 1.0E+04", "CDELT2  = -5.0E-5", "CDELT3  = 5.0E-5",
      "PC1_1   = 2.0E-12", "PC1_3   = 1.0", "PC2_1   = 1.0", "PC2_2   = 0.0",
      "PC3_2   = 1.0", "PC3_3   = 0.0", NULL };

/* The right ascension changes by a billionth of a pixel per channel. Positions
   within about 1.0E-11 degrees of the reference point are not distinguished
   from it when finding a pixel position. */
   static const char *const drift[] = {
      "CTYPE1  = 'RA---TAN'", "CTYPE2  = 'DEC--TAN'", "CTYPE3  = 'WAVE    '",
      "CUNIT3  = 'nm      '",
      "CRPIX1  = 250.0", "CRPIX2  = 1.0", "CRPIX3  = 1.0",
      "CRVAL1  = 150.125", "CRVAL2  = 32.25", "CRVAL3  = 656.3",
      "CDELT1  = -2.0E-4", "CDELT2  = 2.0E-4", "CDELT3  = 0.1",
      "PC1_1   = 1.0E-9", "PC1_2   = 1.0", "PC2_2   = 0.0", "PC2_3   = 1.0",
      "PC3_1   = 1.0", "PC3_3   = 0.0", NULL };

/* An interferometer image with pixels of a few micro-arcseconds. It is rotated
   by a small angle, so the change in right ascension along the second pixel
   axis is small, but is larger than its rounding error. */
   static const char *const vlbi[] = {
      "CTYPE1  = 'RA---SIN'", "CTYPE2  = 'DEC--SIN'", "CTYPE3  = 'FREQ    '",
      "CUNIT3  = 'Hz      '",
      "CRPIX1  = 20.5", "CRPIX2  = 15.5", "CRPIX3  = 1.0",
      "CRVAL1  = 150.125", "CRVAL2  = 32.25", "CRVAL3  = 2.3E+11",
      "CDELT1  = -1.0E-9", "CDELT2  = 1.0E-9", "CDELT3  = 1.0E+09",
      "PC1_2   = -1.0E-4", "PC2_1   = 1.0E-4", NULL };

/* Dates with a spacing of 2.2 microseconds. This is less than four times larger
   than the interval between numbers that can be told apart. In a spectrogram,
   there is a delay between one channel and the next. */
   static const char *dates[] = { "t=60000+2.55E-11*(y-1)" };
   static const char *pixels[] = { "y=1+(t-60000)/2.55E-11" };
   static const char *delayed[] = { "f=1.42E9+1E5*(x-1)",
                                    "t=60000+2.55E-11*(y-1+0.5*(x-1))" };
   static const char *undelayed[] = { "x=1+(f-1.42E9)/1E5",
                              "y=1+(t-60000)/2.55E-11-0.5*(x-1)" };

/* A wavelength that is linear in frequency and varies along both pixel axes, as
   do the dates. The rounding error in a date is equivalent to about a
   thousandth of a pixel. */
   static const char *const coupled[] = {
      "CTYPE1  = 'WAVE-F2W'", "CTYPE2  = 'MJD     '",
      "CUNIT1  = 'nm      '", "CUNIT2  = 'd       '",
      "CRPIX1  = 32.0", "CRPIX2  = 1.0", "CRVAL1  = 500.0", "CRVAL2  = 60000.0",
      "CDELT1  = 0.5", "CDELT2  = 1.0E-8",
      "PC1_2   = 0.1", "PC2_1   = 0.5", NULL };
   static const char *const wantcoupled[] = {
      "CTYPE1  = 'WAVE-F2W'", "CTYPE2  = 'MJD     '", NULL };

/* None of these should need a look-up table, even if one is allowed. */
   static const char *const linvrad[] = { "CTYPE3  = 'VRAD    '", NULL };
   static const char *const linmjd[] = { "CTYPE1  = 'MJD     '", NULL };

   static const int image[] = { 1, 2, 0 }, spectrum[] = { 1, 0, 0 };
   static const int dim[] = { 40, 30 }, nchan = 500, timedim[] = { 64, 100 };
   static const double pixel[] = { 1.0, 1.0, 1.0 };

   astBegin;
   AstFrameSet *fs = slice( readcards( velocity ), 2, image, pixel );
   astSet( fs, "System(1)=VRAD,Unit(1)=m/s" );
   checkwrite( "small-velocity", fs, dim, 0, TOL, PIXTOL );
   AstFitsChan *fc = writeheader( "small-velocity", fs, dim, 1 );
   if( fc ) checkcards( "small-velocity", fc, linvrad );
   checkwrite( "small-drift", slice( readcards( drift ), 1, spectrum, pixel ),
               &nchan, 0, TOL, 0.05 );
   checkwrite( "small-vlbi", slice( readcards( vlbi ), 2, image, pixel ), dim, 0,
               TOL, 10*PIXTOL );

   AstFrame *time = astFrame( 1, "Domain=MJD,Symbol(1)=MJD,Unit(1)=d" );
   fs = frameset( (AstMapping *) astMathMap( 1, 1, 1, dates, 1, pixels, " " ),
                  time );
   checkwrite( "small-time", fs, timedim + 1, 0, TOL, 0.5 );
   fc = writeheader( "small-time", fs, timedim + 1, 1 );
   if( fc ) checkcards( "small-time", fc, linmjd );
   AstFrame *freq = (AstFrame *) astSpecFrame( "System=FREQ,Unit=Hz" );
   fs = frameset( (AstMapping *) astMathMap( 2, 2, 2, delayed, 2, undelayed,
                                             " " ),
                  (AstFrame *) astCmpFrame( freq, time, " " ) );
   checkwrite( "small-spectrogram", fs, timedim, 0, TOL, 0.5 );

   fs = readcards( coupled );
   checkwrite( "small-coupled", fs, timedim, 0, 1.0E-4, 0.05 );
   fc = writeheader( "small-coupled", fs, timedim, 0 );
   if( fc ) checkcards( "small-coupled", fc, wantcoupled );
   astEnd;
}

/* A quadratic function of one variable. */
static AstMapping *quadratic( double c0, double c1, double c2 ) {
   double coeffs[] = { c0, 1.0, 0.0,
                       c1, 1.0, 1.0,
                       c2, 1.0, 2.0 };
   return (AstMapping *) astPolyMap( 1, 1, 3, coeffs, 0, NULL, "IterInverse=1,"
                                     "NiterInverse=20,TolInverse=1.0E-12" );
}

/* Spectral axes that describe one quantity and are linear in another. Each
   one is checked on its own, in a cube, and in an image across which the
   wavelength varies. */
static void testspectra( void ) {
   static const struct {
      const char *system, *unit;
   } spec[ 10 ] = { { "FREQ", "Hz" }, { "ENER", "J" }, { "WAVN", "1/m" },
                    { "WAVE", "m" }, { "AWAV", "m" }, { "VRAD", "m/s" },
                    { "VOPT", "km/s" }, { "ZOPT", " " }, { "BETA", " " },
                    { "VELO", "km/s" } };
   static const char *const linear[ 5 ] = { "FREQ", "WAVE", "AWAV", "VELO",
                                            "LOG" };
   static const double freq[ 3 ] = { 1.42E9, 5.0E14, 1.5E18 };
   static const char *const shape[ 3 ] = { "spectrum", "cube", "image" };
   static const int dim[] = { 40, 30, 100 };
   static const int source[] = { 1, 2, 0 }, skyaxes[] = { 1, 2 };
   static const double pixel[] = { 1.0, 1.0, 10.0 };
   static const double tilt[] = { 1.0, 0.0, 0.0,
                                  0.0, 1.0, 0.0,
                                  0.75, 0.25, 1.0 };
   static const char *fwd[] = { "s=exp(x)" };
   static const char *inv[] = { "x=log(s)" };
   char test[ 100 ];
   int out[ 3 ];

/* The celestial axes. */
   astBegin;
   AstFrameSet *whole = cube( 3, 0, "WAVE", "m", 1.0, 1.0 );
   AstFrame *sky = astPickAxes( astGetFrame( whole, AST__CURRENT ), 2, skyaxes,
                                NULL );
   AstMapping *skymap;
   astMapSplit( mapping( whole ), 2, skyaxes, out, &skymap );

   for( int i = 0; i < 10; i++ ) {
      for( int j = 0; j < 5; j++ ) {
         for( int k = 0; k < 9; k++ ) {
            double f0 = freq[ k/3 ];
            int uselog = !strcmp( linear[ j ], "LOG" );
            const char *system = uselog ? spec[ i ].system : linear[ j ];

/* Conversions between wavelength in air and in vacuum are only defined for
   visible light. A logarithmic axis cannot have negative values. */
            if( k/3 != 1 && ( !strcmp( system, "AWAV" ) ||
                              !strcmp( spec[ i ].system, "AWAV" ) ) ) continue;
            if( uselog && i > 4 ) continue;

/* Create a spectral Frame that describes the linear quantity, and find its
   values at the two ends of the spectrum. The source is at the reference
   position of the celestial axes, if there are any. */
            astBegin;
            AstSpecFrame *frame = astSpecFrame( "System=FREQ,Unit=Hz,"
                                                "StdOfRest=Bary,"
                                                "RestFreq=%.15G Hz", f0 );
            if( k%3 ) astSet( frame, "RefRA=10:00:30,RefDec=32:15:00" );
            AstSpecFrame *linframe = astCopy( frame );
            astSet( linframe, "System=%s", system );
            astClear( linframe, "Unit(1)" );
            double one = 1.0, last = dim[ 2 ];
            double ends[ 2 ] = { 1.001*f0, 1.06*f0 };
            astTran1( astConvert( frame, linframe, " " ), 2, ends, 1, ends );

/* Create the spectrum, then change it to describe the required quantity. */
            if( uselog ) {
               ends[ 0 ] = log( ends[ 0 ] );
               ends[ 1 ] = log( ends[ 1 ] );
            }
            AstMapping *map = (AstMapping *) astWinMap( 1, &one, &last, ends,
                                                        ends + 1, " " );
            if( uselog ) {
               map = (AstMapping *) astCmpMap( map, astMathMap( 1, 1, 1, fwd, 1,
                                                                inv, " " ),
                                               1, " " );
            }
            AstFrameSet *fs = frameset( map, (AstFrame *) linframe );
            astSet( fs, "System=%s", spec[ i ].system );
            astSet( fs, "Unit(1)=%s", spec[ i ].unit );

/* If required, use it as the spectral axis of a cube, and then take a slice
   that is not perpendicular to the spectral axis. */
            if( k%3 ) {
               map = (AstMapping *) astCmpMap( skymap, mapping( fs ), 0, " " );
               if( k%3 == 2 ) {
                  map = (AstMapping *) astCmpMap( astMatrixMap( 3, 3, 0, tilt,
                                                                " " ),
                                                  map, 1, " " );
               }
               fs = frameset( map, (AstFrame *) astCmpFrame( sky,
                                           astGetFrame( fs, AST__CURRENT ),
                                           " " ) );
               if( k%3 == 2 ) fs = slice( fs, 2, source, pixel );
            }

            snprintf( test, sizeof( test ), "%s-%s-%s-%.0EHz", shape[ k%3 ],
                      spec[ i ].system, linear[ j ], f0 );
            checkwrite( test, fs, ( k%3 ) ? dim : dim + 2, 0, TOL, PIXTOL );
            astEnd;
         }
      }
   }

/* A wavelength scale that departs from a straight line by a twentieth of a
   pixel is close enough to be written as linear. The header should still give
   the rest frame. */
   AstFrame *topo = (AstFrame *) astSpecFrame( "System=WAVE,Unit=nm,"
                                               "StdOfRest=Topo" );
   AstFrameSet *fs = frameset( quadratic( 500.0, 0.5, 1.0E-5 ), topo );
   checkwrite( "almost-linear", fs, dim + 2, 0, 1.0E-3, 0.1 );

/* The echo of a planetary radar. The range of frequencies is so small that
   the rounding errors in them are significant compared with the largest
   departure from a straight line that is usually allowed. The header should
   still use the original units. */
   static const double first = 1.0, last = 100.0;
   static const double lowfreq = 2.38E9, highfreq = 2.38E9 + 0.99;
   static const char *const radar[] = { "CTYPE1  = 'FREQ    '",
                                        "CUNIT1  = 'Hz      '",
                                        "SPECSYS = 'TOPOCENT'", NULL };
   topo = (AstFrame *) astSpecFrame( "System=FREQ,Unit=Hz,StdOfRest=Topo" );
   fs = frameset( (AstMapping *) astWinMap( 1, &first, &last, &lowfreq,
                                            &highfreq, " " ), topo );
   checkwrite( "narrow-spectrum", fs, dim + 2, 0, TOL, 1.0E-3 );
   AstFitsChan *fc = writeheader( "narrow-spectrum", fs, dim + 2, 0 );
   if( fc ) checkcards( "narrow-spectrum", fc, radar );

/* Images in which the value on the third world axis changes by about 1.0E-9
   (frequency) or 1.0E-10 (distance) of itself. A departure from a straight
   line of a few rounding errors is then about 1.0E-7 of the change in value.
   The axis should always be described as linear, and not by some algorithm that
   happens to fit as well. */
   static const char *const linfreq[] = { "CTYPE3  = 'FREQ    '", NULL };
   static const char *const lindist[] = { "CTYPE3  = 'DIST    '", NULL };
   for( int i = 0; i < 60; i++ ) {
      double change = pow( 10.0, -8.94 + 0.007*i );
      fs = cube( 3, 1, "FREQ", "Hz", 1.42E9, 1.42E9*change/27.5 );
      snprintf( test, sizeof( test ), "tiny-change-FREQ-%d", i );
      fc = writeheader( test, slice( fs, 2, source, pixel ), dim, 0 );
      if( fc ) checkcards( test, fc, linfreq );
      change = pow( 10.0, -10.2 + 0.007*i );
      fs = cube( 3, 1, "DIST", "m", 244.6, 244.6*change/27.5 );
      snprintf( test, sizeof( test ), "tiny-change-DIST-%d", i );
      fc = writeheader( test, slice( fs, 2, source, pixel ), dim, 0 );
      if( fc ) checkcards( test, fc, lindist );
   }

/* Radio spectra in which the frequency decreases from 1.4 GHz in steps of 10
   MHz. There are 100 channels, but if this is not known when the header is
   written then a larger number is assumed, and the frequency is not positive in
   some of those. The wavelength is infinite in one of them, and a velocity
   does not depend on the sign of the frequency. */
   static const int unknown[] = { -100 };
   static const double startfreq = 1.4E9, endfreq = 1.4E9 - 99.0E7;
   static const char *const widesys[] = { "WAVE", "VELO", "VOPT", "BETA" };
   for( int i = 0; i < 4; i++ ) {
      fs = frameset( (AstMapping *) astWinMap( 1, &first, &last, &startfreq,
                                               &endfreq, " " ),
                     (AstFrame *) astSpecFrame( "System=FREQ,Unit=Hz,"
                                                "StdOfRest=Topo,"
                                                "RestFreq=1.42E9 Hz" ) );
      astSet( fs, "System=%s", widesys[ i ] );
      snprintf( test, sizeof( test ), "wide-spectrum-%s", widesys[ i ] );
      checkwrite( test, fs, unknown, 0, TOL, PIXTOL );
   }

/* The same for cubes of unknown size, and slices through them, in which the
   spectral value changes along every pixel axis. */
   static const int smallcube[] = { -40, -30, -20 };
   for( int i = 0; i < 2; i++ ) {
      const char *ctype = i ? "FREQ-W2F" : "WAVE-F2W";
      fs = i ? cube( 3, 1, ctype, "Hz", 4.57E14, 4.0E12 )
             : cube( 3, 1, ctype, "m", 6.563E-7, 5.0E-9 );
      snprintf( test, sizeof( test ), "wide-cube-%s", ctype );
      checkwrite( test, fs, smallcube, 0, TOL, PIXTOL );
      snprintf( test, sizeof( test ), "wide-image-%s", ctype );
      checkwrite( test, slice( fs, 2, source, pixel ), smallcube, 0, TOL,
                  PIXTOL );
   }

/* The velocities in this cube differ by less than a millimetre per second, so
   the effect of rounding errors is not negligible. The header should not say
   that the velocity, which is linear in frequency, is related to frequency by
   a non-linear algorithm. */
   static const int shortcube[] = { 40, 30, 20 };
   static const char *const linvel[] = { "CTYPE3  = 'VRAD    '", NULL };
   fs = cube( 3, 1, "VRAD", "m/s", 1.5E6, 2.0E-6 );
   fc = writeheader( "tiny-velocity", fs, shortcube, 0 );
   if( fc ) checkcards( "tiny-velocity", fc, linvel );

/* The header of a cube with a single channel should still say that the
   wavelength is linear in frequency. */
   static const int onechan[] = { 40, 30, 1 };
   static const char *const f2w[] = { "CTYPE3  = 'WAVE-F2W'", NULL };
   fs = cube( 3, 0, "WAVE-F2W", "m", 6.563E-7, 2.5E-10 );
   checkwrite( "one-channel", fs, onechan, 0, TOL, PIXTOL );
   fc = writeheader( "one-channel", fs, onechan, 0 );
   if( fc ) checkcards( "one-channel", fc, f2w );
   astEnd;
}

/* Arrays in which a spectral axis, a simple axis or a pair of celestial axes
   can only be described by a look-up table. Use every order of the pixel axes
   and of the world axes. Each world axis varies along a different pixel axis,
   or is constant, or the two celestial axes both vary along the same pixel
   axis (as they do along a slit). */
static void testtables( void ) {
   static const struct {
      const char *name;
      int sky;
      const char *other;
   } tables[] = { { "spectrum-table", 0, "FREQ" }, { "simple-table", 0, "DIST" },
                  { "sky-table", 1, "" }, { "all-table", 1, "WAVE" } };
   static const int order[ 6 ][ 3 ] = { { 1, 2, 3 }, { 1, 3, 2 }, { 2, 1, 3 },
                                        { 2, 3, 1 }, { 3, 1, 2 }, { 3, 2, 1 } };
   static const int source[ 14 ][ 3 ] = { { 1, 2, 3 }, { 1, 3, 2 }, { 2, 1, 3 },
                                          { 2, 3, 1 }, { 3, 1, 2 }, { 3, 2, 1 },
                                          { 1, 2, 0 }, { 2, 1, 0 }, { 1, 0, 2 },
                                          { 2, 0, 1 }, { 0, 1, 2 }, { 0, 2, 1 },
                                          { 1, 1, 2 }, { 2, 2, 1 } };
   static const int full[] = { 60, 60, 100 };
   static const double pixel[] = { 15.0, 15.0, 15.0 };
   static const int skyaxes[] = { 1, 2 }, lastaxis = 3;
   char test[ 100 ];
   int out[ 3 ];

/* Separate the celestial and spectral axes of a cube. */
   astBegin;
   AstFrameSet *whole = cube( 3, 0, "FREQ", "Hz", 3.45E11, 1.0E7 );
   AstFrame *world = astGetFrame( whole, AST__CURRENT );
   AstFrame *linsky = astPickAxes( world, 2, skyaxes, NULL );
   AstFrame *spectrum = astPickAxes( world, 1, &lastaxis, NULL );
   AstMapping *linskymap, *linmap;
   astMapSplit( mapping( whole ), 2, skyaxes, out, &linskymap );
   astMapSplit( mapping( whole ), 1, &lastaxis, out, &linmap );

   for( int i = 0; i < 4; i++ ) {
      for( int j = 0; j < 14; j++ ) {

/* A pair of celestial axes cannot be described by a look-up table if one of
   them is constant. */
         if( tables[ i ].sky && !( source[ j ][ 0 ] && source[ j ][ 1 ] ) ) continue;

         for( int k = 0; k < 6; k++ ) {
            int dim[ 3 ], nax = ( j < 6 ) ? 3 : 2;
            astBegin;
            AstFrame *sky = linsky;
            AstFrame *other = astCopy( spectrum );
            AstMapping *skymap = linskymap;
            AstMapping *othermap = linmap;

/* Replace the celestial axes if they need a look-up table. The source is then
   taken to be at the position of the first pixel when the header is read. */
            if( tables[ i ].sky ) {
               sky = (AstFrame *) astSkyFrame( "System=ICRS" );
               skymap = (AstMapping *) astCmpMap( quadratic( 2.6, 1.0E-4, 1.0E-6 ),
                                                  quadratic( 0.5, 1.0E-4, 1.0E-6 ),
                                                  0, " " );
               astSetRefPos( (AstSpecFrame *) other, (AstSkyFrame *) sky,
                             2.600101, 0.500101 );
            }

/* Replace the other axis if it needs a look-up table. The name of a simple
   axis cannot have more than four characters, since "-TAB" is added to it in
   the header. The frequencies are so far below the default rest frequency that
   the corresponding velocities are all equal to the speed of light. */
            const char *type = tables[ i ].other;
            if( !strcmp( type, "DIST" ) ) {
               other = astFrame( 1, "Domain=DIST,Symbol(1)=DIST,Unit(1)=mm" );
               othermap = quadratic( 500.0, 0.5, 0.005 );
            } else if( !strcmp( type, "WAVE" ) ) {
               astSet( other, "System=WAVE,Unit(1)=nm" );
               othermap = quadratic( 500.0, 0.5, 0.005 );
            } else if( !strcmp( type, "FREQ" ) ) {
               astClear( other, "RestFreq" );
               othermap = quadratic( 1.0E6, 1.0E3, 10.0 );
            }

/* Put them together, with the axes in the required order. */
            AstFrameSet *fs = frameset( (AstMapping *) astCmpMap( skymap, othermap,
                                                                  0, " " ),
                                        (AstFrame *) astCmpFrame( sky, other,
                                                                  " " ) );
            fs = slice( fs, nax, source[ j ], pixel );
            slicedim( nax, 3, source[ j ], full, dim );
            astPermAxes( fs, order[ k ] );
            snprintf( test, sizeof( test ), "%s-%d%d%d-%d%d%d", tables[ i ].name,
                      source[ j ][ 0 ], source[ j ][ 1 ], source[ j ][ 2 ],
                      order[ k ][ 0 ], order[ k ][ 1 ], order[ k ][ 2 ] );
            checkwrite( test, fs, dim, 1, TABTOL, TABPIXTOL );
            astEnd;
         }
      }
   }

/* A spectrum with no celestial axes. */
   checkwrite( "spectrum-only-table",
               frameset( quadratic( 1.0E6, 1.0E3, 10.0 ),
                         (AstFrame *) astSpecFrame( "System=FREQ,Unit=Hz" ) ),
               full + 2, 1, TABTOL, TABPIXTOL );
   astEnd;
}

/* An array with one pixel axis and two world axes, of which the first is
   logarithmic. The inverse transformation finds the pixel position from both
   world coordinates. If the second is held fixed, the position is a linear
   function of the first, even though the first is not a linear function of
   position. */
static void testlog( void ) {
   static const char *fwd[] = { "d=exp(0.01*x)", "p=0.5*x" };
   static const char *inv[] = { "x=2*p*d/exp(0.02*p)" };
   static const char *const want[] = { "CTYPE1  = 'DIST-LOG'",
                                       "CTYPE2  = 'POS     '", NULL };
   static const int dim = 100;
   astBegin;
   AstFrameSet *fs = frameset( (AstMapping *) astMathMap( 1, 2, 2, fwd, 1, inv,
                                                          " " ),
                               astFrame( 2, "Domain=DIST-POS,Symbol(1)=DIST,"
                                         "Symbol(2)=POS" ) );
   checkwrite( "log-axis", fs, &dim, 0, TOL, PIXTOL );
   AstFitsChan *fc = writeheader( "log-axis", fs, &dim, 0 );
   if( fc ) checkcards( "log-axis", fc, want );
   astEnd;
}

/* An array with 1000 pixels on each of two axes, in which the first world
   coordinate is "x + k*( x - 500 )*( y - 500 )" and any others are linear. */
static AstFrameSet *crossterm( double k, int nout ) {
   char ufunc[ 100 ], xfunc[ 100 ];
   const char *fwd[] = { ufunc, "v=y", "w=x+2*y" };
   const char *inv[] = { xfunc, "y=v" };
   AstFrame *frame = NULL;
   snprintf( ufunc, sizeof( ufunc ), "u=x+%G*(x-500)*(y-500)", k );
   snprintf( xfunc, sizeof( xfunc ), "x=(u+500*%G*(v-500))/(1+%G*(v-500))", k,
             k );
   for( int i = 1; i <= nout; i++ ) {
      AstFrame *axis = astFrame( 1, "Domain=AX%d,Symbol(1)=AX%d", i, i );
      frame = frame ? (AstFrame *) astCmpFrame( frame, axis, " " ) : axis;
   }
   return frameset( (AstMapping *) astMathMap( 2, nout, nout, fwd, 2, inv, " " ),
                    frame );
}

/* Mappings that are linear along every line that is parallel to a pixel axis,
   but are not linear as a whole. */
static void testcross( void ) {
   static const int dim[] = { 1000, 1000 };
   static const int onerow[] = { 1000, 1 };
   static const int missing[] = { 1000, 0 };

/* The effect of one axis depends on the position on another. This changes the
   first world coordinate by up to 25 pixels. */
   astBegin;
   checkrefused( "cross-term", crossterm( 1.0E-4, 2 ), dim );
   checkrefused( "cross-term-3axes", crossterm( 1.0E-4, 3 ), dim );

/* It does not matter if the array has a single pixel on the other axis. This is
   so for an axis with an index larger than the value of NAXIS. */
   checkwrite( "cross-term-one-row", crossterm( 1.0E-4, 2 ), onerow, 0, TOL,
               PIXTOL );
   checkwrite( "cross-term-beyond-naxis", crossterm( 1.0E-4, 2 ), missing, 0,
               TOL, PIXTOL );

/* If the change is no more than 0.025 of a pixel, it can be ignored. */
   checkwrite( "small-cross-term", crossterm( 1.0E-7, 2 ), dim, 0, 1.0E-4,
               0.1 );
   checkwrite( "small-cross-term-3axes", crossterm( 1.0E-7, 3 ), dim, 0, 1.0E-4,
               0.1 );

/* An image slicer. Every 100 rows of the image show a different slit, and the
   slits are side by side, so the position along a slit increases with row
   number within each group of rows but then starts again. */
   static const char *fwd[] = { "slit=int((y-1)/100)+1" };
   static const char *inv[] = { "x", "y" };
   static const double matrix[] = { 1.0, 0.0, 0.0, 1.0, 0.0, 0.0 };
   AstMapping *slit[ 10 ];
   for( int i = 0; i < 10; i++ ) {
      double first[] = { 0.0, -100.0*i };
      double position[] = { 0.0, 0.0, 7.0*i };
      slit[ i ] = (AstMapping *) astCmpMap( astShiftMap( 2, first, " " ),
                                    astMatrixMap( 2, 3, 0, matrix, " " ), 1, " " );
      slit[ i ] = (AstMapping *) astCmpMap( slit[ i ],
                                    astShiftMap( 3, position, " " ), 1, " " );
   }
   checkrefused( "slicer", frameset( (AstMapping *) astSwitchMap(
                                        astMathMap( 2, 1, 1, fwd, 2, inv, " " ),
                                        NULL, 10, (void **) slit, " " ),
                                     astFrame( 3, " " ) ), dim );
   astEnd;
}

/* Maps of the whole sky, in each projection that can show it. The coordinate
   system is changed after the header has been read, so the header must describe
   the map with a new reference point and a new position for the pole. A map in
   most of these projections has the same celestial coordinates along its left
   and right edges, and the two can be confused because of rounding errors. That
   must not make the map appear to be distorted. */
static void testwholesky( void ) {
   static const struct {
      const char *name;
      double crpix[ 2 ];
      int dim[ 2 ];
   } map[] = {
      { "CYP", { 50.5, 25.5 }, { 100, 50 } },
      { "CEA", { 50.5, 25.5 }, { 100, 50 } },
      { "CAR", { 50.5, 25.5 }, { 100, 50 } },
      { "MER", { 50.5, 25.5 }, { 100, 50 } },
      { "SFL", { 50.5, 25.5 }, { 100, 50 } },
      { "PAR", { 50.5, 25.5 }, { 100, 50 } },
      { "MOL", { 50.5, 25.5 }, { 100, 50 } },
      { "AIT", { 50.5, 25.5 }, { 100, 50 } },
      { "HPX", { 50.5, 25.5 }, { 100, 50 } },
      { "ARC", { 50.5, 50.5 }, { 100, 100 } },
      { "ZEA", { 32.5, 32.5 }, { 64, 64 } },
      { "XPH", { 50.5, 50.5 }, { 100, 100 } },
      { "TSC", { 88.0, 38.0 }, { 100, 75 } },
      { "QSC", { 88.0, 38.0 }, { 100, 75 } } };
   static const double dec[] = { 0.0, 60.0 };
   char test[ 40 ];

   for( int i = 0; i < 28; i++ ) {
      const char *name = map[ i/2 ].name;
      snprintf( test, sizeof( test ), "wholesky-%s-dec%g", name, dec[ i%2 ] );
      astBegin;
      AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
      put( fc, "CTYPE1  = 'RA---%s'", name );
      put( fc, "CTYPE2  = 'DEC--%s'", name );
      put( fc, "RADESYS = 'ICRS'" );
      put( fc, "CRPIX1  = %.1f", map[ i/2 ].crpix[ 0 ] );
      put( fc, "CRPIX2  = %.1f", map[ i/2 ].crpix[ 1 ] );
      put( fc, "CRVAL1  = 120.0" );
      put( fc, "CRVAL2  = %.1f", dec[ i%2 ] );
      put( fc, "CDELT1  = -3.6" );
      put( fc, "CDELT2  = 3.6" );
      astClear( fc, "Card" );
      AstFrameSet *fs = (AstFrameSet *) astRead( fc );
      if( !fs ) {
         fail( test, "the header cannot be read" );
      } else {
         astSetC( fs, "System", "ECLIPTIC" );
         checkwrite( test, fs, map[ i/2 ].dim, 0, TOL, PIXTOL );
      }
      astEnd;
   }
}

/* Maps of the whole sky in the HPX projection. Near the poles the sky is cut
   into facets, whose edges are at 45 degrees to the pixel axes and pass through
   many pixel centres. A position on an edge has the same celestial coordinates
   as one on the edge of the next facet, and the two can be confused because of
   rounding errors. That must not make the map appear to be distorted. */
static void testfacets( void ) {
   static const int nfacet[] = { 4, 3 };
   static const double crval1[] = { 0.0, 180.0 };
   static const double matrix[] = { -1.0, 1.0 };
   char test[ 40 ];

   for( int i = 0; i < 16; i++ ) {
      int facets = nfacet[ i & 1 ];
      double lon = crval1[ ( i >> 1 ) & 1 ];
      int sized = ( i >> 2 ) & 1;
      int reversed = ( i >> 3 ) & 1;
      int dim[] = { sized ? 720 : -720, sized ? 360 : -360 };
      snprintf( test, sizeof( test ), "facets-%d-ra%g%s%s", facets, lon,
                reversed ? "-reversed" : "", sized ? "" : "-nosize" );
      astBegin;
      AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
      put( fc, "CTYPE1  = 'RA---HPX'" );
      put( fc, "CTYPE2  = 'DEC--HPX'" );
      put( fc, "RADESYS = 'ICRS'" );
      put( fc, "PV2_1   = %d", facets );
      put( fc, "PV2_2   = 3" );
      put( fc, "CRPIX1  = 360.5" );
      put( fc, "CRPIX2  = 180.5" );
      put( fc, "CRVAL1  = %.1f", lon );
      put( fc, "CRVAL2  = 0.0" );
      put( fc, "CDELT1  = -0.5" );
      put( fc, "CDELT2  = 0.5" );
      astClear( fc, "Card" );
      AstFrameSet *fs = (AstFrameSet *) astRead( fc );
      if( !fs ) {
         fail( test, "the header cannot be read" );
      } else {

/* Reverse the direction of longitude in half of them. */
         if( reversed ) {
            AstMatrixMap *mm = astMatrixMap( 2, 2, 1, matrix, " " );
            fs = frameset( (AstMapping *) astCmpMap( mapping( fs ), mm, 1, " " ),
                           astGetFrame( fs, AST__CURRENT ) );
         }
         checkwrite( test, fs, dim, 0, TOL, PIXTOL );
      }
      astEnd;
   }
}

/* Images in every projection, with and without the LONPOLE keyword. */
static void testprojections( void ) {

/* The projections and their parameters, with the native latitude of the
   reference point. */
   static const struct {
      const char *name;
      double theta0, pv[ 3 ];
   } proj[] = {
      { "AZP", 90.0, { 2.0, 0.0, 0.0 } }, { "TAN", 90.0, { 0.0, 0.0, 0.0 } },
      { "STG", 90.0, { 0.0, 0.0, 0.0 } }, { "SIN", 90.0, { 0.0, 0.0, 0.0 } },
      { "ARC", 90.0, { 0.0, 0.0, 0.0 } }, { "ZPN", 90.0, { 1.0, 0.0, 0.1 } },
      { "ZEA", 90.0, { 0.0, 0.0, 0.0 } }, { "AIR", 90.0, { 45.0, 0.0, 0.0 } },
      { "AZP", 90.0, { 2.0, 30.0, 0.0 } }, { "SZP", 90.0, { 2.0, 30.0, 60.0 } },
      { "SIN", 90.0, { 0.1, 0.2, 0.0 } }, { "XPH", 90.0, { 0.0, 0.0, 0.0 } },
      { "SZP", 90.0, { 2.0, 90.0, 60.0 } }, { "SZP", 90.0, { 2.0, 30.0, 90.0 } },
      { "CYP", 0.0, { 1.0, 0.7, 0.0 } }, { "CEA", 0.0, { 0.5, 0.0, 0.0 } },
      { "CAR", 0.0, { 0.0, 0.0, 0.0 } }, { "MER", 0.0, { 0.0, 0.0, 0.0 } },
      { "SFL", 0.0, { 0.0, 0.0, 0.0 } }, { "PAR", 0.0, { 0.0, 0.0, 0.0 } },
      { "MOL", 0.0, { 0.0, 0.0, 0.0 } }, { "AIT", 0.0, { 0.0, 0.0, 0.0 } },
      { "COP", 45.0, { 45.0, 25.0, 0.0 } }, { "COE", 45.0, { 45.0, 25.0, 0.0 } },
      { "COD", 45.0, { 45.0, 25.0, 0.0 } }, { "COO", 45.0, { 45.0, 25.0, 0.0 } },
      { "BON", 0.0, { 45.0, 0.0, 0.0 } }, { "PCO", 0.0, { 0.0, 0.0, 0.0 } },
      { "TSC", 0.0, { 0.0, 0.0, 0.0 } }, { "CSC", 0.0, { 0.0, 0.0, 0.0 } },
      { "QSC", 0.0, { 0.0, 0.0, 0.0 } }, { "HPX", 0.0, { 4.0, 3.0, 0.0 } } };

/* The latitude of the reference point. */
   static const double dec[] = { -90.0, -30.0, 60.0, 90.0 };

/* The size of a pixel in degrees, and whether LONPOLE is included with its
   default value (1) or another value (2). In the last form the coordinate
   system is changed after the header has been read, which changes the value of
   LONPOLE. */
   static const struct {
      const char *name;
      double pixel;
      int lonpole;
   } form[] = {
      { "small", 0.2, 0 }, { "wide", 3.6, 0 }, { "wide-default", 3.6, 1 },
      { "small-lonpole", 0.2, 2 }, { "wide-lonpole", 3.6, 2 },
      { "small-ecliptic", 0.2, 0 } };
   static const int dim[] = { 100, 100 };
   int nproj = sizeof( proj )/sizeof( *proj );
   char test[ 60 ];

   for( int i = 0; i < nproj*4*6; i++ ) {
      int iproj = i/24, idec = ( i/6 ) % 4, iform = i % 6;
      const char *name = proj[ iproj ].name;
      int cube = !strcmp( name + 1, "SC" ), csc = !strcmp( name, "CSC" );
      double lonpole = ( dec[ idec ] >= proj[ iproj ].theta0 ) ? 0.0 : 180.0;

/* If the reference point is at a celestial pole, but not at a native one, the
   default is the only possible value of LONPOLE. */
      if( form[ iform ].lonpole == 2 ) {
         if( fabs( dec[ idec ] ) == 90.0 && proj[ iproj ].theta0 != 90.0 ) {
            continue;
         }
         lonpole += 30.0;
      }

      astBegin;
      snprintf( test, sizeof( test ), "proj%d-%s-dec%g-%s", iproj + 1, name,
                dec[ idec ], form[ iform ].name );
      AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
      put( fc, "CTYPE1  = 'RA---%s'", name );
      put( fc, "CTYPE2  = 'DEC--%s'", name );
      put( fc, "RADESYS = 'ICRS'" );
      put( fc, "CRVAL1  = 120.0" );
      put( fc, "CRVAL2  = %.1f", dec[ idec ] );

/* The faces of a cube cover native longitudes from -45 to 315 degrees. */
      put( fc, "CRPIX1  = %.1f",
           ( cube && form[ iform ].pixel > 1.0 ) ? 88.0 : 40.5 );
      put( fc, "CRPIX2  = 45.5" );
      put( fc, "CDELT1  = %.1f", -form[ iform ].pixel );
      put( fc, "CDELT2  = %.1f", form[ iform ].pixel );
      for( int m = 0; m < 3; m++ ) {
         double pv = proj[ iproj ].pv[ m ];
         if( pv != 0.0 ) put( fc, "PV2_%d   = %.1f", m + 1, pv );
      }
      if( form[ iform ].lonpole ) put( fc, "LONPOLE = %.1f", lonpole );
      astClear( fc, "Card" );
      AstFrameSet *fs = (AstFrameSet *) astRead( fc );
      if( !fs ) {
         fail( test, "the header cannot be read" );
      } else {
         if( iform == 5 ) astSetC( fs, "System", "ECLIPTIC" );
         checkwrite( test, fs, dim, 0, csc ? CSCTOL : TOL,
                     csc ? CSCPIXTOL : PIXTOL );

/* The original header did not need LONPOLE and LATPOLE in the first two forms,
   so the new one does not need them either. */
         fc = writeheader( test, fs, dim, 0 );
         if( fc && iform < 2 && ( astTestFits( fc, "LONPOLE", NULL ) ||
                                  astTestFits( fc, "LATPOLE", NULL ) ) ) {
            fail( test, "the header has a LONPOLE or LATPOLE keyword" );
         }
      }
      astEnd;
   }
}

/* Images with the reference point at a pole of the native coordinates, and at or
   very close to a celestial pole. The native longitude of the celestial pole is
   the value of LONPOLE, but it cannot be found accurately by transforming the
   celestial pole. */
static void testnearpole( void ) {
   static const struct {
      const char *name, *pv[ 3 ];
   } proj[] = {
      { "AZP", { "PV2_1   = 2.0", "PV2_2   = 30.0" } },
      { "SZP", { "PV2_1   = 2.0", "PV2_2   = 30.0", "PV2_3   = 60.0" } },
      { "SIN", { "PV2_1   = 0.1", "PV2_2   = 0.2" } },
      { "XPH", { NULL } },
      { "CAR", { "PV1_0   = 1.0", "PV1_1   = 0.0", "PV1_2   = 90.0" } } };
   static const double distance[] = { 0.0, 1.0E-13, 1.0E-12, 1.0E-10, 1.0E-8,
                                      1.0E-6 };
   static const int dim[] = { 100, 100 };
   char test[ 60 ];

   for( int i = 0; i < 5*6*4; i++ ) {
      int iproj = i/24, idist = ( i/4 ) % 6, south = ( i/2 ) % 2;
      double dec = 90.0 - distance[ idist ];
      if( south ) dec = -dec;
      snprintf( test, sizeof( test ), "nearpole-%s-%s%.0E-%s", proj[ iproj ].name,
                south ? "south" : "north", distance[ idist ],
                ( i % 2 ) ? "lonpole" : "default" );
      astBegin;
      AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
      put( fc, "CTYPE1  = 'RA---%s'", proj[ iproj ].name );
      put( fc, "CTYPE2  = 'DEC--%s'", proj[ iproj ].name );
      put( fc, "RADESYS = 'ICRS'" );
      put( fc, "CRPIX1  = 40.5" );
      put( fc, "CRPIX2  = 45.5" );
      put( fc, "CRVAL1  = 120.0" );
      put( fc, "CRVAL2  = %.17g", dec );
      put( fc, "CDELT1  = -0.2" );
      put( fc, "CDELT2  = 0.2" );
      for( int m = 0; m < 3; m++ ) {
         if( proj[ iproj ].pv[ m ] ) put( fc, "%s", proj[ iproj ].pv[ m ] );
      }
      if( i % 2 ) put( fc, "LONPOLE = 50.0" );
      astClear( fc, "Card" );
      AstFrameSet *fs = (AstFrameSet *) astRead( fc );
      if( !fs ) {
         fail( test, "the header cannot be read" );
      } else {
         checkwrite( test, fs, dim, 0, TOL, PIXTOL );
      }
      astEnd;
   }
}

/* Images in which projection parameters for the longitude axis shift the
   fiducial point (the position given by the CRVAL values), before and after the
   coordinate system is changed. The orientation of a zenithal projection can
   usually be described by rotating the image about its reference pixel, but not
   if the fiducial point has been shifted. (Galactic coordinates are not used as
   their conversion matrix is only given to 12 decimal places, so it is not an
   exact rotation and no header can describe it to the accuracy tested here.) */
static void testfiducial( void ) {
   static const char *const proj[] = { "TAN", "SIN", "ARC", "ZEA", "STG", "SZP",
                                       "SFL", "CAR", "AIT" };
   static const struct {
      double phi0, theta0;
   } point[] = { { 0.0, 85.0 }, { 0.0, 60.0 }, { 20.0, 60.0 }, { -110.0, 35.0 } };
   static const char *const system[] = { "ICRS", "ECLIPTIC" };
   static const int dim[] = { 100, 100 };
   char test[ 60 ];

   for( int i = 0; i < 9*4*2; i++ ) {
      const char *name = proj[ i/8 ];
      double phi0 = point[ ( i/2 ) % 4 ].phi0;
      double theta0 = point[ ( i/2 ) % 4 ].theta0;
      snprintf( test, sizeof( test ), "fiducial-%s-%g-%g-%s", name, phi0, theta0,
                system[ i % 2 ] );
      astBegin;
      AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
      put( fc, "CTYPE1  = 'RA---%s'", name );
      put( fc, "CTYPE2  = 'DEC--%s'", name );
      put( fc, "RADESYS = 'ICRS'" );
      put( fc, "CRPIX1  = 40.5" );
      put( fc, "CRPIX2  = 45.5" );
      put( fc, "CRVAL1  = 120.0" );
      put( fc, "CRVAL2  = 25.0" );
      put( fc, "CDELT1  = -0.1" );
      put( fc, "CDELT2  = 0.1" );
      put( fc, "PV1_0   = 1.0" );
      put( fc, "PV1_1   = %.1f", phi0 );
      put( fc, "PV1_2   = %.1f", theta0 );
      if( !strcmp( name, "SZP" ) ) put( fc, "PV2_1   = 2.0" );
      put( fc, "LONPOLE = 180.0" );
      astClear( fc, "Card" );
      AstFrameSet *fs = (AstFrameSet *) astRead( fc );
      if( !fs ) {
         fail( test, "the header cannot be read" );
      } else {
         astSetC( fs, "System", system[ i % 2 ] );
         checkwrite( test, fs, dim, 0, TOL, PIXTOL );

/* The default value of LONPOLE depends on the native longitude of the fiducial
   point. FITS-WCS paper II gives a different default to the FITS Standard if
   this is not zero, so the header must give a value. */
         fc = writeheader( test, fs, dim, 0 );
         if( fc && phi0 != 0.0 && !astTestFits( fc, "LONPOLE", NULL ) ) {
            fail( test, "the header has no LONPOLE keyword" );
         }
      }
      astEnd;
   }
}

/* Images of a cube with an extra pixel axis that has no effect on the world
   coordinates. It has several pixels, or its length is not known. */
static void testunused( void ) {
   static const int source[] = { 1, 2, 0 };
   static const double pixel[] = { 7.123, 12.456, 1.0 };
   static const int several[] = { 40, 30, 50 };
   static const int unknown[] = { 40, 30, -1 };
   static const int missing[] = { 40, 30, 0 };

   astBegin;
   AstFrameSet *fs = slice( cube( 3, 0, "FREQ", "Hz", 1.42E9, 1.0E4 ), 3,
                            source, pixel );
   checkrefused( "unused-axis", fs, several );
   checkrefused( "unused-axis-length-unknown", fs, unknown );
   checkwrite( "unused-axis-beyond-naxis", fs, missing, 0, TOL, PIXTOL );
   astEnd;
}

/* Which headers show that a pixel axis with no NAXISi keyword has a single
   pixel. An axis with an index larger than the value of NAXIS does, but only if
   NAXIS gives the number of axes in the image. The header of a table does not
   say how many axes an image that is stored in it has. A FITS-CLASS header
   always describes three axes, whatever the value of NAXIS. The FrameSet
   written is that of an image which has a third pixel axis that has no effect,
   or that of a CLASS cube. */
static void testnaxis( void ) {
   static const struct {
      const char *name, *encoding, *card[ 5 ];
      int written;
   } header[] = {
      { "naxis-two", "FITS-WCS",
        { "NAXIS   = 2", "NAXIS1  = 40", "NAXIS2  = 30" }, 1 },
      { "naxis-two-extension", "FITS-WCS",
        { "XTENSION= 'IMAGE   '", "NAXIS   = 2", "NAXIS1  = 40",
          "NAXIS2  = 30" }, 1 },
      { "naxis-absent", "FITS-WCS", { "NAXIS1  = 40", "NAXIS2  = 30" }, 0 },
      { "naxis-zero", "FITS-WCS", { "NAXIS   = 0" }, 0 },
      { "naxis-three", "FITS-WCS",
        { "NAXIS   = 3", "NAXIS1  = 40", "NAXIS2  = 30" }, 0 },
      { "naxis-table", "FITS-WCS",
        { "XTENSION= 'BINTABLE'", "NAXIS   = 2", "NAXIS1  = 40",
          "NAXIS2  = 30" }, 0 },
      { "naxis-class", "FITS-CLASS", { "NAXIS   = 1", "NAXIS1  = 1024" }, 1 }
   };
   static const int source[] = { 1, 2, 0 };
   static const double pixel[] = { 7.123, 12.456, 1.0 };
   const char *srcdir = getenv( "srcdir" ) ? getenv( "srcdir" ) : ".";

   for( size_t i = 0; i < sizeof( header )/sizeof( *header ); i++ ) {
      const char *test = header[ i ].name;
      AstFrameSet *fs;
      astBegin;
      if( !strcmp( header[ i ].encoding, "FITS-CLASS" ) ) {
         AstFitsChan *in = astFitsChan( NULL, NULL, "SourceFile=%s/fixtures/"
                                        "wcsconv/inputs/class-sfl.head",
                                        srcdir );
         astClear( in, "Card" );
         fs = (AstFrameSet *) astRead( in );
      } else {
         fs = slice( cube( 3, 0, "FREQ", "Hz", 1.42E9, 1.0E4 ), 3, source,
                     pixel );
      }
      AstFitsChan *fc = astFitsChan( NULL, NULL, "Encoding=%s",
                                     header[ i ].encoding );
      for( int j = 0; header[ i ].card[ j ]; j++ ) {
         put( fc, "%s", header[ i ].card[ j ] );
      }
      int written = fs ? astWrite( fc, fs ) : -1;
      if( !astOK || written != header[ i ].written ) {
         astClearStatus;
         fail( test, "the FrameSet should%s be written",
               header[ i ].written ? "" : " not" );
      }
      astEnd;
   }
}

/* Images with a CAR projection and a distant reference pixel, so that the
   native longitude (the longitude relative to that of the reference pixel) is
   outside the range -180 to +180 degrees for which AST can use the projection.
   The reference pixel has to be moved by a number of complete turns. The
   native longitude may depend on any pixel axis, and any world axis may depend
   on the same pixel axes. The reference point is on the equator, so the
   longitude and latitude are the CRVAL values plus the change caused by the
   matrix. */
static void testcar( void ) {
   static const struct {
      const char *name;
      double crpix[ 3 ], pc[ 3 ][ 3 ];
   } image[] = {
      { "car", { -500.0, 3.0, 5.0 },
        { { 1.0, 0.0, 0.0 }, { 0.0, 1.0, 0.0 }, { 0.0, 0.0, 1.0 } } },
      { "car-tilted", { -500.0, 3.0, 5.0 },
        { { 0.984807753012208, -0.17364817766693, 0.0 },
          { 0.17364817766693, 0.984807753012208, 0.0 }, { 0.0, 0.0, 1.0 } } },
      { "car-transposed", { 3.0, -500.0, 5.0 },
        { { 0.0, -1.0, 0.0 }, { 1.0, 0.0, 0.0 }, { 0.0, 0.0, 1.0 } } },
      { "car-axis3", { 5.0, 3.0, -500.0 },
        { { 0.0, 0.0, 1.0 }, { 0.0, 1.0, 0.0 }, { 1.0, 0.0, 0.0 } } },
      { "car-coupled", { -500.0, 3.0, 5.0 },
        { { 1.0, 0.0, 0.0 }, { 0.0, 1.0, 0.0 }, { 0.5, 0.0, 1.0 } } } };
   static const char *const ctype[] = { "RA---CAR", "DEC--CAR", "FREQ" };
   static const double crval[] = { 200.0, 0.0, 1.4E9 };
   static const double cdelt[] = { -0.5, 0.5, 1.0E4 };
   static const double pixel[][ 3 ] = { { 1.0, 1.0, 1.0 }, { 20.0, 1.0, 7.0 },
                                        { 4.0, 20.0, 20.0 } };

   for( int i = 0; i < 10; i++ ) {
      const char *test = image[ i/2 ].name;
      astBegin;
      AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
      for( int j = 0; j < 3; j++ ) {
         put( fc, "NAXIS%d  = 20", j + 1 );
         put( fc, "CTYPE%d  = '%s'", j + 1, ctype[ j ] );
         put( fc, "CRPIX%d  = %.15G", j + 1, image[ i/2 ].crpix[ j ] );
         put( fc, "CRVAL%d  = %.15G", j + 1, crval[ j ] );
         if( i%2 == 0 ) put( fc, "CDELT%d  = %.15G", j + 1, cdelt[ j ] );
         for( int k = 0; k < 3; k++ ) {
            double pc = image[ i/2 ].pc[ j ][ k ];
            if( i%2 == 0 ) {
               put( fc, "PC%d_%d   = %.15G", j + 1, k + 1, pc );
            } else {
               put( fc, "CD%d_%d   = %.15G", j + 1, k + 1, pc*cdelt[ j ] );
            }
         }
      }
      put( fc, "CUNIT3  = 'Hz'" );
      astClear( fc, "Card" );
      AstFrameSet *fs = (AstFrameSet *) astRead( fc );
      if( !fs ) {
         fail( test, "the header cannot be read" );
         astEnd;
         continue;
      }
      for( int m = 0; m < 3; m++ ) {
         double want[ 3 ], got[ 3 ];
         for( int j = 0; j < 3; j++ ) {
            want[ j ] = crval[ j ];
            for( int k = 0; k < 3; k++ ) {
               want[ j ] += cdelt[ j ]*image[ i/2 ].pc[ j ][ k ]*
                            ( pixel[ m ][ k ] - image[ i/2 ].crpix[ k ] );
            }
         }
         astTranN( fs, 1, 3, 1, pixel[ m ], 1, 3, 1, got );
         double dlon = remainder( got[ 0 ]*180.0/PI - want[ 0 ], 360.0 );
         double dlat = got[ 1 ]*180.0/PI - want[ 1 ];
         if( !( fabs( dlon ) < 1.0E-9 && fabs( dlat ) < 1.0E-9 ) ) {
            fail( test, "the position is wrong by (%.3g,%.3g) degrees", dlon,
                  dlat );
         }
         if( !( fabs( got[ 2 ] - want[ 2 ] ) < 1.0E-3 ) ) {
            fail( test, "the frequency is wrong by %.3g Hz", got[ 2 ] - want[ 2 ] );
         }
      }
      astEnd;
   }
}

/* Images with a CAR projection, in a header that may not give the size of the
   image. The reference pixel can be at the centre of an image of the whole sky,
   whose corners may be just outside the valid range of longitude, or a long way
   from a small image, all of which is outside the range. */
static void testcarsize( void ) {
   static const struct {
      const char *name;
      int dim[ 2 ];
      double crpix[ 2 ], cdelt, angle;
   } image[] = {
      { "allsky", { 360, 180 }, { 180.5, 90.5 }, 1.0, 0.0 },
      { "allsky-extra", { 361, 181 }, { 181.0, 91.0 }, 1.0, 0.0 },
      { "allsky-offset", { 360, 180 }, { 181.0, 91.0 }, 1.0, 0.0 },
      { "allsky-chipass", { 5401, 1741 }, { 2701.0, 1351.0 }, 1.0/15.0, 0.0 },
      { "allsky-tilted", { 360, 180 }, { 180.5, 90.5 }, 1.0, 1.0 },
      { "allsky-tilted", { 360, 180 }, { 180.5, 90.5 }, 1.0, -1.0 },
      { "allsky-diagonal", { 361, 181 }, { 181.0, 91.0 }, 1.0, 27.0 },
      { "allsky-diagonal", { 361, 181 }, { 181.0, 91.0 }, 1.0, -27.0 },
      { "allsky-turned", { 181, 361 }, { 91.0, 181.0 }, 1.0, 90.0 },
      { "allsky-turned", { 181, 361 }, { 91.0, 181.0 }, 1.0, -90.0 },
      { "partsky-turned", { 100, 100 }, { 61.4, 97.4 }, 2.0, -100.0 },
      { "distant-left", { 20, 20 }, { -500.0, 10.0 }, 0.5, 0.0 },
      { "distant-right", { 20, 20 }, { 500.0, 10.0 }, 0.5, 0.0 },
      { "distant-tilted", { 20, 20 }, { 500.0, 10.0 }, 0.5, 10.0 },
      { "distant-tilted", { 20, 20 }, { 500.0, 10.0 }, 0.5, -10.0 } };
   const double crval1 = 200.0;

/* Use both directions of longitude, with and without the size of the image. */
   for( int i = 0; i < 4*(int) ( sizeof( image )/sizeof( image[ 0 ] ) ); i++ ) {
      const char *test = image[ i/4 ].name;
      const int *dim = image[ i/4 ].dim;
      const double *crpix = image[ i/4 ].crpix;
      const char *size = ( i & 1 ) ? "without" : "with";
      double cdelt1 = ( i & 2 ) ? image[ i/4 ].cdelt : -image[ i/4 ].cdelt;
      double angle = image[ i/4 ].angle*PI/180.0;
      double cosa = cos( angle ), sina = sin( angle );
      int bad = 0, good = 0;

      astBegin;
      AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
      if( !( i & 1 ) ) {
         put( fc, "NAXIS1  = %d", dim[ 0 ] );
         put( fc, "NAXIS2  = %d", dim[ 1 ] );
      }
      put( fc, "CTYPE1  = 'RA---CAR'" );
      put( fc, "CTYPE2  = 'DEC--CAR'" );
      put( fc, "CRPIX1  = %.17G", crpix[ 0 ] );
      put( fc, "CRPIX2  = %.17G", crpix[ 1 ] );
      put( fc, "CRVAL1  = %.17G", crval1 );
      put( fc, "CRVAL2  = 0.0" );
      put( fc, "CDELT1  = %.17G", cdelt1 );
      put( fc, "CDELT2  = %.17G", image[ i/4 ].cdelt );
      put( fc, "PC1_1   = %.17G", cosa );
      put( fc, "PC1_2   = %.17G", -sina );
      put( fc, "PC2_1   = %.17G", sina );
      put( fc, "PC2_2   = %.17G", cosa );
      astClear( fc, "Card" );
      AstFrameSet *fs = (AstFrameSet *) astRead( fc );
      if( !fs ) {
         fail( test, "the header %s NAXIS cards cannot be read", size );
         astEnd;
         continue;
      }

/* Check positions over the whole of the image, except for any that are not in
   the same turn as its centre, or are close to the edge of the map. The first
   position is the centre. */
      double centre = 0.0;
      for( int j = 0; j <= 11*11; j++ ) {
         double gx = 0.5 + dim[ 0 ]*( j ? ( ( j - 1 )%11 + 0.5 )/11.0 : 0.5 );
         double gy = 0.5 + dim[ 1 ]*( j ? ( ( j - 1 )/11 + 0.5 )/11.0 : 0.5 );
         double dx = gx - crpix[ 0 ], dy = gy - crpix[ 1 ], lon, lat;
         double x = cdelt1*( cosa*dx - sina*dy );
         double y = image[ i/4 ].cdelt*( sina*dx + cosa*dy );
         if( j == 0 ) centre = 360.0*rint( x/360.0 );
         if( fabs( x - centre ) > 179.9 || fabs( y ) > 89.9 ) continue;
         astTran2( fs, 1, &gx, &gy, 1, &lon, &lat );
         if( lon != AST__BAD && lat != AST__BAD &&
             fabs( remainder( lon*180.0/PI - crval1 - x, 360.0 ) ) < 1.0E-9 &&
             fabs( lat*180.0/PI - y ) < 1.0E-9 ) {
            good++;
         } else {
            bad++;
         }
      }
      if( bad || !good ) {
         fail( test, "%d of %d positions are wrong in the header %s NAXIS "
               "cards (CDELT1 = %g, angle = %g)", bad, bad + good, size, cdelt1,
               image[ i/4 ].angle );
      }
      astEnd;
   }
}

int main( int argc, char **argv ) {
   int status_value = 0;
   int *status = &status_value;

   astWatch( status );
   if( argc > 1 ) {
      char path[ 512 ];
      savedir = argv[ 1 ];
      snprintf( path, sizeof( path ), "%s/headers.oracle", savedir );
      oracle = fopen( path, "w" );
      if( !oracle ) fail( "testfitsaxes", "cannot write the file %s", path );
   }

   testslices();
   testslits();
   testexamples();
   testkeywords();
   testsmall();
   testspectra();
   testtables();
   testlog();
   testcross();
   testwholesky();
   testfacets();
   testprojections();
   testnearpole();
   testfiducial();
   testunused();
   testnaxis();
   testcar();
   testcarsize();

   if( oracle ) fclose( oracle );
   if( !astOK ) fail( "testfitsaxes", "an AST error was reported" );
   if( failures ) {
      printf( " %d FITS axis tests failed\n", failures );
      return 1;
   }
   printf( " All FITS axis tests passed\n" );
   return 0;
}
