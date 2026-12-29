/*
*  Name:
*     testgrfplplot

*  Purpose:
*     Check the graphics attributes of the PLplot version of the grf module.

*  Description:
*     When the Plot class changes a graphics attribute it asks astGAttr for the
*     old value, and puts it back when it has finished drawing. PLplot cannot
*     report most of these values, so src/grf_plplot.c has to remember them.
*     This program checks that:
*
*       - astGAttr returns the value of each attribute, whether or not it is
*         given a new one.
*       - The attributes are the same after a Plot has drawn something using
*         values of its own.
*       - Text that contains escape sequences can be drawn after text that has
*         a Size of its own.
*
*     Nothing is displayed, since the output goes to the PLplot "null" device.

*  Notes:
*     - This is a native C test with no Fortran original.
*     - It calls the grf module directly, as well as the public C API.
*/

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <plplot.h>
#include "ast.h"
#include "grf.h"
#include "plplotutil.h"

/* The attributes, with two values for each. They are different from each other,
   and from the initial value of the attribute, which is 1. */
static const struct {
   int attr;
   const char *name;
   double first;
   double second;
} ATTR[] = {
   { GRF__STYLE, "Style", 3.0, 2.0 },
   { GRF__WIDTH, "Width", 4.0, 2.0 },
   { GRF__SIZE, "Size", 1.5, 0.75 },
   { GRF__FONT, "Font", 3.0, 2.0 },
   { GRF__COLOUR, "Colour", 4.0, 2.0 }
};
#define NATTR (int)( sizeof( ATTR )/sizeof( ATTR[ 0 ] ) )

static int failures = 0;

static void fail( const char *test, const char *fmt, ... )
   __attribute__((format(printf, 2, 3)));

/* Report a failed test. */
static void fail( const char *test, const char *fmt, ... ) {
   va_list args;
   fprintf( stderr, "%s: ", test );
   va_start( args, fmt );
   vfprintf( stderr, fmt, args );
   va_end( args );
   fputc( '\n', stderr );
   failures++;
}

/* Check that an attribute has the expected value. */
static void check( const char *test, int i, double value, double expected ) {
   if( value == AST__BAD ) {
      fail( test, "no value was returned for %s", ATTR[ i ].name );
   } else if( fabs( value - expected ) > 1.0E-9 ) {
      fail( test, "%s is %g but should be %g", ATTR[ i ].name, value,
            expected );
   }
}

/* Return the value of an attribute without changing it. */
static double get( int i ) {
   double value = AST__BAD;
   astGAttr( ATTR[ i ].attr, AST__BAD, &value, GRF__LINE );
   return value;
}

/* Test the values that astGAttr returns. */
static void testvalues( void ) {
   for( int i = 0; i < NATTR; i++ ) {
      double old = AST__BAD;
      check( "initial value", i, get( i ), 1.0 );
      astGAttr( ATTR[ i ].attr, ATTR[ i ].first, NULL, GRF__LINE );
      check( "first value", i, get( i ), ATTR[ i ].first );
      astGAttr( ATTR[ i ].attr, ATTR[ i ].second, &old, GRF__LINE );
      check( "value replaced", i, old, ATTR[ i ].first );
      check( "second value", i, get( i ), ATTR[ i ].second );
      astGAttr( ATTR[ i ].attr, 1.0, NULL, GRF__LINE );
   }
}

/* Draw something, which is chosen by "item", and return a description of it.
   NULL is returned if there is nothing left to draw. */
static const char *draw( AstPlot *plot, int item ) {
   static const double pos[] = { 5.0, 5.0 };
   static const float up[] = { 0.0f, 1.0f };
   static const double start[] = { 2.0, 3.0 };
   static const double end[] = { 8.0, 6.0 };

   switch( item ) {
   case 0:
      astText( plot, "Text", pos, up, "CC" );
      return "text";
   case 1:
      astText( plot, "10%^50+%s70+2%^+%s+", pos, up, "CC" );
      return "text with escape sequences";
   case 2:
      astMark( plot, 1, 2, 1, pos, 3 );
      return "a marker";
   case 3:
      astCurve( plot, start, end );
      return "a curve";
   case 4:
      astBorder( plot );
      return "the border";
   case 5:
      astGrid( plot );
      return "a grid";
   default:
      return NULL;
   }
}

/* Test that the attributes are restored after each thing has been drawn, if all
   of the things in the Plot have the given settings. */
static void testrestored( AstFrame *frame, const char *settings ) {
   static const float gbox[] = { 0.2f, 0.2f, 0.8f, 0.8f };
   static const double bbox[] = { 0.0, 0.0, 10.0, 10.0 };
   const char *drawn = "";

   for( int item = 0; drawn && astOK; item++ ) {
      astBegin;
      AstPlot *plot = astPlot( frame, gbox, bbox, "Grid=1" );
      astSet( plot, "%s", settings );
      for( int i = 0; i < NATTR; i++ ) {
         astGAttr( ATTR[ i ].attr, ATTR[ i ].first, NULL, GRF__LINE );
      }
      drawn = draw( plot, item );
      if( !astOK ) {
         fail( settings, "%s could not be drawn", drawn );
      } else if( drawn ) {
         char test[ 200 ];
         snprintf( test, sizeof( test ), "after drawing %s with \"%s\"", drawn,
                   settings );
         for( int i = 0; i < NATTR; i++ ) {
            check( test, i, get( i ), ATTR[ i ].first );
         }
      }
      astEnd;
   }
}

/* Test that text with escape sequences can be drawn after other text that has
   its own Size. */
static void testescapes( AstFrame *frame ) {
   static const float gbox[] = { 0.2f, 0.2f, 0.8f, 0.8f };
   static const double bbox[] = { 0.0, 0.0, 10.0, 10.0 };
   astBegin;
   AstPlot *plot = astPlot( frame, gbox, bbox, " " );
   astSet( plot, "Size=2" );
   draw( plot, 0 );
   astClear( plot, "Size" );
   draw( plot, 1 );
   if( !astOK ) {
      fail( "escapes", "text with escape sequences could not be drawn" );
   }
   astEnd;
}

int main( void ) {
   int status = 0;
   astWatch( &status );
   astBegin;

   astPlSetupDevice( NULL );
   c_plinit();
   c_pladv( 0 );
   c_plvpor( 0.0, 1.0, 0.0, 1.0 );
   c_plwind( 0.0, 1.0, 0.0, 1.0 );

   AstFrame *frame = astFrame( 2, " " );
   testescapes( frame );
   if( !astOK ) astClearStatus;
   for( int i = 0; i < NATTR; i++ ) {
      astGAttr( ATTR[ i ].attr, 1.0, NULL, GRF__LINE );
   }
   testvalues();
   testrestored( frame, "Colour=2,Width=2,Size=0.8,Font=2,Style=2" );
   testrestored( frame, "Colour(Border)=2" );
   testrestored( frame, "Size(Strings)=2" );

   c_plend();
   astEnd;

   if( !astOK ) fail( "testgrfplplot", "an AST error was reported" );
   if( failures ) {
      printf( " %d PLplot attribute tests failed\n", failures );
      return 1;
   }
   printf( " All PLplot attribute tests passed\n" );
   return 0;
}
