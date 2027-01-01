/*
*  Name:
*     testplot3dattr.c
*
*  Purpose:
*     Check which encapsulated Plot a plane-suffixed Plot3D attribute
*     reaches, and that the Norm attribute survives a dump.
*
*  Description:
*     A Plot3D holds three 2D Plots, one for each plane of the graphics
*     cube.  An attribute name with a plane suffix ("Colour_XZ(Border)")
*     addresses the Plot of that plane alone, and the suffix may be
*     spelled either way round ("Colour_ZX").  The Plots cannot be
*     reached through the public interface, so each test sets or clears
*     an attribute, writes the Plot3D with astToString and reads the
*     dump to see which Plot's section holds the attribute's card.
*
*     The Plot3D's own Norm attribute is checked through a round trip of
*     the dump: a set component is written, read back set with its value
*     and compared by astEqual, while an unset or cleared component stays
*     unset.
*
*     astText accepts the three-component up vector a Plot3D takes.
*
*     Built as C11 because it serialises to Native form.
*/

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ast.h"
#include "grf_log.h"
#include "grf3d_log.h"

static int status = 0;
static int nfail = 0;

static void fail( const char *what, const char *detail ) {
   nfail++;
   printf( "FAIL: %s: %s\n", what, detail );
}

static void expect_int( const char *what, int got, int expected ) {
   if( got != expected ) {
      char detail[200];
      snprintf( detail, sizeof(detail), "expected %d, got %d", expected, got );
      fail( what, detail );
   }
}

static void expect_near( const char *what, double got, double expected ) {
   if( fabs( got - expected ) > 1e-9 ) {
      char detail[200];
      snprintf( detail, sizeof(detail), "expected %.9g, got %.9g",
                expected, got );
      fail( what, detail );
   }
}

/* Report and clear a bad AST status. */
static void expect_ok( const char *what ) {
   if( !astOK ) {
      char detail[200];
      snprintf( detail, sizeof(detail), "AST status %d", status );
      fail( what, detail );
      astClearStatus;
   }
}

/* Return the text of the Plot3D dump "dump" from the "<plane> =" card
   that introduces the encapsulated Plot for "plane" ("PlotXY", "PlotXZ"
   or "PlotYZ") up to the " End Plot" line that closes it, in a static
   buffer, or "" when the dump has no such section.  The Plot3D's own
   closing line is " End Plot3D", so the match includes the newline. */
static const char *plot_section( const char *dump, const char *plane ) {
   static char buf[65536];
   char key[32];
   const char *start;
   const char *end;
   size_t len;

   buf[0] = '\0';
   snprintf( key, sizeof(key), " %s =\n", plane );
   start = strstr( dump, key );
   if( !start ) return buf;
   end = strstr( start, " End Plot\n" );
   if( !end ) return buf;
   len = (size_t) ( end - start );
   if( len >= sizeof(buf) ) len = sizeof(buf) - 1;
   memcpy( buf, start, len );
   buf[len] = '\0';
   return buf;
}

/* Whether the section of "dump" for "plane" holds a card line that
   begins with "card" ("Col1 =" for any value, "Col1 = 3" for one
   value).  A missing section is a failure in itself. */
static int has_card( const char *dump, const char *plane, const char *card ) {
   const char *section = plot_section( dump, plane );
   char needle[64];

   if( !*section ) {
      fail( "plot_section", plane );
      return 0;
   }
   snprintf( needle, sizeof(needle), "\n %s", card );
   return strstr( section, needle ) != NULL;
}

/* A plane suffix, in either spelling, reaches the Plot it names and no
   other.  The single element Border is used rather than a group such
   as Axes so that astTest has one answer. */
static void test_plane_suffixes( void ) {
   float gbox[6] = { 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f };
   double bbox[6] = { 0.5, 0.5, 0.5, 10.5, 10.5, 10.5 };
   AstPlot3D *p;
   char *dump;

   astBegin;
   p = astPlot3D( astFrame( 3, " " ), gbox, bbox, " " );
   expect_ok( "astPlot3D" );

   astSet( p, "Colour_XZ(Border)=3" );
   dump = astToString( p );
   expect_ok( "Colour_XZ(Border)=3" );
   expect_int( "Colour_XZ sets Col1 in PlotXZ",
               has_card( dump, "PlotXZ", "Col1 = 3" ), 1 );
   expect_int( "Colour_XZ leaves PlotYZ alone",
               has_card( dump, "PlotYZ", "Col1 =" ), 0 );
   expect_int( "Colour_XZ leaves PlotXY alone",
               has_card( dump, "PlotXY", "Col1 =" ), 0 );
   dump = astFree( dump );

   astClear( p, "Colour_ZX(Border)" );
   dump = astToString( p );
   expect_ok( "astClear Colour_ZX(Border)" );
   expect_int( "Colour_ZX clears Col1 in PlotXZ",
               has_card( dump, "PlotXZ", "Col1 =" ), 0 );
   expect_int( "Colour_ZX clears nothing in PlotYZ",
               has_card( dump, "PlotYZ", "Col1 =" ), 0 );
   expect_int( "Colour_ZX clears nothing in PlotXY",
               has_card( dump, "PlotXY", "Col1 =" ), 0 );
   dump = astFree( dump );

   astSet( p, "Width_YZ(Border)=2" );
   dump = astToString( p );
   expect_ok( "Width_YZ(Border)=2" );
   expect_int( "Width_YZ sets Width1 in PlotYZ",
               has_card( dump, "PlotYZ", "Width1 = 2" ), 1 );
   expect_int( "Width_YZ leaves PlotXZ alone",
               has_card( dump, "PlotXZ", "Width1 =" ), 0 );
   expect_int( "Width_YZ leaves PlotXY alone",
               has_card( dump, "PlotXY", "Width1 =" ), 0 );
   dump = astFree( dump );

   expect_near( "astGetD Width_YZ(Border)",
                astGetD( p, "Width_YZ(Border)" ), 2.0 );
   expect_near( "astGetD Width_XZ(Border) is the default",
                astGetD( p, "Width_XZ(Border)" ), 1.0 );
   expect_int( "astTest Width_ZY(Border)",
               astTest( p, "Width_ZY(Border)" ), 1 );
   expect_int( "astTest Width_XZ(Border)",
               astTest( p, "Width_XZ(Border)" ), 0 );
   expect_ok( "get and test" );
   astEnd;
}

/* A set Norm component survives a dump and is read back set with its
   value; an unset or cleared component stays unset. */
static void test_norm_round_trip( void ) {
   float gbox[6] = { 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f };
   double bbox[6] = { 0.5, 0.5, 0.5, 10.5, 10.5, 10.5 };
   AstPlot3D *p;
   AstPlot3D *copy;
   char *dump;

   astBegin;
   p = astPlot3D( astFrame( 3, " " ), gbox, bbox, " " );
   astSet( p, "Norm(2)=0.5" );
   dump = astToString( p );
   copy = astFromString( dump );
   expect_ok( "Norm(2)=0.5 round trip" );
   expect_int( "the copy equals the original", astEqual( p, copy ), 1 );
   expect_int( "Norm(2) is set in the copy", astTest( copy, "Norm(2)" ), 1 );
   expect_near( "Norm(2) in the copy", astGetD( copy, "Norm(2)" ), 0.5 );
   expect_int( "Norm(1) is unset in the copy", astTest( copy, "Norm(1)" ), 0 );
   dump = astFree( dump );

   astSet( p, "Norm(1)=1" );
   astClear( p, "Norm(1)" );
   dump = astToString( p );
   expect_ok( "Norm(1) set and cleared" );
   expect_int( "no Norm1 card after clearing",
               strstr( dump, "\n Norm1 =" ) != NULL, 0 );
   copy = astFromString( dump );
   expect_ok( "cleared Norm(1) round trip" );
   expect_int( "Norm(1) is unset in the new copy",
               astTest( copy, "Norm(1)" ), 0 );
   expect_int( "Norm(2) is still set in the new copy",
               astTest( copy, "Norm(2)" ), 1 );
   dump = astFree( dump );
   astEnd;
}

/* astEqual sees Norm: two Plot3Ds alike but for a set Norm component
   are unequal. */
static void test_equal_sees_norm( void ) {
   float gbox[6] = { 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f };
   double bbox[6] = { 0.5, 0.5, 0.5, 10.5, 10.5, 10.5 };
   AstPlot3D *p1;
   AstPlot3D *p2;

   astBegin;
   p1 = astPlot3D( astFrame( 3, " " ), gbox, bbox, " " );
   p2 = astPlot3D( astFrame( 3, " " ), gbox, bbox, " " );
   expect_int( "alike Plot3Ds are equal", astEqual( p1, p2 ), 1 );
   astSet( p2, "Norm(3)=0" );
   expect_int( "a set Norm(3) makes them unequal", astEqual( p1, p2 ), 0 );
   expect_ok( "astEqual" );
   astEnd;
}

/* A Plot3D takes a three-component up vector.  Norm is set so that the
   text is passed to the grf3d module, whose log output reads all three
   components. */
static void test_text_three_component_up( void ) {
   float gbox[6] = { 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f };
   double bbox[6] = { 0.5, 0.5, 0.5, 10.5, 10.5, 10.5 };
   double pos[3] = { 5.0, 5.0, 5.0 };
   float up[3] = { 0.0f, 0.5f, 1.0f };
   AstPlot3D *p;
   FILE *fp = tmpfile();

   if( !fp ) {
      fail( "tmpfile", "cannot create the grf3d log file" );
      return;
   }

   astGrf3DLogInit( fp );
   astBegin;
   p = astPlot3D( astFrame( 3, " " ), gbox, bbox, " " );
   astSet( p, "Norm(1)=0,Norm(2)=0,Norm(3)=1" );
   astText( p, "label", pos, up, "CC" );
   expect_ok( "astText with a three-component up vector" );
   astEnd;
   astGrf3DLogClose();
   fclose( fp );
   astGrf3DLogInit( NULL );
}

int main( void ) {
   astWatch( &status );

   astGrfLogInit( NULL );
   astGrf3DLogInit( NULL );

   test_plane_suffixes();
   test_norm_round_trip();
   test_equal_sees_norm();
   test_text_three_component_up();

   astGrfLogClose();
   astGrf3DLogClose();

   if( nfail == 0 ) {
      printf( "All Plot3D attribute tests passed\n" );
      return 0;
   }
   printf( "%d Plot3D attribute test(s) failed\n", nfail );
   return 1;
}
