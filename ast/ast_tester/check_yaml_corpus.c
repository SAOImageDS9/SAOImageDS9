/*
 * check_yaml_corpus: check one row of the YAML corpus in fixtures/yaml
 * against its expectation files.
 *
 * Usage:
 *   check_yaml_corpus [--write] <fixtures-dir> <name>
 *
 * <fixtures-dir> is the fixture root, holding yaml/corpus.txt, and <name>
 * names the row of corpus.txt.  The layout of the corpus and the meaning
 * of each expectation file are given in fixtures/yaml/README.md; the same
 * files are the expectations of the YamlChan of the Rust port of AST, so
 * the two libraries are held to the same text.
 *
 * What is checked depends on the kind the row gives:
 *   - object: yaml/<name>.asdf, read once through a YamlChan with the
 *     row's PreserveName, must give an Object whose Native dump through a
 *     default Channel is yaml/<name>.native, and after the read the
 *     YamlEncoding attribute of the YamlChan must be set and be ASDF;
 *   - rejected: yaml/rejected/<name>.asdf, read once through a YamlChan
 *     with the row's PreserveName, must fail with the status whose name is
 *     the first line of yaml/rejected/<name>.error, and the first message
 *     astPutErr receives after the context message that names the calling
 *     routine must be its second line.  An .error file whose only line is
 *     NULL says instead that the read gives no Object and no error.
 *
 * The document is delivered to the YamlChan one line at a time, each line
 * being the text up to a newline, without the newline.  A carriage return
 * before the newline is kept, so that a document with CRLF line endings
 * reaches the YamlChan as it would from a file read by a source function
 * that removes only the newline.
 *
 * The dumps are compared by the rule of compare_dumps.c, which is included
 * here so that the rule has one definition: every numeric token by AST's
 * own astEQUAL, every other token and the white space between tokens
 * exactly, on every platform, as check_xml_corpus.c compares them.  The
 * error files are compared exactly.
 *
 * With --write, <fixtures-dir> is the source root of the fixtures and the
 * expectation file of the row is captured from the library before it is
 * checked: the .native file of an object row, the .error file of a
 * rejected row.  The file the name would have as a row of the other kind
 * is removed, and the exit status is that of the check that follows.  The
 * documents and corpus.txt are never written: a row is added to corpus.txt
 * by hand, and the CMake target regen_yaml_corpus captures every row.
 *
 * Exit status: 0 when every expectation of the row is met, 1 when one is
 * not, 2 for a usage error or a missing file.
 */
#define COMPARE_DUMPS_NO_MAIN
#include "compare_dumps.c"

#include "ast.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The C names of the error codes an .error file may name.  A new code is
   added here and nowhere else. */
static const struct {
   const char *name;
   int code;
} ERROR_CODES[] = {
   { "AST__BASDF", AST__BASDF },
   { "AST__BYAML", AST__BYAML },
   { "AST__INTER", AST__INTER },
   { "AST__LYAML", AST__LYAML },
   { "AST__MPGER", AST__MPGER },
   { "AST__MPPER", AST__MPPER },
   { "AST__NOTMP", AST__NOTMP },
   { "AST__YAML", AST__YAML },
};
#define NERROR_CODES ( (int) ( sizeof( ERROR_CODES ) / sizeof( ERROR_CODES[ 0 ] ) ) )

/* The text of an .error file recording a read that gives no Object and no
   error. */
#define NULL_RESULT "NULL\n"

/* The kinds of row. */
typedef enum { KIND_OBJECT, KIND_REJECTED } Kind;

/* The subdirectory of yaml/ holding the files of each kind of row. */
static const char *const KIND_DIRS[] = { "", "rejected/" };

/* A row of corpus.txt: its kind and the PreserveName of the YamlChan that
   reads its document. */
typedef struct {
   Kind kind;
   int preservename;
} Row;

/* A growing, null-terminated text. */
typedef struct {
   char *text;
   size_t len;
   size_t cap;
} Text;

/* The row and the number of failed checks, for reports. */
static const char *docname = "";
static int nfail = 0;

/* The Text the sink appends to. */
static Text *sink_text = NULL;

/* The remainder of the text the source delivers lines from. */
static char *source_pos = NULL;
static char *source_end = NULL;

/* The first error message astPutErr received while capturing, and the
   number of messages received. */
static char first_error[ 4096 ];
static int have_error = 0;
static int nmessages = 0;

/* Record a failed check. */
static void fail( const char *fmt, ... )
   __attribute__((format(printf, 1, 2)));
static void fail( const char *fmt, ... ) {
   va_list ap;
   printf( "%s: ", docname );
   va_start( ap, fmt );
   vprintf( fmt, ap );
   va_end( ap );
   printf( "\n" );
   nfail++;
}

static void text_init( Text *t ) {
   t->cap = 256;
   t->len = 0;
   t->text = malloc( t->cap );
   if( !t->text ) {
      fprintf( stderr, "out of memory\n" );
      exit( 2 );
   }
   t->text[ 0 ] = '\0';
}

static void text_free( Text *t ) {
   free( t->text );
   t->text = NULL;
   t->len = t->cap = 0;
}

static void text_append( Text *t, const char *s ) {
   size_t n = strlen( s );
   if( t->len + n + 1 > t->cap ) {
      while( t->len + n + 1 > t->cap ) t->cap *= 2;
      t->text = realloc( t->text, t->cap );
      if( !t->text ) {
         fprintf( stderr, "out of memory\n" );
         exit( 2 );
      }
   }
   memcpy( t->text + t->len, s, n + 1 );
   t->len += n;
}

/* Append each line the channel writes, followed by a newline, to the Text
   in sink_text, exactly as the line is delivered. */
static void sink( const char *line ) {
   if( !sink_text ) return;
   text_append( sink_text, line );
   text_append( sink_text, "\n" );
}

/* Deliver the next line of the source text, without its newline.  A
   carriage return before the newline is kept.  A newline ending the text
   does not start another line. */
static const char *source( void ) {
   char *line;
   char *nl;

   if( !source_pos || source_pos >= source_end ) return NULL;
   line = source_pos;
   nl = memchr( line, '\n', (size_t) ( source_end - line ) );
   if( nl ) {
      *nl = '\0';
      source_pos = nl + 1;
   } else {
      source_pos = source_end;
   }
   return line;
}

/* The first report of an error made within a call to a public function is
   preceded by a context message, "AST: Error in routine ... at line ... in
   file ...", naming the caller's routine, line and file (astError_ in
   src/error.c).  That message says where this program called the library,
   not what the library reported, so it is passed over: the message an
   .error file records is the first one after it. */
static void capture_err( int status_value, const char *message ) {
   (void) status_value;
   nmessages++;
   if( nmessages == 1 && !strncmp( message, "AST: Error", 10 ) ) return;
   if( !have_error ) {
      snprintf( first_error, sizeof first_error, "%s", message );
      have_error = 1;
   }
}

/* The path of a file of the corpus for a row of kind "kind". */
static void corpus_path( char *buf, size_t size, const char *dir, Kind kind,
                         const char *name, const char *ext ) {
   if( (size_t) snprintf( buf, size, "%s/yaml/%s%s%s%s", dir,
                          KIND_DIRS[ kind ], name, ext ? "." : "",
                          ext ? ext : "" ) >= size ) {
      fprintf( stderr, "path too long: %s/yaml/%s%s\n", dir,
               KIND_DIRS[ kind ], name );
      exit( 2 );
   }
}

static int file_exists( const char *path ) {
   FILE *fp = fopen( path, "r" );
   if( !fp ) return 0;
   fclose( fp );
   return 1;
}

/* Read the whole of a file into "t", which is initialised here. */
static void read_file( const char *path, Text *t ) {
   char buf[ 4096 ];
   size_t n;
   FILE *fp = fopen( path, "rb" );
   if( !fp ) {
      fprintf( stderr, "%s: cannot open %s\n", docname, path );
      exit( 2 );
   }
   text_init( t );
   while( ( n = fread( buf, 1, sizeof buf - 1, fp ) ) > 0 ) {
      buf[ n ] = '\0';
      if( strlen( buf ) != n ) {
         fprintf( stderr, "%s: %s holds a null character\n", docname, path );
         exit( 2 );
      }
      text_append( t, buf );
   }
   fclose( fp );
}

/* Does "got" match the expected text "want"?  Identical texts match, and
   so do texts with the same number of lines whose lines match by the rule
   of compare_dumps.c and end alike, so that a text without its final
   newline differs from one with it. */
static int texts_match( const char *got, const char *want ) {
   char *g;
   char *w;
   char *gl;
   char *wl;
   int ok = 1;

   if( !strcmp( got, want ) ) return 1;

   g = malloc( strlen( got ) + 1 );
   w = malloc( strlen( want ) + 1 );
   if( !g || !w ) {
      fprintf( stderr, "out of memory\n" );
      exit( 2 );
   }
   strcpy( g, got );
   strcpy( w, want );
   gl = g;
   wl = w;
   while( ok && *gl && *wl ) {
      char *gn = strchr( gl, '\n' );
      char *wn = strchr( wl, '\n' );
      if( gn ) *gn = '\0';
      if( wn ) *wn = '\0';
      ok = ( ( gn != NULL ) == ( wn != NULL ) ) && lines_match( gl, wl );
      gl = gn ? gn + 1 : gl + strlen( gl );
      wl = wn ? wn + 1 : wl + strlen( wl );
   }
   if( ok ) ok = !*gl && !*wl;
   free( g );
   free( w );
   return ok;
}

/* Whether the expectation files are being captured (--write). */
static int writing = 0;

/* Write "text" as the expectation file of extension "ext" of the row, of
   kind "kind". */
static void write_text( const char *dir, Kind kind, const char *ext,
                        const char *text ) {
   char path[ 4096 ];
   FILE *fp;
   int ok = 0;

   corpus_path( path, sizeof path, dir, kind, docname, ext );
   fp = fopen( path, "w" );
   if( fp ) {
      ok = fputs( text, fp ) != EOF;
      if( fclose( fp ) ) ok = 0;
   }
   if( !ok ) {
      fprintf( stderr, "%s: cannot write %s\n", docname, path );
      exit( 2 );
   }
}

/* Remove the expectation file of extension "ext" the row would have as a
   row of kind "kind", if there is one. */
static void remove_expectation( const char *dir, Kind kind, const char *ext ) {
   char path[ 4096 ];

   corpus_path( path, sizeof path, dir, kind, docname, ext );
   if( !file_exists( path ) ) return;
   if( remove( path ) ) {
      fprintf( stderr, "%s: cannot remove %s\n", docname, path );
      exit( 2 );
   }
}

/* The C name of the error code "code". */
static const char *error_code_name( int code ) {
   int i;

   for( i = 0; i < NERROR_CODES; i++ ) {
      if( ERROR_CODES[ i ].code == code ) return ERROR_CODES[ i ].name;
   }
   fprintf( stderr, "%s: the read fails with status %d, which has no name "
            "here; add it to ERROR_CODES\n", docname, code );
   exit( 2 );
}

/* Make "text" the text the source delivers, a copy of which is returned
   for end_source to free. */
static char *start_source( const char *text ) {
   size_t n = strlen( text );
   char *copy = malloc( n + 1 );
   if( !copy ) {
      fprintf( stderr, "out of memory\n" );
      exit( 2 );
   }
   memcpy( copy, text, n + 1 );
   source_pos = copy;
   source_end = copy + n;
   return copy;
}

static void end_source( char *copy ) {
   source_pos = source_end = NULL;
   free( copy );
}

/* Append the Native dump of "obj", written by a default Channel, to "t". */
static void dump( AstObject *obj, Text *t ) {
   AstChannel *ch = astChannel( NULL, sink, " " );
   sink_text = t;
   astWrite( ch, obj );
   sink_text = NULL;
   ch = astAnnul( ch );
}

/* Report and clear an error left by the step "what". */
static int failed( const char *what ) {
   if( astOK ) return 0;
   fail( "%s failed with status %d", what, astStatus );
   astClearStatus;
   return 1;
}

/* Read "doc" once through a YamlChan with the row's PreserveName,
   capturing the first message astPutErr receives.  Returns the status the
   read left, which is then cleared, and in "gotobj" whether the read gave
   an Object. */
static int read_capturing( const char *doc, const Row *row, int *gotobj ) {
   AstYamlChan *ch;
   AstObject *obj;
   char *copy;
   int code;

   first_error[ 0 ] = '\0';
   have_error = 0;
   nmessages = 0;
   copy = start_source( doc );
   astSetPutErr( capture_err );
   ch = astYamlChan( source, NULL, "PreserveName=%d", row->preservename );
   obj = astRead( ch );
   astSetPutErr( NULL );
   code = astStatus;
   astClearStatus;
   *gotobj = obj != NULL;
   if( obj ) obj = astAnnul( obj );
   ch = astAnnul( ch );
   end_source( copy );
   return code;
}

/* The checks of an object row: the document reads to an Object dumped as
   the .native file, and leaves YamlEncoding set to ASDF. */
static void check_object( const char *dir, const Row *row ) {
   char path[ 4096 ];
   AstYamlChan *ch;
   AstObject *obj;
   Text doc;
   Text t;
   char *copy;
   const char *enc;

   corpus_path( path, sizeof path, dir, KIND_OBJECT, docname, "asdf" );
   read_file( path, &doc );
   if( writing ) remove_expectation( dir, KIND_REJECTED, "error" );

   copy = start_source( doc.text );
   ch = astYamlChan( source, NULL, "PreserveName=%d", row->preservename );
   obj = astRead( ch );
   if( !failed( "reading the document" ) ) {
      if( !obj ) {
         fail( "the read gives no Object" );
      } else {
         text_init( &t );
         dump( obj, &t );
         if( !failed( "dumping the Object read" ) ) {
            if( writing ) write_text( dir, KIND_OBJECT, "native", t.text );
            corpus_path( path, sizeof path, dir, KIND_OBJECT, docname,
                         "native" );
            {
               Text want;
               read_file( path, &want );
               if( !texts_match( t.text, want.text ) ) {
                  fail( "the text differs from %s.native\n--- got\n%s"
                        "--- expected\n%s", docname, t.text, want.text );
               }
               text_free( &want );
            }
         }
         text_free( &t );
         obj = astAnnul( obj );
      }

      if( !astTest( ch, "YamlEncoding" ) ) {
         fail( "YamlEncoding is not set after the read" );
      } else {
         enc = astGetC( ch, "YamlEncoding" );
         if( !failed( "getting YamlEncoding" ) && strcmp( enc, "ASDF" ) ) {
            fail( "YamlEncoding is %s after the read, not ASDF", enc );
         }
      }
      failed( "testing YamlEncoding" );
   }
   if( obj ) obj = astAnnul( obj );
   ch = astAnnul( ch );
   end_source( copy );
   text_free( &doc );
}

/* The capture of a rejected row: its .error file from the status and the
   first message of the read, or NULL when the read gives no Object and no
   error.  A read that gives an Object leaves no .error file, which the
   check then reports. */
static void capture_error( const char *dir, const char *doc,
                           const Row *row ) {
   Text t;
   int code;
   int gotobj;

   code = read_capturing( doc, row, &gotobj );
   if( code == 0 ) {
      if( gotobj ) {
         remove_expectation( dir, KIND_REJECTED, "error" );
      } else {
         write_text( dir, KIND_REJECTED, "error", NULL_RESULT );
      }
      return;
   }
   text_init( &t );
   text_append( &t, error_code_name( code ) );
   text_append( &t, "\n" );
   text_append( &t, first_error );
   text_append( &t, "\n" );
   write_text( dir, KIND_REJECTED, "error", t.text );
   text_free( &t );
}

/* The checks of a rejected row: the read fails with the code and message
   the .error file names, or gives no Object and no error when the file is
   NULL. */
static void check_rejected( const char *dir, const Row *row ) {
   char path[ 4096 ];
   Text doc;
   Text want;
   char *msg;
   char *end;
   int code;
   int gotobj;
   int i;

   corpus_path( path, sizeof path, dir, KIND_REJECTED, docname, "asdf" );
   read_file( path, &doc );

   if( writing ) {
      remove_expectation( dir, KIND_OBJECT, "native" );
      capture_error( dir, doc.text, row );
   }

   corpus_path( path, sizeof path, dir, KIND_REJECTED, docname, "error" );
   if( !file_exists( path ) ) {
      fail( "the read gives an Object, but a rejected row must not" );
      text_free( &doc );
      return;
   }
   read_file( path, &want );

   if( !strcmp( want.text, NULL_RESULT ) ) {
      code = read_capturing( doc.text, row, &gotobj );
      if( code != 0 ) {
         fail( "the read failed with status %d (%s), but %s.error expects "
               "no Object and no error", code, first_error, docname );
      } else if( gotobj ) {
         fail( "the read gives an Object, but %s.error expects none",
               docname );
      }
      text_free( &want );
      text_free( &doc );
      return;
   }

   msg = strchr( want.text, '\n' );
   end = msg ? strchr( msg + 1, '\n' ) : NULL;
   if( !msg || !end || end[ 1 ] ) {
      fprintf( stderr, "%s: %s is neither two lines nor NULL\n", docname,
               path );
      exit( 2 );
   }
   *msg++ = '\0';
   *end = '\0';

   for( i = 0; i < NERROR_CODES; i++ ) {
      if( !strcmp( ERROR_CODES[ i ].name, want.text ) ) break;
   }
   if( i == NERROR_CODES ) {
      fprintf( stderr, "%s: %s names %s, which is not in ERROR_CODES\n",
               docname, path, want.text );
      exit( 2 );
   }

   code = read_capturing( doc.text, row, &gotobj );
   if( code == 0 ) {
      fail( "the read succeeded, but %s.error expects %s", docname,
            want.text );
   } else if( code != ERROR_CODES[ i ].code ) {
      fail( "the read failed with status %d, not %s (%d)", code, want.text,
            ERROR_CODES[ i ].code );
   } else if( strcmp( first_error, msg ) ) {
      fail( "the first error message differs from %s.error\n--- got\n%s\n"
            "--- expected\n%s", docname, first_error, msg );
   }
   text_free( &want );
   text_free( &doc );
}

/* Find the row of corpus.txt for "name" and return its kind and
   PreserveName in "row". */
static void corpus_row( const char *dir, const char *name, Row *row ) {
   char path[ 4096 ];
   char line[ 4096 ];
   int found = 0;
   int have_kind = 0;
   FILE *fp;

   row->kind = KIND_OBJECT;
   row->preservename = 0;

   if( (size_t) snprintf( path, sizeof path, "%s/yaml/corpus.txt", dir )
       >= sizeof path ) {
      fprintf( stderr, "path too long: %s/yaml/corpus.txt\n", dir );
      exit( 2 );
   }
   fp = fopen( path, "r" );
   if( !fp ) {
      fprintf( stderr, "%s: cannot open %s\n", name, path );
      exit( 2 );
   }
   while( fgets( line, sizeof line, fp ) ) {
      char *save = NULL;
      char *word;
      char *hash = strchr( line, '#' );
      if( hash ) *hash = '\0';
      word = strtok_r( line, " \t\r\n", &save );
      if( !word ) continue;
      if( strcmp( word, name ) ) continue;
      if( found ) {
         fprintf( stderr, "%s: corpus.txt names it twice\n", name );
         exit( 2 );
      }
      found = 1;
      while( ( word = strtok_r( NULL, " \t\r\n", &save ) ) ) {
         if( !strcmp( word, "kind=object" ) ) {
            row->kind = KIND_OBJECT;
            have_kind = 1;
         } else if( !strcmp( word, "kind=rejected" ) ) {
            row->kind = KIND_REJECTED;
            have_kind = 1;
         } else if( !strcmp( word, "preservename=0" ) ||
                    !strcmp( word, "preservename=1" ) ) {
            row->preservename = word[ 13 ] - '0';
         } else {
            fprintf( stderr, "%s: corpus.txt gives the field \"%s\", which "
                     "is not one of kind= or preservename=\n", name, word );
            exit( 2 );
         }
      }
   }
   fclose( fp );
   if( !found ) {
      fprintf( stderr, "%s: no row in %s\n", name, path );
      exit( 2 );
   }
   if( !have_kind ) {
      fprintf( stderr, "%s: the row in %s gives no kind\n", name, path );
      exit( 2 );
   }
}

int main( int argc, char *argv[] ) {
   const char *dir;
   Row row;
   int status = 0;

   if( argc > 1 && !strcmp( argv[ 1 ], "--write" ) ) {
      writing = 1;
      argv++;
      argc--;
   }
   if( argc != 3 ) {
      fprintf( stderr,
               "usage: check_yaml_corpus [--write] <fixtures-dir> <name>\n" );
      return 2;
   }
   dir = argv[ 1 ];
   docname = argv[ 2 ];

   /* The rule of compare_dumps.c for every text: numbers by astEQUAL, the
      white space exactly. */
   use_astequal = 1;
   single_space_tokens = 1;

   corpus_row( dir, docname, &row );

   astWatch( &status );
   astBegin;

   if( row.kind == KIND_OBJECT ) {
      check_object( dir, &row );
   } else {
      check_rejected( dir, &row );
   }

   astEnd;

   if( nfail ) {
      printf( "%s: %d check%s failed\n", docname, nfail,
              nfail == 1 ? "" : "s" );
      return 1;
   }
   printf( "%s: every expectation is met\n", docname );
   return 0;
}
