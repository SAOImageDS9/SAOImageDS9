/* Enable POSIX 2008 (clock_gettime) and drand48. */
#define _DEFAULT_SOURCE
#define _XOPEN_SOURCE 700
#define _DARWIN_C_SOURCE

/*
 * bench_survey.c
 *
 * Time an example of nearly every class of Mapping in both directions, every
 * map projection, the conversions between common coordinate systems, and some
 * operations on Regions and images. It is meant for comparing two versions
 * of the library, to find the classes whose speed has changed, including any
 * that have become slower. bench_transform looks at a few classes in detail.
 *
 * Copyright (C) 2026 Association of Universities for Research in Astronomy,
 * Inc. (AURA)
 *
 * This file is distributed under the same licence as the AST library.
 *
 * Usage:
 *   bench_survey [-r nreps] [-N points] [-o output.csv] [-t text]
 *
 * -t runs only the benchmarks whose names contain the text.
 *
 * Each transformation is timed for a single point and for the number given
 * by -N, which is 65536 by default and cannot be more, at random positions.
 * The inverse is given the outputs of the forward transformation. An
 * operation is timed as one "point".
 *
 * CSV output, as for bench_transform:
 *   transform,n_points,rep,time_s
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#include "ast.h"

#define NMAX 65536
#define MAXAX 3
#define MAXCALLS ( 1 << 20 )
#define MIN_BATCH_S 0.004
#define NIMAGE 1024
#define NCOEF 30

static const char *g_only = NULL;
static int g_npoint = NMAX;
static int g_reps = 5;
static FILE *g_out = NULL;
static double g_in[ MAXAX ][ NMAX ];
static double g_mid[ MAXAX ][ NMAX ];
static double g_res[ MAXAX ][ NMAX ];

static double now_s( void ) {
   struct timespec ts;
   clock_gettime( CLOCK_MONOTONIC, &ts );
   return (double) ts.tv_sec + 1.0E-9*(double) ts.tv_nsec;
}

/* The arguments of the operation that is being timed. */
typedef struct Args {
   AstMapping *map;
   AstObject *obj;
   double (*in)[ NMAX ];
   double *image;
   int forward;
   int n;
   int nin;
   int nout;
} Args;

/* Time an operation, and write the results. An operation that this version
   of the library cannot do is left out. */
static void measure( const char *name, void (*func)( Args * ), Args *args ) {
   int ncall = 1;
   if( !astOK ) astClearStatus;
   if( g_only && !strstr( name, g_only ) ) return;
   for( int rep = -1; rep < g_reps && astOK; ) {
      double t0 = now_s();
      double t;
      for( int i = 0; i < ncall && astOK; i++ ) (*func)( args );
      t = now_s() - t0;
      if( !astOK ) {
         break;
      } else if( rep >= 0 ) {
         fprintf( g_out, "%s,%d,%d,%.9e\n", name, args->n, rep++, t/ncall );
      } else if( t < MIN_BATCH_S && ncall < MAXCALLS ) {
         ncall *= 2;
      } else {
         rep = 0;
      }
   }
   if( !astOK ) {
      fprintf( stderr, "%s: not available\n", name );
      astClearStatus;
   }
   fflush( g_out );
}

static void do_transform( Args *a ) {
   const double *in[ MAXAX ] = { a->in[ 0 ], a->in[ 1 ], a->in[ 2 ] };
   double *out[ MAXAX ] = { g_res[ 0 ], g_res[ 1 ], g_res[ 2 ] };
   astTranP( a->map, a->n, a->nin, in, a->forward, a->nout, out );
}

/* Time both directions of a Mapping, for inputs within the given bounds. */
static void survey( const char *name, void *object, const double *lbnd,
                    const double *ubnd ) {
   AstMapping *map = (AstMapping *) object;
   Args args = { 0 };
   char label[ 80 ];
   const double *in[ MAXAX ] = { g_in[ 0 ], g_in[ 1 ], g_in[ 2 ] };
   double *mid[ MAXAX ] = { g_mid[ 0 ], g_mid[ 1 ], g_mid[ 2 ] };
   int nin;
   int nout;

   if( !astOK || !map ) {
      fprintf( stderr, "%s: not available\n", name );
      if( !astOK ) astClearStatus;
      return;
   }

   nin = astGetI( map, "Nin" );
   nout = astGetI( map, "Nout" );
   if( !astGetI( map, "TranForward" ) ) return;

   srand48( 42 );
   for( int i = 0; i < g_npoint; i++ ) {
      for( int j = 0; j < nin; j++ ) {
         g_in[ j ][ i ] = lbnd[ j ] + ( ubnd[ j ] - lbnd[ j ] )*drand48();
      }
   }
   astTranP( map, g_npoint, nin, in, 1, nout, mid );

   args.map = map;
   for( int forward = 1; forward >= 0; forward-- ) {
      if( !forward && !astGetI( map, "TranInverse" ) ) break;
      snprintf( label, sizeof( label ), "%s_%s", name, forward ? "fwd" : "inv" );
      args.forward = forward;
      args.in = forward ? g_in : g_mid;
      args.nin = forward ? nin : nout;
      args.nout = forward ? nout : nin;
      args.n = 1;
      measure( label, do_transform, &args );
      args.n = g_npoint;
      if( args.n > 1 ) measure( label, do_transform, &args );
   }
}

/* The Mapping that converts between two Frames, or NULL. */
static AstMapping *conversion( void *from, void *to ) {
   AstFrameSet *fs = astConvert( from, to, " " );
   return fs ? astGetMapping( fs, AST__BASE, AST__CURRENT ) : NULL;
}

static void simple_maps( const double *lo, const double *hi ) {
   const char *fwd[] = { "r=sqrt(x*x+y*y)", "t=atan2(y,x)" };
   const char *inv[] = { "x=r*cos(t)", "y=r*sin(t)" };
   const double centre[] = { 0.0, 0.0 };
   const double diag[] = { 2.0, 0.5 };
   const double full2[] = { -0.5, -0.8660254, -0.8660254, 0.5 };
   const double full3[] = { 0.81379768, -0.5, 0.29619813,
                            0.46984631, 0.8660254, 0.17101007,
                            -0.34202014, 0.0, 0.93969262 };
   const double grism_lo[] = { -0.05 }, grism_hi[] = { 0.05 };
   const double ina[] = { 0.0, 0.0 }, inb[] = { 1.0, 1.0 };
   const double lut_lo[] = { 0.0 }, lut_hi[] = { 990.0 };
   const double outa[] = { 3.0, 4.0 }, outb[] = { 5.5, 7.1 };
   const double shift[] = { 12.3, -4.5 };
   const double unit_lo[] = { -1.0, -1.0, -1.0 }, unit_hi[] = { 1.0, 1.0, 1.0 };
   const int perm[] = { 2, 1 };
   double lut[ 1000 ];
   AstMapping *shiftmap = (AstMapping *) astShiftMap( 2, shift, " " );
   AstMapping *zoommap = (AstMapping *) astZoomMap( 2, 1.7, " " );
   AstMapping *zoom1 = (AstMapping *) astZoomMap( 1, 1.7, " " );
   AstMapping *shift1 = (AstMapping *) astShiftMap( 1, shift, " " );

   for( int i = 0; i < 1000; i++ ) lut[ i ] = i + 3.0*sin( i/50.0 );

   survey( "ShiftMap", shiftmap, lo, hi );
   survey( "ZoomMap", zoommap, lo, hi );
   survey( "UnitMap", astUnitMap( 2, " " ), lo, hi );
   survey( "WinMap", astWinMap( 2, ina, inb, outa, outb, " " ), lo, hi );
   survey( "PermMap", astPermMap( 2, perm, 2, perm, NULL, " " ), lo, hi );
   survey( "MatrixMap_diagonal", astMatrixMap( 2, 2, 1, diag, " " ), lo, hi );
   survey( "MatrixMap_2x2", astMatrixMap( 2, 2, 0, full2, " " ), lo, hi );
   survey( "MatrixMap_3x3", astMatrixMap( 3, 3, 0, full3, " " ), lo, hi );
   survey( "LutMap", astLutMap( 1000, lut, 0.0, 1.0, " " ), lut_lo, lut_hi );
   survey( "MathMap", astMathMap( 2, 2, 2, fwd, 2, inv, " " ), lo, hi );
   survey( "PcdMap", astPcdMap( 1.0E-9, centre, " " ), lo, hi );
   survey( "UnitNormMap", astUnitNormMap( 2, centre, " " ), lo, hi );
   survey( "SphMap", astSphMap( " " ), unit_lo, unit_hi );
   survey( "CmpMap_series", astCmpMap( zoommap, shiftmap, 1, " " ), lo, hi );
   survey( "CmpMap_parallel", astCmpMap( zoom1, shift1, 0, " " ), lo, hi );
   survey( "TranMap", astTranMap( zoommap, shiftmap, " " ), lo, hi );
   survey( "GrismMap", astGrismMap( "GrismNR=1.5,GrismNRP=1E5,GrismWaveR=5E-7,"
                                    "GrismAlpha=0.3,GrismG=3E5,GrismM=1" ),
           grism_lo, grism_hi );
}

static void polynomials( const double *lo, const double *hi ) {
   const double one[] = { 1.0, 1, 1,   1.0E-5, 1, 2,   2.0E-9, 1, 3 };
   const double two[] = { 0.11034133, 1, 1, 0,   -3.0E-8, 1, 2, 0,
                          3.4168E-4, 1, 0, 1,    -1.0E-8, 1, 0, 2,
                          1.4E-7, 1, 1, 1,       3.1436E-4, 2, 1, 0,
                          7.0E-8, 2, 2, 0,       0.10828278, 2, 0, 1,
                          2.1E-7, 2, 0, 2,       -2.0E-8, 2, 1, 1 };
   const double three[] = { 1.0, 1, 1, 0, 0,   1.0E-5, 1, 2, 0, 0,
                            1.0E-5, 1, 0, 1, 1,   1.0, 2, 0, 1, 0,
                            1.0E-5, 2, 1, 0, 1,   1.0, 3, 0, 0, 1,
                            1.0E-5, 3, 1, 1, 0 };
   const double cheb[] = { -1024.0, 1, 1, 0,  -1773.6, 1, 0, 1,  0.9, 1, 2, 0,
                           -0.4, 1, 1, 1,  0.3, 1, 0, 2,  0.05, 1, 3, 0,
                           -1773.6, 2, 1, 0,  1024.0, 2, 0, 1,  -0.7, 2, 2, 0,
                           0.2, 2, 1, 1,  0.6, 2, 0, 2,  -0.04, 2, 0, 3 };
   const double cheb_lo[] = { -2048.0, -2048.0 }, cheb_hi[] = { 2048.0, 2048.0 };
   double cu[ NCOEF*NCOEF ], cv[ NCOEF*NCOEF ], t[ NCOEF + 4 ], g[ NCOEF ];
   AstPolyMap *poly2 = astPolyMap( 2, 2, 10, two, 0, NULL, " " );

   for( int i = 0; i < NCOEF + 4; i++ ) {
      int j = i < 3 ? 0 : ( i > NCOEF ? NCOEF - 3 : i - 3 );
      t[ i ] = 2048.0*( 2.0*j/( NCOEF - 3 ) - 1.0 );
   }
   for( int i = 0; i < NCOEF; i++ ) {
      g[ i ] = ( t[ i + 1 ] + t[ i + 2 ] + t[ i + 3 ] )/3.0;
   }
   for( int i = 0; i < NCOEF; i++ ) {
      for( int j = 0; j < NCOEF; j++ ) {
         double a = g[ i ]/2048.0, b = g[ j ]/2048.0;
         cu[ j + NCOEF*i ] = g[ i ] + 5.0*sin( 2.0*a + 1.5*b );
         cv[ j + NCOEF*i ] = g[ j ] + 5.0*cos( 1.2*a - 2.2*b );
      }
   }

   survey( "PolyMap_1d", astPolyMap( 1, 1, 3, one, 0, NULL, " " ), lo, hi );
   survey( "PolyMap_2d", poly2, lo, hi );
   survey( "PolyMap_3d", astPolyMap( 3, 3, 7, three, 0, NULL, " " ), lo, hi );
   survey( "ChebyMap_2d", astChebyMap( 2, 2, 12, cheb, 0, NULL, cheb_lo, cheb_hi,
                                       NULL, NULL, " " ), lo, hi );
   survey( "SplineMap", astSplineMap( 4, 4, NCOEF, NCOEF, t, t, cu, cv, " " ),
           lo, hi );
   survey( "RateMap", astRateMap( poly2, 1, 1, " " ), lo, hi );
}

/* Every projection, for the range of latitudes in which it is usable. */
static void projections( void ) {
   static const struct {
      const char *name;
      int type;
      double lat_lo, lat_hi;
      const char *params;
   } proj[] = {
      { "AZP", AST__AZP, 0.6, 1.5, "PV2_1=2,PV2_2=30" },
      { "SZP", AST__SZP, 0.6, 1.5, "PV2_1=2,PV2_2=180,PV2_3=60" },
      { "TAN", AST__TAN, 0.3, 1.5, " " },
      { "STG", AST__STG, -1.0, 1.5, " " },
      { "SIN", AST__SIN, 0.1, 1.5, " " },
      { "ARC", AST__ARC, -1.0, 1.5, " " },
      { "ZPN", AST__ZPN, 0.6, 1.5, "PV2_1=1,PV2_3=0.05" },
      { "ZEA", AST__ZEA, -1.0, 1.5, " " },
      { "AIR", AST__AIR, 0.1, 1.5, "PV2_1=45" },
      { "CYP", AST__CYP, -1.4, 1.4, "PV2_1=1,PV2_2=1" },
      { "CEA", AST__CEA, -1.4, 1.4, "PV2_1=1" },
      { "CAR", AST__CAR, -1.4, 1.4, " " },
      { "MER", AST__MER, -1.4, 1.4, " " },
      { "SFL", AST__SFL, -1.4, 1.4, " " },
      { "PAR", AST__PAR, -1.4, 1.4, " " },
      { "MOL", AST__MOL, -1.4, 1.4, " " },
      { "AIT", AST__AIT, -1.4, 1.4, " " },
      { "COP", AST__COP, 0.1, 1.4, "PV2_1=45,PV2_2=25" },
      { "COE", AST__COE, -1.0, 1.4, "PV2_1=45,PV2_2=25" },
      { "COD", AST__COD, -1.0, 1.4, "PV2_1=45,PV2_2=25" },
      { "COO", AST__COO, -1.0, 1.4, "PV2_1=45,PV2_2=25" },
      { "BON", AST__BON, -1.0, 1.4, "PV2_1=45" },
      { "PCO", AST__PCO, -1.4, 1.4, " " },
      { "TSC", AST__TSC, -1.4, 1.4, " " },
      { "CSC", AST__CSC, -1.4, 1.4, " " },
      { "QSC", AST__QSC, -1.4, 1.4, " " },
      { "HPX", AST__HPX, -1.4, 1.4, "PV2_1=4,PV2_2=3" },
      { "XPH", AST__XPH, -1.4, 1.4, " " },
      { "TPN", AST__TPN, 1.4, 1.56, "PV1_1=1,PV1_4=1E-3,PV2_1=1,PV2_4=1E-3" }
   };
   for( size_t i = 0; i < sizeof( proj )/sizeof( proj[ 0 ] ); i++ ) {
      char name[ 40 ];
      const double lo[] = { -3.1, proj[ i ].lat_lo };
      const double hi[] = { 3.1, proj[ i ].lat_hi };
      snprintf( name, sizeof( name ), "WcsMap_%s", proj[ i ].name );
      survey( name, astWcsMap( 2, proj[ i ].type, 1, 2, "%s", proj[ i ].params ),
              lo, hi );
   }
}

static void conversions( void ) {
   static const char *sky[] = { "FK4", "FK5", "GALACTIC", "ECLIPTIC", "GAPPT",
                                "AZEL" };
   static const char *spec[] = { "FREQ", "VRAD", "VOPT", "VELO", "AWAV" };
   static const char *scale[] = { "UTC", "TDB", "GMST" };
   const double sky_lo[] = { 0.0, -1.4 }, sky_hi[] = { 6.28, 1.4 };
   const double wave_lo[] = { 4000.0 }, wave_hi[] = { 9000.0 };
   const double mjd_lo[] = { 55000.0 }, mjd_hi[] = { 60000.0 };
   char name[ 40 ];

   for( size_t i = 0; i < sizeof( sky )/sizeof( sky[ 0 ] ); i++ ) {
      snprintf( name, sizeof( name ), "Sky_ICRS_to_%s", sky[ i ] );
      survey( name, conversion(
         astSkyFrame( "System=ICRS,Epoch=2020.5,ObsLon=-155,ObsLat=19" ),
         astSkyFrame( "System=%s,Epoch=2020.5,ObsLon=-155,ObsLat=19",
                      sky[ i ] ) ), sky_lo, sky_hi );
   }
   for( size_t i = 0; i < sizeof( spec )/sizeof( spec[ 0 ] ); i++ ) {
      snprintf( name, sizeof( name ), "Spec_WAVE_to_%s", spec[ i ] );
      survey( name, conversion(
         astSpecFrame( "System=WAVE,Unit=Angstrom,RestFreq=5E14 Hz" ),
         astSpecFrame( "System=%s,RestFreq=5E14 Hz", spec[ i ] ) ),
         wave_lo, wave_hi );
   }
   for( size_t i = 0; i < sizeof( scale )/sizeof( scale[ 0 ] ); i++ ) {
      snprintf( name, sizeof( name ), "Time_TAI_to_%s", scale[ i ] );
      survey( name, conversion( astTimeFrame( "System=MJD,TimeScale=TAI" ),
                                astTimeFrame( "System=MJD,TimeScale=%s",
                                              scale[ i ] ) ), mjd_lo, mjd_hi );
   }
}

/* A FrameSet for an image, which may have the keywords that Astropy writes
   even if they have their default values. */
static AstFrameSet *image( double crpix, int poles ) {
   AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
   astPutFits( fc, "CTYPE1  = 'RA---TAN'", 0 );
   astPutFits( fc, "CTYPE2  = 'DEC--TAN'", 0 );
   astPutFits( fc, "CRVAL1  = 150.0", 0 );
   astPutFits( fc, "CRVAL2  = 30.0", 0 );
   astPutFits( fc, "CDELT1  = -1.0E-4", 0 );
   astPutFits( fc, "CDELT2  = 1.0E-4", 0 );
   astSetFitsF( fc, "CRPIX1", crpix, " ", 0 );
   astSetFitsF( fc, "CRPIX2", crpix, " ", 0 );
   if( poles ) {
      astPutFits( fc, "LONPOLE = 180.0", 0 );
      astPutFits( fc, "LATPOLE = 30.0", 0 );
   }
   astClear( fc, "Card" );
   return astRead( fc );
}

static void do_moc( Args *a ) {
   AstMoc *moc = astMoc( a->forward ? "MaxOrder=12,MinOrder=12" :
                                      "MaxOrder=12" );
   astAddRegion( moc, AST__OR, a->obj );
   astAnnul( moc );
}

static void do_mask( Args *a ) {
   int lbnd[] = { 1, 1 }, ubnd[] = { NIMAGE, NIMAGE };
   for( int i = 0; i < NIMAGE*NIMAGE; i++ ) a->image[ i ] = 1.0;
   astMaskD( a->obj, NULL, a->forward, 2, lbnd, ubnd, a->image, AST__BAD );
}

static void do_lock( Args *a ) {
   astUnlock( a->obj, 1 );
   astLock( a->obj, 1 );
}

static void operations( const double *lo, const double *hi ) {
   Args args = { 0 };
   AstFrame *grid = astFrame( 2, "Domain=GRID" );
   AstFrameSet *fs1 = image( 512.0, 0 );
   AstFrameSet *fs2 = image( 700.0, 1 );
   const double centre[] = { 500.0, 500.0 }, edge[] = { 900.0, 500.0 };
   const double sky_centre[] = { 1.0, 0.5 }, sky_edge[] = { 1.0, 0.535 };
   AstRegion *circle = (AstRegion *) astCircle( grid, 0, centre, edge, NULL,
                                                " " );

   survey( "Circle", circle, lo, hi );

/* The Mapping between the pixels of two images that overlap on the sky. */
   astInvert( fs1 );
   astInvert( fs2 );
   survey( "Images_same_projection", astSimplify( conversion( fs1, fs2 ) ),
           lo, hi );
   astInvert( fs1 );

/* A Circle of radius two degrees, with cells of 0.9 arc-minutes. "forward"
   says whether to start with the smallest cells or with large ones. */
   args.n = 1;
   args.obj = (AstObject *) astCircle( astSkyFrame( " " ), 0, sky_centre,
                                       sky_edge, NULL, " " );
   measure( "Moc_from_circle", do_moc, &args );
   args.forward = 1;
   measure( "Moc_from_circle_minorder", do_moc, &args );

   args.image = malloc( sizeof( double )*NIMAGE*NIMAGE );
   args.obj = (AstObject *) circle;
   if( args.image ) {
      args.forward = 1;
      measure( "Mask_inside", do_mask, &args );
      args.forward = 0;
      measure( "Mask_outside", do_mask, &args );
      free( args.image );
   }

   args.obj = (AstObject *) fs1;
   measure( "Lock_FrameSet", do_lock, &args );
}

int main( int argc, char *argv[] ) {
   const double lo[] = { -2000.0, -2000.0, -2000.0 };
   const double hi[] = { 2000.0, 2000.0, 2000.0 };
   int status = 0;

   g_out = stdout;
   for( int i = 1; i < argc; i++ ) {
      if( !strcmp( argv[ i ], "-r" ) && i + 1 < argc ) {
         g_reps = atoi( argv[ ++i ] );
      } else if( !strcmp( argv[ i ], "-N" ) && i + 1 < argc ) {
         g_npoint = atoi( argv[ ++i ] );
      } else if( !strcmp( argv[ i ], "-t" ) && i + 1 < argc ) {
         g_only = argv[ ++i ];
      } else if( !strcmp( argv[ i ], "-o" ) && i + 1 < argc ) {
         g_out = fopen( argv[ ++i ], "w" );
      } else {
         g_out = NULL;
      }
      if( !g_out ) break;
   }
   if( !g_out || g_reps < 1 || g_npoint < 1 || g_npoint > NMAX ) {
      fprintf( stderr, "Usage: %s [-r nreps] [-N points] [-o output.csv] "
               "[-t text]\n", argv[ 0 ] );
      return 1;
   }

   astWatch( &status );
   astBegin;
   fprintf( g_out, "transform,n_points,rep,time_s\n" );
   simple_maps( lo, hi );
   polynomials( lo, hi );
   projections();
   conversions();
   operations( lo, hi );
   astEnd;

   if( g_out != stdout ) fclose( g_out );
   return status ? 1 : 0;
}
