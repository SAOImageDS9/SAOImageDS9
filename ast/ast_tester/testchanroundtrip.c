/*
*  Name:
*     testchanroundtrip

*  Purpose:
*     Round-trip every Native fixture through the NATIVE formats of
*     XmlChan and YamlChan.

*  Description:
*     Every file below $srcdir/fixtures whose name ends in ".map", ".simp"
*     or ".ast" is read with a plain Channel, one Object after another.
*     Each Object read is written through an XmlChan with XmlFormat=NATIVE
*     and through a YamlChan with YamlEncoding=NATIVE, each into a buffer
*     of lines, and read back from that buffer by a fresh channel of the
*     same kind and format. The Object read back and the Object first read
*     are both dumped through a plain Channel, and the two dumps must be
*     identical, byte for byte: an XmlChan or a YamlChan in its NATIVE
*     format is a transliteration of the dump, so any difference is a
*     value its writer or its reader lost.
*
*     An Object the plain Channel cannot read is counted as unread and is
*     not a failure; reading stops at the first such Object of a file.
*
*     One line is printed for each failure, naming the file, the index of
*     the Object within it (counting from 1), the channel, and the first
*     line at which the two dumps differ. The test fails if a failure is
*     not listed in "expected" below, if a listed failure does not occur,
*     or if the number of files found or of Objects read, unread or
*     compared is not the number recorded below.

*  Notes:
*     - This is a native C test with no Fortran original.
*     - The YamlChan half is skipped, with a message, when AST was built
*       without a YAML backend: the probe write then fails with
*       AST__NOYAML.
*     - The fixtures are read from the source tree. A cut-down
*       distribution carries only some of them (fixtures/DIST_TIER says
*       "cutdown"), so there the test exits with 77, which automake
*       reports as a skip, and the CMake build registers it as a disabled
*       test that does not run this program.
*     - The fixture tree is walked with the POSIX <dirent.h> and
*       <sys/stat.h>, as transform_oracle_util.c walks the oracle's
*       fixtures.
*/
#include "ast.h"
#include "ast_err.h"

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/* The number of fixture files found, Objects read from them, Objects the
   plain Channel could not read, and Objects compared through each channel.
   A change to the fixture tree changes these, and the change must be made
   here deliberately. */
#define EXPECTED_FILES 1109
#define EXPECTED_OBJECTS 1109
#define EXPECTED_UNREAD 0

/* Round trips known to fail, of which there are none.  An entry names the
   file (relative to the fixture root), the index of the Object within the
   file, the channel ("xml" or "yaml") and why it fails.  The number of
   failures must be the number of entries. */
static const struct {
   const char *file;
   int index;
   const char *channel;
   const char *reason;
} expected[] = {
   { NULL, 0, NULL, NULL }
};

#define NEXPECTED ( (int) ( sizeof( expected ) / sizeof( expected[ 0 ] ) ) - 1 )

/* Whether each expected failure occurred. */
static int seen[ sizeof( expected ) / sizeof( expected[ 0 ] ) ];

/* A fixture holding an IntraMap names a transformation function that must be
   registered before the dump can be read; the registrations are those of
   simplify.c and roundtrip.c. */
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

static void *Alloc( void *ptr, size_t size ) {
   ptr = realloc( ptr, size );
   if( !ptr ) {
      fprintf( stderr, "testchanroundtrip: out of memory\n" );
      exit( 2 );
   }
   return ptr;
}

static char *Copy( const char *text ) {
   char *result = Alloc( NULL, strlen( text ) + 1 );
   strcpy( result, text );
   return result;
}

/* Return "a" and "b" joined by a "/", or "b" alone when "a" is empty. The
   caller frees it. */
static char *Join( const char *a, const char *b ) {
   size_t n = strlen( a ) + strlen( b ) + 2;
   char *result = Alloc( NULL, n );
   snprintf( result, n, "%s%s%s", a, *a ? "/" : "", b );
   return result;
}

/* The error messages AST reports, kept so that a failure can show them.
   They are not printed as they arrive, because the Objects the plain
   Channel cannot read would fill the log. */
static char errors[ 4096 ];

static void CaptureErr( int status_value, const char *message ) {
   size_t used = strlen( errors );
   (void) status_value;
   if( used + strlen( message ) + 2 < sizeof( errors ) ) {
      strcat( errors, message );
      strcat( errors, "\n" );
   }
}

/* A buffer of lines: what a writing channel delivers to its sink, and what
   the source of a reading channel hands out again.  Channel source and sink
   functions take no context, so the buffer is static. */
static char **lines = NULL;
static int nlines = 0;
static int capacity = 0;
static int next_line = 0;

static void LineSink( const char *line ) {
   if( nlines == capacity ) {
      capacity = capacity ? 2 * capacity : 256;
      lines = Alloc( lines, (size_t) capacity * sizeof( *lines ) );
   }
   lines[ nlines++ ] = Copy( line );
}

static const char *LineSource( void ) {
   return ( next_line < nlines ) ? lines[ next_line++ ] : NULL;
}

static void ClearLines( void ) {
   int i;
   for( i = 0; i < nlines; i++ ) free( lines[ i ] );
   nlines = next_line = 0;
}

/* The Native dump of an Object, one string with a newline after each
   line. */
static char *dump = NULL;
static size_t dump_len = 0;
static size_t dump_cap = 0;

static void DumpSink( const char *line ) {
   size_t n = strlen( line );
   if( dump_len + n + 2 > dump_cap ) {
      dump_cap = 2 * ( dump_len + n + 2 );
      dump = Alloc( dump, dump_cap );
   }
   memcpy( dump + dump_len, line, n );
   dump_len += n;
   dump[ dump_len++ ] = '\n';
   dump[ dump_len ] = 0;
}

/* Return the Native dump of "obj" through a default Channel, or NULL if
   the write fails. The caller frees it. */
static char *Dump( AstObject *obj ) {
   AstChannel *ch;
   int ok;

   dump_len = 0;
   if( dump ) dump[ 0 ] = 0;
   ch = astChannel( NULL, DumpSink, " " );
   ok = ( astWrite( ch, obj ) == 1 ) && astOK;
   ch = astAnnul( ch );
   return ( ok && dump ) ? Copy( dump ) : NULL;
}

/* Write "obj" through a channel of kind "channel" ("xml" or "yaml") with
   the attributes "attrs" into the line buffer, and read it back through a
   fresh channel of the same kind and attributes. Returns the Object read
   back, or NULL with "*stage" naming the step that failed. */
static AstObject *Through( AstObject *obj, const char *channel,
                           const char *attrs, const char **stage ) {
   AstChannel *reader;
   AstChannel *writer;
   AstObject *result;
   int nwritten;

   ClearLines();
   if( !strcmp( channel, "xml" ) ) {
      writer = (AstChannel *) astXmlChan( NULL, LineSink, "%s", attrs );
   } else {
      writer = (AstChannel *) astYamlChan( NULL, LineSink, "%s", attrs );
   }
   nwritten = astWrite( writer, obj );
   writer = astAnnul( writer );
   if( nwritten != 1 || !astOK ) {
      *stage = "write";
      return NULL;
   }

   if( !strcmp( channel, "xml" ) ) {
      reader = (AstChannel *) astXmlChan( LineSource, NULL, "%s", attrs );
   } else {
      reader = (AstChannel *) astYamlChan( LineSource, NULL, "%s", attrs );
   }
   result = astRead( reader );
   reader = astAnnul( reader );
   if( !result || !astOK ) {
      *stage = "read";
      if( result ) result = astAnnul( result );
      return NULL;
   }
   return result;
}

/* Print line "line" of a dump, labelled "label": the "n" characters at
   "text", or a marker if the dump has ended. */
static void PrintLine( int line, const char *label, const char *text,
                       size_t n ) {
   if( *text ) {
      printf( "    line %d %s %.*s\n", line, label, (int) n, text );
   } else {
      printf( "    line %d %s <end of dump>\n", line, label );
   }
}

/* Print the first line at which "a" and "b" differ. */
static void PrintFirstDifference( const char *a, const char *b ) {
   int line = 1;
   const char *ea;
   const char *eb;
   size_t na;
   size_t nb;

   while( *a || *b ) {
      ea = strchr( a, '\n' );
      eb = strchr( b, '\n' );
      na = ea ? (size_t) ( ea - a ) : strlen( a );
      nb = eb ? (size_t) ( eb - b ) : strlen( b );
      if( na != nb || strncmp( a, b, na ) ) {
         PrintLine( line, "first:  ", a, na );
         PrintLine( line, "through:", b, nb );
         return;
      }
      a += na + ( ea ? 1 : 0 );
      b += nb + ( eb ? 1 : 0 );
      line++;
   }
}

/* Return the index in "expected" of the given failure, or -1. */
static int FindExpected( const char *file, int index, const char *channel ) {
   int i;
   for( i = 0; i < NEXPECTED; i++ ) {
      if( !strcmp( expected[ i ].file, file ) && expected[ i ].index == index &&
          !strcmp( expected[ i ].channel, channel ) ) return i;
   }
   return -1;
}

/* The fixture files, as paths relative to the fixture root. */
static char **files = NULL;
static int nfiles = 0;
static int files_cap = 0;

static int HasSuffix( const char *name, const char *suffix ) {
   size_t n = strlen( name );
   size_t s = strlen( suffix );
   return n > s && !strcmp( name + n - s, suffix );
}

/* Add each fixture below "root"/"rel" (rel empty at the top) to "files". */
static void Walk( const char *root, const char *rel ) {
   DIR *dir;
   struct dirent *entry;
   struct stat st;
   char *path;
   char *sub;

   path = *rel ? Join( root, rel ) : Copy( root );
   dir = opendir( path );
   if( !dir ) {
      fprintf( stderr, "testchanroundtrip: cannot open %s\n", path );
      exit( 2 );
   }
   while( ( entry = readdir( dir ) ) ) {
      if( entry->d_name[ 0 ] == '.' ) continue;
      sub = Join( rel, entry->d_name );
      free( path );
      path = Join( root, sub );
      if( stat( path, &st ) ) {
         fprintf( stderr, "testchanroundtrip: cannot stat %s\n", path );
         exit( 2 );
      }
      if( S_ISDIR( st.st_mode ) ) {
         Walk( root, sub );
         free( sub );
      } else if( S_ISREG( st.st_mode ) &&
                 ( HasSuffix( sub, ".map" ) || HasSuffix( sub, ".simp" ) ||
                   HasSuffix( sub, ".ast" ) ) ) {
         if( nfiles == files_cap ) {
            files_cap = files_cap ? 2 * files_cap : 1024;
            files = Alloc( files, (size_t) files_cap * sizeof( *files ) );
         }
         files[ nfiles++ ] = sub;
      } else {
         free( sub );
      }
   }
   closedir( dir );
   free( path );
}

static int CompareNames( const void *a, const void *b ) {
   return strcmp( *(char * const *) a, *(char * const *) b );
}

/* Return non-zero if the fixture tree is a cut-down distribution. */
static int CutDown( const char *root ) {
   FILE *fp;
   char *path;
   char tier[ 32 ] = "";

   path = Join( root, "DIST_TIER" );
   fp = fopen( path, "r" );
   free( path );
   if( !fp ) return 0;
   if( !fgets( tier, sizeof( tier ), fp ) ) tier[ 0 ] = 0;
   fclose( fp );
   return !strncmp( tier, "cutdown", 7 );
}

/* Return non-zero if this AST has a YAML backend: a YamlChan can write. */
static int HaveYaml( void ) {
   AstObject *obj;
   AstYamlChan *ch;
   int result;

   ClearLines();
   obj = (AstObject *) astUnitMap( 1, " " );
   ch = astYamlChan( NULL, LineSink, "YamlEncoding=NATIVE" );
   astWrite( ch, obj );
   result = astOK;
   if( astStatus == AST__NOYAML ) astClearStatus;
   ch = astAnnul( ch );
   obj = astAnnul( obj );
   ClearLines();
   return result;
}

int main( void ) {
   static const struct {
      const char *name;
      const char *attrs;
   } channels[] = {
      { "xml", "XmlFormat=NATIVE" },
      { "yaml", "YamlEncoding=NATIVE" }
   };
   AstChannel *chin;
   AstObject *back;
   AstObject *obj;
   char *dump1;
   char *dump2;
   char *path;
   char *root;
   const char *srcdir;
   const char *stage;
   int compared[ 2 ] = { 0, 0 };
   int exp;
   int failed = 0;
   int ichan;
   int ifile;
   int index;
   int nchan;
   int nfail = 0;
   int nobjects = 0;
   int nunread = 0;
   int status_value = 0;
   int *status = &status_value;

   srcdir = getenv( "srcdir" );
   if( !srcdir || !*srcdir ) srcdir = ".";
   root = Join( srcdir, "fixtures" );

   if( CutDown( root ) ) {
      printf( "testchanroundtrip: skipped (a cut-down distribution carries "
              "only some of the fixtures)\n" );
      free( root );
      return 77;
   }

   astWatch( &status_value );
   astSetPutErr( CaptureErr );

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

   nchan = 2;
   if( !HaveYaml() ) {
      printf( "testchanroundtrip: YamlChan half skipped (no YAML backend "
              "compiled)\n" );
      nchan = 1;
   }

   Walk( root, "" );
   qsort( files, (size_t) nfiles, sizeof( *files ), CompareNames );

   for( ifile = 0; ifile < nfiles; ifile++ ) {
      path = Join( root, files[ ifile ] );

      astBegin;
      chin = astChannel( NULL, NULL, "SourceFile=%s", path );
      for( index = 1; ; index++ ) {
         errors[ 0 ] = 0;
         obj = astRead( chin );
         if( !astOK ) {
            astClearStatus;
            nunread++;
            break;
         }
         if( !obj ) break;
         nobjects++;

         dump1 = Dump( obj );
         if( !dump1 ) {
            printf( "%s: Object %d: cannot dump the Object read:\n%s",
                    files[ ifile ], index, errors );
            astClearStatus;
            failed = 1;
            obj = astAnnul( obj );
            continue;
         }

         for( ichan = 0; ichan < nchan; ichan++ ) {
            errors[ 0 ] = 0;
            stage = NULL;
            dump2 = NULL;
            back = Through( obj, channels[ ichan ].name,
                            channels[ ichan ].attrs, &stage );
            if( back ) {
               dump2 = Dump( back );
               if( !dump2 ) stage = "dump";
               back = astAnnul( back );
            }
            compared[ ichan ]++;
            if( dump2 && !strcmp( dump1, dump2 ) ) {
               exp = FindExpected( files[ ifile ], index,
                                   channels[ ichan ].name );
               if( exp >= 0 ) {
                  seen[ exp ] = 1;
                  printf( "%s: Object %d: %s: listed as failing, but "
                          "passed\n", files[ ifile ], index,
                          channels[ ichan ].name );
                  failed = 1;
               }
            } else {
               nfail++;
               exp = FindExpected( files[ ifile ], index,
                                   channels[ ichan ].name );
               printf( "%s: Object %d: %s: %s%s\n", files[ ifile ], index,
                       channels[ ichan ].name,
                       stage ? stage : "the dumps differ",
                       stage ? " failed" : "" );
               if( stage ) {
                  printf( "%s", errors );
               } else {
                  PrintFirstDifference( dump1, dump2 );
               }
               if( exp >= 0 ) {
                  seen[ exp ] = 1;
                  printf( "    (expected: %s)\n", expected[ exp ].reason );
               } else {
                  failed = 1;
               }
               astClearStatus;
            }
            free( dump2 );
         }
         free( dump1 );
         obj = astAnnul( obj );
      }
      chin = astAnnul( chin );
      astEnd;
      free( path );
   }

   for( exp = 0; exp < NEXPECTED; exp++ ) {
      if( !seen[ exp ] &&
          ( nchan > 1 || strcmp( expected[ exp ].channel, "yaml" ) ) ) {
         printf( "%s: Object %d: %s: listed as failing, but not seen\n",
                 expected[ exp ].file, expected[ exp ].index,
                 expected[ exp ].channel );
         failed = 1;
      }
   }

   printf( "testchanroundtrip: %d files, %d Objects read, %d unread, "
           "%d compared through XmlChan, %d through YamlChan, %d failures\n",
           nfiles, nobjects, nunread, compared[ 0 ], compared[ 1 ], nfail );

   if( nfiles != EXPECTED_FILES ) {
      printf( "testchanroundtrip: found %d files, expected %d\n", nfiles,
              EXPECTED_FILES );
      failed = 1;
   }
   if( nobjects != EXPECTED_OBJECTS ) {
      printf( "testchanroundtrip: read %d Objects, expected %d\n", nobjects,
              EXPECTED_OBJECTS );
      failed = 1;
   }
   if( nfail != NEXPECTED ) {
      printf( "testchanroundtrip: %d failures, expected %d\n", nfail,
              NEXPECTED );
      failed = 1;
   }
   if( nunread != EXPECTED_UNREAD ) {
      printf( "testchanroundtrip: %d Objects unread, expected %d\n", nunread,
              EXPECTED_UNREAD );
      failed = 1;
   }
   for( ichan = 0; ichan < nchan; ichan++ ) {
      if( compared[ ichan ] != EXPECTED_OBJECTS ) {
         printf( "testchanroundtrip: compared %d Objects through %s, "
                 "expected %d\n", compared[ ichan ], channels[ ichan ].name,
                 EXPECTED_OBJECTS );
         failed = 1;
      }
   }

   for( ifile = 0; ifile < nfiles; ifile++ ) free( files[ ifile ] );
   free( files );
   ClearLines();
   free( lines );
   free( dump );
   free( root );

   if( failed ) {
      printf( "testchanroundtrip: FAILED\n" );
      return 1;
   }
   printf( "testchanroundtrip: passed\n" );
   return 0;
}
