/*
 * check_xml_corpus: check one row of the XML corpus in fixtures/xml
 * against its expectation files.
 *
 * Usage:
 *   check_xml_corpus [--write] <fixtures-dir> <name>
 *
 * <fixtures-dir> is the fixture root, holding xml/corpus.txt, and <name>
 * names the row of corpus.txt.  The layout of the corpus and the meaning
 * of each expectation file are given in fixtures/xml/README.md; the same
 * files are the expectations of the XmlChan of the Rust port of AST, so
 * the two libraries are held to the same text.
 *
 * What is checked depends on the kind the row gives:
 *   - object: the Object read from xml/<name>.native through a default
 *     Channel is written through an XmlChan in each of the settings of
 *     SETTINGS, and each text must be xml/<name>.<setting>.xml, each line
 *     as the sink receives it followed by a newline.  Each of those files,
 *     read back through a default XmlChan and dumped through a default
 *     Channel, must give the text of xml/<name>.native itself;
 *   - rejected: xml/rejected/<name>.xml, read once through an XmlChan with
 *     the row's Skip and, when the row gives one, XmlFormat, must fail with
 *     the status whose name is the first line of xml/rejected/<name>.error,
 *     and the first message astPutErr receives after the context message
 *     that names the calling routine must be its second line;
 *   - wrapped: xml/wrapped/<name>.xml, read through one XmlChan with the
 *     row's Skip, must give the row's n Objects in turn, the Native dump of
 *     the k-th through a default Channel being xml/wrapped/<name>.<k>.native,
 *     and the read after the last must give no Object and no error;
 *   - ivoa: xml/ivoa/<name>.xml, read through one XmlChan with the row's
 *     Skip, Strict (when the row sets it) and XmlFormat, must give an
 *     Object whose Native dump through a default Channel is
 *     xml/ivoa/<name>.native and whose astWarnings are the text of
 *     xml/ivoa/<name>.warnings, and the read after it must give no Object
 *     and no error.
 *
 * The texts are compared by the rule of compare_dumps.c, which is included
 * here so that the rule has one definition: every numeric token by AST's
 * own astEQUAL, every other token and the white space between tokens
 * exactly, on every platform, as check_stcs_corpus.c compares them.  The
 * error files and the warnings files are compared exactly.
 *
 * With --write, <fixtures-dir> is the source root of the fixtures and the
 * expectation files of the row are captured from the library before they
 * are checked: the .<setting>.xml files of an object row, the .error file
 * of a rejected row, the .<k>.native files of a wrapped row and the
 * .native and .warnings files of an ivoa row.  The files
 * the name would have as a row of another kind are removed, as are the
 * .<k>.native files of a wrapped row beyond its n, and the exit status is
 * that of the check that follows.  The .native inputs, the documents and
 * corpus.txt are never written: a row is added to corpus.txt by hand, and
 * the CMake target regen_xml_corpus captures every row.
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
   { "AST__BADIN", AST__BADIN },
   { "AST__INTER", AST__INTER },
   { "AST__XMLCM", AST__XMLCM },
   { "AST__XMLWF", AST__XMLWF },
};
#define NERROR_CODES ( (int) ( sizeof( ERROR_CODES ) / sizeof( ERROR_CODES[ 0 ] ) ) )

/* One way of writing an Object: the name of its setting, which is the
   extension of its expectation file before ".xml", and the attributes of
   the XmlChan that writes it. */
typedef struct {
   const char *name;
   const char *options;
} Setting;

static const Setting SETTINGS[] = {
   { "plain", "" },
   { "indent", "Indent=1,Comment=1" },
   { "quoted", "XmlFormat=quoted,Indent=1,Comment=1" },
   { "full0", "Indent=1,Comment=1,Full=0" },
   { "full1", "Indent=1,Comment=1,Full=1" },
   { "len60", "XmlLength=60" },
   { "len60-indent", "Indent=1,XmlLength=60" },
   { "prefix", "XmlPrefix=ast,Indent=1" },
};
#define NSETTINGS ( (int) ( sizeof( SETTINGS ) / sizeof( SETTINGS[ 0 ] ) ) )

/* The kinds of row. */
typedef enum { KIND_OBJECT, KIND_REJECTED, KIND_WRAPPED, KIND_IVOA } Kind;

/* The subdirectory of xml/ holding the files of each kind of row. */
static const char *const KIND_DIRS[] = { "", "rejected/", "wrapped/", "ivoa/" };

/* A row of corpus.txt: its kind, Skip, Strict (set when the row gives
   strict=1), XmlFormat (empty when the row gives none) and, for a wrapped
   row, the number of Objects its document holds. */
typedef struct {
   Kind kind;
   int skip;
   int strict;
   char format[ 16 ];
   int n;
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

/* Deliver the next line of the source text, without its newline (or the
   carriage return before one).  A newline ending the text does not start
   another line. */
static const char *source( void ) {
   char *line;
   char *nl;
   size_t n;

   if( !source_pos || source_pos >= source_end ) return NULL;
   line = source_pos;
   nl = memchr( line, '\n', (size_t) ( source_end - line ) );
   if( nl ) {
      *nl = '\0';
      source_pos = nl + 1;
   } else {
      source_pos = source_end;
   }
   n = strlen( line );
   if( n && line[ n - 1 ] == '\r' ) line[ n - 1 ] = '\0';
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
   if( (size_t) snprintf( buf, size, "%s/xml/%s%s%s%s", dir,
                          KIND_DIRS[ kind ], name, ext ? "." : "",
                          ext ? ext : "" ) >= size ) {
      fprintf( stderr, "path too long: %s/xml/%s%s\n", dir,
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
   row of kind "kind", if there is one.  Returns whether there was. */
static int remove_expectation( const char *dir, Kind kind, const char *ext ) {
   char path[ 4096 ];

   corpus_path( path, sizeof path, dir, kind, docname, ext );
   if( !file_exists( path ) ) return 0;
   if( remove( path ) ) {
      fprintf( stderr, "%s: cannot remove %s\n", docname, path );
      exit( 2 );
   }
   return 1;
}

/* Remove the .<k>.native files of a wrapped row from k = "first" on, for
   as long as there is one. */
static void remove_wrapped_from( const char *dir, int first ) {
   char ext[ 32 ];
   int k;

   for( k = first; ; k++ ) {
      snprintf( ext, sizeof ext, "%d.native", k );
      if( !remove_expectation( dir, KIND_WRAPPED, ext ) ) break;
   }
}

/* Remove the expectation files the row would have as a row of any kind
   other than "kind". */
static void remove_other_kinds( const char *dir, Kind kind ) {
   char ext[ 64 ];
   int i;

   if( kind != KIND_OBJECT ) {
      for( i = 0; i < NSETTINGS; i++ ) {
         snprintf( ext, sizeof ext, "%s.xml", SETTINGS[ i ].name );
         remove_expectation( dir, KIND_OBJECT, ext );
      }
   }
   if( kind != KIND_REJECTED ) remove_expectation( dir, KIND_REJECTED, "error" );
   if( kind != KIND_WRAPPED ) remove_wrapped_from( dir, 1 );
   if( kind != KIND_IVOA ) {
      remove_expectation( dir, KIND_IVOA, "native" );
      remove_expectation( dir, KIND_IVOA, "warnings" );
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

/* Compare "got" with the file of extension "ext", reporting both texts on
   a difference.  When capturing, the file is written first. */
static void check_text( const char *got, const char *dir, Kind kind,
                        const char *ext, int exact ) {
   char path[ 4096 ];
   Text want;
   int ok;

   if( writing ) write_text( dir, kind, ext, got );
   corpus_path( path, sizeof path, dir, kind, docname, ext );
   read_file( path, &want );
   ok = exact ? !strcmp( got, want.text ) : texts_match( got, want.text );
   if( !ok ) {
      fail( "the text differs from %s%s.%s\n--- got\n%s--- expected\n%s",
            KIND_DIRS[ kind ], docname, ext, got, want.text );
   }
   text_free( &want );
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

/* The XmlChan attributes of a read with the row's Skip, Strict (given
   only when the row sets it) and XmlFormat. */
static void read_options( const Row *row, char *buf, size_t size ) {
   int n = snprintf( buf, size, "Skip=%d", row->skip );

   if( row->strict && n >= 0 && (size_t) n < size ) {
      n += snprintf( buf + n, size - n, ",Strict=1" );
   }
   if( row->format[ 0 ] && n >= 0 && (size_t) n < size ) {
      snprintf( buf + n, size - n, ",XmlFormat=%s", row->format );
   }
}

/* Read "doc", which must fail, through an XmlChan with the attributes
   "options", capturing the first message astPutErr receives.  Returns the
   status the read left, which is then cleared. */
static int read_failing( const char *doc, const char *options ) {
   AstXmlChan *ch;
   AstObject *obj;
   char *copy;
   int code;

   first_error[ 0 ] = '\0';
   have_error = 0;
   nmessages = 0;
   copy = start_source( doc );
   astSetPutErr( capture_err );
   ch = astXmlChan( source, NULL, "%s", options );
   obj = astRead( ch );
   astSetPutErr( NULL );
   code = astStatus;
   astClearStatus;
   if( obj ) obj = astAnnul( obj );
   ch = astAnnul( ch );
   end_source( copy );
   return code;
}

/* The checks of an object row: each setting writes its .xml text, and
   each .xml file reads back to the Object of the .native input. */
static void check_object( const char *dir ) {
   char path[ 4096 ];
   char ext[ 64 ];
   AstChannel *ch;
   AstObject *obj;
   AstObject *again;
   AstXmlChan *xch;
   Text native;
   Text xml;
   Text t;
   char *copy;
   int i;
   int n;

   corpus_path( path, sizeof path, dir, KIND_OBJECT, docname, "native" );
   read_file( path, &native );
   if( writing ) remove_other_kinds( dir, KIND_OBJECT );
   copy = start_source( native.text );
   ch = astChannel( source, NULL, " " );
   obj = astRead( ch );
   ch = astAnnul( ch );
   end_source( copy );
   if( failed( "reading the .native input" ) || !obj ) {
      if( !nfail ) fail( "%s.native holds no Object", docname );
      text_free( &native );
      return;
   }

   for( i = 0; i < NSETTINGS; i++ ) {
      snprintf( ext, sizeof ext, "%s.xml", SETTINGS[ i ].name );

      text_init( &t );
      xch = astXmlChan( NULL, sink, "%s", SETTINGS[ i ].options );
      sink_text = &t;
      n = astWrite( xch, obj );
      sink_text = NULL;
      xch = astAnnul( xch );
      if( !failed( "writing" ) ) {
         if( n != 1 ) fail( "writing %s wrote %d objects", ext, n );
         check_text( t.text, dir, KIND_OBJECT, ext, 0 );
      }
      text_free( &t );

      corpus_path( path, sizeof path, dir, KIND_OBJECT, docname, ext );
      if( !file_exists( path ) ) continue;
      read_file( path, &xml );
      copy = start_source( xml.text );
      xch = astXmlChan( source, NULL, " " );
      again = astRead( xch );
      xch = astAnnul( xch );
      end_source( copy );
      if( !failed( "reading back the .xml text" ) ) {
         if( !again ) {
            fail( "%s.%s reads back to no Object", docname, ext );
         } else {
            text_init( &t );
            dump( again, &t );
            if( !failed( "dumping the Object read back" ) &&
                !texts_match( t.text, native.text ) ) {
               fail( "%s.%s reads back to other text than %s.native\n"
                     "--- got\n%s--- expected\n%s", docname, ext, docname,
                     t.text, native.text );
            }
            text_free( &t );
         }
      }
      if( again ) again = astAnnul( again );
      text_free( &xml );
   }

   obj = astAnnul( obj );
   text_free( &native );
}

/* The capture of a rejected row: its .error file from the status and the
   first message of the read, which must fail. */
static void capture_error( const char *dir, const char *doc,
                           const char *options ) {
   Text t;
   int code;

   code = read_failing( doc, options );
   if( code == 0 ) {
      remove_expectation( dir, KIND_REJECTED, "error" );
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
   the .error file names. */
static void check_rejected( const char *dir, const Row *row ) {
   char options[ 64 ];
   char path[ 4096 ];
   Text doc;
   Text want;
   char *msg;
   char *end;
   int code;
   int i;

   read_options( row, options, sizeof options );
   corpus_path( path, sizeof path, dir, KIND_REJECTED, docname, "xml" );
   read_file( path, &doc );

   if( writing ) {
      remove_other_kinds( dir, KIND_REJECTED );
      capture_error( dir, doc.text, options );
   }

   corpus_path( path, sizeof path, dir, KIND_REJECTED, docname, "error" );
   if( !file_exists( path ) ) {
      fail( "the read succeeded, but a rejected row must fail" );
      text_free( &doc );
      return;
   }
   read_file( path, &want );
   msg = strchr( want.text, '\n' );
   end = msg ? strchr( msg + 1, '\n' ) : NULL;
   if( !msg || !end || end[ 1 ] ) {
      fprintf( stderr, "%s: %s is not two lines\n", docname, path );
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

   code = read_failing( doc.text, options );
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

/* The checks of a wrapped row: its n Objects read in turn from one
   XmlChan dump as its .<k>.native files, and the read after the last
   gives no Object and no error. */
static void check_wrapped( const char *dir, const Row *row ) {
   char options[ 64 ];
   char path[ 4096 ];
   char ext[ 32 ];
   AstXmlChan *ch;
   AstObject *obj;
   Text doc;
   Text t;
   char *copy;
   int k;

   read_options( row, options, sizeof options );
   corpus_path( path, sizeof path, dir, KIND_WRAPPED, docname, "xml" );
   read_file( path, &doc );
   if( writing ) {
      remove_other_kinds( dir, KIND_WRAPPED );
      remove_wrapped_from( dir, row->n + 1 );
   }

   copy = start_source( doc.text );
   ch = astXmlChan( source, NULL, "%s", options );
   for( k = 1; k <= row->n; k++ ) {
      snprintf( ext, sizeof ext, "%d.native", k );
      obj = astRead( ch );
      if( failed( "reading the document" ) ) break;
      if( !obj ) {
         fail( "read %d gives no Object, but the row says n=%d", k, row->n );
         break;
      }
      text_init( &t );
      dump( obj, &t );
      if( !failed( "dumping the Object read" ) ) {
         check_text( t.text, dir, KIND_WRAPPED, ext, 0 );
      }
      text_free( &t );
      obj = astAnnul( obj );
   }
   if( k > row->n ) {
      obj = astRead( ch );
      if( !failed( "the read after the last Object" ) && obj ) {
         fail( "read %d gives a %s, but the row says n=%d", k,
               astGetC( obj, "Class" ), row->n );
      }
      if( obj ) obj = astAnnul( obj );
   }
   ch = astAnnul( ch );
   end_source( copy );
   text_free( &doc );
}

/* The text of the warnings of "ch": the value of Warning_1, Warning_2 and
   so on, each followed by a newline, and empty when there are none.
   Appended to "t". */
static void warnings_text( AstXmlChan *ch, Text *t ) {
   AstKeyMap *warnings = astWarnings( ch );
   char key[ 32 ];
   const char *value;
   int n;
   int k;

   if( warnings ) {
      n = astMapSize( warnings );
      for( k = 1; k <= n; k++ ) {
         snprintf( key, sizeof key, "Warning_%d", k );
         if( astMapGet0C( warnings, key, &value ) ) {
            text_append( t, value );
            text_append( t, "\n" );
         } else {
            fail( "astWarnings has no %s of its %d entries", key, n );
         }
      }
      warnings = astAnnul( warnings );
   }
}

/* The checks of an ivoa row: the document read through one XmlChan gives
   an Object dumped as its .native file, the warnings of the channel are
   its .warnings file exactly, and the read after the Object gives no
   Object and no error. */
static void check_ivoa( const char *dir, const Row *row ) {
   char options[ 64 ];
   char path[ 4096 ];
   AstXmlChan *ch;
   AstObject *obj;
   Text doc;
   Text t;
   char *copy;

   read_options( row, options, sizeof options );
   corpus_path( path, sizeof path, dir, KIND_IVOA, docname, "xml" );
   read_file( path, &doc );
   if( writing ) remove_other_kinds( dir, KIND_IVOA );

   copy = start_source( doc.text );
   ch = astXmlChan( source, NULL, "%s", options );
   obj = astRead( ch );
   if( !failed( "reading the document" ) ) {
      if( !obj ) {
         fail( "the read gives no Object" );
      } else {
         text_init( &t );
         dump( obj, &t );
         if( !failed( "dumping the Object read" ) ) {
            check_text( t.text, dir, KIND_IVOA, "native", 0 );
         }
         text_free( &t );
         obj = astAnnul( obj );

         text_init( &t );
         warnings_text( ch, &t );
         check_text( t.text, dir, KIND_IVOA, "warnings", 1 );
         text_free( &t );

         obj = astRead( ch );
         if( !failed( "the read after the Object" ) && obj ) {
            fail( "the read after the Object gives a %s",
                  astGetC( obj, "Class" ) );
         }
         if( obj ) obj = astAnnul( obj );
      }
   }
   ch = astAnnul( ch );
   end_source( copy );
   text_free( &doc );
}

/* Find the row of corpus.txt for "name" and return its kind, Skip, Strict,
   XmlFormat and n in "row". */
static void corpus_row( const char *dir, const char *name, Row *row ) {
   char path[ 4096 ];
   char line[ 4096 ];
   int found = 0;
   int have_kind = 0;
   int have_n = 0;
   FILE *fp;

   row->kind = KIND_OBJECT;
   row->skip = 0;
   row->strict = 0;
   row->format[ 0 ] = '\0';
   row->n = 0;

   if( (size_t) snprintf( path, sizeof path, "%s/xml/corpus.txt", dir )
       >= sizeof path ) {
      fprintf( stderr, "path too long: %s/xml/corpus.txt\n", dir );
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
         } else if( !strcmp( word, "kind=wrapped" ) ) {
            row->kind = KIND_WRAPPED;
            have_kind = 1;
         } else if( !strcmp( word, "kind=ivoa" ) ) {
            row->kind = KIND_IVOA;
            have_kind = 1;
         } else if( !strcmp( word, "skip=0" ) || !strcmp( word, "skip=1" ) ) {
            row->skip = word[ 5 ] - '0';
         } else if( !strcmp( word, "strict=0" ) ||
                    !strcmp( word, "strict=1" ) ) {
            row->strict = word[ 7 ] - '0';
         } else if( !strcmp( word, "format=native" ) ||
                    !strcmp( word, "format=quoted" ) ||
                    !strcmp( word, "format=ivoa" ) ) {
            snprintf( row->format, sizeof row->format, "%s", word + 7 );
         } else if( !strncmp( word, "n=", 2 ) &&
                    sscanf( word + 2, "%d", &row->n ) == 1 && row->n > 0 ) {
            have_n = 1;
         } else {
            fprintf( stderr, "%s: corpus.txt gives the field \"%s\", which "
                     "is not one of kind=, skip=, strict=, format= or n=\n",
                     name, word );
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
   if( have_n != ( row->kind == KIND_WRAPPED ) ) {
      fprintf( stderr, "%s: the row in %s %s\n", name, path,
               have_n ? "gives n but is not wrapped" :
                        "is wrapped but gives no n" );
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
               "usage: check_xml_corpus [--write] <fixtures-dir> <name>\n" );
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
      check_object( dir );
   } else if( row.kind == KIND_REJECTED ) {
      check_rejected( dir, &row );
   } else if( row.kind == KIND_WRAPPED ) {
      check_wrapped( dir, &row );
   } else {
      check_ivoa( dir, &row );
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
