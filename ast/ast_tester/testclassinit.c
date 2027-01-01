/*
 * Tests that several threads can use AST classes for the first time at the
 * same moment.
 *
 * Each thread has its own virtual function tables, which it initialises
 * the first time it uses a class, but the static variables that a class
 * sets up at the same time are shared by all threads.  Each thread here
 * creates and uses its own Objects, from a wide range of classes, as soon
 * as all the threads are running.  No Object is passed between threads and
 * the main thread uses no class until the others have finished, so the
 * threads really are the first users of each class.
 *
 * All the threads do the same work, so they must all get the same results,
 * which must also match those of the main thread working alone.  Problems
 * with shared variables depend on timing, and most show up only in a build
 * that uses ThreadSanitizer (-fsanitize=thread), which reports the
 * unprotected access itself and so makes this test fail.
 */
#include "sae_par.h"
#include "ast.h"
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>

#define NTHREAD 8
#define NPIX 12
#define MAXRES 600

/* The results of the work done by one thread. */
typedef struct Results {
   int status;
   int nres;
   double res[ MAXRES ];
} Results;

/* A gate that holds the threads back until they are all running. */
static pthread_mutex_t gate_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t gate_cond = PTHREAD_COND_INITIALIZER;
static int gate_count = 0;

static void wait_at_gate( void ) {
   pthread_mutex_lock( &gate_mutex );
   if( ++gate_count == NTHREAD ) {
      pthread_cond_broadcast( &gate_cond );
   } else {
      while( gate_count < NTHREAD ) {
         pthread_cond_wait( &gate_cond, &gate_mutex );
      }
   }
   pthread_mutex_unlock( &gate_mutex );
}

static void store( Results *results, double value ) {
   if( results->nres < MAXRES ) {
      results->res[ results->nres++ ] = value;
   }
}

/* Transform three positions with a 2-D Mapping, in both directions where
   they are defined, and store the results. Annuls the Mapping. */
static void use_mapping( Results *results, AstMapping *map ) {
   const double x[] = { 0.3, 0.5, 0.7 };
   const double y[] = { 0.2, 0.4, 0.6 };
   double u[ 3 ];
   double v[ 3 ];
   int forward;
   int i;

   map = astSimplify( map );
   for( forward = 0; forward < 2; forward++ ) {
      if( astGetI( map, forward ? "TranForward" : "TranInverse" ) ) {
         astTran2( map, 3, x, y, forward, u, v );
         for( i = 0; i < 3; i++ ) {
            store( results, u[ i ] );
            store( results, v[ i ] );
         }
      }
   }
   map = astAnnul( map );
}

/* Find the distance between two positions in a Frame. Annuls the Frame. */
static void use_frame( Results *results, AstFrame *frame ) {
   const double start[] = { 0.1, 0.2 };
   const double end[] = { 0.3, 0.5 };

   store( results, astDistance( frame, start, end ) );
   store( results, strlen( astGetC( frame, "Title" ) ) );
   frame = astAnnul( frame );
}

static void use_mappings( Results *results ) {
   const double ina[] = { 0.0, 0.0 };
   const double inb[] = { 1.0, 1.0 };
   const double outa[] = { 1.0, 2.0 };
   const double outb[] = { 3.0, 5.0 };
   const double matrix[] = { 1.0, 0.5, -0.5, 1.0 };
   const double poly[] = { 1.0, 1.0, 1.0, 0.0, 2.0, 2.0, 0.0, 1.0 };
   const double lut[] = { 0.0, 1.0, 4.0 };
   const double disco[] = { 0.0, 0.0 };
   const double lbnd[] = { -1.0, -1.0 };
   const double ubnd[] = { 1.0, 1.0 };
   const int perm[] = { 2, 1 };
   const char *fwd[] = { "u=sin(x)", "v=y*y" };
   const char *inv[] = { "x=asin(u)", "y=sqrt(v)" };

   use_mapping( results, (AstMapping *) astUnitMap( 2, " " ) );
   use_mapping( results, (AstMapping *) astZoomMap( 2, 1.5, " " ) );
   use_mapping( results, (AstMapping *) astShiftMap( 2, outa, " " ) );
   use_mapping( results, (AstMapping *) astWinMap( 2, ina, inb, outa, outb,
                                                   " " ) );
   use_mapping( results, (AstMapping *) astMatrixMap( 2, 2, 0, matrix,
                                                      " " ) );
   use_mapping( results, (AstMapping *) astPermMap( 2, perm, 2, perm, NULL,
                                                    " " ) );
   use_mapping( results, (AstMapping *) astPolyMap( 2, 2, 2, poly, 0, NULL,
                                                    " " ) );
   use_mapping( results, (AstMapping *) astChebyMap( 2, 2, 2, poly, 0, NULL,
                                                     lbnd, ubnd, NULL, NULL,
                                                     " " ) );
   use_mapping( results, (AstMapping *) astPcdMap( 0.1, disco, " " ) );
   use_mapping( results, (AstMapping *) astWcsMap( 2, AST__TAN, 1, 2,
                                                   " " ) );
   use_mapping( results, (AstMapping *) astMathMap( 2, 2, 2, fwd, 2, inv,
                                                    " " ) );
   use_mapping( results, (AstMapping *) astSlaMap( 0, " " ) );
   use_mapping( results, (AstMapping *) astCmpMap(
                   astLutMap( 3, lut, 0.0, 1.0, " " ),
                   astSpecMap( 1, 0, " " ), 0, " " ) );
   use_mapping( results, (AstMapping *) astTranMap(
                   astZoomMap( 2, 2.0, " " ),
                   astNormMap( astFrame( 2, " " ), " " ), " " ) );
   use_mapping( results, (AstMapping *) astCmpMap(
                   astTimeMap( 0, " " ), astRateMap(
                      astZoomMap( 1, 3.0, " " ), 1, 1, " " ), 0, " " ) );
}

static void use_frames( Results *results ) {
   use_frame( results, astFrame( 2, " " ) );
   use_frame( results, (AstFrame *) astSkyFrame( "System=GALACTIC" ) );
   use_frame( results, (AstFrame *) astCmpFrame(
                 astSpecFrame( "System=FREQ" ), astTimeFrame( " " ), " " ) );
   use_frame( results, (AstFrame *) astCmpFrame(
                 astDSBSpecFrame( " " ), astFluxFrame( AST__BAD, NULL, " " ),
                 " " ) );
   use_frame( results, (AstFrame *) astSpecFluxFrame(
                 astSpecFrame( " " ), astFluxFrame( AST__BAD, NULL, " " ),
                 " " ) );
}

/* Test positions against some Regions. */
static void use_regions( Results *results ) {
   const double centre[] = { 0.4, 0.4 };
   const double corner[] = { 0.6, 0.5 };
   const double axes[] = { 0.3, 0.2 };
   const double angle[] = { 0.2, 0.0 };
   const double radius[] = { 0.25 };
   const double vertices[] = { 0.1, 0.8, 0.4, 0.2, 0.2, 0.9 };
   AstFrame *frame = astFrame( 2, " " );
   AstRegion *box = (AstRegion *) astBox( frame, 0, centre, corner, NULL,
                                          " " );
   AstRegion *circle = (AstRegion *) astCircle( frame, 1, centre, radius,
                                                NULL, " " );

   store( results, astOverlap( box, circle ) );
   use_mapping( results, (AstMapping *) astCmpRegion( box, circle, AST__AND,
                                                      " " ) );
   use_mapping( results, (AstMapping *) astEllipse( frame, 1, centre, axes,
                                                    angle, NULL, " " ) );
   use_mapping( results, (AstMapping *) astPolygon( frame, 3, 3, vertices,
                                                    NULL, " " ) );
   use_mapping( results, (AstMapping *) astInterval( frame, centre, corner,
                                                     NULL, " " ) );
   use_mapping( results, (AstMapping *) astNullRegion( frame, NULL, " " ) );
}

/* Read a WCS from a FITS header, write it out in other forms, and convert
   it to another coordinate system. */
static void use_channels( Results *results ) {
   static const char *cards[] = {
      "CTYPE1  = 'RA---TAN'", "CTYPE2  = 'DEC--TAN'",
      "CRVAL1  =                 10.0", "CRVAL2  =                 20.0",
      "CRPIX1  =                  1.0", "CRPIX2  =                  1.0",
      "CDELT1  =                -0.01", "CDELT2  =                 0.01" };
   AstFitsChan *fits = astFitsChan( NULL, NULL, " " );
   AstKeyMap *map = astKeyMap( " " );
   AstObject *copy;
   AstObject *wcs;
   char *text;
   size_t i;

   for( i = 0; i < sizeof( cards )/sizeof( *cards ); i++ ) {
      astPutFits( fits, cards[ i ], 0 );
   }
   astClear( fits, "Card" );
   wcs = astRead( fits );
   if( wcs ) {
      text = astToString( wcs );
      copy = astFromString( text );
      text = astFree( text );
      astMapPut0A( map, "WCS", copy, NULL );
      store( results, astMapSize( map ) );
      use_mapping( results, (AstMapping *) copy );
      use_mapping( results, (AstMapping *) astConvert(
                      wcs, astSkyFrame( "System=GALACTIC" ), " " ) );
   }
}

/* Resample an image with each of the interpolation kernels that use
   constants. */
static void use_kernels( Results *results ) {
   const int kernels[] = { AST__SINC, AST__SINCCOS, AST__SINCGAUSS,
                           AST__SINCSINC, AST__SOMB, AST__SOMBCOS };
   const int lbnd[] = { 1 };
   const int ubnd[] = { NPIX };
   const double params[] = { 2.0, 2.0 };
   const double shift[] = { 0.3 };
   AstShiftMap *map = astShiftMap( 1, shift, " " );
   double in[ NPIX ];
   double out[ NPIX ];
   int i;
   size_t k;

   for( i = 0; i < NPIX; i++ ) {
      in[ i ] = ( i*i ) % 7;
   }
   for( k = 0; k < sizeof( kernels )/sizeof( *kernels ); k++ ) {
      astResampleD( map, 1, lbnd, ubnd, in, NULL, kernels[ k ], NULL, params,
                    0, 0.0, 100, AST__BAD, 1, lbnd, ubnd, lbnd, ubnd, out,
                    NULL );
      for( i = 0; i < NPIX; i++ ) {
         store( results, out[ i ] );
      }
   }
}

static void *work( void *arg ) {
   Results *results = arg;
   int status = SAI__OK;

   astWatch( &status );
   astBegin;
   use_kernels( results );
   use_mappings( results );
   use_frames( results );
   use_regions( results );
   use_channels( results );
   astEnd;
   results->status = status;
   if( !astOK ) {
      astClearStatus;
   }
   return NULL;
}

static void *thread_work( void *arg ) {
   wait_at_gate();
   return work( arg );
}

int main( void ) {
   static Results expected;
   static Results results[ NTHREAD ];
   pthread_t threads[ NTHREAD ];
   int fails = 0;
   int i;

   for( i = 0; i < NTHREAD; i++ ) {
      if( pthread_create( &threads[ i ], NULL, thread_work,
                          &results[ i ] ) ) {
         printf( "FAIL: could not create thread %d\n", i );
         return 1;
      }
   }
   for( i = 0; i < NTHREAD; i++ ) {
      if( pthread_join( threads[ i ], NULL ) ) {
         printf( "FAIL: could not join thread %d\n", i );
         return 1;
      }
   }

   work( &expected );
   if( expected.status != SAI__OK || expected.nres == 0 ||
       expected.nres == MAXRES ) {
      printf( "FAIL: main thread: status %d, %d results\n", expected.status,
              expected.nres );
      fails++;
   }
   for( i = 0; i < NTHREAD; i++ ) {
      if( results[ i ].status != SAI__OK ||
          results[ i ].nres != expected.nres ||
          memcmp( results[ i ].res, expected.res,
                  expected.nres*sizeof( *expected.res ) ) ) {
         printf( "FAIL: thread %d: status %d, results differ from those of "
                 "the main thread\n", i, results[ i ].status );
         fails++;
      }
   }

   if( !fails ) {
      printf( " All class initialisation tests passed\n" );
   }
   return fails ? 1 : 0;
}
