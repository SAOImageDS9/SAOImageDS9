/*
 *  Test the StcsChan class.
 *  Converted from the Fortran test teststcschan.f.
 *
 *  Differences from the Fortran original:
 *  - COMMON-block variables (iread, idoc, iwrite, buff) replaced by C
 *    static global variables.
 *  - source() returns const char * (NULL when exhausted) instead of
 *    calling ast_putline.
 *  - sink() takes const char * instead of calling ast_getline.
 *  - err_mark/err_rlse/err_annul replaced by astClearStatus.
 *  - msg_out/err_rep replaced by printf.
 *  - VAL__BADD / VAL__MAXD replaced by AST__BAD and DBL_MAX.
 *  - readast() uses astChannel with SourceFile attribute instead of a
 *    Fortran unit-10 rsource callback.
 *  - assertd() tolerance uses 0.5e-8 relative criterion, matching Fortran.
 *  - assertc() prints a caret marker at the first differing character,
 *    matching the Fortran behaviour.
 *  - test3 has no Fortran counterpart. It checks that a PositionInterval
 *    reads to a Box, that a Box or Interval written as STC-S reads back, that an
 *    all-sky Region writes as AllSky, and that an unsupported spatial unit
 *    is reported as AST__BADIN.
 *  - test4 has no Fortran counterpart. It checks that incomplete and
 *    malformed text is reported as an error or read without harm.
 *  - The PROPS KeyMap read from doc3 is compared with
 *    stcschan-test1-doc3-props.ast as dump text rather than with astEqual,
 *    which compares only the class of two KeyMaps.
 */

#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>

/* ---- globals shared between source/sink and the tests ---- */

/* source side: which document and which line within it */
static int idoc = 0;
static int iread = 0;

/* sink side: line count and buffer */
#define MAXBUFF 30
#define BUFFLEN 400
static int iwrite = 0;
static char buff[MAXBUFF][BUFFLEN];

/* ---- Document strings ---- */

/* doc 1: has "fred" at the end → should trigger AST__BADIN */
static const char *doc1[] = {
   "StartTime 1900-01-01 Circle ICRS 148.9 69.1 2.0 fred",
   "SpectralInterval 4000 7000 unit Angstrom",
   NULL
};

/* doc 2: SpeCtralInterval (misspelled) – should produce warnings */
static const char *doc2[] = {
   "StartTime 1900-01-01 Circle ICRS 148.9 69.1 2.0 ",
   "SpeCtralInterval 4000 7000 unit Angstrom",
   NULL
};

/* doc 3: full multi-component stcs document */
static const char *doc3[] = {
   "TimeInterVal TT GEoCENTER",
   "1996-01-01T00:00:00 1996-01-01T00:30:00",
   "Time MJD 50814.0 Error 1.2",
   "Resolution 0.8 PixSize 1024.0",
   "Circle ICRS GEOCENTER 179.0 -11.5 0.5",
   "Position 179.0 -11.5 Error 0.000889",
   "Resolution 0.001778 Size 0.000333 0.000278",
   "PixSIZE 0.000083 0.000083",
   "Spectral BARYCENTER 1420.4 unit MHz",
   "Resolution 10.0",
   "RedshiftInterval BARYCENTER VELOCITY OPTICAL",
   "200.0 2300.0 Redshift 300.0",
   "Resolution 0.7 PixSize 0.3",
   NULL
};

/* doc 4: simple TimeInterval + Spectral (no redshift) */
static const char *doc4[] = {
   "TimeInterval TT GEOCENTER",
   "1996-01-01T00:00:00 1996-01-01T00:30:00",
   "Time mjd 50814.0 ERROR 1.2",
   "Resolution 0.8 PixSize 1024.0",
   "Spectral barycenter 1420.4 UNIT MHz",
   "Resolution 10.0",
   NULL
};

/* doc 5: like doc 3 but with a compound (Union/Intersection/Difference/Not)
   spatial region */
static const char *doc5[] = {
   "tIMEiNTERVAL tt geocenter",
   "1996-01-01T00:00:00 1996-01-01T00:30:00",
   "Time MJD 50814.0 Error 1.2",
   "Resolution 0.8 PixSize 1024.0",
   " ",
   "Union ICRS GEOCENTER",
   "      (Circle 180 10 20",
   "       Circle 190 10 20",
   "       Intersection (",
   "          cIRCLE 120 -10 20 dIFFERENCE ",
   "          ( Circle 130 -10 20 ",
   "            Circle 115 -10 10 ",
   "          )",
   "          Not (Circle 118 -8 3)",
   "       )",
   "      )",
   "Position 179.0 -11.5 Error 0.000889",
   "Resolution 0.001778 Size 0.000333 0.000278",
   "PixSize 0.000083 0.000083",
   "Spectral BARYCENTER 1420.4 unit MHz",
   "rESOLUTION 10.0",
   "rEDSHIFTiNTERVAL barycenter velocity optical",
   "200.0 2300.0 rEDSHIFT 300.0",
   "Resolution 0.7 PixSize 0.3",
   NULL
};

/* doc 6: Union with compound spatial structure */
static const char *doc6[] = {
   "Union ICRS TOPOCENTER (",
   "   Circle 180 10 20",
   "   Circle 190 10 20",
   "   Intersection (",
   "      Circle 120 -10 20",
   "      Difference (",
   "         Circle 130 -10 20",
   "         Circle 125 -10 2",
   "      )",
   "      Not ( Circle 118 -8 3 )",
   "   )",
   "   Box 165 -30 30 60",
   ")",
   NULL
};

/* doc 7: the lines most recently written to buff, see buff_to_doc() */
static const char *doc_buff[ MAXBUFF + 1 ];

/* doc 8: a PositionInterval, which is what a Box or Interval is written as */
static const char *doc8[] = {
   "PositionInterval ICRS 10 20 30 40",
   NULL
};

/* doc 9: a PositionInterval with the optional words before the limits */
static const char *doc9[] = {
   "PositionInterval fillfactor 0.5 ICRS GEOCENTER 10 20 30 40",
   NULL
};

/* doc 10: the whole sky */
static const char *doc10[] = {
   "AllSky ICRS",
   NULL
};

/* doc 11: the whole sky with a fill factor */
static const char *doc11[] = {
   "AllSky fillfactor 0.5 ICRS",
   NULL
};

/* doc 12: AllSky inside a compound region */
static const char *doc12[] = {
   "Union ICRS ( AllSky Circle 10 20 1 )",
   NULL
};

/* doc 13: a spatial unit that AST does not support for a SkyFrame */
static const char *doc13[] = {
   "Circle ICRS 10 20 1 unit m",
   NULL
};

/* doc 14: the same unit on a PositionInterval */
static const char *doc14[] = {
   "PositionInterval ICRS 10 20 30 40 unit m",
   NULL
};

/* doc 15: a supported unit other than degrees */
static const char *doc15[] = {
   "Circle ICRS 10 20 1 unit arcsec",
   NULL
};

/* doc 16: a time interval over the whole sky, which astRead simplifies to
   an Interval whose spatial bounds are undefined */
static const char *doc16[] = {
   "TimeInterval TT 1996-01-01T00:00:00 1996-01-01T00:30:00 AllSky ICRS",
   NULL
};

static const char **docs[] = { NULL, doc1, doc2, doc3, doc4, doc5, doc6,
                               doc_buff, doc8, doc9, doc10, doc11, doc12,
                               doc13, doc14, doc15, doc16 };
#define NDOCS ( (int) ( sizeof( docs ) / sizeof( docs[ 0 ] ) ) )

/* ---- Source callback ---- */

static const char *source( void ) {
   const char **d;
   if( idoc < 1 || idoc >= NDOCS ) return NULL;
   d = docs[idoc];
   if( d[iread] != NULL ) {
      return d[iread++];
   }
   return NULL;
}

/* ---- Sink callback ---- */

static void sink( const char *line ) {
   size_t l;
   if( !line ) return;
   if( iwrite < 0 ) {
      /* debug mode: print instead of storing */
      printf( "%s\n", line );
   } else if( iwrite < MAXBUFF ) {
      strncpy( buff[iwrite], line, BUFFLEN - 1 );
      buff[iwrite][BUFFLEN - 1] = '\0';
      /* strip trailing whitespace so C comparisons work like Fortran's
         fixed-length string equality (which ignores trailing spaces) */
      l = strlen( buff[iwrite] );
      while( l > 0 && buff[iwrite][l-1] == ' ' ) l--;
      buff[iwrite][l] = '\0';
      iwrite++;
   }
}

/* ---- Helper: error ---- */

static void error( const char *text, int *status ) {
   if( *status == 0 ) {
      *status = 1;
      printf( "%s\n", text );
   }
}

/* ---- Assertion helpers ---- */

static void asserta( AstObject *obj, const char *anam, const char *asb,
                     int *status ) {
   const char *aval;
   char abuf[500];
   size_t l;
   if( *status != 0 ) return;
   aval = astGetC( obj, anam );
   /* copy and strip trailing whitespace, matching Fortran string semantics */
   strncpy( abuf, aval ? aval : "", sizeof(abuf)-1 );
   abuf[sizeof(abuf)-1] = '\0';
   l = strlen( abuf );
   while( l > 0 && abuf[l-1] == ' ' ) l--;
   abuf[l] = '\0';
   if( strcmp( abuf, asb ) != 0 ) {
      printf( "%s (%s) should be \"%s\".\n", anam, abuf, asb );
      *status = 1;
   }
}

static void assertc( const char *name, const char *val, const char *sb,
                     int *status ) {
   size_t i;
   char blank[600];
   if( *status != 0 ) return;
   if( strcmp( val, sb ) != 0 ) {
      printf( "%s (%s) should be:\n", name, val );
      printf( "%s\n", sb );
      /* print caret at first differing position */
      memset( blank, ' ', sizeof(blank) );
      blank[sizeof(blank)-1] = '\0';
      for( i = 0; val[i] && sb[i] && val[i] == sb[i]; i++ ) {}
      if( i < sizeof(blank) - 2 ) blank[i] = '^';
      blank[i+1] = '\0';
      printf( "%s\n", blank );
      *status = 1;
   }
}

static void asserti( const char *name, int val, int sb, int *status ) {
   if( *status != 0 ) return;
   if( val != sb ) {
      printf( "%s (%d) should be %d.\n", name, val, sb );
      *status = 1;
   }
}

static void assertd( const char *name, double val, double sb, int *status ) {
   if( *status != 0 ) return;
   if( fabs( val - sb ) > fabs( 0.5e-8 * ( val + sb ) ) ) {
      printf( "%s (%.15g) should be %.15g.\n", name, val, sb );
      *status = 1;
   }
}

static void assert_true( const char *name, int val, int *status ) {
   if( *status != 0 ) return;
   if( !val ) {
      printf( "%s is not true.\n", name );
      *status = 1;
   }
}

/* ---- Document helpers for test3 ---- */

/* Make the lines most recently written to buff readable as document 7. */
static void buff_to_doc( void ) {
   int i;
   for( i = 0; i < iwrite; i++ ) doc_buff[ i ] = buff[ i ];
   doc_buff[ iwrite ] = NULL;
}

/* Join the lines most recently written to buff with single spaces, for
   checks that do not depend on where the writer broke its lines. */
static const char *buff_join( void ) {
   static char joined[ MAXBUFF*BUFFLEN ];
   int i;
   joined[ 0 ] = '\0';
   for( i = 0; i < iwrite; i++ ) {
      if( i ) strcat( joined, " " );
      strcat( joined, buff[ i ] );
   }
   return joined;
}

/* Read document "doc" through "ch", recording a test failure if an error
   is reported or no Object is returned. */
static AstObject *read_doc( AstStcsChan *ch, int doc, const char *what,
                            int *status ) {
   AstObject *obj;
   char msg[ 200 ];
   if( *status != 0 ) return AST__NULL;
   idoc = doc; iread = 0;
   obj = astRead( ch );
   if( !astOK ) {
      astClearStatus;
      snprintf( msg, sizeof( msg ), "Failed to read %s", what );
      error( msg, status );
      obj = AST__NULL;
   } else if( obj == AST__NULL ) {
      snprintf( msg, sizeof( msg ), "No object read from %s", what );
      error( msg, status );
   }
   return obj;
}

/* Return non-zero if any warning in "km" contains "text". */
static int has_warning( AstKeyMap *km, const char *text ) {
   const char *msg;
   char key[ 20 ];
   int i;
   if( km == AST__NULL ) return 0;
   for( i = 1; i <= astMapSize( km ); i++ ) {
      snprintf( key, sizeof( key ), "Warning_%d", i );
      if( astMapGet0C( km, key, &msg ) && strstr( msg, text ) ) return 1;
   }
   return 0;
}

/* ---- Error message capture ---- */

static char errbuf[ 2000 ];

/* Error handler that appends each message to errbuf. */
static void capture_err( int status_value, const char *message ) {
   (void) status_value;
   if( strlen( errbuf ) + strlen( message ) + 2 < sizeof( errbuf ) ) {
      strcat( errbuf, message );
      strcat( errbuf, "\n" );
   }
}

/* Read document "doc", which names a spatial unit that AST does not
   support for a SkyFrame, and check that it is refused with AST__BADIN
   and exactly the expected message. */
static void check_unit_error( AstStcsChan *ch, int doc, const char *what,
                              int *status ) {
   AstObject *obj;
   char msg[ 200 ];
   if( *status != 0 ) return;
   errbuf[ 0 ] = '\0';
   astSetPutErr( capture_err );
   idoc = doc; iread = 0;
   obj = astRead( ch );
   astSetPutErr( NULL );
   if( astOK ) {
      snprintf( msg, sizeof( msg ), "No error for %s", what );
      error( msg, status );
   } else if( astStatus != AST__BADIN ) {
      astClearStatus;
      snprintf( msg, sizeof( msg ), "Unexpected error (not AST__BADIN) for %s",
                what );
      error( msg, status );
   } else {
      astClearStatus;
      assert_true( "unit error message",
                   strstr( errbuf, "astRead(StcsChan): Unsupported units (m) "
                           "for a spherical co-ordinate system within an "
                           "STC-S description." ) != NULL, status );
      assert_true( "unit error returns no object", obj == AST__NULL, status );
   }
}

/* ---- readast: read an AST object from a .ast text file ---- */

static AstObject *readast( const char *file, int *status ) {
   AstChannel *ch;
   AstObject *obj;
   const char *srcdir;
   if( *status != 0 ) return NULL;
   srcdir = getenv("srcdir") ? getenv("srcdir") : ".";
   ch = astChannel( NULL, NULL, "SourceFile=%s/%s", srcdir, file );
   obj = astRead( ch );
   astAnnul( ch );
   return obj;
}

/* ---- dump_matches: compare a Native dump with a .ast text file ---- */

/* The text a dump is written to by dump_sink. */
static char *dump_text = NULL;
static size_t dump_len = 0;

static void dump_sink( const char *line ) {
   size_t n = strlen( line );
   dump_text = astGrow( dump_text, dump_len + n + 2, 1 );
   if( dump_text ) {
      memcpy( dump_text + dump_len, line, n );
      dump_len += n;
      dump_text[ dump_len++ ] = '\n';
      dump_text[ dump_len ] = '\0';
   }
}

/* Return non-zero if the Native dump of "obj", written by a default
   Channel, is the text of "file", byte for byte.  astEqual cannot be used
   for a KeyMap, as it compares the class alone. */
static int dump_matches( AstObject *obj, const char *file ) {
   AstChannel *ch;
   FILE *fp;
   char *path;
   int nc = 0;
   char *want;
   const char *srcdir;
   long size;
   int result = 0;

   srcdir = getenv("srcdir") ? getenv("srcdir") : ".";
   path = astAppendStringf( NULL, &nc, "%s/%s", srcdir, file );
   if( !path ) return 0;
   fp = fopen( path, "rb" );
   if( !fp ) {
      printf( "Cannot open %s\n", path );
      path = astFree( path );
      return 0;
   }
   if( fseek( fp, 0, SEEK_END ) || ( size = ftell( fp ) ) < 0 ) {
      printf( "Cannot find the size of %s\n", path );
      fclose( fp );
      path = astFree( path );
      return 0;
   }
   path = astFree( path );
   rewind( fp );
   want = astMalloc( (size_t) size + 1 );
   if( want && fread( want, 1, (size_t) size, fp ) == (size_t) size ) {
      want[ size ] = '\0';
      dump_text = NULL;
      dump_len = 0;
      ch = astChannel( NULL, dump_sink, " " );
      astWrite( ch, obj );
      ch = astAnnul( ch );
      result = astOK && dump_text && !strcmp( dump_text, want );
      if( astOK && !result ) {
         printf( "Dump:\n%s", dump_text ? dump_text : "" );
      }
      dump_text = astFree( dump_text );
   }
   want = astFree( want );
   fclose( fp );
   return result;
}

/* ================================================================ */

static void test1( int *status ) {
   AstStcsChan *ch;
   AstObject *obj, *sb, *iobj;
   AstKeyMap *km;
   double lbnd[4], ubnd[4];
   double xin[7], yin[7], xout[7], yout[7];
   int nobj;

   if( *status != 0 ) return;
   astBegin;

   ch = astStcsChan( source, sink, "ReportLevel=3" );

   /* --- doc 4: simple valid document, read it first --- */
   idoc = 4; iread = 0;
   obj = astRead( ch );

   /* --- doc 1: contains unknown word "fred" → should give AST__BADIN --- */
   idoc = 1; iread = 0;
   obj = astRead( ch );
   if( astOK ) {
      error( "Failed to report error about \"fred\"", status );
   } else if( astStatus == AST__BADIN ) {
      astClearStatus;
   } else {
      astClearStatus;
      error( "Unexpected error (not AST__BADIN) for \"fred\" document",
             status );
   }

   /* --- doc 2: misspelled keyword → should produce warnings --- */
   idoc = 2; iread = 0;
   obj = astRead( ch );

   km = astWarnings( ch );
   if( km == AST__NULL )
      error( "No Warnings keymap", status );
   asserti( "Warnings mapsize", astMapSize( km ), 4, status );

   asserta( (AstObject *)obj, "Class", "Prism", status );
   asserta( (AstObject *)obj, "Naxes", "4", status );
   asserta( (AstObject *)obj, "Label(1)",
            "Modified Julian Date offset from 1900-01-01", status );
   asserta( (AstObject *)obj, "Label(2)", "Right ascension", status );
   asserta( (AstObject *)obj, "Label(3)", "Declination", status );
   asserta( (AstObject *)obj, "Label(4)", "Wavelength", status );
   asserta( (AstObject *)obj, "Unit(1)", "d", status );
   asserta( (AstObject *)obj, "Unit(4)", "Angstrom", status );

   astGetRegionBounds( (AstRegion *)obj, lbnd, ubnd );
   astSetC( obj, "Format(1)", "iso.2" );
   assertd( "Time upper bounds", ubnd[0], DBL_MAX, status );
   assertc( "Time lower bound",
            astFormat( (AstFrame *)obj, 1, lbnd[0] ),
            "1900-01-01 00:00:00.00", status );
   assertd( "RA lower bound",    lbnd[1], 2.50080939227851,  status );
   assertd( "RA upper bound",    ubnd[1], 2.6967811201606,   status );
   assertd( "Dec lower bound",   lbnd[2], 1.171115928088195, status );
   assertd( "Dec upper bound",   ubnd[2], 1.24091013301998,  status );
   assertd( "Wavelength lower bound", lbnd[3], 4000.0, status );
   assertd( "Wavelength upper bound", ubnd[3], 7000.0, status );

   /* --- doc 3: full document, compare with reference .ast file --- */
   idoc = 3; iread = 0;
   obj = astRead( ch );

   sb = readast( "fixtures/programs/teststcschan/stcschan-test1-doc3.ast", status );
   if( *status == 0 ) {
      if( !astEqual( obj, sb ) )
         error( "Object read from doc3 is not equal to the object read "
                "from file fixtures/programs/teststcschan/stcschan-test1-doc3.ast.", status );
   }

   /* --- doc 3 again with StcsCoords + StcsProps → KeyMap --- */
   astSetL( ch, "StcsCoords", 1 );
   astSetL( ch, "StcsProps",  1 );

   idoc = 3; iread = 0;
   obj = astRead( ch );

   asserta( obj, "Class", "KeyMap", status );
   assert_true( "Has PROPS entry",
                astMapHasKey( (AstKeyMap *)obj, "PROPS" ), status );
   assert_true( "Has COORDS entry",
                astMapHasKey( (AstKeyMap *)obj, "COORDS" ), status );

   if( astMapGet0A( (AstKeyMap *)obj, "AREA", &iobj ) ) {
      sb = readast( "fixtures/programs/teststcschan/stcschan-test1-doc3.ast", status );
      if( *status == 0 && !astEqual( iobj, sb ) )
         error( "AREA read from doc3 is not equal to the object read "
                "from file fixtures/programs/teststcschan/stcschan-test1-doc3.ast", status );
   } else {
      error( "No AREA entry found", status );
   }

   if( astMapGet0A( (AstKeyMap *)obj, "PROPS", &iobj ) ) {
      if( *status == 0 &&
          !dump_matches( iobj, "fixtures/programs/teststcschan/stcschan-test1-doc3-props.ast" ) )
         error( "The dump of PROPS read from doc3 differs from file "
                "fixtures/programs/teststcschan/stcschan-test1-doc3-props.ast", status );
   } else {
      error( "No PROPS entry found", status );
   }

   /* --- doc 5: compound spatial region, write back and check lines --- */
   idoc = 5; iread = 0;
   astSetL( ch, "Indent", 1 );
   obj = astRead( ch );

   iwrite = 0;
   nobj = astWrite( ch, obj );
   asserti( "N obj", nobj, 1, status );

   assertc( "line 1 3",  buff[0],
      "TimeInterval TT geocenter 1996-01-01T00:00:00 1996-01-01T00:30:00",
      status );
   assertc( "line 2 3",  buff[1],
      "   Time MJD 50814.0 Error 1.2 Resolution 0.8 PixSize 1024.0",
      status );
   assertc( "line 3 3",  buff[2],
      "Union ICRS GEOCENTER (", status );
   assertc( "line 4 3",  buff[3],
      "      Circle 180 10 20", status );
   assertc( "line 5 3",  buff[4],
      "      Circle 190 10 20", status );
   assertc( "line 6 3",  buff[5],
      "      Intersection (", status );
   assertc( "line 7 3",  buff[6],
      "         Circle 120 -10 20", status );
   assertc( "line 8 3",  buff[7],
      "         Difference (", status );
   assertc( "line 9 3",  buff[8],
      "            Circle 130 -10 20", status );
   assertc( "line 10 3", buff[9],
      "            Circle 115 -10 10", status );
   assertc( "line 11 3", buff[10],
      "         )", status );
   assertc( "line 12 3", buff[11],
      "      )", status );
   assertc( "line 13 3", buff[12],
      "   )", status );
   assertc( "line 14 3", buff[13],
      "   Position 179.0 -11.5 Error 0.000889 0.000889 Resolution 0.001778",
      status );
   assertc( "line 15 3", buff[14],
      "   Size 0.000333 0.000278 PixSize 0.000083 0.000083", status );
   assertc( "line 16 3", buff[15],
      "Spectral BARYCENTER 1420.4 unit MHz Resolution 10.0", status );
   assertc( "line 17 3", buff[16],
      "RedshiftInterval BARYCENTER VELOCITY OPTICAL 200 2300 Redshift 300",
      status );
   assertc( "line 18 3", buff[17],
      "   Resolution 0.7 PixSize 0.3", status );

   /* --- doc 6: compound union, check region bounds and tran2 --- */
   idoc = 6; iread = 0;
   astSet( ch, "StcsArea=1,StcsCoords=0,StcsProps=0" );
   obj = astRead( ch );

   astGetRegionBounds( (AstRegion *)obj, lbnd, ubnd );
   assertd( "RA lower bound",  lbnd[0], 1.91424188686355,  status );
   assertd( "RA upper bound",  ubnd[0], 3.6708117195183,   status );
   assertd( "Dec lower bound", lbnd[1], -1.04715070055065, status );
   assertd( "Dec upper bound", ubnd[1],  0.523598775598299, status );

   xin[0] =  2.174188;   yin[0] = -0.1689054;
   xin[1] =  2.051477;   yin[1] = -0.1311494;
   xin[2] =  2.5302;     yin[2] = -0.2462959;
   xin[3] =  2.171585;   yin[3] =  0.05485025;
   xin[4] =  2.818546;   yin[4] = -0.9324675;
   xin[5] =  2.900912;   yin[5] =  0.3367061;
   xin[6] =  3.615757;   yin[6] =  0.1548211;

   astTran2( (AstMapping *)obj, 7, xin, yin, 1, xout, yout );
   if( xout[0] != AST__BAD ) error( "XOUT(1) not bad", status );
   if( xout[1] != AST__BAD ) error( "XOUT(2) not bad", status );
   if( xout[2] != AST__BAD ) error( "XOUT(3) not bad", status );
   if( xout[3] == AST__BAD ) error( "XOUT(4) is bad", status );
   if( xout[4] == AST__BAD ) error( "XOUT(5) is bad", status );
   if( xout[5] == AST__BAD ) error( "XOUT(6) is bad", status );
   if( xout[6] == AST__BAD ) error( "XOUT(7) is bad", status );

   astEnd;

   if( *status != 0 ) printf( "test1 failed.\n" );
}

/* ================================================================ */

static void test2( int *status ) {
   AstStcsChan *ch;
   AstSkyFrame *sf;
   AstCircle *unc;
   AstEllipse *reg;
   AstObject *obj;
   double p1[2], p2[2], p3[3];
   int nobj;

   if( *status != 0 ) return;
   astBegin;

   ch = astStcsChan( source, sink, "ReportLevel=3" );
   astSetL( ch, "Indent", 1 );
   astSetI( ch, "StcsLength", 60 );

   sf  = astSkyFrame( " " );
   p1[0] = 0.0;  p1[1] = 1.3;
   p2[0] = 0.01;
   unc = astCircle( sf, 1, p1, p2, NULL, " " );

   p1[0] = 1.3;  p1[1] = 0.5;
   p2[0] = 0.3;  p2[1] = 0.1;
   p3[0] = 1.0;
   reg = astEllipse( sf, 1, p1, p2, p3, (AstRegion *)unc, " " );

   iwrite = 0;
   nobj = astWrite( ch, (AstObject *)reg );
   asserti( "N obj",  nobj,   1, status );
   asserti( "iwrite", iwrite, 2, status );
   assertc( "line 1", buff[0],
      "Ellipse ICRS TOPOCENTER 74.48451 28.64789 17.18873 5.729578",
      status );
   assertc( "line 2", buff[1],
      "   57.29578 Error 0.5729514 0.5726735", status );

   astSet( ch, "StcsCoords=1,StcsProps=1" );

   idoc = 3; iread = 0;
   obj = astRead( ch );

   if( obj != AST__NULL ) {
      iwrite = 0;
      nobj = astWrite( ch, obj );
      asserti( "N obj 2", nobj, 1, status );

      assertc( "line 1 2", buff[0],
         "TimeInterval TT GEoCENTER 1996-01-01T00:00:00", status );

      assertc( "line 2 2", buff[1],
         "   1996-01-01T00:30:00 Time MJD 50814.0 Error 1.2", status );

      assertc( "line 3 2", buff[2],
         "   Resolution 0.8 PixSize 1024.0", status );

      assertc( "line 4 2", buff[3],
         "Circle ICRS GEOCENTER 179.0 -11.5 0.5 Position 179.0 -11.5",
         status );

      assertc( "line 5 2", buff[4],
         "   Error 0.000889 0.000889 Resolution 0.001778 Size 0.000333",
         status );

      assertc( "line 6 2", buff[5],
         "   0.000278 PixSize 0.000083 0.000083", status );

      assertc( "line 7 2", buff[6],
         "Spectral BARYCENTER 1420.4 unit MHz Resolution 10.0", status );

      assertc( "line 8 2", buff[7],
         "RedshiftInterval BARYCENTER VELOCITY OPTICAL 200 2300",
         status );

      assertc( "line 9 2", buff[8],
         "   Redshift 300 Resolution 0.7 PixSize 0.3", status );

   } else {
      printf( "No object read from doc 3\n" );
   }

   astEnd;

   if( *status != 0 ) printf( "test2 failed.\n" );
}

/* ================================================================ */

static void test3( int *status ) {
   AstStcsChan *ch;
   AstSkyFrame *sf;
   AstBox *box;
   AstInterval *interval;
   AstCircle *circle;
   AstCmpRegion *cmp;
   AstNullRegion *nr;
   AstKeyMap *km;
   AstObject *obj;
   const char *msg;
   double lbnd[2], ubnd[2];
   double p1[2], p2[2];
   double centre[2];
   double radius;
   int nobj;

   if( *status != 0 ) return;
   astBegin;

   ch = astStcsChan( source, sink, "ReportLevel=3" );
   sf = astSkyFrame( "System=ICRS" );

   /* --- doc 8: a PositionInterval reads to a Box --- */
   obj = read_doc( ch, 8, "a PositionInterval", status );
   if( obj ) {
      asserta( obj, "Class", "Box", status );
      astGetRegionBounds( (AstRegion *) obj, lbnd, ubnd );
      assertd( "PositionInterval lbnd[0]", lbnd[0], 10.0*AST__DD2R, status );
      assertd( "PositionInterval lbnd[1]", lbnd[1], 20.0*AST__DD2R, status );
      assertd( "PositionInterval ubnd[0]", ubnd[0], 30.0*AST__DD2R, status );
      assertd( "PositionInterval ubnd[1]", ubnd[1], 40.0*AST__DD2R, status );
   }

   /* --- doc 9: optional words before the limits --- */
   obj = read_doc( ch, 9, "a PositionInterval with a fill factor", status );
   if( obj ) {
      asserta( obj, "Class", "Box", status );
      assertd( "PositionInterval FillFactor", astGetD( obj, "FillFactor" ),
               0.5, status );
      astGetRegionBounds( (AstRegion *) obj, lbnd, ubnd );
      assertd( "PositionInterval fillfactor lbnd[0]", lbnd[0],
               10.0*AST__DD2R, status );
      assertd( "PositionInterval fillfactor lbnd[1]", lbnd[1],
               20.0*AST__DD2R, status );
      assertd( "PositionInterval fillfactor ubnd[0]", ubnd[0],
               30.0*AST__DD2R, status );
      assertd( "PositionInterval fillfactor ubnd[1]", ubnd[1],
               40.0*AST__DD2R, status );
   }

   /* --- a Box writes as a PositionInterval and reads back --- */
   p1[0] = 10.0*AST__DD2R; p1[1] = 20.0*AST__DD2R;
   p2[0] = 30.0*AST__DD2R; p2[1] = 40.0*AST__DD2R;
   box = astBox( sf, 1, p1, p2, NULL, " " );
   iwrite = 0;
   nobj = astWrite( ch, (AstObject *) box );
   asserti( "Box N obj", nobj, 1, status );
   asserti( "Box iwrite", iwrite, 1, status );
   assertc( "Box line 1", buff[0],
            "PositionInterval ICRS TOPOCENTER 10 20 30 40", status );

   buff_to_doc();
   obj = read_doc( ch, 7, "the STC-S written for a Box", status );
   if( obj ) {
      asserta( obj, "Class", "Box", status );
      astGetRegionBounds( (AstRegion *) obj, lbnd, ubnd );
      assertd( "Box round trip lbnd[0]", lbnd[0], 10.0*AST__DD2R, status );
      assertd( "Box round trip lbnd[1]", lbnd[1], 20.0*AST__DD2R, status );
      assertd( "Box round trip ubnd[0]", ubnd[0], 30.0*AST__DD2R, status );
      assertd( "Box round trip ubnd[1]", ubnd[1], 40.0*AST__DD2R, status );
   }

   /* --- an Interval writes as the same PositionInterval and reads back --- */
   interval = astInterval( sf, p1, p2, NULL, " " );
   iwrite = 0;
   nobj = astWrite( ch, (AstObject *) interval );
   asserti( "Interval N obj", nobj, 1, status );
   asserti( "Interval iwrite", iwrite, 1, status );
   assertc( "Interval line 1", buff[0],
            "PositionInterval ICRS TOPOCENTER 10 20 30 40", status );

   buff_to_doc();
   obj = read_doc( ch, 7, "the STC-S written for an Interval", status );
   if( obj ) {
      asserta( obj, "Class", "Box", status );
      astGetRegionBounds( (AstRegion *) obj, lbnd, ubnd );
      assertd( "Interval round trip lbnd[0]", lbnd[0], 10.0*AST__DD2R, status );
      assertd( "Interval round trip lbnd[1]", lbnd[1], 20.0*AST__DD2R, status );
      assertd( "Interval round trip ubnd[0]", ubnd[0], 30.0*AST__DD2R, status );
      assertd( "Interval round trip ubnd[1]", ubnd[1], 40.0*AST__DD2R, status );
   }

   /* --- doc 10: AllSky reads to a negated NullRegion and writes back --- */
   obj = read_doc( ch, 10, "AllSky", status );
   if( obj ) {
      asserta( obj, "Class", "NullRegion", status );
      asserti( "AllSky Negated", astGetI( obj, "Negated" ), 1, status );
      iwrite = 0;
      nobj = astWrite( ch, obj );
      asserti( "AllSky N obj", nobj, 1, status );
      asserti( "AllSky iwrite", iwrite, 1, status );
      assertc( "AllSky line 1", buff[0], "AllSky ICRS TOPOCENTER", status );
      km = astWarnings( ch );
      assert_true( "AllSky write has no warnings", km == AST__NULL, status );
   }

   /* --- a negated NullRegion built directly writes the same way --- */
   nr = astNullRegion( sf, NULL, "Negated=1" );
   iwrite = 0;
   nobj = astWrite( ch, (AstObject *) nr );
   asserti( "Negated NullRegion N obj", nobj, 1, status );
   asserti( "Negated NullRegion iwrite", iwrite, 1, status );
   assertc( "Negated NullRegion line 1", buff[0], "AllSky ICRS TOPOCENTER",
            status );

   /* --- doc 11: the fill factor survives the round trip --- */
   obj = read_doc( ch, 11, "AllSky with a fill factor", status );
   if( obj ) {
      assertd( "AllSky FillFactor", astGetD( obj, "FillFactor" ), 0.5,
               status );
      iwrite = 0;
      nobj = astWrite( ch, obj );
      asserti( "AllSky fillfactor N obj", nobj, 1, status );
      assert_true( "AllSky fillfactor written",
                   strstr( buff_join(), "AllSky fillfactor 0.5 ICRS" ) != NULL,
                   status );
   }

   /* --- doc 12: AllSky inside a Union reads as the whole sky, because
      astRead simplifies the Region it builds --- */
   obj = read_doc( ch, 12, "a Union containing AllSky", status );
   if( obj ) {
      asserta( obj, "Class", "NullRegion", status );
      asserti( "Union AllSky Negated", astGetI( obj, "Negated" ), 1, status );
   }

   /* --- a Union built directly is not simplified by the writer, so the
      all-sky component is written inside the Union --- */
   p1[0] = 10.0*AST__DD2R; p1[1] = 20.0*AST__DD2R;
   p2[0] = 1.0*AST__DD2R;
   circle = astCircle( sf, 1, p1, p2, NULL, " " );
   nr = astNullRegion( sf, NULL, "Negated=1" );
   cmp = astCmpRegion( nr, circle, AST__OR, " " );
   iwrite = 0;
   nobj = astWrite( ch, (AstObject *) cmp );
   asserti( "Union AllSky N obj", nobj, 1, status );
   assert_true( "Union AllSky starts with Union",
                strncmp( buff[0], "Union ", 6 ) == 0, status );
   assert_true( "Union AllSky written",
                strstr( buff_join(), "AllSky" ) != NULL, status );
   assert_true( "Union AllSky keeps the Circle",
                strstr( buff_join(), "Circle 10 20 1" ) != NULL, status );

   /* --- a negated Circle still writes through the Not path --- */
   p1[0] = 10.0*AST__DD2R; p1[1] = 20.0*AST__DD2R;
   p2[0] = 1.0*AST__DD2R;
   circle = astCircle( sf, 1, p1, p2, NULL, "Negated=1" );
   iwrite = 0;
   nobj = astWrite( ch, (AstObject *) circle );
   asserti( "Not Circle N obj", nobj, 1, status );
   assert_true( "Not Circle starts with Not",
                strncmp( buff[0], "Not ", 4 ) == 0, status );
   assert_true( "Not Circle contains the Circle",
                strstr( buff_join(), "Circle 10 20 1" ) != NULL, status );

   /* --- a plain NullRegion is still refused --- */
   nr = astNullRegion( sf, NULL, " " );
   iwrite = 0;
   nobj = astWrite( ch, (AstObject *) nr );
   asserti( "NullRegion N obj", nobj, 0, status );
   km = astWarnings( ch );
   if( km == AST__NULL ) {
      error( "No warning for an unsupported NullRegion", status );
   } else {
      asserti( "NullRegion warnings", astMapSize( km ), 1, status );
      if( astMapGet0C( km, "Warning_1", &msg ) ) {
         assertc( "NullRegion warning", msg,
                  "The supplied NullRegion cannot be written out since "
                  "STC-S does not support NullRegion regions.", status );
      }
   }

   /* --- docs 13 and 14: an unsupported unit is an error, not a crash --- */
   check_unit_error( ch, 13, "a Circle in metres", status );
   check_unit_error( ch, 14, "a PositionInterval in metres", status );

   /* --- doc 15: a supported unit other than degrees still scales --- */
   obj = read_doc( ch, 15, "a Circle in arcsec", status );
   if( obj ) {
      asserta( obj, "Class", "Circle", status );
      astCirclePars( (AstCircle *) obj, centre, &radius, NULL );
      assertd( "arcsec radius", radius, AST__DD2R/3600.0, status );
   }

   /* --- an Interval with an undefined spatial limit is refused with a
      warning rather than crashing the writer --- */
   p1[0] = AST__BAD; p1[1] = 20.0*AST__DD2R;
   p2[0] = 30.0*AST__DD2R; p2[1] = 40.0*AST__DD2R;
   interval = astInterval( sf, p1, p2, NULL, " " );
   iwrite = 0;
   nobj = astWrite( ch, (AstObject *) interval );
   asserti( "Undefined limit N obj", nobj, 0, status );
   assert_true( "Undefined limit warning",
                has_warning( astWarnings( ch ), "undefined lower limit" ),
                status );

   /* --- doc 16: the same refusal for the Region read from a time interval
      over the whole sky --- */
   obj = read_doc( ch, 16, "a TimeInterval over the whole sky", status );
   if( obj ) {
      iwrite = 0;
      nobj = astWrite( ch, obj );
      asserti( "All-sky TimeInterval N obj", nobj, 0, status );
      assert_true( "All-sky TimeInterval warning",
                   has_warning( astWarnings( ch ), "undefined lower limit" ),
                   status );
   }

   astEnd;

   if( *status != 0 ) printf( "test3 failed.\n" );
}

/* ================================================================ */

/* ================================================================ */
/* test4: incomplete and malformed text                               */
/* ================================================================ */

/* Read "text" as an STC-S description. If "code" is zero the read should
   succeed and return an Object. Otherwise it should report "code", with a
   message that contains "expect", and return no Object. */
static void check_text( AstStcsChan *ch, const char *text, int code,
                        const char *expect, int *status ) {
   AstObject *obj;
   char msg[ sizeof( errbuf ) + 400 ];
   int got;
   if( *status != 0 ) return;
   doc_buff[ 0 ] = text;
   doc_buff[ 1 ] = NULL;
   errbuf[ 0 ] = '\0';
   astSetPutErr( capture_err );
   idoc = 7; iread = 0;
   obj = astRead( ch );
   astSetPutErr( NULL );
   got = astStatus;
   if( !astOK ) astClearStatus;
   if( got != code ) {
      snprintf( msg, sizeof( msg ), "Status %d instead of %d from '%s': %s",
                got, code, text, errbuf );
      error( msg, status );
   } else if( ( obj != AST__NULL ) != ( code == 0 ) ) {
      snprintf( msg, sizeof( msg ), "%s returned from '%s'",
                obj ? "An Object was" : "No Object was", text );
      error( msg, status );
   } else if( expect && !strstr( errbuf, expect ) ) {
      snprintf( msg, sizeof( msg ), "No '%s' in the message for '%s': %s",
                expect, text, errbuf );
      error( msg, status );
   }
   if( obj ) obj = astAnnul( obj );
}

/* The size of a word that is too long to be read. */
#define LONGWORD 60

static void test4( int *status ) {
   static const char *props[] = { "unit", "Error", "Resolution", "Size",
                                  "PixSize", "Position" };
   static const char *starts[] = { "", "Time TT 1996-01-01T00:00:00 unit s " };
   AstStcsChan *ch;
   char longword[ LONGWORD + 1 ];
   char text[ 200 ];
   size_t i, j;

   if( *status != 0 ) return;
   astBegin;
   ch = astStcsChan( source, sink, "StcsArea=1,StcsCoords=1,StcsProps=1" );

   /* --- the redshift sub-phrase is the last one, so there may be no word
      after the units... --- */
   check_text( ch, "RedshiftInterval 1 2 unit", AST__BADIN,
               "Unsupported units () for the redshift sub-phrase", status );
   check_text( ch, "Redshift TOPOCENTER 0.5 unit", AST__BADIN,
               "Unsupported units () for the redshift sub-phrase", status );
   check_text( ch, "Redshift TOPOCENTER REDSHIFT OPTICAL 0.5 unit Hz", 0,
               NULL, status );

   /* --- ...or after the type --- */
   check_text( ch, "Redshift VELOCITY", 0, NULL, status );
   check_text( ch, "Redshift TOPOCENTER REDSHIFT", 0, NULL, status );
   check_text( ch, "RedshiftInterval VELOCITY", 0, NULL, status );

   /* --- flavours that AST does not support --- */
   check_text( ch, "Circle ICRS SPHER3 10 20 30 1", AST__BADIN,
               "Unsupported space 'Flavor' (SPHER3)", status );
   check_text( ch, "Circle ICRS UNITSPHER 10 20 1", AST__BADIN,
               "Unsupported space 'Flavor' (UNITSPHER)", status );
   check_text( ch, "AllSky SPHER3", AST__BADIN,
               "Unsupported space 'Flavor' (SPHER3)", status );

   /* --- a property that is followed by something that is not a value,
      with and without an earlier sub-phrase --- */
   memset( longword, 'x', LONGWORD );
   longword[ LONGWORD ] = '\0';
   for( j = 0; j < sizeof( starts )/sizeof( *starts ); j++ ) {
      for( i = 0; i < sizeof( props )/sizeof( *props ); i++ ) {
         snprintf( text, sizeof( text ), "%sCircle ICRS 10 20 1 %s",
                   starts[ j ], props[ i ] );
         check_text( ch, text, AST__BADIN, "astRead(StcsChan)", status );
         snprintf( text, sizeof( text ), "%sCircle ICRS 10 20 1 %s fred",
                   starts[ j ], props[ i ] );
         check_text( ch, text, AST__BADIN, "fred", status );
         snprintf( text, sizeof( text ), "%sCircle ICRS 10 20 1 %s %s",
                   starts[ j ], props[ i ], longword );
         check_text( ch, text, AST__BGWRD, "Word is too long", status );
      }
   }

   /* --- error messages quote up to 50 characters of the text. Use words
      that make the text a little shorter and longer than that. --- */
   for( i = 1; i < 10; i++ ) {
      snprintf( text, sizeof( text ),
                "TimeInterval TT GEOCENTER 1996-01-01T00:00:00 %.*s", (int) i,
                "xxxxxxxxxx" );
      check_text( ch, text, AST__BADIN, ( i < 4 ) ? "00:00 x" :
                  "TimeInterval TT GEOCENTER 1996-01-01T00:00:00 xxxx...",
                  status );
   }

   astEnd;
   if( *status != 0 ) printf( "test4 failed.\n" );
}
#undef LONGWORD

/* ================================================================ */

int main( void ) {
   int status = 0;
   astWatch( &status );
   astBegin;

   test2( &status );
   test1( &status );
   test3( &status );
   test4( &status );

   astEnd;

   if( status == 0 ) {
      printf( " All StcsChan tests passed\n" );
   } else {
      printf( "StcsChan tests failed\n" );
   }
   return status;
}
