/*
 * check_stcs_corpus: check one document of the STC-S corpus in
 * fixtures/stcs against its expectation files.
 *
 * Usage:
 *   check_stcs_corpus [--write] <fixtures-dir> <name>
 *
 * <fixtures-dir> is the fixture root, holding stcs/corpus.txt, and <name>
 * names the row of corpus.txt and the document stcs/<name>.stcs.  The
 * layout of the corpus and the meaning of each expectation file are given
 * in fixtures/stcs/README.md; the same files are the expectations of the
 * StcsChan of the Rust port of AST, so the two libraries are held to the
 * same text.
 *
 * The document is read through an StcsChan at ReportLevel 3 with
 * StcsArea, StcsCoords and StcsProps all set.  When <name>.error exists,
 * the read must fail with the status whose name is the file's first line,
 * and the first message astPutErr receives after the context message that
 * names the calling routine must be its second line.
 * Otherwise:
 *   - the Native dump of the object read (a default Channel) must be
 *     <name>.native, the dump of the KeyMap read with StcsProps alone set
 *     must be <name>.props.native, and the warnings of the first read, one
 *     per line, must be <name>.warnings;
 *   - the object written through an StcsChan at Indent 0 and StcsLength
 *     70, at Indent 1 and StcsLength 20 and, for a row that says "indent",
 *     at Indent 1 and StcsLength 70 must be <name>.out, <name>.out-20 and
 *     <name>.out-indent, each line as the sink receives it, trailing spaces
 *     included, followed by a newline.  StcsLength is ignored at Indent 0,
 *     so the short-line variant is written with Indent set.  Each write
 *     must write one object, and give the warnings in
 *     <name>.write-warnings, one per line, or none when there is no such
 *     file;
 *   - <name>.out, <name>.out-20 and any <name>.out-indent, each read back
 *     with the three attributes set and written again at Indent 0 and
 *     StcsLength 70, must be the text of <name>.out.
 * The documents in WRITES_NOTHING_EXCLUDED and READ_BACK_EXCLUDED are
 * checked for what they do instead (a document in WRITES_NOTHING_EXCLUDED
 * writes no object but still gives the warnings of its .write-warnings
 * file), so that each fails when it starts to
 * behave like the others.
 *
 * The texts are compared by the rule of compare_dumps.c, which is included
 * here so that the rule has one definition: every numeric token by AST's
 * own astEQUAL, every other token and the white space between tokens
 * exactly, on every platform.  The expectation files cannot be byte-exact
 * anywhere in particular, because glibc 2.34 and 2.39 round the results of
 * libm differently in the last digit, and a tolerance that holds on every
 * platform is one rule rather than a byte comparison with exceptions.  The
 * warnings, of the reads and of the writes, and the error message are
 * compared exactly.
 *
 * With --write, <fixtures-dir> is the source root of the fixtures and the
 * expectation files of the row are captured from the library before they
 * are checked: each text the checks compare is written to its file first,
 * a file that no longer applies is removed (.error for a document that
 * reads, every other file for one that does not, .write-warnings when the
 * write warns of nothing, .out-indent for a row that does not say
 * "indent"), and the exit status is that of the check that follows.  The
 * .moc files and corpus.txt are never written: a row is added to
 * corpus.txt by hand, and the CMake target regen_stcs_corpus captures
 * every row.
 *
 * Exit status: 0 when every expectation of the document is met, 1 when one
 * is not, 2 for a usage error or a missing file.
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
   { "AST__ATTIN", AST__ATTIN },
   { "AST__BADIN", AST__BADIN },
   { "AST__BGWRD", AST__BGWRD },
   { "AST__INTER", AST__INTER },
   { "AST__MPKER", AST__MPKER },
};
#define NERROR_CODES ( (int) ( sizeof( ERROR_CODES ) / sizeof( ERROR_CODES[ 0 ] ) ) )

/* A document excluded from one of the checks, with the reason.  Each list
   of them ends with a NULL name. */
typedef struct {
   const char *name;
   const char *why;
} Excluded;

/* The documents that read but write nothing, each with the reason.  Their
   .out files are empty, and they are not read back. */
static const Excluded WRITES_NOTHING_EXCLUDED[] = {
   { "timeinterval-allsky",
     "AllSky after a time sub-phrase reads as an Interval whose sky axes are "
     "unbounded, which cannot be written as a PositionInterval, so nothing "
     "is written" },
   { NULL, NULL }
};

/* The documents whose .out text the reader rejects, each with the reason.
   Their .out text must still fail to read with AST__BADIN. */
static const Excluded READ_BACK_EXCLUDED[] = {
   { "position",
     "a Position sub-phrase is written with its position twice, once for "
     "the shape and once as the Position property, and the reader rejects "
     "the second" },
   { NULL, NULL }
};

/* One way of writing a document: the extension of its expectation file and
   the Indent and StcsLength it is written with. */
typedef struct {
   const char *ext;
   int indent;
   int length;
} Variant;

static const Variant WRITE_VARIANTS[] = {
   { "out", 0, 70 },
   { "out-20", 1, 20 },
};
#define NWRITE_VARIANTS ( (int) ( sizeof( WRITE_VARIANTS ) / sizeof( WRITE_VARIANTS[ 0 ] ) ) )

/* The variant written for a row that says "indent". */
static const Variant INDENT_VARIANT = { "out-indent", 1, 70 };

/* A growing, null-terminated text. */
typedef struct {
   char *text;
   size_t len;
   size_t cap;
} Text;

/* The document and the number of failed checks, for reports. */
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

/* The path of a file of the corpus. */
static void corpus_path( char *buf, size_t size, const char *dir,
                         const char *name, const char *ext ) {
   if( (size_t) snprintf( buf, size, "%s/stcs/%s%s%s", dir, name,
                          ext ? "." : "", ext ? ext : "" ) >= size ) {
      fprintf( stderr, "path too long: %s/stcs/%s\n", dir, name );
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

/* Write "text" as the expectation file of extension "ext". */
static void write_text( const char *dir, const char *ext, const char *text ) {
   char path[ 4096 ];
   FILE *fp;
   int ok = 0;

   corpus_path( path, sizeof path, dir, docname, ext );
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

/* Remove the expectation file of extension "ext", if there is one. */
static void remove_expectation( const char *dir, const char *ext ) {
   char path[ 4096 ];

   corpus_path( path, sizeof path, dir, docname, ext );
   if( file_exists( path ) && remove( path ) ) {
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

/* Compare "got" with the file of extension "ext", reporting both texts on
   a difference.  When capturing, the file is written first. */
static void check_text( const char *got, const char *dir, const char *ext,
                        int exact ) {
   char path[ 4096 ];
   Text want;
   int ok;

   if( writing ) write_text( dir, ext, got );
   corpus_path( path, sizeof path, dir, docname, ext );
   read_file( path, &want );
   ok = exact ? !strcmp( got, want.text ) : texts_match( got, want.text );
   if( !ok ) {
      fail( "the text differs from %s.%s\n--- got\n%s--- expected\n%s",
            docname, ext, got, want.text );
   }
   text_free( &want );
}

/* Append the warnings "ch" holds, one per line, to "warnings". */
static void append_warnings( AstStcsChan *ch, Text *warnings ) {
   AstKeyMap *km;
   int i;

   if( !astOK ) return;
   km = astWarnings( ch );
   if( km ) {
      for( i = 1; i <= astMapSize( km ) && astOK; i++ ) {
         char key[ 32 ];
         const char *msg;
         snprintf( key, sizeof key, "Warning_%d", i );
         if( astMapGet0C( km, key, &msg ) ) {
            text_append( warnings, msg );
            text_append( warnings, "\n" );
         } else {
            fail( "the warnings have no %s", key );
         }
      }
      km = astAnnul( km );
   }
}

/* Read "doc" through an StcsChan at ReportLevel 3 with the given StcsArea,
   StcsCoords and StcsProps.  The warnings, one per line, are appended to
   "warnings" when it is not NULL. */
static AstObject *read_stcs( const char *doc, int area, int coords,
                             int props, Text *warnings ) {
   AstStcsChan *ch;
   AstObject *obj;
   char *copy;
   size_t n = strlen( doc );

   copy = malloc( n + 1 );
   if( !copy ) {
      fprintf( stderr, "out of memory\n" );
      exit( 2 );
   }
   memcpy( copy, doc, n + 1 );
   source_pos = copy;
   source_end = copy + n;

   ch = astStcsChan( source, NULL,
                     "ReportLevel=3,StcsArea=%d,StcsCoords=%d,StcsProps=%d",
                     area, coords, props );
   obj = astRead( ch );
   if( warnings ) append_warnings( ch, warnings );
   ch = astAnnul( ch );
   source_pos = source_end = NULL;
   free( copy );
   return obj;
}

/* Read "doc", which must fail, capturing the first message astPutErr
   receives.  Returns the status the read left, which is then cleared. */
static int read_failing( const char *doc ) {
   AstObject *obj;
   int code;

   first_error[ 0 ] = '\0';
   have_error = 0;
   nmessages = 0;
   astSetPutErr( capture_err );
   obj = read_stcs( doc, 1, 1, 1, NULL );
   astSetPutErr( NULL );
   code = astStatus;
   astClearStatus;
   if( obj ) obj = astAnnul( obj );
   return code;
}

/* Append the Native dump of "obj", written by a default Channel, to "t". */
static void dump( AstObject *obj, Text *t ) {
   AstChannel *ch = astChannel( NULL, sink, " " );
   sink_text = t;
   astWrite( ch, obj );
   sink_text = NULL;
   ch = astAnnul( ch );
}

/* Write "obj" through an StcsChan at ReportLevel 3 with the given Indent
   and StcsLength, appending the text to "t" and, when "warnings" is not
   NULL, the warnings, one per line, to "warnings".  Returns the number of
   objects written. */
static int write_stcs( AstObject *obj, int indent, int length, Text *t,
                       Text *warnings ) {
   AstStcsChan *ch;
   int n;

   ch = astStcsChan( NULL, sink, "ReportLevel=3,Indent=%d,StcsLength=%d",
                     indent, length );
   sink_text = t;
   n = astWrite( ch, obj );
   sink_text = NULL;
   if( warnings ) append_warnings( ch, warnings );
   ch = astAnnul( ch );
   return n;
}

/* Report and clear an error left by the step "what". */
static int failed( const char *what ) {
   if( astOK ) return 0;
   fail( "%s failed with status %d", what, astStatus );
   astClearStatus;
   return 1;
}

/* The capture of whether the document reads.  A document whose read fails
   gets an .error file from the status and the first message, and loses
   the expectation files of a document that reads; one that reads loses
   its .error file, and the checks capture its other files. */
static void capture_error( const char *dir, const char *doc ) {
   static const char *const OF_A_READ[] = {
      "native", "props.native", "warnings", "out", "out-20", "out-indent",
      "write-warnings", NULL
   };
   Text t;
   int code;
   int i;

   code = read_failing( doc );
   if( code == 0 ) {
      remove_expectation( dir, "error" );
      return;
   }
   text_init( &t );
   text_append( &t, error_code_name( code ) );
   text_append( &t, "\n" );
   text_append( &t, first_error );
   text_append( &t, "\n" );
   write_text( dir, "error", t.text );
   text_free( &t );
   for( i = 0; OF_A_READ[ i ]; i++ ) remove_expectation( dir, OF_A_READ[ i ] );
}

/* The .error check: the read fails with the code and message the file
   names. */
static void check_error( const char *dir, const char *doc ) {
   char path[ 4096 ];
   Text want;
   char *msg;
   char *end;
   int code;
   int i;

   corpus_path( path, sizeof path, dir, docname, "error" );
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

   code = read_failing( doc );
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
}

/* The reading checks.  Returns the object read with all three attributes
   set, or NULL if there is none. */
static AstObject *check_reading( const char *dir, const char *doc ) {
   AstObject *obj;
   AstObject *props;
   Text warnings;
   Text t;

   text_init( &warnings );
   obj = read_stcs( doc, 1, 1, 1, &warnings );
   if( failed( "reading the document" ) || !obj ) {
      if( !nfail ) fail( "no object was read" );
      text_free( &warnings );
      return NULL;
   }

   text_init( &t );
   dump( obj, &t );
   if( !failed( "dumping the object read" ) ) {
      check_text( t.text, dir, "native", 0 );
   }
   text_free( &t );

   props = read_stcs( doc, 0, 0, 1, NULL );
   if( !failed( "reading the properties alone" ) ) {
      if( !props || !astIsAKeyMap( props ) ) {
         fail( "reading the properties alone gave %s, not a KeyMap",
               props ? astGetC( props, "Class" ) : "no object" );
      } else {
         text_init( &t );
         dump( props, &t );
         if( !failed( "dumping the properties" ) ) {
            check_text( t.text, dir, "props.native", 0 );
         }
         text_free( &t );
      }
   }
   if( props ) props = astAnnul( props );

   check_text( warnings.text, dir, "warnings", 1 );
   text_free( &warnings );
   return obj;
}

/* The reason "name" is in the exclusion list "list", or NULL when it is
   not. */
static const char *excluded_why( const Excluded *list, const char *name ) {
   for( ; list->name; list++ ) {
      if( !strcmp( list->name, name ) ) return list->why;
   }
   return NULL;
}

/* The number of documents in the exclusion list "list". */
static int excluded_count( const Excluded *list ) {
   int n = 0;
   for( ; list->name; list++ ) n++;
   return n;
}

static int writes_nothing( const char *name ) {
   return excluded_why( WRITES_NOTHING_EXCLUDED, name ) != NULL;
}

static const char *read_back_excluded( const char *name ) {
   return excluded_why( READ_BACK_EXCLUDED, name );
}

/* Write "obj" in "variant" and compare the text with its file, and the
   warnings with the .write-warnings file, or with none when there is no
   such file.  When capturing, the first variant ("first" set) writes or
   removes the .write-warnings file and the later variants are checked
   against it, so that variants whose warnings differ fail the capture. */
static void check_variant( AstObject *obj, const char *dir,
                           const Variant *variant, int first ) {
   char path[ 4096 ];
   Text t;
   Text warnings;
   int want = writes_nothing( docname ) ? 0 : 1;
   int n;

   text_init( &t );
   text_init( &warnings );
   n = write_stcs( obj, variant->indent, variant->length, &t, &warnings );
   if( !failed( "writing" ) ) {
      if( n != want ) {
         fail( "writing %s wrote %d objects, not %d%s", variant->ext, n,
               want, want ? "" : "; remove it from WRITES_NOTHING_EXCLUDED" );
      }
      check_text( t.text, dir, variant->ext, 0 );
      if( writing && first ) {
         if( warnings.len ) {
            write_text( dir, "write-warnings", warnings.text );
         } else {
            remove_expectation( dir, "write-warnings" );
         }
      }
      corpus_path( path, sizeof path, dir, docname, "write-warnings" );
      if( file_exists( path ) ) {
         check_text( warnings.text, dir, "write-warnings", 1 );
      } else if( warnings.len ) {
         fail( "writing %s gave warnings, but there is no %s.write-warnings"
               "\n--- got\n%s", variant->ext, docname, warnings.text );
      }
   }
   text_free( &warnings );
   text_free( &t );
}

/* Read back the text of "variant", write it at Indent 0 and StcsLength 70
   and compare that with the .out text "out". */
static void read_back( const char *dir, const Variant *variant,
                       const char *out ) {
   char path[ 4096 ];
   AstObject *again;
   Text text;
   Text t;
   int n;

   corpus_path( path, sizeof path, dir, docname, variant->ext );
   read_file( path, &text );
   again = read_stcs( text.text, 1, 1, 1, NULL );
   if( !failed( "reading back the written text" ) ) {
      if( !again ) {
         fail( "%s.%s read back gives no object", docname, variant->ext );
      } else {
         text_init( &t );
         n = write_stcs( again, 0, 70, &t, NULL );
         if( !failed( "writing the text read back" ) ) {
            if( n != 1 ) {
               fail( "%s.%s read back writes %d objects", docname,
                     variant->ext, n );
            }
            if( !texts_match( t.text, out ) ) {
               fail( "%s.%s read back is written as other text than %s.out\n"
                     "--- got\n%s--- expected\n%s", docname, variant->ext,
                     docname, t.text, out );
            }
         }
         text_free( &t );
         again = astAnnul( again );
      }
   }
   text_free( &text );
}

/* The writing checks, and the read-back of the written texts. */
static void check_writing( AstObject *obj, const char *dir, int indent ) {
   char path[ 4096 ];
   const char *why;
   Text out;
   int i;
   int n;

   for( i = 0; i < NWRITE_VARIANTS; i++ ) {
      check_variant( obj, dir, &WRITE_VARIANTS[ i ], i == 0 );
   }
   if( writing && !indent ) remove_expectation( dir, INDENT_VARIANT.ext );
   corpus_path( path, sizeof path, dir, docname, INDENT_VARIANT.ext );
   if( indent ) {
      check_variant( obj, dir, &INDENT_VARIANT, 0 );
   } else if( file_exists( path ) ) {
      fail( "%s.%s exists but the corpus.txt row does not say indent",
            docname, INDENT_VARIANT.ext );
   }

   if( writes_nothing( docname ) ) return;

   corpus_path( path, sizeof path, dir, docname, "out" );
   read_file( path, &out );
   why = read_back_excluded( docname );
   if( why ) {
      n = read_failing( out.text );
      if( n == 0 ) {
         fail( "%s.out now reads; remove it from READ_BACK_EXCLUDED (%s)",
               docname, why );
      } else if( n != AST__BADIN ) {
         fail( "%s.out fails to read with status %d, not AST__BADIN: %s",
               docname, n, first_error );
      }
   } else {
      for( i = 0; i < NWRITE_VARIANTS + indent; i++ ) {
         read_back( dir, i < NWRITE_VARIANTS ? &WRITE_VARIANTS[ i ] :
                    &INDENT_VARIANT, out.text );
      }
   }
   text_free( &out );
}

/* Find the row of corpus.txt for "name" and return whether it says
   "indent".  Every document named in an exclusion list must have a row. */
static int corpus_row( const char *dir, const char *name ) {
   char path[ 4096 ];
   char line[ 4096 ];
   int found = 0;
   int indent = 0;
   int nwn = 0;
   int nrb = 0;
   FILE *fp;

   if( (size_t) snprintf( path, sizeof path, "%s/stcs/corpus.txt", dir )
       >= sizeof path ) {
      fprintf( stderr, "path too long: %s/stcs/corpus.txt\n", dir );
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
      if( writes_nothing( word ) ) nwn++;
      if( read_back_excluded( word ) ) nrb++;
      if( strcmp( word, name ) ) continue;
      if( found ) {
         fprintf( stderr, "%s: corpus.txt names it twice\n", name );
         exit( 2 );
      }
      found = 1;
      while( ( word = strtok_r( NULL, " \t\r\n", &save ) ) ) {
         if( !strcmp( word, "indent" ) ) indent = 1;
      }
   }
   fclose( fp );
   if( !found ) {
      fprintf( stderr, "%s: no row in %s\n", name, path );
      exit( 2 );
   }
   if( nwn != excluded_count( WRITES_NOTHING_EXCLUDED ) ||
       nrb != excluded_count( READ_BACK_EXCLUDED ) ) {
      fprintf( stderr, "%s: a document in WRITES_NOTHING_EXCLUDED or "
               "READ_BACK_EXCLUDED has no row in %s\n", name, path );
      exit( 2 );
   }
   return indent;
}

int main( int argc, char *argv[] ) {
   char path[ 4096 ];
   const char *dir;
   AstObject *obj;
   Text doc;
   int indent;
   int status = 0;

   if( argc > 1 && !strcmp( argv[ 1 ], "--write" ) ) {
      writing = 1;
      argv++;
      argc--;
   }
   if( argc != 3 ) {
      fprintf( stderr,
               "usage: check_stcs_corpus [--write] <fixtures-dir> <name>\n" );
      return 2;
   }
   dir = argv[ 1 ];
   docname = argv[ 2 ];

   /* The rule of compare_dumps.c for every text: numbers by astEQUAL, the
      white space exactly. */
   use_astequal = 1;
   single_space_tokens = 1;

   indent = corpus_row( dir, docname );

   corpus_path( path, sizeof path, dir, docname, "stcs" );
   read_file( path, &doc );

   astWatch( &status );
   astBegin;

   if( writing ) capture_error( dir, doc.text );

   corpus_path( path, sizeof path, dir, docname, "error" );
   if( file_exists( path ) ) {
      check_error( dir, doc.text );
   } else {
      obj = check_reading( dir, doc.text );
      if( obj ) {
         check_writing( obj, dir, indent );
         obj = astAnnul( obj );
      }
   }

   astEnd;
   text_free( &doc );

   if( nfail ) {
      printf( "%s: %d check%s failed\n", docname, nfail,
              nfail == 1 ? "" : "s" );
      return 1;
   }
   printf( "%s: every expectation is met\n", docname );
   return 0;
}
