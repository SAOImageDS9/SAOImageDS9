/*
 *  Test the MocChan class.
 *  Converted from the Fortran test testmocchan.f.
 *
 *  The Fortran version used COMMON-block source/sink callbacks with an
 *  in-memory file array. This C version uses static arrays with C-style
 *  source (returns const char *) and sink (takes const char *) callbacks.
 */
#include "ast.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MXLINE 500
#define LINELEN 200

static char files[MXLINE][LINELEN];
static int filelen;
static int iline;

/* The number of checks that have failed. AST watches the status that stopit
   sets, and it is cleared after each error that a test expects, so it does not
   always show that an earlier check failed. */
static int nfail = 0;

static void stopit( const char *text, int *status ) {
   nfail++;
   if( *status != 0 ) return;
   *status = 1;
   printf( "%s\n", text );
}

static const char *source( void ) {
   if( iline < filelen ) {
      return files[iline++];
   }
   return NULL;
}

static void sink( const char *line );
static char dump[MXLINE][LINELEN];
static int ndump;

static void dumpsink( const char *line ) {
   if( ndump < MXLINE && line ) {
      strncpy( dump[ndump], line, LINELEN - 1 );
      dump[ndump][LINELEN - 1] = '\0';
      ndump++;
   }
}

static const char *dumpsource( void ) {
   if( iline < ndump ) {
      return dump[iline++];
   }
   return NULL;
}

/* Preserve the reversed MocEnc names used by older writers and readers.
   Explain the actual format when comments are enabled, and round-trip
   with or without comments. */
static void checkDumpFormat( const char *format, const char *encoded,
                             int comments, int *status ) {
   AstMocChan *mch;
   AstChannel *dch;
   AstObject *obj;
   char want[ 40 ];
   char explanation[ 80 ];
   int i, found;

   if( *status != 0 ) return;
   mch = astMocChan( NULL, NULL, "MocFormat=%s", format );
   dch = astChannel( dumpsource, dumpsink, "Comment=%d", comments );
   ndump = 0;
   astWrite( dch, mch );
   snprintf( want, sizeof( want ), "MocEnc = \"%s\"", encoded );
   snprintf( explanation, sizeof( explanation ),
             "%s means %s (backwards compatibility)", encoded, format );
   found = 0;
   for( i = 0; i < ndump; i++ ) {
      if( strstr( dump[i], want ) ) {
         found = 1;
         if( comments && !strstr( dump[i], explanation ) )
            stopit( "Error dump comment", status );
      }
      if( !comments && strchr( dump[i], '#' ) )
         stopit( "Error dump no comment", status );
   }
   if( !found ) stopit( "Error dump 1", status );
   iline = 0;
   obj = astRead( dch );
   if( !obj || strcmp( astGetC( obj, "MocFormat" ), format ) )
      stopit( "Error dump 2", status );
}

/* These fixtures were written by master at
   3dc9d49a88377864447c7b048139b3f5dddbc5b6 using astWrite on MocChans
   constructed with MocFormat=STRING and MocFormat=JSON respectively.
   Keep the original dumps: a round-trip using only the current library
   cannot establish compatibility with the historical reversed names. */
static void checkLoadMasterDump( const char *file, const char *format,
                                 int *status ) {
   AstChannel *ch;
   AstObject *obj;
   const char *srcdir;

   if( *status != 0 ) return;
   srcdir = getenv( "srcdir" );
   if( !srcdir ) srcdir = ".";
   ch = astChannel( NULL, NULL,
                    "SourceFile=%s/fixtures/programs/testmocchan/%s",
                    srcdir, file );
   obj = astRead( ch );
   if( !obj || !astIsAMocChan( obj ) ||
       !astTest( obj, "MocFormat" ) ||
       strcmp( astGetC( obj, "MocFormat" ), format ) ) {
      stopit( "Error loading master MocChan dump", status );
   }
   if( obj ) obj = astAnnul( obj );
   ch = astAnnul( ch );
}

/* A MocChan read from a dump holding a negative MocLLn has a MocLineLen
   of zero, as setting a negative value gives. */
static void checkLoadNegativeLineLen( int *status ) {
   AstChannel *dch;
   AstObject *obj;

   if( *status != 0 ) return;
   strcpy( dump[ 0 ], " Begin MocChan" );
   strcpy( dump[ 1 ], "    MocLLn = -3" );
   strcpy( dump[ 2 ], " End MocChan" );
   ndump = 3;
   dch = astChannel( dumpsource, NULL, " " );
   iline = 0;
   obj = astRead( dch );
   if( !obj || astGetI( obj, "MocLineLen" ) != 0 )
      stopit( "Error load 1", status );
}

/* A MocLineLen of zero, which any negative value becomes, is too short
   for any value and is reported rather than crashing. */
static void checkZeroLineLen( int *status ) {
   AstMocChan *mch;
   AstMoc *moc;
   int ret;

   if( *status != 0 ) return;
   moc = astMoc( " " );
   astAddCell( moc, AST__OR, 3, (int64_t)5 );
   mch = astMocChan( NULL, sink, "MocLineLen=-5" );
   if( astGetI( mch, "MocLineLen" ) != 0 ) stopit( "Error zero 1", status );
   filelen = 0;
   ret = astWrite( mch, moc );
   if( astStatus != AST__SMBUF || ret != 0 ) stopit( "Error zero 2", status );
   astClearStatus;
}

/* A MocChan writes only Mocs. Writing any other Object returns zero
   without an error and writes nothing. */
static void checkWriteNonMoc( int *status ) {
   AstFrame *frm;
   AstMocChan *mch;
   int ret;

   if( *status != 0 ) return;
   frm = astFrame( 2, " " );
   mch = astMocChan( NULL, sink, " " );
   filelen = 0;
   ret = astWrite( mch, frm );
   if( !astOK || ret != 0 || filelen != 0 )
      stopit( "Error non-Moc 1", status );
   astClearStatus;
   astAnnul( mch );
   astAnnul( frm );
}

static void sink( const char *line ) {
   if( filelen < MXLINE && line && line[0] ) {
      strncpy( files[filelen], line, LINELEN - 1 );
      files[filelen][LINELEN - 1] = '\0';
      filelen++;
   }
}

int main( void ) {
   int status_value = 0;
   int *status = &status_value;
   AstMoc *moc;
   AstSkyFrame *sf;
   AstRegion *reg1;
   AstMocChan *ch;
   AstObject *obj;
   double point[1], centre[2];

   astWatch( status );
   astBegin;

   /* Create a simple MOC */
   moc = astMoc( "maxorder=9" );
   astAddCell( moc, AST__OR, 7, (int64_t)1000 );
   astAddCell( moc, AST__OR, 7, (int64_t)1001 );
   astAddCell( moc, AST__OR, 7, (int64_t)1002 );
   astAddCell( moc, AST__OR, 7, (int64_t)997 );
   astAddCell( moc, AST__OR, 6, (int64_t)500 );

   /* Write MOC to channel (default STRING format) */
   ch = astMocChan( source, sink, " " );
   filelen = 0;
   if( astWrite( ch, moc ) != 1 )
      stopit( "Error 1", status );

   if( strcmp( files[0], "6/500 7/997 1000-1002 9/" ) != 0 )
      stopit( "Error 2", status );

   if( astTest( ch, "MocFormat" ) )
      stopit( "Error 3", status );

   /* Read back */
   iline = 0;
   obj = astRead( ch );
   if( !obj )
      stopit( "Error 4", status );

   if( obj && !astEqual( obj, moc ) )
      stopit( "Error 5", status );

   if( !astTest( ch, "MocFormat" ) )
      stopit( "Error 6", status );

   if( strcmp( astGetC( ch, "MocFormat" ), "STRING" ) != 0 )
      stopit( "Error 7", status );

   /* Write in JSON format */
   astSetC( ch, "MocFormat", "json" );
   filelen = 0;
   if( astWrite( ch, moc ) != 1 )
      stopit( "Error 8", status );

   if( strcmp( files[0],
              "{\"6\":[500],\"7\":[997,1000,1001,1002],\"9\":[]}" ) != 0 )
      stopit( "Error 9", status );

   /* Read back from JSON */
   astClear( ch, "MocFormat" );
   iline = 0;
   obj = astRead( ch );
   if( !obj )
      stopit( "Error 10", status );

   if( obj && !astEqual( obj, moc ) )
      stopit( "Error 11", status );

   if( strcmp( astGetC( ch, "MocFormat" ), "JSON" ) != 0 )
      stopit( "Error 12", status );

   astClear( ch, "MocFormat" );

   /* Create a MOC from a sky region (circle) */
   moc = astMoc( "maxorder=15,minorder=12" );
   sf = astSkyFrame( "system=icrs" );
   centre[0] = 1.0;
   centre[1] = 1.0;
   point[0] = 0.01;
   reg1 = (AstRegion *)astCircle( sf, 1, centre, point, NULL, " " );
   astAddRegion( moc, AST__OR, reg1 );

   /* Write and read back (STRING format) */
   filelen = 0;
   if( astWrite( ch, moc ) != 1 )
      stopit( "Error 13", status );

   iline = 0;
   obj = astRead( ch );
   if( !obj )
      stopit( "Error 14", status );

   if( obj && !astEqual( obj, moc ) )
      stopit( "Error 15", status );

   /* Write and read back (JSON format) */
   astSetC( ch, "MocFormat", "json" );

   filelen = 0;
   if( astWrite( ch, moc ) != 1 )
      stopit( "Error 16", status );

   iline = 0;
   obj = astRead( ch );
   if( !obj )
      stopit( "Error 17", status );

   if( obj && !astEqual( obj, moc ) )
      stopit( "Error 18", status );

   checkDumpFormat( "STRING", "JSON", 1, status );
   checkDumpFormat( "JSON", "STRING", 1, status );
   checkDumpFormat( "STRING", "JSON", 0, status );
   checkDumpFormat( "JSON", "STRING", 0, status );
   checkLoadMasterDump( "backcompat_string.ast", "STRING", status );
   checkLoadMasterDump( "backcompat_json.ast", "JSON", status );
   checkZeroLineLen( status );
   checkLoadNegativeLineLen( status );
   checkWriteNonMoc( status );

   astEnd;

   if( *status == 0 && nfail == 0 ) {
      printf( " All MocChan tests passed\n" );
   } else {
      printf( "MocChan tests failed\n" );
   }
   return ( *status != 0 || nfail != 0 ) ? 1 : 0;
}
