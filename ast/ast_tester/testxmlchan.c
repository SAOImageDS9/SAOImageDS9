/*
 *  Test the XmlChan class.
 *  Converted from the Fortran test testxmlchan.f.
 *
 *  The Fortran version used COMMON-block source/sink callbacks with a
 *  3-file in-memory array. This C version uses static arrays with C-style
 *  callbacks. The test writes an object via Channel, then via XmlChan
 *  (native and quoted formats), reads back from XmlChan, writes via
 *  Channel again, and compares the two Channel outputs line-by-line.
 */
#include "ast.h"
#include <stdio.h>
#include <string.h>

#define MXLINE 500
#define LINELEN 2048
#define NFILES 3

static char files[NFILES][MXLINE][LINELEN];
static int file_len[NFILES];
static int cur_file;
static int cur_line;

static const char *source( void ) {
   if( cur_line < file_len[cur_file] ) {
      return files[cur_file][cur_line++];
   }
   return NULL;
}

static void sink( const char *line ) {
   if( line && line[0] && file_len[cur_file] < MXLINE ) {
      strncpy( files[cur_file][file_len[cur_file]], line, LINELEN - 1 );
      files[cur_file][file_len[cur_file]][LINELEN - 1] = '\0';
      file_len[cur_file]++;
   }
}

/* Write object to file ifil using a basic Channel */
static void chanwrite( AstObject *obj, int ifil, int *status ) {
   AstChannel *ch;
   if( *status != 0 ) return;
   cur_file = ifil;
   file_len[ifil] = 0;
   ch = astChannel( NULL, sink, " " );
   if( astWrite( ch, obj ) != 1 ) {
      printf( "Failed to write object to Channel\n" );
      *status = 1;
   }
   astAnnul( ch );
}

/* Write object to file ifil using an XmlChan with given format */
static void xmlwrite( AstObject *obj, int ifil, const char *fmt, int *status ) {
   AstXmlChan *ch;
   if( *status != 0 ) return;
   cur_file = ifil;
   file_len[ifil] = 0;
   ch = astXmlChan( NULL, sink, "indent=1,comment=1" );
   astSetI( ch, "XmlLength", LINELEN );
   astSetC( ch, "XmlFormat", fmt );
   if( astWrite( ch, obj ) != 1 ) {
      printf( "Failed to write object to XmlChan\n" );
      *status = 1;
   }
   astAnnul( ch );
}

/* Read object from file ifil using an XmlChan */
static AstObject *xmlread( int ifil, int *status ) {
   AstXmlChan *ch;
   AstObject *obj;
   if( *status != 0 ) return NULL;
   cur_file = ifil;
   cur_line = 0;
   ch = astXmlChan( source, NULL, " " );
   obj = astRead( ch );
   if( !obj ) {
      printf( "Failed to read object from XmlChan\n" );
      *status = 1;
   }
   astAnnul( ch );
   return obj;
}

/* Are files a and b the same, line for line?  Reports the first difference. */
static int samefiles( int a, int b ) {
   int i;
   if( file_len[a] != file_len[b] ) {
      printf( "Files %d and %d have different lengths (%d, %d)\n",
              a, b, file_len[a], file_len[b] );
      return 0;
   }
   for( i = 0; i < file_len[a]; i++ ) {
      if( strcmp( files[a][i], files[b][i] ) != 0 ) {
         printf( "Line %d differs:\n  '%s'\n  '%s'\n",
                 i + 1, files[a][i], files[b][i] );
         return 0;
      }
   }
   return 1;
}

/* The XmlLength limit.  A ZoomMap wrapped in six series CmpMaps ends, as
   XML, in seven closing tags: 66 characters with no space or quote in
   them, longer than a limit of 60.  Written through an XmlChan with
   XmlLength=60 it must come out as lines of at most 60 characters, none
   empty, that concatenate to the text an XmlChan without a limit writes,
   and those lines must read back to the same Object.  The writer used to
   keep the last space and quote of the line before and break such a run
   at its own start, for ever. */
static int testxmllength( int *status ) {
   AstMapping *m;
   AstObject *obj2;
   AstXmlChan *ch;
   int i, k, ok = 1;
   size_t len, total = 0;

   if( *status != 0 ) return 0;

   m = (AstMapping *) astZoomMap( 1, 7.0, " " );
   for( k = 6; k >= 1; k-- ) {
      m = (AstMapping *) astCmpMap( astZoomMap( 1, (double) k, " " ), m, 1, " " );
   }

/* The dump to reproduce, and the XML with no limit, which is one line. */
   chanwrite( (AstObject *) m, 0, status );
   cur_file = 1;
   file_len[1] = 0;
   ch = astXmlChan( NULL, sink, " " );
   if( astWrite( ch, m ) != 1 || file_len[1] != 1 ) {
      printf( "XmlLength: writing without a limit gave %d lines, not 1\n",
              file_len[1] );
      ok = 0;
   }
   astAnnul( ch );

/* The same XML in lines of at most 60 characters. */
   cur_file = 2;
   file_len[2] = 0;
   ch = astXmlChan( NULL, sink, "XmlLength=60" );
   if( astWrite( ch, m ) != 1 ) {
      printf( "XmlLength: writing with XmlLength=60 failed\n" );
      ok = 0;
   }
   astAnnul( ch );
   for( i = 0; i < file_len[2]; i++ ) {
      len = strlen( files[2][i] );
      if( len > 60 ) {
         printf( "XmlLength: line %d has %d characters: '%s'\n", i + 1,
                 (int) len, files[2][i] );
         ok = 0;
      }
      total += len;
   }
   if( ok && total != strlen( files[1][0] ) ) {
      printf( "XmlLength: the %d lines hold %d characters, the unsplit text "
              "%d\n", file_len[2], (int) total, (int) strlen( files[1][0] ) );
      ok = 0;
   }
   if( ok ) {
      total = 0;
      for( i = 0; i < file_len[2]; i++ ) {
         len = strlen( files[2][i] );
         if( strncmp( files[1][0] + total, files[2][i], len ) != 0 ) {
            printf( "XmlLength: line %d is not the next piece of the unsplit "
                    "text: '%s'\n", i + 1, files[2][i] );
            ok = 0;
            break;
         }
         total += len;
      }
   }

/* The lines must read back to the Object. */
   if( ok ) {
      obj2 = xmlread( 2, status );
      if( obj2 ) chanwrite( obj2, 1, status );
      ok = samefiles( 0, 1 );
   }

   if( !ok ) printf( "Test failed on XmlLength=60\n" );
   return ok;
}

int main( void ) {
   int status_value = 0;
   int *status = &status_value;
   int ifmt, ok;
   const char *fmts[2] = { "native", "quoted" };
   AstSkyFrame *sf;
   AstFrame *f;
   AstMapping *m;
   AstFrameSet *fs;
   AstObject *obj, *obj2;

   astWatch( status );
   astBegin;

   /* Create the test object: a FrameSet with a SkyFrame */
   sf = astSkyFrame( " " );
   f = astFrame( 2, " " );
   astSetC( f, "Title", "A new title" );
   m = (AstMapping *)astUnitMap( 2, " " );
   fs = astFrameSet( f, " " );
   astAddFrame( fs, 1, m, sf );
   obj = (AstObject *)fs;

   /* Write object to file 0 via Channel */
   chanwrite( obj, 0, status );

   /* Test each XML format */
   ok = 1;
   for( ifmt = 0; ifmt < 2 && ok; ifmt++ ) {

      /* Write to file 1 via XmlChan */
      xmlwrite( obj, 1, fmts[ifmt], status );

      /* Read back from file 1 */
      obj2 = xmlread( 1, status );

      /* Write to file 2 via Channel */
      if( obj2 ) chanwrite( obj2, 2, status );

      /* Compare files 0 and 2 */
      ok = samefiles( 0, 2 );

      if( !ok ) {
         printf( "Test failed on XmlFormat '%s'\n", fmts[ifmt] );
      }
   }

   if( ok ) ok = testxmllength( status );

   astEnd;

   if( ok && *status == 0 ) {
      printf( " All XmlChan tests passed\n" );
   } else {
      printf( "XmlChan tests failed\n" );
   }
   return ok ? *status : 1;
}
