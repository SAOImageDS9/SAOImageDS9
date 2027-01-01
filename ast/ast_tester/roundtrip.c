/*
 *  roundtrip — read one native-encoded Object and dump it straight back,
 *  or through an XmlChan on the way.
 *
 *  Usage:
 *     roundtrip [--via xml[,<attributes>]] <in> <out>
 *
 *  The output should be byte-identical to the input: reading a dump and
 *  writing it again is the identity, and the ctests registered against this
 *  program assert exactly that over the whole fixture corpus.
 *
 *  With --via xml, the Object read from <in> is first written through an
 *  XmlChan into a buffer of lines and read back from that buffer through a
 *  default XmlChan, and it is the Object read back that is dumped to <out>.
 *  The output must still be byte-identical to the input: an XmlChan writes
 *  every value a Channel writes, doubles with the same AST__DBL_DIG digits,
 *  so a difference is a value the XML writer or the XML reader lost.  The
 *  text after the comma, when there is one, is the attribute string of the
 *  XmlChan that writes, so "--via xml,XmlFormat=quoted" takes the QUOTED
 *  format and "--via xml,XmlLength=60" splits the lines; the XmlChan that
 *  reads is always a default one, as the XML corpus reads its files.  The
 *  XML is also written to <out>.xml, so that a difference can be laid at
 *  the writer's or the reader's door.
 *
 *  This is the only test that can see an attribute lost on load.  Both
 *  simplify test families call astSimplify after reading, and astSimplify sets
 *  IsSimple on every node it visits, so a record dropped by a loader is put
 *  straight back and the comparison cannot tell.  That is why the IsSimp
 *  loader defect fixed in this branch survived: nothing here compared a dump
 *  against a re-dump of the same object.
 *
 *  Channel attributes match those the fixtures were written with -- the
 *  defaults, as gen_simplify_fixtures uses -- so any difference is the
 *  library's, not the harness's.
 */
#include "ast.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A fixture holding an IntraMap names a transformation function that has to be
   registered before the dump can be read, exactly as simplify.c does.  Without
   this the read fails and the fixture would have to be excluded, which would
   lose the round-trip check for nine fixtures. */
static void TestIntraTran( AstMapping *mapping, int npoint, int ncoord_in,
                           const double *ptr_in[], int forward,
                           int ncoord_out, double *ptr_out[] ) {
   int icoord;
   int ipoint;

   (void) mapping;
   (void) forward;

   for( icoord = 0; icoord < ncoord_out; icoord++ ) {
      for( ipoint = 0; ipoint < npoint; ipoint++ ) {
         ptr_out[ icoord ][ ipoint ] = ( icoord < ncoord_in ) ?
            ptr_in[ icoord ][ ipoint ] : AST__BAD;
      }
   }
}

/* The lines the XmlChan that writes delivers to its sink, each as it was
   delivered, and the next one the source of the XmlChan that reads returns.
   Channel source and sink functions take no context, so the buffer is
   static. */
static char **lines = NULL;
static int nlines = 0;
static int capacity = 0;
static int next_line = 0;

static void Sink( const char *line ) {
   char *copy;

   if( nlines == capacity ) {
      capacity = capacity ? 2 * capacity : 256;
      lines = realloc( lines, (size_t) capacity * sizeof( *lines ) );
      if( !lines ) {
         fprintf( stderr, "roundtrip: out of memory\n" );
         exit( 2 );
      }
   }
   copy = malloc( strlen( line ) + 1 );
   if( !copy ) {
      fprintf( stderr, "roundtrip: out of memory\n" );
      exit( 2 );
   }
   strcpy( copy, line );
   lines[ nlines++ ] = copy;
}

static const char *Source( void ) {
   return ( next_line < nlines ) ? lines[ next_line++ ] : NULL;
}

static void FreeLines( void ) {
   int i;

   for( i = 0; i < nlines; i++ ) free( lines[ i ] );
   free( lines );
   lines = NULL;
   nlines = capacity = next_line = 0;
}

/* Write "obj" through an XmlChan with the attributes "attrs" into the line
   buffer, save the lines to "xmlfile", one per line, and read the buffer
   back through a default XmlChan.  Returns the Object read back, or NULL
   after a report on stderr. */
static AstObject *ViaXml( AstObject *obj, const char *attrs,
                          const char *xmlfile ) {
   AstObject *result;
   AstXmlChan *reader;
   AstXmlChan *writer;
   FILE *fp;
   int i;

   writer = astXmlChan( NULL, Sink, "%s", attrs );
   if( astWrite( writer, obj ) != 1 ) {
      fprintf( stderr, "roundtrip: writing the Object through an XmlChan "
               "with \"%s\" failed\n", attrs );
      return NULL;
   }
   writer = astAnnul( writer );

   fp = fopen( xmlfile, "w" );
   if( !fp ) {
      fprintf( stderr, "roundtrip: cannot write %s\n", xmlfile );
      return NULL;
   }
   for( i = 0; i < nlines; i++ ) fprintf( fp, "%s\n", lines[ i ] );
   if( fclose( fp ) ) {
      fprintf( stderr, "roundtrip: cannot write %s\n", xmlfile );
      return NULL;
   }

   reader = astXmlChan( Source, NULL, " " );
   result = astRead( reader );
   reader = astAnnul( reader );
   if( !result ) {
      fprintf( stderr, "roundtrip: reading the XML in %s back failed\n",
               xmlfile );
   }
   return result;
}

int main( int argc, char *argv[] ) {
   AstChannel *chin;
   AstChannel *chout;
   AstObject *obj;
   char *xmlfile = NULL;
   const char *attrs = "";
   const char *in;
   const char *out;
   const char *via = NULL;
   int iarg = 1;
   int status_value = 0;
   int *status = &status_value;

   if( argc > 2 && !strcmp( argv[ 1 ], "--via" ) ) {
      via = argv[ 2 ];
      iarg = 3;
   }
   if( argc - iarg != 2 ) {
      fprintf( stderr, "usage: roundtrip [--via xml[,<attributes>]] <in> <out>\n" );
      return 2;
   }
   in = argv[ iarg ];
   out = argv[ iarg + 1 ];

/* The only Channel class to go through is XmlChan; what follows the comma
   is handed to it as its attributes. */
   if( via ) {
      if( strncmp( via, "xml", 3 ) || ( via[ 3 ] && via[ 3 ] != ',' ) ) {
         fprintf( stderr, "roundtrip: --via takes xml[,<attributes>], "
                  "not \"%s\"\n", via );
         return 2;
      }
      if( via[ 3 ] ) attrs = via + 4;
      xmlfile = malloc( strlen( out ) + 5 );
      if( !xmlfile ) {
         fprintf( stderr, "roundtrip: out of memory\n" );
         return 2;
      }
      sprintf( xmlfile, "%s.xml", out );
   }

   astWatch( &status_value );

/* The same four registrations simplify.c makes, so the same fixtures are
   readable here. */
   astIntraReg_( "simplifyidentity", 1, 1, TestIntraTran,
                 AST__SIMPFI | AST__SIMPIF,
                 "Identity IntraMap for simplify fixtures",
                 "AST test suite", "starlink-ast", status );
   astIntraReg_( "simplifyidentity2", 1, 1, TestIntraTran,
                 AST__SIMPFI | AST__SIMPIF,
                 "Second identity IntraMap for simplify fixtures",
                 "AST test suite", "starlink-ast", status );
   astIntraReg_( "nosimpfi", 1, 1, TestIntraTran, AST__SIMPIF,
                 "IntraMap without SIMPFI for simplify fixtures",
                 "AST test suite", "starlink-ast", status );
   astIntraReg_( "nosimpif", 1, 1, TestIntraTran, AST__SIMPFI,
                 "IntraMap without SIMPIF for simplify fixtures",
                 "AST test suite", "starlink-ast", status );

   astBegin;

   chin = astChannel( NULL, NULL, "SourceFile=%s", in );
   obj = astRead( chin );
   if( !obj ) {
      fprintf( stderr, "roundtrip: astRead failed for %s\n", in );
      astEnd;
      free( xmlfile );
      return 1;
   }

/* Through the XmlChan: the Object dumped below is the one read back. */
   if( via ) {
      obj = ViaXml( obj, attrs, xmlfile );
      FreeLines();
      if( !obj ) {
         astEnd;
         free( xmlfile );
         return 1;
      }
   }

   chout = astChannel( NULL, NULL, "SinkFile=%s", out );
   if( astWrite( chout, obj ) != 1 ) {
      fprintf( stderr, "roundtrip: astWrite failed for %s\n", out );
      astEnd;
      free( xmlfile );
      return 1;
   }

   astEnd;
   free( xmlfile );
   return ( status_value != 0 );
}
