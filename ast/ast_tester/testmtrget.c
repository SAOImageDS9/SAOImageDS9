/* Test the protected function astMtrGet, which returns the matrix of a
   MatrixMap for either direction. A MatrixMap whose matrix is singular has
   no inverse matrix, and astMtrGet must return NULL, without error, for
   it. */
#define astCLASS testmtrget
#include "error.h"
#include "ast_err.h"
#include "object.h"
#include "mapping.h"
#include "matrixmap.h"
#include "memory.h"
#include <stdio.h>

void astBegin_( void );
void astEnd_( int * );

static int failures = 0;

static void check( int ok, const char *message ) {
   if( !ok ) {
      fprintf( stderr, "%s\n", message );
      failures++;
   }
}

int main( void ) {
   int status_value = 0;
   int *status = &status_value;
   double singular[ 4 ] = { 1.0, 2.0, 2.0, 4.0 };
   double regular[ 4 ] = { 2.0, 0.0, 1.0, 4.0 };
   double *matrix;
   int form;
   AstMatrixMap *mm;

   astWatch( status );
   astBegin_();

/* A regular matrix has a matrix in both directions. */
   mm = astMatrixMap( 2, 2, 0, regular, "", status );
   matrix = astMtrGet( mm, 1, 1, &form );
   check( matrix && matrix[ 0 ] == 2.0 && matrix[ 2 ] == 1.0,
          "The forward matrix of a regular MatrixMap is wrong" );
   matrix = astFree( matrix );
   matrix = astMtrGet( mm, 0, 1, &form );
   check( matrix && matrix[ 0 ] == 0.5 && matrix[ 3 ] == 0.25,
          "The inverse matrix of a regular MatrixMap is wrong" );
   matrix = astFree( matrix );
   mm = astAnnul( mm );

/* A singular matrix has no inverse matrix, whether the inverse is asked
   for directly or as the forward matrix of the inverted MatrixMap. */
   mm = astMatrixMap( 2, 2, 0, singular, "", status );
   matrix = astMtrGet( mm, 1, 1, &form );
   check( matrix && matrix[ 1 ] == 2.0 && matrix[ 3 ] == 4.0,
          "The forward matrix of a singular MatrixMap is wrong" );
   matrix = astFree( matrix );
   matrix = astMtrGet( mm, 0, 1, &form );
   check( !matrix, "A singular MatrixMap returned an inverse matrix" );
   matrix = astFree( matrix );
   astInvert( mm );
   matrix = astMtrGet( mm, 1, 1, &form );
   check( !matrix, "An inverted singular MatrixMap returned a forward "
          "matrix" );
   matrix = astFree( matrix );
   mm = astAnnul( mm );

   check( astOK, "Unexpected AST error" );
   astEnd_( status );
   astFlushMemory( 1 );
   if( !failures ) puts( "All astMtrGet tests passed" );
   return failures ? 1 : 0;
}
