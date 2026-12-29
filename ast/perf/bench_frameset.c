/* Enable POSIX 2008 (clock_gettime). */
#define _POSIX_C_SOURCE 200809L

/*
 * bench_frameset.c
 *
 * Time the transformations described by whole FITS headers and FrameSets,
 * and the time taken to read each one, to show what a change in one class of
 * Mapping does for a real image.
 *
 * Copyright (C) 2026 Association of Universities for Research in Astronomy,
 * Inc. (AURA)
 *
 * This file is distributed under the same licence as the AST library.
 *
 * Usage:
 *   bench_frameset [-n side1,side2,...] [-r nreps] [-o output.csv]
 *                  [--values file] [--save dir]
 *                  file[@size1,size2,...] ...
 *
 * Each file is a FITS header, with a card on each line, or the dump of an
 * AST FrameSet. The positions are a grid of side by side pixels (default
 * 256) that covers the first two pixel axes of the image, in the order in
 * which the pixels are stored. Any other axis has the value at its middle.
 * If several sides are given, the transformations are timed for each.
 * The size of the image comes from the NAXISi cards of a header. For a dump,
 * or to replace those values, it is given after the name of the file. An
 * axis for which there is no size has 1000 pixels.
 *
 * For each file there are up to three benchmarks, named after the file:
 *   name_read: read the FrameSet from the header or dump, held in memory
 *   name_fwd:  pixel to world coordinates
 *   name_inv:  world to pixel coordinates, for the positions that have them
 *
 * The transformations use the simplified Mapping from the base Frame to the
 * current Frame, as a program that transforms many positions should.
 *
 * CSV output, as for bench_transform:
 *   transform,n_points,rep,time_s
 *
 * --values times nothing. It writes the outputs of each transformation in
 * hexadecimal, one position to a line, so that two versions of the library
 * can be compared by perf/compare_versions.py.
 *
 * --save times nothing. It writes a dump of each FrameSet to a file in the
 * given directory, and prints the name of the file and the size of the image
 * in the form in which they can be given to this program. Two versions of
 * the library can then transform exactly the same FrameSet, whatever changes
 * there have been in how a header is read.
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "ast.h"

#define MAXAX 7
#define MAXCALLS ( 1 << 20 )
#define MIN_BATCH_S 0.01
#define DEFAULT_SIZE 1000.0
#define MAXSIDE 32
#define MAXLEN 32768

static int g_side[ MAXSIDE ] = { 256 };
static int g_nside = 1;
static int g_reps = 5;
static FILE *g_out = NULL;
static FILE *g_values = NULL;
static const char *g_save = NULL;

static double now_s( void ) {
   struct timespec ts;
   clock_gettime( CLOCK_MONOTONIC, &ts );
   return (double) ts.tv_sec + 1.0E-9*(double) ts.tv_nsec;
}

/* Read a whole file into a string, which the caller frees. */
static char *read_text( const char *path ) {
   FILE *fp = fopen( path, "rb" );
   char *text = NULL;
   long size;
   if( !fp ) return NULL;
   if( !fseek( fp, 0, SEEK_END ) && ( size = ftell( fp ) ) >= 0 ) {
      rewind( fp );
      text = malloc( (size_t) size + 1 );
      if( text ) text[ fread( text, 1, (size_t) size, fp ) ] = 0;
   }
   fclose( fp );
   return text;
}

/* Is the text the dump of an AST Object? The first line that is not blank or
   a comment then starts with the word "Begin". */
static int is_dump( const char *text ) {
   while( *text ) {
      text += strspn( text, " \t\r\n" );
      if( *text != '#' && *text != '!' ) break;
      text += strcspn( text, "\n" );
   }
   return !strncmp( text, "Begin ", 6 );
}

/* Turn a header with a card on each line into cards of 80 characters with
   nothing between them, as they are in a FITS file. */
static char *make_cards( const char *text ) {
   size_t nline = 1;
   const char *p;
   char *cards;
   char *q;
   for( p = text; *p; p++ ) nline += ( *p == '\n' );
   cards = malloc( 80*nline + 1 );
   if( !cards ) return NULL;
   q = cards;
   for( p = text; *p; ) {
      size_t len = strcspn( p, "\r\n" );
      if( len > 0 ) {
         memset( q, ' ', 80 );
         memcpy( q, p, len < 80 ? len : 80 );
         q += 80;
      }
      p += len;
      p += strspn( p, "\r\n" );
   }
   *q = 0;
   return cards;
}

/* The source function for a Channel that reads from memory. */
static const char *g_next = NULL;
static const char *source( void ) {
   static char line[ 1001 ];
   size_t len;
   if( !g_next || !*g_next ) return NULL;
   len = strcspn( g_next, "\n" );
   memcpy( line, g_next, len < 1000 ? len : 1000 );
   line[ len < 1000 ? len : 1000 ] = 0;
   g_next += len + ( g_next[ len ] == '\n' );
   return line;
}

/* Read a FrameSet. Optionally, find the sizes given by the header. */
static AstObject *read_object( const char *text, int dump, double *size ) {
   AstObject *obj;
   if( dump ) {
      AstChannel *chan = astChannel( source, NULL, " " );
      g_next = text;
      obj = astRead( chan );
      astAnnul( chan );
   } else {
      AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
      astPutCards( fc, text );
      if( size ) {
         for( int i = 0; i < MAXAX; i++ ) {
            char key[ 20 ];
            int val;
            snprintf( key, sizeof( key ), "NAXIS%d", i + 1 );
            if( size[ i ] <= 0.0 && astGetFitsI( fc, key, &val ) && val > 0 ) {
               size[ i ] = val;
            }
         }
      }
      astClear( fc, "Card" );
      obj = astRead( fc );
      astAnnul( fc );
   }
   return obj;
}

static void record( const char *name, const char *what, int n, int rep,
                    double t ) {
   fprintf( g_out, "%s_%s,%d,%d,%.9e\n", name, what, n, rep, t );
}

/* Time one direction, or write its values. */
static void do_transform( const char *name, AstMapping *map, int forward,
                          int n, int nin, double **in, int nout,
                          double **out ) {
   const char *what = forward ? "fwd" : "inv";
   int ncall = 1;
   double t;

   if( g_values ) {
      astTranP( map, n, nin, (const double **) in, forward, nout, out );
      if( !astOK ) return;
      fprintf( g_values, "transform %s_%s %d %d %d\n", name, what, nin, nout,
               n );
      for( int i = 0; i < n; i++ ) {
         for( int j = 0; j < nin; j++ ) fprintf( g_values, "%a ", in[ j ][ i ] );
         for( int j = 0; j < nout; j++ ) {
            fprintf( g_values, "%a%c", out[ j ][ i ], j < nout - 1 ? ' ' : '\n' );
         }
      }
      return;
   }

   for( int rep = -1; rep < g_reps && astOK; ) {
      double t0 = now_s();
      for( int i = 0; i < ncall; i++ ) {
         astTranP( map, n, nin, (const double **) in, forward, nout, out );
      }
      t = now_s() - t0;
      if( rep >= 0 ) {
         record( name, what, n, rep++, t/ncall );
      } else if( t < MIN_BATCH_S && ncall < MAXCALLS ) {
         ncall *= 2;
      } else {
         rep = 0;
      }
   }
}

static void do_read( const char *name, const char *text, int dump ) {
   int ncall = 1;
   for( int rep = -1; rep < g_reps && astOK; ) {
      double t0 = now_s();
      double t;
      for( int i = 0; i < ncall; i++ ) {
         astBegin;
         (void) read_object( text, dump, NULL );
         astEnd;
      }
      t = now_s() - t0;
      if( rep >= 0 ) {
         record( name, "read", 1, rep++, t/ncall );
      } else if( t < MIN_BATCH_S && ncall < MAXCALLS ) {
         ncall *= 2;
      } else {
         rep = 0;
      }
   }
}

/* Write the dump of a FrameSet to a file, and print the argument that makes
   this program use it. */
static void save( const char *name, AstObject *obj, int nin,
                  const double *size ) {
   char path[ 1000 ];
   char *text = astToString( obj );
   FILE *fp;
   snprintf( path, sizeof( path ), "%s/%s.ast", g_save, name );
   fp = text ? fopen( path, "w" ) : NULL;
   if( fp ) {
      fputs( text, fp );
      fclose( fp );
      printf( "%s", path );
      for( int j = 0; j < nin; j++ ) {
         printf( "%c%g", j ? ',' : '@', size[ j ] > 0.0 ? size[ j ]
                                                        : DEFAULT_SIZE );
      }
      printf( "\n" );
   } else {
      fprintf( stderr, "%s: cannot be written\n", path );
   }
   astFree( text );
}

/* Run the benchmarks for a grid with the given number of pixels along each
   side. Returns zero if there is not enough memory. */
static int do_grid( const char *name, AstMapping *map, int side, int nin,
                    int nout, const double *size ) {
   double *in[ MAXAX ] = { NULL };
   double *out[ MAXAX ] = { NULL };
   double *back[ MAXAX ] = { NULL };
   int n = side*side;
   int ok = 1;

   for( int j = 0; j < nin || j < nout; j++ ) {
      in[ j ] = malloc( sizeof( double )*(size_t) n );
      out[ j ] = malloc( sizeof( double )*(size_t) n );
      back[ j ] = malloc( sizeof( double )*(size_t) n );
      if( !in[ j ] || !out[ j ] || !back[ j ] ) ok = 0;
   }

   for( int j = 0; j < nin && ok; j++ ) {
      double len = size[ j ] > 0.0 ? size[ j ] : DEFAULT_SIZE;
      for( int i = 0; i < n; i++ ) {
         if( j > 1 ) {
            in[ j ][ i ] = 0.5 + 0.5*len;
         } else if( nin == 1 ) {
            in[ j ][ i ] = 0.5 + len*( i + 0.5 )/n;
         } else {
            int k = j ? i / side : i % side;
            in[ j ][ i ] = 0.5 + len*( k + 0.5 )/side;
         }
      }
   }

   if( ok ) {
      do_transform( name, map, 1, n, nin, in, nout, out );
      if( astOK && astGetI( map, "TranInverse" ) ) {
         int ngood = 0;

/* Use the outputs above, without the positions that have none. They are
   rounded if values are to be compared, so that every version of the library
   is given the same ones. */
         astTranP( map, n, nin, (const double **) in, 1, nout, out );
         for( int i = 0; i < n; i++ ) {
            int good = 1;
            for( int j = 0; j < nout; j++ ) {
               if( out[ j ][ i ] == AST__BAD || !isfinite( out[ j ][ i ] ) ) {
                  good = 0;
               }
            }
            if( !good ) continue;
            for( int j = 0; j < nout; j++ ) {
               double v = out[ j ][ i ];
               out[ j ][ ngood ] = g_values ? (double)(float) v : v;
            }
            ngood++;
         }
         if( ngood > 0 ) {
            do_transform( name, map, 0, ngood, nout, out, nin, back );
         }
      }
   }

   for( int j = 0; j < MAXAX; j++ ) {
      free( in[ j ] );
      free( out[ j ] );
      free( back[ j ] );
   }
   return ok;
}

/* Run the benchmarks for one file. Returns non-zero if it is not usable. */
static int do_file( char *arg ) {
   AstMapping *map;
   AstObject *obj;
   char *at = strrchr( arg, '@' );
   char *cards = NULL;
   char *text;
   char name[ 60 ];
   const char *base;
   const char *use;
   double size[ MAXAX ] = { 0.0 };
   int dump;
   int nin = 0;
   int nout = 0;
   int ok = 0;

   if( at ) {
      char *p = at + 1;
      *at = 0;
      for( int i = 0; i < MAXAX && *p; i++ ) {
         size[ i ] = strtod( p, &p );
         p += ( *p == ',' );
      }
   }

   base = strrchr( arg, '/' );
   base = base ? base + 1 : arg;
   snprintf( name, sizeof( name ), "%.*s", (int) strcspn( base, "." ), base );

   text = read_text( arg );
   if( !text ) {
      fprintf( stderr, "%s: cannot be read\n", arg );
      return 1;
   }
   dump = is_dump( text );
   if( !dump ) cards = make_cards( text );
   use = dump ? text : cards;

   astBegin;
   obj = use ? read_object( use, dump, size ) : NULL;
   if( obj && astOK && astIsAMapping( obj ) ) {
      map = astIsAFrameSet( obj ) ? astGetMapping( obj, AST__BASE, AST__CURRENT )
                                  : (AstMapping *) obj;
      map = astSimplify( map );
      nin = astGetI( map, "Nin" );
      nout = astGetI( map, "Nout" );
      if( g_save && astOK && nin <= MAXAX ) {
         save( name, obj, nin, size );
         ok = 1;
      } else if( astOK && nin <= MAXAX && nout <= MAXAX &&
                 astGetI( map, "TranForward" ) ) {
         ok = 1;
         if( !g_values ) do_read( name, use, dump );
         for( int i = 0; i < g_nside && ok; i++ ) {
            ok = do_grid( name, map, g_side[ i ], nin, nout, size );
         }
      }
   }

   if( !astOK ) {
      astClearStatus;
      ok = 0;
   }
   if( !ok ) fprintf( stderr, "%s: no transformation to time\n", arg );
   astEnd;

   free( cards );
   free( text );
   return !ok;
}

/* Read the list of sides. Returns zero if it is not usable. */
static int set_sides( const char *text ) {
   char *end;
   g_nside = 0;
   do {
      long side = strtol( text, &end, 10 );
      if( end == text || side < 1 || side > MAXLEN || g_nside == MAXSIDE ) {
         return 0;
      }
      g_side[ g_nside++ ] = (int) side;
      text = end + 1;
   } while( *end == ',' );
   return !*end;
}

static void usage( const char *prog ) {
   fprintf( stderr, "Usage: %s [-n side1,side2,...] [-r nreps]\n       "
            "[-o output.csv] [--values file] [--save dir]\n       file[@size1,size2,...] ...\n", prog );
}

int main( int argc, char *argv[] ) {
   int i;
   int nbad = 0;
   int nfile = 0;
   int ok = 1;
   int status = 0;

   g_out = stdout;
   astWatch( &status );

   for( i = 1; i < argc; i++ ) {
      if( !strcmp( argv[ i ], "-n" ) && i + 1 < argc ) {
         ok = set_sides( argv[ ++i ] );
      } else if( !strcmp( argv[ i ], "-r" ) && i + 1 < argc ) {
         g_reps = atoi( argv[ ++i ] );
      } else if( !strcmp( argv[ i ], "-o" ) && i + 1 < argc ) {
         g_out = fopen( argv[ ++i ], "w" );
      } else if( !strcmp( argv[ i ], "--values" ) && i + 1 < argc ) {
         g_values = fopen( argv[ ++i ], "w" );
         if( !g_values ) g_out = NULL;
      } else if( !strcmp( argv[ i ], "--save" ) && i + 1 < argc ) {
         g_save = argv[ ++i ];
      } else {
         break;
      }
   }
   if( i >= argc || !ok || g_reps < 1 || !g_out ) {
      usage( argv[ 0 ] );
      return 1;
   }

   if( !g_values && !g_save ) fprintf( g_out, "transform,n_points,rep,time_s\n" );
   for( ; i < argc; i++ ) {
      nfile++;
      nbad += do_file( argv[ i ] );
      fflush( g_out );
   }

   if( g_out != stdout ) fclose( g_out );
   if( g_values ) fclose( g_values );
   return nbad == nfile;
}
