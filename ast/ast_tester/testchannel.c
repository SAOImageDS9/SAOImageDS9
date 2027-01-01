/*
 *  Test the Channel class (file-based I/O).
 *  Converted from the Fortran test testchannel.f.
 *
 *  This C version cleans up the temporary files (fred.txt, fred2.txt)
 *  on exit; the Fortran version leaves them behind.
 */
#include "ast.h"
#include "ast_err.h"
#include <stdio.h>
#include <string.h>

static void stopit( int i, int *status ) {
   if( *status != 0 ) return;
   printf( "Error %d\n", i );
   *status = 1;
}

/* An IntraMap transformation that is never called. */
static void tran( AstMapping *this, int npoint, int ncoord_in,
                  const double *ptr_in[], int forward, int ncoord_out,
                  double *ptr_out[] ) {}

/* The line of the last dump that names "Iflag". */
static char iflag_line[ 200 ];

static void iflag_sink( const char *line ) {
   if( strstr( line, "Iflag" ) ) {
      strncpy( iflag_line, line, sizeof( iflag_line ) - 1 );
   }
}

/* The lines a source function hands to a Channel, ending with NULL. */
static const char **source_lines;

static const char *lines_source( void ) {
   return *source_lines ? *source_lines++ : NULL;
}

/* The text of the error messages reported, one per line. */
static char err_text[ 1000 ];

static void capture_err( int status_value, const char *message ) {
   (void) status_value;
   if( strlen( err_text ) + strlen( message ) + 1 < sizeof( err_text ) ) {
      strcat( err_text, message );
      strcat( err_text, "\n" );
   }
}

/* A CmpMap dump in which an item named "IsA" or "End" has an Object as
   its value. Such an item is read as any other Object item, so the
   CmpMap has no MapA and the CmpMap loader reports that. */
static void isa_end_object_items( int *status ) {
   static const char *isa_text[] = {
      " Begin CmpMap", " Nin = 1", " IsA =", " Begin ZoomMap",
      " Nin = 1", " IsA Mapping", " Zoom = 2", " End ZoomMap",
      " End CmpMap", NULL
   };
   static const char *end_text[] = {
      " Begin CmpMap", " Nin = 1", " IsA Mapping", " End =",
      " Begin ZoomMap", " Nin = 1", " IsA Mapping", " Zoom = 2",
      " End ZoomMap", " End CmpMap", NULL
   };
   const char **texts[] = { isa_text, end_text };
   AstChannel *ch;
   AstObject *obj;
   int i;

   for( i = 0; i < 2 && astOK; i++ ) {
      source_lines = texts[ i ];
      ch = astChannel( lines_source, NULL, " " );
      err_text[ 0 ] = 0;
      astSetPutErr( capture_err );
      obj = astRead( ch );
      astSetPutErr( NULL );
      if( astOK ) {
         if( obj ) astAnnul( obj );
         stopit( 9 + i, status );
      } else if( astStatus != AST__LDERR ||
                 !strstr( err_text, "The first component Mapping is "
                          "missing" ) ) {
         astClearStatus;
         stopit( 9 + i, status );
      } else {
         astClearStatus;
      }
      astAnnul( ch );
   }
}

/* A dump in which an item named "Begin" has an Object as its value,
   where an Object is expected: as the first line, and as the first line
   of the value of a CmpMap's MapA. Such an item names no class, so it
   does not begin an Object, and the read reports that the "Begin" is
   missing. */
static void begin_object_item( int *status ) {
   static const char *top_text[] = {
      " Begin =", " Begin ZoomMap", " Nin = 1", " IsA Mapping",
      " Zoom = 2", " End ZoomMap", NULL
   };
   static const char *nested_text[] = {
      " Begin CmpMap", " Nin = 1", " IsA Mapping", " MapA =", " Begin =",
      " Begin ZoomMap", " Nin = 1", " IsA Mapping", " Zoom = 2",
      " End ZoomMap", " End CmpMap", NULL
   };
   const char **texts[] = { top_text, nested_text };
   AstChannel *ch;
   AstObject *obj;
   int i;

   for( i = 0; i < 2 && astOK; i++ ) {
      source_lines = texts[ i ];
      ch = astChannel( lines_source, NULL, " " );
      err_text[ 0 ] = 0;
      astSetPutErr( capture_err );
      obj = astRead( ch );
      astSetPutErr( NULL );
      if( astOK ) {
         if( obj ) astAnnul( obj );
         stopit( 11 + i, status );
      } else if( astStatus != AST__BADIN ||
                 !strstr( err_text, "Missing \"Begin\"" ) ) {
         astClearStatus;
         stopit( 11 + i, status );
      } else {
         astClearStatus;
      }
      astAnnul( ch );
   }
}

int main( void ) {
   int status_value = 0;
   int *status = &status_value;
   AstSkyFrame *sf, *sf2;
   AstChannel *ch;
   char buff[60];

   astWatch( status );
   astBegin;

   /* Test TuneC for header delimiter. */
   astTuneC( "hrdel", AST__TUNULLC, buff, sizeof(buff) );
   if( strcmp( buff, "%-%^50+%s70+h%+" ) != 0 && astOK ) {
      stopit( 0, status );
   }
   astTuneC( "hrdel", "junk", buff, sizeof(buff) );
   astTuneC( "hrdel", AST__TUNULLC, buff, sizeof(buff) );
   if( strcmp( buff, "junk" ) != 0 && astOK ) {
      stopit( -1, status );
   }

   /* Write a SkyFrame to a file via a Channel. */
   sf = astSkyFrame( " " );
   ch = astChannel( NULL, NULL, "SinkFile=./fred.txt" );
   if( astWrite( ch, sf ) != 1 ) {
      stopit( 1, status );
   }

   /* Attempting to read while SinkFile is still set should give RDERR. */
   astSet( ch, "SourceFile=./fred.txt" );
   if( astOK ) {
      sf2 = (AstSkyFrame *)astRead( ch );
      if( astStatus == AST__RDERR ) {
         astClearStatus;
      } else {
         stopit( 7, status );
      }
   }

   /* Clear the SinkFile, then read back from the file. */
   astClear( ch, "SinkFile" );
   astSet( ch, "SourceFile=./fred.txt" );
   sf2 = (AstSkyFrame *)astRead( ch );
   if( !sf2 ) stopit( 2, status );
   if( sf2 && !astEqual( sf, sf2 ) ) {
      stopit( 3, status );
   }

   /* Write to a second file and read it back. */
   astSet( ch, "SinkFile=./fred2.txt" );
   if( astWrite( ch, sf ) != 1 ) {
      stopit( 4, status );
   }
   astClear( ch, "SinkFile" );

   astSet( ch, "SourceFile=./fred2.txt" );
   sf2 = (AstSkyFrame *)astRead( ch );
   if( !sf2 ) stopit( 5, status );
   if( sf2 && !astEqual( sf, sf2 ) ) {
      stopit( 6, status );
   }

   /* A Channel with Full set to 1 writes the unset IntraFlag of an
      IntraMap, which is blank. */
   astIntraReg( "testchannel", 1, 1, tran, 0, "Test", "Author", "Contact" );
   if( astOK ) {
      AstIntraMap *im = astIntraMap( "testchannel", 1, 1, " " );
      AstChannel *full = astChannel( NULL, iflag_sink, "Full=1" );
      iflag_line[ 0 ] = 0;
      astWrite( full, im );
      if( astOK && !strstr( iflag_line, "Iflag = \"\"" ) ) {
         stopit( 8, status );
      }
   }

   /* An "IsA" or "End" item whose value is an Object is read as an
      Object item. The read crashed taking it for the end of a class. */
   isa_end_object_items( status );

   /* An item named "Begin" whose value is an Object does not begin an
      Object. */
   begin_object_item( status );

   astEnd;

   /* Clean up temp files. */
   remove( "./fred.txt" );
   remove( "./fred2.txt" );

   if( *status == 0 ) {
      printf( " All Channel tests passed\n" );
   } else {
      printf( "Channel tests failed\n" );
   }
   return *status;
}
