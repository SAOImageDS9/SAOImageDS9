/*
 * The module loaded and unloaded by testthreadunload.c.  It is linked with
 * AST, which testthreadunload itself is not.
 */

#include "ast.h"

int use_ast( void );

/* Make the calling thread use AST.  Returns the AST status. */
int use_ast( void ) {
   int status = 0;
   int *old_status = astWatch( &status );
   AstFrame *frame = astFrame( 1, " " );
   frame = astAnnul( frame );
   astWatch( old_status );
   return status;
}
