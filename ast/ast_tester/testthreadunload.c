/*
 * Tests that a thread which has used AST can exit after the module that
 * brought AST into the process has been unloaded.
 *
 * AST releases a thread's data in a function that pthreads calls when the
 * thread exits, so AST must still be in memory at that point.  This program
 * is not linked with AST: it uses it through a module, the path to which is
 * given on the command line, so that unloading the module would also unload
 * AST if nothing prevented it.  A failure shows up as a crash.
 */

#include <dlfcn.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>

typedef int (*UseAst)( void );

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
static int ast_used = 0;
static int unloaded = 0;
static int worker_status = 0;
static UseAst use_ast;

/* Use AST, then wait for the module to be unloaded before exiting. */
static void *worker( void *arg ) {
   (void) arg;
   worker_status = use_ast();

   pthread_mutex_lock( &mutex );
   ast_used = 1;
   pthread_cond_signal( &cond );
   while( !unloaded ) {
      pthread_cond_wait( &cond, &mutex );
   }
   pthread_mutex_unlock( &mutex );
   return NULL;
}

int main( int argc, char **argv ) {
   pthread_t thread;
   void *module;
   void *symbol;
   int fails = 0;

   if( argc != 2 ) {
      printf( "Usage: testthreadunload <module>\n" );
      return 1;
   }

/* RTLD_GLOBAL lets AST find the error and graphics functions that are linked
   into the module. */
   module = dlopen( argv[ 1 ], RTLD_NOW | RTLD_GLOBAL );
   symbol = module ? dlsym( module, "use_ast" ) : NULL;
   if( !symbol ) {
      printf( "FAIL: could not load module: %s\n", dlerror() );
      return 1;
   }
   memcpy( &use_ast, &symbol, sizeof( use_ast ) );

   if( pthread_create( &thread, NULL, worker, NULL ) ) {
      printf( "FAIL: could not create thread\n" );
      return 1;
   }

   pthread_mutex_lock( &mutex );
   while( !ast_used ) {
      pthread_cond_wait( &cond, &mutex );
   }
   if( dlclose( module ) ) {
      printf( "FAIL: could not unload module: %s\n", dlerror() );
      fails++;
   }
   unloaded = 1;
   pthread_cond_signal( &cond );
   pthread_mutex_unlock( &mutex );

   if( pthread_join( thread, NULL ) ) {
      printf( "FAIL: could not join thread\n" );
      fails++;
   }
   if( worker_status ) {
      printf( "FAIL: AST status %d in worker\n", worker_status );
      fails++;
   }

   if( !fails ) {
      printf( " All thread unload tests passed\n" );
   }
   return fails ? 1 : 0;
}
