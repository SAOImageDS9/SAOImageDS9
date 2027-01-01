/*
 * Tests for YamlChan
 *
 * Mostly a no-op if no YAML backend was configured at build-time, but still
 * compiled to keep open the possibility of adding tests of minimal expected
 * (non-)functionality when trying to use YamlChan in that case.
 */
#include "ast.h"
#include "mers.h"
#include "sae_par.h"
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef YAML_BACKEND

/* Error sink: accumulates messages for test_parser_error. */
#define ERR_BUF_SIZE 4096
static char err_buf[ERR_BUF_SIZE];
static void capture_err( int status_value, const char *msg ){
   (void) status_value;
   if( strlen(err_buf) + strlen(msg) + 1 < ERR_BUF_SIZE ) {
      strcat( err_buf, msg );
      strcat( err_buf, "\n" );
   }
}

/* Return the directory holding the read-only test fixture files.

   The fixture data file lives in the source directory, which the test
   harness points at via the 'srcdir' environment variable (falling back to
   the current directory for a plain in-source run). */
static const char *fixture_dir( void ){
   const char *dir = getenv( "srcdir" );
   return ( dir && *dir ) ? dir : ".";
}

static void stopit( int i, int *status );
static void check_imaging_wcs( AstObject *obj, const char *text, int *status );
static void check_tansip_wcs( AstObject *obj, const char *text, int *status );
static void check_equal_transforms( AstObject *obj, AstObject *obj2, const char *text, int *status );
static void check_sphmap_mappings( AstMapping *map, AstMapping *map2, const char *text, int *status );
static void check_divide_outputs( AstMapping *map, AstMapping *map2, const char *text, int *status );
static void check_fitswcs_imaging( AstObject *obj, const char *text, int *status );

static void test_yamlencoding_attribute( int *status );
static void test_asdf_header( int *status );
static void test_imaging_wcs_roundtrip( int *status );
static void test_tansip_wcs_roundtrip( int *status );
static void test_lsst_wcs_roundtrip( int *status );
static void test_native_encoding_roundtrip( int *status );
static void test_sphmap_roundtrip( int *status );
static void test_divide_roundtrip( int *status );
static void test_rotate_sequence_3d_roundtrip( int *status );
static void test_affine_roundtrip( int *status );
static void test_chebymap_roundtrips( int *status );
static void test_ndarray_without_data( int *status );
static void test_constant_polynomial( int *status );
static void test_time_equinox( int *status );
static void test_quantity( int *status );
static void test_transforms_1d( int *status );
static void test_transforms_2d( int *status );
static void test_earthlocation( int *status );
static void test_yamlchan_dump( int *status );
static void test_fitswcs_imaging_roundtrip( int *status );
static void test_fitswcs_imaging_handbuilt( int *status );

static void test_parser_error( int *status );
static void test_corrupt_asdf( int *status );
static void test_write_unsupported_frame( int *status );
static void test_zenithal_perspective_fixture( int *status );
static void test_zenithal_perspective_roundtrip( int *status );
static void test_write_identity_step( int *status );
static void test_write_unwritable_sky_step( int *status );
static void test_write_unwritable_step( int *status );
static void test_write_permmap_inverted( int *status );
static void test_write_permmap_bad_output( int *status );
static void test_write_long_document( int *status );
static void test_number_text( int *status );
static void test_write_zoommap_inverted( int *status );
static void test_hex_number( int *status );
static void test_quoted_special( int *status );
static void test_write_zoommap_angle_name( int *status );
static void test_copy_yamlchan( int *status );
static void test_write_remap_axes_one_output( int *status );
static void test_write_permmap_constants( int *status );
static void test_write_divide_unwritable_operand( int *status );
static void test_write_divide_unwritable_inverse( int *status );
static void test_write_divide_hidden_inversion( int *status );
static void test_write_divide_inverted( int *status );
static void test_write_matrixmap_singular_inverted( int *status );
static void test_write_frame_many_axes( int *status );
static void test_write_cmpmap_pattern_error( int *status );
static int file_count( const char *path, const char *needle );
static int file_has_axes( const char *path, int nax, int copies );
static void check_written_fs( AstFrameSet *fs, const char *file,
                              const char *label, int code, int *status );
static void test_write_merged_scaling( int *status );
static void test_write_compose_one_left( int *status );
static void test_write_frameset_paths( int *status );
static void test_write_divide_permuted( int *status );
static void test_write_skyframe_no_asdf( int *status );
static void test_write_polymap_empty_output( int *status );
static void test_write_matrixmap_bad_element( int *status );
static void test_write_skyframe_permuted( int *status );
static void test_write_healpix( int *status );
static void test_write_ecliptic( int *status );
static void test_write_parallel_affine( int *status );
static void test_write_affine_after_inverted_write( int *status );
static void test_write_component_affine( int *status );
static void test_write_conversion_inverse( int *status );
static void test_write_frame_default_axes( int *status );
static void test_write_one_element_sequences( int *status );
static void test_write_one_frame( int *status );
static void test_permmap_cycle_roundtrip( int *status );
static void test_write_wcsmap_axes( int *status );
static void test_read_class_names( int *status );
static void test_write_ident_cmpmap( int *status );
static void test_write_repeated_mapping( int *status );
static void test_write_keeps_invert( int *status );
static AstObject *native_roundtrip( AstObject *obj, const char *file );
static void test_native_item_after_isa( int *status );
static void test_native_quoted_text( int *status );
static void test_native_double_digits( int *status );
static void test_load_long_item_name( int *status );
static void test_native_untagged_object( int *status );
static void test_native_large_integer( int *status );
static void test_native_isa_end_object( int *status );
static void test_source_text_key( int *status );
static void test_write_whole_cmpmap_name( int *status );
static void test_read_constant_dimensions( int *status );
static void test_jyear_equinox( int *status );
static void test_ortho_polynomial_basis( int *status );
static void test_ndarray_1_2( int *status );
#endif


/* Return the contents of the named file in memory obtained with
   astMalloc, or NULL if it cannot be read, with each flow sequence joined
   onto one line.

   Where a flow sequence is broken over lines is up to the YAML library:
   libyaml breaks one only where a line would be too long, and libfyaml
   puts each item, the tag of an item, and the closing bracket, on a line
   of its own. The checks of what a document holds compare its text, so
   they are made on this form, which is the same for both: between a pair
   of square brackets, a line break and the indentation that follows it
   become one space, or nothing next to a bracket. The documents checked
   hold no square bracket that is not part of a flow sequence. */
static char *flow_text( const char *path ){
   FILE *fd;
   char *buf = NULL;
   char *in;
   char *next;
   char *out;
   int depth;
   long size;
   size_t nread;

   fd = fopen( path, "rb" );
   if( !fd ) return NULL;
   fseek( fd, 0, SEEK_END );
   size = ftell( fd );
   rewind( fd );
   if( size >= 0 ) buf = astMalloc( (size_t) size + 1 );
   if( buf ) {
      nread = fread( buf, 1, (size_t) size, fd );
      buf[ nread ] = 0;

      depth = 0;
      in = buf;
      out = buf;
      while( *in ) {
         if( *in == '[' ) {
            depth++;
         } else if( *in == ']' && depth > 0 ) {
            depth--;
         } else if( *in == '\n' && depth > 0 ) {
            next = in + 1;
            while( *next == ' ' ) next++;
            if( out[ -1 ] != '[' && *next != ']' ) *out++ = ' ';
            in = next;
            continue;
         }
         *out++ = *in++;
      }
      *out = 0;
   }
   fclose( fd );
   return buf;
}

/* Return non-zero if the named file exists and contains the supplied
   string, once its flow sequences are each on one line. */
static int file_contains( const char *path, const char *needle ){
   char *buf;
   int result = 0;

   buf = flow_text( path );
   if( buf ) {
      result = ( strstr( buf, needle ) != NULL );
      buf = astFree( buf );
   }
   return result;
}

/* Return the signed difference (a - b) of two angles in radians, reduced to
   the range (-pi,pi]. Used to compare longitudes that may differ by a
   multiple of 2*pi (e.g. AST's SphMap returns longitudes in (-pi,pi] while
   the reference values are normalised to [0,2*pi)). */
static double angDiff( double a, double b ){
   double twopi = 2.0*M_PI;
   double d = a - b;
   while( d > twopi/2.0 ) d -= twopi;
   while( d <= -twopi/2.0 ) d += twopi;
   return d;
}

int main(void){

   int status_value;
   int *status = &status_value;

   status_value = SAI__OK;

   astBegin;

#ifdef YAML_BACKEND
   test_yamlencoding_attribute( status );
   test_asdf_header( status );
   test_imaging_wcs_roundtrip( status );
   test_tansip_wcs_roundtrip( status );
   test_lsst_wcs_roundtrip( status );
   test_native_encoding_roundtrip( status );
   test_sphmap_roundtrip( status );
   test_divide_roundtrip( status );
   test_rotate_sequence_3d_roundtrip( status );
   test_affine_roundtrip( status );
   test_chebymap_roundtrips( status );
   test_ndarray_without_data( status );
   test_constant_polynomial( status );
   test_time_equinox( status );
   test_quantity( status );
   test_transforms_1d( status );
   test_transforms_2d( status );
   test_earthlocation( status );
   test_yamlchan_dump( status );
   test_fitswcs_imaging_roundtrip( status );
   test_fitswcs_imaging_handbuilt( status );
   test_parser_error( status );
   test_corrupt_asdf( status );
   test_write_unsupported_frame( status );
   test_zenithal_perspective_fixture( status );
   test_zenithal_perspective_roundtrip( status );
   test_write_identity_step( status );
   test_write_unwritable_sky_step( status );
   test_write_unwritable_step( status );
   test_write_permmap_inverted( status );
   test_write_permmap_bad_output( status );
   test_write_long_document( status );
   test_number_text( status );
   test_write_zoommap_inverted( status );
   test_hex_number( status );
   test_quoted_special( status );
   test_write_zoommap_angle_name( status );
   test_copy_yamlchan( status );
   test_write_remap_axes_one_output( status );
   test_write_permmap_constants( status );
   test_write_divide_unwritable_operand( status );
   test_write_divide_unwritable_inverse( status );
   test_write_divide_hidden_inversion( status );
   test_write_divide_inverted( status );
   test_write_matrixmap_singular_inverted( status );
   test_write_frame_many_axes( status );
   test_write_cmpmap_pattern_error( status );
   test_write_merged_scaling( status );
   test_write_compose_one_left( status );
   test_write_frameset_paths( status );
   test_write_divide_permuted( status );
   test_write_skyframe_no_asdf( status );
   test_write_polymap_empty_output( status );
   test_write_matrixmap_bad_element( status );
   test_write_skyframe_permuted( status );
   test_write_healpix( status );
   test_write_ecliptic( status );
   test_write_parallel_affine( status );
   test_write_affine_after_inverted_write( status );
   test_write_component_affine( status );
   test_write_conversion_inverse( status );
   test_write_frame_default_axes( status );
   test_write_one_element_sequences( status );
   test_write_one_frame( status );
   test_permmap_cycle_roundtrip( status );
   test_write_wcsmap_axes( status );
   test_read_class_names( status );
   test_write_ident_cmpmap( status );
   test_write_repeated_mapping( status );
   test_write_keeps_invert( status );
   test_native_item_after_isa( status );
   test_native_quoted_text( status );
   test_native_double_digits( status );
   test_load_long_item_name( status );
   test_native_untagged_object( status );
   test_native_large_integer( status );
   test_native_isa_end_object( status );
   test_source_text_key( status );
   test_write_whole_cmpmap_name( status );
   test_read_constant_dimensions( status );
   test_jyear_equinox( status );
   test_ortho_polynomial_basis( status );
   test_ndarray_1_2( status );
#endif

   astEnd;

#ifdef YAML_BACKEND
   if( *status == SAI__OK ) {
      printf( " All YamlChan tests passed (" YAML_BACKEND ")\n" );
   } else {
      printf( "YamlChan tests failed\n" );
   }
   return *status == SAI__OK ? 0 : 1;
#else
   printf( " YamlChan tests skipped (no YAML backend compiled)\n" );
#endif

   return status_value;
}



#ifdef YAML_BACKEND

void stopit( int i, int *status ){
   if( *status == SAI__OK ) {
      printf("Error %d\n", i );
      *status = SAI__ERROR;
   }
}


static int chrMatch( const char *a, const char *b ){
   int result = 0;
   if( a && b ) result = !strcmp( a, b );
   return result;
}


/* Test getting, setting, and clearing the YamlEncoding attribute. */
void test_yamlencoding_attribute( int *status ){
   AstYamlChan *ch;

   if( *status != SAI__OK ) return;

   ch = astYamlChan( NULL, NULL, " " );

   if( !chrMatch( astGetC( ch, "YAMLENCODING" ), "ASDF" ) ) stopit( -1, status );

   if( astTest( ch, "YAMLENCODING" ) ) stopit( -2, status );

   astSetC( ch, "YamlEncoding", "ASDF" );

   if( !astTest( ch, "YAMLENCODING" ) ) stopit( -3, status );

   if( !chrMatch( astGetC( ch, "YAMLENCODING" ), "ASDF" ) ) stopit( -4, status );

   astClear( ch, "YamlEncoding" );

   if( astTest( ch, "YAMLENCODING" ) ) stopit( -5, status );

   if( !chrMatch(astGetC( ch, "YAMLENCODING" ),"ASDF") ) stopit( -6, status );

   astAnnul( ch );
}



/* Test that the ASDF output file begins with the required directives in the
   correct order, and that the root tag uses the declared "!" handle shorthand
   rather than the full verbatim form.  Both %YAML 1.1 and %TAG directives are
   required by the ASDF standard and must appear before the "---" marker. */
void test_asdf_header( int *status ){
   AstObject *obj;
   AstYamlChan *ch;
   FILE *f;
   char buf[256];
   int i;

/* libfyaml's streaming emitter unfortunately always puts the document-start
   marker and the root tag on separate lines; libyaml puts them on one line.
   As far as YAML is concerned this is only a cosmetic difference though. */
#if defined(YAML)
   static const char *expected[] = {
      "#ASDF 1.0.0\n",
      "#ASDF_STANDARD 1.5.0\n",
      "%YAML 1.1\n",
      "%TAG ! tag:stsci.edu:asdf/\n",
      "--- !core/asdf-1.1.0\n",
   };
#elif defined(FYAML)
   static const char *expected[] = {
      "#ASDF 1.0.0\n",
      "#ASDF_STANDARD 1.5.0\n",
      "%YAML 1.1\n",
      "%TAG ! tag:stsci.edu:asdf/\n",
      "---\n",
      "!core/asdf-1.1.0\n",
   };
#endif

   if( *status != SAI__OK )
      return; /* LCOV_EXCL_LINE */

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/imaging_wcs.asdf,SinkFile=asdf_header_test.asdf",
           fixture_dir() );
   obj = astRead( ch );

   if( !obj ) {
      stopit( 70, status ); /* LCOV_EXCL_LINE */
      astAnnul( ch ); /* LCOV_EXCL_LINE */
      return; /* LCOV_EXCL_LINE */
   }

   if( astWrite( ch, obj ) != 1 )
      stopit( 71, status ); /* LCOV_EXCL_LINE */

   astAnnul( obj );
   astAnnul( ch );

   if( *status != SAI__OK ) {
      remove( "asdf_header_test.asdf" ); /* LCOV_EXCL_LINE */
      return; /* LCOV_EXCL_LINE */
   }

   f = fopen( "asdf_header_test.asdf", "r" );
   if( !f ) {
      stopit( 72, status ); /* LCOV_EXCL_LINE */
      return; /* LCOV_EXCL_LINE */
   }

   for( i = 0; i < (int)(sizeof(expected)/sizeof(expected[0])); i++ ) {
      if( !fgets( buf, sizeof(buf), f ) ) {
         stopit( 73, status ); /* LCOV_EXCL_LINE */
         break; /* LCOV_EXCL_LINE */
      }
      if( strcmp( buf, expected[i] ) != 0 ) {
         printf( "  ASDF header line %d mismatch:\n"  /* LCOV_EXCL_LINE */
                 "    expected: %s" /* LCOV_EXCL_LINE */
                 "    got:      %s", i + 1, expected[i], buf ); /* LCOV_EXCL_LINE */
         stopit( 74, status ); /* LCOV_EXCL_LINE */
         break; /* LCOV_EXCL_LINE */
      }
   }

   fclose( f );
   remove( "asdf_header_test.asdf" );
}



/* Test round-trip of imaging_wcs.asdf: write to yamltest.asdf, read back,
   verify numerical transform results are unchanged. */
void test_imaging_wcs_roundtrip( int *status ){
   AstYamlChan *ch;
   AstObject *obj;
   AstObject *obj2;

   if( *status != SAI__OK ) return;

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/imaging_wcs.asdf,SinkFile=yamltest.asdf",
           fixture_dir() );

   obj = astRead( ch );
   check_imaging_wcs( obj, "Read tests failed for fixtures/programs/testyamlchan/imaging_wcs.asdf", status );

   if( astWrite( ch, obj ) != 1 ) stopit( 13, status );

   astClear( ch, "SourceFile,SinkFile" );
   astSet( ch, "SourceFile=yamltest.asdf" );
   astClear( ch, "YamlEncoding" );

   obj2 = astRead( ch );
   if( !chrMatch( astGetC( ch, "YAMLENCODING" ), "ASDF" ) ) stopit( 131, status );
   check_imaging_wcs( obj2, "Read tests failed for yamltest.asdf", status );

   astAnnul( obj );
   astAnnul( obj2 );
   astAnnul( ch );
}



/* Test round-trip of tanSipWcs: read from tanSipWcs.txt (native AST channel),
   write to tanSipWcs.asdf, read back from ASDF, verify transform values. */
void test_tansip_wcs_roundtrip( int *status ){
   AstYamlChan *ch;
   AstChannel *ch2;
   AstObject *obj;
   AstObject *obj2;

   if( *status != SAI__OK ) return;

   ch  = astYamlChan( NULL, NULL, " " );
   ch2 = astChannel( NULL, NULL, " " );

   astSet( ch2, "SourceFile=%s/fixtures/programs/testyamlchan/tanSipWcs.txt", fixture_dir() );
   obj = astRead( ch2 );
   check_tansip_wcs( obj, "Read tests failed for fixtures/programs/testyamlchan/tanSipWcs.txt", status );

   astSet( ch, "SinkFile=tanSipWcs.asdf" );
   if( astWrite( ch, obj ) != 1 ) stopit( 14, status );

   astClear( ch, "SourceFile,SinkFile" );
   astSet( ch, "SourceFile=tanSipWcs.asdf" );
   obj2 = astRead( ch );
   check_tansip_wcs( obj2, "Read tests failed for tanSipWcs.asdf", status );

   astAnnul( obj );
   astAnnul( obj2 );
   astAnnul( ch );
   astAnnul( ch2 );
}



/* Test round-trip of lsst_wcs: read from lsst_wcs.txt, write to
   lsst_wcs.asdf, read back, verify transforms agree numerically. */
void test_lsst_wcs_roundtrip( int *status ){
   AstYamlChan *ch;
   AstChannel *ch2;
   AstObject *obj;
   AstObject *obj2;

   if( *status != SAI__OK ) return;

   ch  = astYamlChan( NULL, NULL, " " );
   ch2 = astChannel( NULL, NULL, " " );

   astSet( ch2, "SourceFile=%s/fixtures/programs/testyamlchan/lsst_wcs.txt", fixture_dir() );
   obj = astRead( ch2 );

   astSet( ch, "SinkFile=lsst_wcs.asdf" );
   if( astWrite( ch, obj ) != 1 ) stopit( 15, status );

   astClear( ch, "SinkFile" );
   astSet( ch, "SourceFile=lsst_wcs.asdf" );
   obj2 = astRead( ch );
   if( !obj2 ) stopit( 16, status );

   check_equal_transforms( obj, obj2, "Tests failed for fixtures/programs/testyamlchan/lsst_wcs.txt", status );

   astAnnul( obj );
   astAnnul( obj2 );
   astAnnul( ch );
   astAnnul( ch2 );
}



/* Test NATIVE encoding round-trip: write and read back using YamlEncoding=NATIVE,
   verify the recovered object is equal to the original. */
void test_native_encoding_roundtrip( int *status ){
   AstYamlChan *ch;
   AstChannel *ch2;
   AstObject *obj;
   AstObject *obj2;

   if( *status != SAI__OK ) return;

   ch2 = astChannel( NULL, NULL, " " );
   astSet( ch2, "SourceFile=%s/fixtures/programs/testyamlchan/lsst_wcs.txt", fixture_dir() );
   obj = astRead( ch2 );
   astAnnul( ch2 );

   ch = astYamlChan( NULL, NULL, "YamlEncoding=NATIVE " );

   if( !chrMatch( astGetC( ch, "YAMLENCODING" ), "NATIVE" ) ) stopit( 17, status );

   if( !astTest( ch, "YAMLENCODING" ) ) stopit( 18, status );

   astSet( ch, "SinkFile=nativetest.yaml" );
   if( astWrite( ch, obj ) != 1 ) stopit( 19, status );

   astClear( ch, "YamlEncoding" );
   astClear( ch, "SinkFile" );
   astSet( ch, "SourceFile=nativetest.yaml" );
   obj2 = astRead( ch );
   if( !obj2 ) stopit( 20, status );

   if( !astEqual( obj2, obj ) ) stopit( 21, status );

   if( !chrMatch( astGetC( ch, "YAMLENCODING" ), "NATIVE") ) stopit( 22, status );

   astAnnul( obj );
   astAnnul( obj2 );
   astAnnul( ch );
}



/* Test SphMap round-trip: write a FrameSet containing an AST SphMap to
   ASDF, read it back, and verify the recovered mapping gives the same
   numerical results as the original (i.e. keeps the correct units in
   radians). */
void test_sphmap_roundtrip( int *status ){
   AstYamlChan *ch;
   AstFrame *frm3d;
   AstFrame *frm2d;
   AstFrameSet *sphfs;
   AstObject *sphfs2;
   AstObject *sphfs3;
   AstMapping *sphmap;
   AstMapping *sphmap2;
   AstMapping *sphmap3;

   if( *status != SAI__OK ) return;

   frm3d = astFrame( 3, "Domain=CART3D" );
   frm2d = astFrame( 2, "Domain=SPH" );
   sphmap = (AstMapping *) astSphMap( " " );
   sphfs = astFrameSet( frm3d, " " );
   astAddFrame( sphfs, AST__BASE, sphmap, frm2d );
   astAnnul( sphmap );
   astAnnul( frm3d );
   astAnnul( frm2d );

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SinkFile=sphmap_roundtrip.asdf" );
   if( astWrite( ch, sphfs ) != 1 ) stopit( 30, status );

   astClear( ch, "SinkFile" );
   astSet( ch, "SourceFile=sphmap_roundtrip.asdf" );
   sphfs2 = astRead( ch );
   if( !sphfs2 ) stopit( 31, status );

   sphmap  = astGetMapping( sphfs,  AST__BASE, AST__CURRENT );
   sphmap2 = astGetMapping( (AstFrameSet *) sphfs2, AST__BASE, AST__CURRENT );

   check_sphmap_mappings( sphmap, sphmap2, "SphMap round-trip test failed", status );

/* Write the object recovered from ASDF back out and read it again. This
   exercises the path where a spherical_cartesian read from ASDF (a SphMap
   flanked by unit ZoomMaps) is re-serialised. */
   astClear( ch, "SourceFile" );
   astSet( ch, "SinkFile=sphmap_roundtrip2.asdf" );
   if( astWrite( ch, sphfs2 ) != 1 ) stopit( 33, status );

   astClear( ch, "SinkFile" );
   astSet( ch, "SourceFile=sphmap_roundtrip2.asdf" );
   sphfs3 = astRead( ch );
   if( !sphfs3 ) stopit( 34, status );

   sphmap3 = astGetMapping( (AstFrameSet *) sphfs3, AST__BASE, AST__CURRENT );
   check_sphmap_mappings( sphmap, sphmap3, "SphMap re-serialisation test failed",
                          status );

   astAnnul( sphmap );
   astAnnul( sphmap2 );
   astAnnul( sphmap3 );
   astAnnul( sphfs );
   astAnnul( sphfs2 );
   astAnnul( sphfs3 );
   astAnnul( ch );
}



void check_imaging_wcs( AstObject *obj, const char *text, int *status ){
   double xout[ 6 ];
   double yout[ 6 ];
   double xin[ 6 ] = {-0.25, -2.0, -1.0,  0.1, 1.5, 1.0 };
   double yin[ 6 ] = { 0.0, 0.0, -2.5, -0.2, 2.5, 2.5};

   if( *status != SAI__OK ) return;

   astTran2( obj, 6, xin, yin, 1, xout, yout );

   if( fabs( xout[ 0 ] - 0.0964300052 ) > 1.0E-10 ) {
      stopit( 1, status );
   } else if( fabs( xout[ 1 ] - 0.0964301088 ) > 1.0E-10 ) {
      stopit( 2, status );
   } else if( fabs( xout[ 2 ] - 0.0964301532 ) > 1.0E-10 ) {
      stopit( 3, status );
   } else if( fabs( xout[ 3 ] - 0.0964299927 ) > 1.0E-10 ) {
      stopit( 4, status );
   } else if( fabs( xout[ 4 ] - 0.0964297983 ) > 1.0E-10 ) {
      stopit( 5, status );
   } else if( fabs( xout[ 5 ] - 0.0964298276 ) > 1.0E-10 ) {
      stopit( 6, status );
   } else if( fabs( yout[ 0 ] + 1.2575438634 ) > 1.0E-10 ) {
      stopit( 7, status );
   } else if( fabs( yout[ 1 ] + 1.25754399404 ) > 1.0E-10 ) {
      stopit( 8, status );
   } else if( fabs( yout[ 2 ] + 1.25754387354 ) > 1.0E-10 ) {
      stopit( 9, status );
   } else if( fabs( yout[ 3 ] + 1.25754383357 ) > 1.0E-10 ) {
      stopit( 10, status );
   } else if( fabs( yout[ 4 ] + 1.25754377796 ) > 1.0E-10 ) {
      stopit( 11, status );
   } else if( fabs( yout[ 5 ] + 1.25754381562 ) > 1.0E-10 ) {
      stopit( 12, status );
   }

   if( *status != SAI__OK ) printf( "%s\n", text );

}



void check_tansip_wcs( AstObject *obj, const char *text, int *status ){
   int i;
   double xout[ 6 ];
   double xin[ 6 ] = {-25.0, -200.0, -100.0,  10.0, 150.0, 100.0 };
   double xrec[ 6 ];
   double xoutT[ 6 ] = { 0.7408749950008373, 0.7397105172925298, 0.7404083214098485, 0.7411104249728614, 0.7420090246546116, 0.741675898352057 };
   double yout[ 6 ];
   double yin[ 6 ] = {0.0,  0.0, -250.0, -20.0, 250.0, 250.0 };
   double yrec[ 6 ];
   double youtT[ 6 ] = { 0.7658201704375505, 0.7658040776691578, 0.7646142651379874, 0.7657273765608887, 0.7670347808637439, 0.7670304352978341 };

   if( *status != SAI__OK ) return;

   astTran2( obj, 6, xin, yin, 1, xout, yout );
   for( i = 0; i < 6; i++ ){
      if( fabs( xout[ i ] - xoutT[ i ] ) > 1.0E-12 ) {
         if( *status == SAI__OK ) printf("%g %g %g\n", xout[ i ], xoutT[ i ], fabs( xout[ i ] - xoutT[ i ] ));
         stopit( i, status );
      } else if( fabs( yout[ i ] - youtT[ i ] ) > 1.0E-12 ) {
         if( *status == SAI__OK ) printf("%g %g %g\n", yout[ i ], youtT[ i ], fabs( yout[ i ] - youtT[ i ] ));
         stopit( i + 6, status );
      }
   }

   astTran2( obj, 6, xout, yout, 0, xrec, yrec );
   for( i = 0; i < 6; i++ ){
      if( fabs( xin[ i ] - xrec[ i ] ) > 1.0E-8 ) {
         if( *status == SAI__OK ) printf("%g %g %g\n", xin[ i ], xrec[ i ], fabs( xin[ i ] - xrec[ i ] ));
         stopit( i + 12, status );
      } else if( fabs( yin[ i ] - yrec[ i ] ) > 1.0E-8 ) {
         if( *status == SAI__OK ) printf("%g %g %g\n", yin[ i ], yrec[ i ], fabs( yin[ i ] - yrec[ i ] ));
         stopit( i + 18, status );
      }
   }

   if( *status != SAI__OK ) printf( "%s\n", text );

}



void check_equal_transforms( AstObject *obj, AstObject *obj2, const char *text, int *status ){

   int i;
   double xout[ 6 ];
   double xout2[ 6 ];
   double xin[ 6 ] = {-25.0, -200.0, -100.0,  10.0, 150.0, 100.0};
   double xrec[ 6 ];
   double xrec2[ 6 ];
   double yout[ 6 ];
   double yout2[ 6 ];
   double yin[ 6 ] = {0.0,  0.0, -250.0, -20.0, 250.0, 250.0};
   double yrec[ 6 ];
   double yrec2[ 6 ];

   if( *status != SAI__OK ) return;

   astTran2( obj, 6, xin, yin, 1, xout, yout );
   astTran2( obj2, 6, xin, yin, 1, xout2, yout2 );

   for( i = 0; i < 6; i++ ){
      if( fabs( xout[ i ] - xout2[ i ] ) > 1.0E-12 ) {
         if( *status == SAI__OK ) printf("%g %g %g\n", xout[ i ], xout2[ i ], fabs( xout[ i ] - xout2[ i ] ));
         stopit( i, status );
      } else if( fabs( yout[ i ] - yout2[ i ] ) > 1.0E-12 ) {
         if( *status == SAI__OK ) printf("%g %g %g\n", yout[ i ], yout2[ i ], fabs( yout[ i ] - yout2[ i ] ));
         stopit( i + 6, status );
      }
   }

   astTran2( obj, 6, xout, yout, 0, xrec, yrec );
   astTran2( obj, 6, xout2, yout2, 0, xrec2, yrec2 );

   for( i = 0; i < 6; i++ ){
      if( fabs( xrec[ i ] - xrec2[ i ] ) > 1.0E-8 ) {
         if( *status == SAI__OK ) printf("%g %g %g\n", xrec[ i ], xrec2[ i ], fabs( xrec[ i ] - xrec2[ i ] ) );
         stopit( i + 12, status );
      } else if( fabs( yrec[ i ] - yrec2[ i ] ) > 1.0E-8 ) {
         if( *status == SAI__OK ) printf("%g %g %g\n", yrec[ i ], yrec2[ i ], fabs( yrec[ i ] - yrec2[ i ] ) );
         stopit( i + 18, status );
      }
   }

   if( *status != SAI__OK ) printf( "%s\n", text );

}



/* Test divide transform round-trip: build the compound mapping that
   ReadDivide produces ((x,y,z) -> (x/x, y/x, z/x)) as a FrameSet,
   write it to ASDF, read it back, and verify the numerical outputs
   are unchanged. */
void test_divide_roundtrip( int *status ){
   AstCmpMap *abmap;
   AstCmpMap *divmap;
   AstCmpMap *t1;
   AstCmpMap *t2;
   AstFrame *frm_in;
   AstFrame *frm_out;
   AstFrameSet *divfs;
   AstMathMap *mm1d;
   AstMapping *divide_mapping;
   AstMapping *divmap1;
   AstMapping *divmap2;
   AstMapping *divmap3;
   AstObject *divfs2;
   AstObject *divfs3;
   AstPermMap *forkmap;
   AstPermMap *intrlvmap;
   AstPermMap *mapa;
   AstPermMap *mapb;
   AstYamlChan *ch;

/* One-dimensional division MathMap (same expressions as ReadDivide uses). */
   static const char *fwd1d[] = { "q=p/r" };
   static const char *inv1d[] = { "p", "r" };

/* Fork permutation: 3 inputs -> 6 outputs [x,y,z,x,y,z].
   Note: the public astPermMap interface uses 1-based coordinate indices.
   A value of 0 means AST__BAD. */
   int fork_perm[6] = { 1, 2, 3, 1, 2, 3 };

/* Identity permutation for A: (x,y,z) -> (x,y,z) */
   int a_outperm[3] = { 1, 2, 3 };
   int a_inperm[3]  = { 1, 2, 3 };

/* Projection permutation for B: (x,y,z) -> (x,x,x) */
   int b_outperm[3] = { 1, 1, 1 };
   int b_inperm[3]  = { 1, 1, 1 };

/* Interleave permutation: [a0,a1,a2,b0,b1,b2] -> [a0,b0,a1,b1,a2,b2]
   Inverse (inperm): [a0,b0,a1,b1,a2,b2] -> [a0,a1,a2,b0,b1,b2] */
   int intrlv_outperm[6] = { 1, 4, 2, 5, 3, 6 };
   int intrlv_inperm[6]  = { 1, 3, 5, 2, 4, 6 };

   int i;

   if( *status != SAI__OK ) return;

/* Build ForkMap: 3 inputs -> 6 outputs. */
   forkmap = astPermMap( 3, NULL, 6, fork_perm, NULL, " " );

/* Build sub-transform A (identity: x,y,z -> x,y,z) and
   B (x,y,z -> x,x,x).  The divide mapping computes (x/x, y/x, z/x).
   Both PermMaps are given an explicit inperm (inverse permutation) so that
   WritePermMap can serialise their custom inverses without producing AST__BAD
   constant values. */
   mapa = astPermMap( 3, a_inperm, 3, a_outperm, NULL, " " );
   mapb = astPermMap( 3, b_inperm, 3, b_outperm, NULL, " " );

/* ABMap: A and B in parallel, 6 inputs -> 6 outputs. */
   abmap = astCmpMap( (AstMapping *) mapa, (AstMapping *) mapb, 0, " " );
   mapa = astAnnul( mapa );
   mapb = astAnnul( mapb );

/* IntrlvMap: reorder to interleaved pairs. */
   intrlvmap = astPermMap( 6, intrlv_inperm, 6, intrlv_outperm, NULL, " " );

/* DivMap: 3 parallel 1-D MathMaps, each computing q=p/r. */
   divmap = NULL;
   for( i = 0; i < 3 && astOK; i++ ) {
      mm1d = astMathMap( 2, 1, 1, fwd1d, 2, inv1d, "simpfi=0,simpif=0" );
      if( divmap == NULL ) {
         divmap = (AstCmpMap *) mm1d;
      } else {
         AstCmpMap *tmp = astCmpMap( (AstMapping *) divmap, (AstMapping *) mm1d, 0, " " );
         divmap = astAnnul( divmap );
         mm1d = astAnnul( mm1d );
         divmap = tmp;
      }
   }

/* Chain: forkmap -> abmap -> intrlvmap -> divmap. */
   t1 = astCmpMap( (AstMapping *) forkmap, (AstMapping *) abmap, 1, " " );
   t2 = astCmpMap( (AstMapping *) t1, (AstMapping *) intrlvmap, 1, " " );
   divide_mapping = (AstMapping *) astCmpMap( (AstMapping *) t2, (AstMapping *) divmap, 1, " " );

   astAnnul( forkmap );
   astAnnul( abmap );
   astAnnul( intrlvmap );
   astAnnul( divmap );
   astAnnul( t1 );
   astAnnul( t2 );

/* Wrap the mapping in a FrameSet. */
   frm_in = astFrame( 3, "Domain=PIXEL" );
   frm_out = astFrame( 3, "Domain=PROJ" );
   divfs = astFrameSet( frm_in, " " );
   astAddFrame( divfs, AST__BASE, divide_mapping, frm_out );
   frm_in = astAnnul( frm_in );
   frm_out = astAnnul( frm_out );
   divide_mapping = astAnnul( divide_mapping );

/* Write to ASDF. */
   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SinkFile=divide_roundtrip.asdf" );
   if( astWrite( ch, (AstObject *) divfs ) != 1 ) stopit( 40, status );

/* Read back. */
   astClear( ch, "SinkFile" );
   astSet( ch, "SourceFile=divide_roundtrip.asdf" );
   divfs2 = astRead( ch );

   if( !divfs2 )
      stopit( 41, status ); /* LCOV_EXCL_LINE */

/* Compare the mappings numerically. */
   divmap1 = astGetMapping( divfs, AST__BASE, AST__CURRENT );
   divmap2 = astGetMapping( (AstFrameSet *) divfs2, AST__BASE, AST__CURRENT );

   check_divide_outputs( divmap1, divmap2,
                         "Divide round-trip test failed", status );

/* Write the object recovered from ASDF back out and read it again. The first
   write above exercised the structural FindDivide path (the hand-built divide
   had no summary); this second write exercises the KeyMap fast-path, since
   ReadDivide attaches a "divide" summary to the Mapping it returns and
   WriteMapping writes it directly via WriteProxyDivide. */
   astClear( ch, "SourceFile" );
   astSet( ch, "SinkFile=divide_roundtrip2.asdf" );
   if( astWrite( ch, divfs2 ) != 1 ) stopit( 58, status );

   astClear( ch, "SinkFile" );
   astSet( ch, "SourceFile=divide_roundtrip2.asdf" );
   divfs3 = astRead( ch );
   if( !divfs3 ) stopit( 59, status );

   divmap3 = astGetMapping( (AstFrameSet *) divfs3, AST__BASE, AST__CURRENT );
   check_divide_outputs( divmap1, divmap3,
                         "Divide re-serialisation test failed", status );

   astAnnul( divmap1 );
   astAnnul( divmap2 );
   astAnnul( divmap3 );
   astAnnul( divfs );
   astAnnul( divfs2 );
   astAnnul( divfs3 );
   astAnnul( ch );
}


/* Compare forward-transform outputs from two mappings over 4 test points.
   The transform is A/B where A=identity, B=project, giving (x/x, y/x, z/x).
   Uses astTranN for a 3-input, 3-output mapping.

   Input layout for astTranN: in[coord * npoint + point] with npoint=4,
   indim=3 (coords stored coord-major).
   Output layout: out[coord * npoint + point], outdim=3. */
void check_divide_outputs( AstMapping *map, AstMapping *map2, const char *text, int *status ){

/* Four test points, stored as [x0,x1,x2,x3, y0,y1,y2,y3, z0,z1,z2,z3].
   Values chosen so that all expected outputs are exact binary fractions. */
   double xin[12] = {
      1.0, 2.0, 4.0, 8.0,   /* x coords */
      3.0, 6.0, 5.0, 4.0,   /* y coords */
      2.0, 8.0, 1.0, 4.0    /* z coords */
   };

/* Expected outputs: (x/x, y/x, z/x). */
   double xout_expected[12] = {
      1.0, 1.0, 1.0, 1.0,  /* x/x */
      3.0, 3.0, 1.25, 0.5, /* y/x */
      2.0, 4.0, 0.25, 0.5  /* z/x */
   };

   double xout1[12];
   double xout2[12];
   int i;

   if( *status != SAI__OK ) return;

   astTranN( map,  4, 3, 4, xin, 1, 3, 4, xout1 );
   astTranN( map2, 4, 3, 4, xin, 1, 3, 4, xout2 );

   for( i = 0; i < 12; i++ ) {
      if( fabs( xout1[i] - xout_expected[i] ) > 1.0E-10 ) {
         if( *status == SAI__OK )
            printf( "Divide map output[%d]: got %g expected %g\n",
                    i, xout1[i], xout_expected[i] );
         stopit( 42 + i, status );
         break;
      }
      if( fabs( xout2[i] - xout_expected[i] ) > 1.0E-10 ) {
         if( *status == SAI__OK )
            printf( "Divide roundtrip output[%d]: got %g expected %g\n",
                    i, xout2[i], xout_expected[i] );
         stopit( 54 + i, status );
         break;
      }
   }

   if( *status != SAI__OK ) printf( "%s\n", text );
}


void check_sphmap_mappings( AstMapping *map, AstMapping *map2, const char *text, int *status ){
/* Three test points as unit 3-D Cartesian vectors.
   Layout for astTranN: in[coord * npoint + point], npoint=3, indim=3. */
   double s = 1.0 / sqrt( 3.0 );
   double xin[9] = {
      1.0, 0.0, s,    /* x coords of the 3 points */
      0.0, 1.0, s,    /* y coords */
      0.0, 0.0, s     /* z coords */
   };
   double xout1[6], xout2[6];  /* 2 output coords x 3 points */
   int i;

   if( *status != SAI__OK ) return;

   astTranN( map,  3, 3, 3, xin, 1, 2, 3, xout1 );
   astTranN( map2, 3, 3, 3, xin, 1, 2, 3, xout2 );

   for( i = 0; i < 6; i++ ) {
      if( fabs( xout1[i] - xout2[i] ) > 1.0E-10 ) {
         if( *status == SAI__OK )
            printf( "SphMap round-trip mismatch at output[%d]: %g vs %g\n",
                    i, xout1[i], xout2[i] );
         stopit( 32 + i, status );
         break;
      }
   }

   if( *status != SAI__OK ) printf( "%s\n", text );
}


/* Test rotate_sequence_3d cartesian and null transform: read an ASDF WCS
   containing a rotate_sequence_3d cartesian transform (90deg rotation about
   the x-axis) with an explicit 'transform: null' in the last step, then
   verify the mapping produces the expected numerical output.

   Bugs caught:
   1. ReadRotateSequence3d did not convert angles from degrees to radians
      before calling Deuler, so the rotation matrix was completely wrong.
   2. The GetChoice cartesian/spherical condition was inverted (== 1 instead
      of == 0), making cartesian rotations enter the spherical rotation path.
   3. ReadStep failed with a type-mismatch error when the last WCS step
      carried an explicit 'transform: null' stored as a non-object value. */
void test_rotate_sequence_3d_roundtrip( int *status ){
   AstFrameSet *fs;
   AstMapping *map;
   AstYamlChan *ch;
   int i;

/* Three unit-axis test vectors, coord-major for astTranN (npoint=3, nin=3):
   [x0 x1 x2  y0 y1 y2  z0 z1 z2] */
   double xin[9] = {
      1.0, 0.0, 0.0,
      0.0, 1.0, 0.0,
      0.0, 0.0, 1.0
   };

/* Expected: 90 deg rotation about x */
   double xout_expected[9] = {
      1.0, 0.0, 0.0,
      0.0, 0.0, 1.0,
      0.0, -1.0, 0.0
   };
   double xout[9];

   if( *status != SAI__OK )
      return;

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/rotate_seq3d_cartesian.asdf", fixture_dir() );
   fs = (AstFrameSet *) astRead( ch );
   astAnnul( ch );
   if( !fs ) {
      stopit( 60, status );
      return;
   }

   map = astGetMapping( fs, AST__BASE, AST__CURRENT );
   astAnnul( fs );

   astTranN( map, 3, 3, 3, xin, 1, 3, 3, xout );
   astAnnul( map );

   for( i = 0; i < 9; i++ ){
      if( fabs( xout[i] - xout_expected[i] ) > 1.0E-10 ){
         if( *status == SAI__OK )
            printf( "rotate_sequence_3d output[%d]: got %.15g expected %.15g\n",
                    i, xout[i], xout_expected[i] );
         stopit( 61 + i, status );
         break;
      }
   }

   if( *status != SAI__OK )
      printf( "rotate_sequence_3d and null-transform regression test failed\n" );
}



/* Test affine round-trip: build a FrameSet whose mapping is a 2-D MatrixMap
   followed by a 2-D ShiftMap (the pattern FindAffine recognises), write it to
   ASDF as an affine transform, read it back and verify the recovered mapping
   gives the same numerical results. Exercises FindAffine, WriteProxyAffine,
   WriteAsdfAffine and ReadAffine. */
void test_affine_roundtrip( int *status ){
   AstYamlChan *ch;
   AstFrame *frm_in;
   AstFrame *frm_out;
   AstFrameSet *affs;
   AstObject *affs2;
   AstMatrixMap *mm;
   AstShiftMap *sm;
   AstMapping *affine;
   double matrix[4] = { 0.6, -0.8, 0.8, 0.6 };
   double shift[2] = { 100.0, -50.0 };

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

/* MatrixMap (a rotation, so it will not collapse to a diagonal WinMap)
   followed in series by a ShiftMap. */
   mm = astMatrixMap( 2, 2, 0, matrix, " " );
   sm = astShiftMap( 2, shift, " " );
   affine = (AstMapping *) astCmpMap( mm, sm, 1, " " );
   astAnnul( mm );
   astAnnul( sm );

   frm_in = astFrame( 2, "Domain=PIXEL" );
   frm_out = astFrame( 2, "Domain=WORLD" );
   affs = astFrameSet( frm_in, " " );
   astAddFrame( affs, AST__BASE, affine, frm_out );
   astAnnul( frm_in );
   astAnnul( frm_out );
   astAnnul( affine );

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SinkFile=affine_roundtrip.asdf" );

   if( astWrite( ch, affs ) != 1 )
      stopit( 70, status ); /* LCOV_EXCL_LINE */

   astClear( ch, "SinkFile" );
   astSet( ch, "SourceFile=affine_roundtrip.asdf" );
   affs2 = astRead( ch );

   if( !affs2 )
      stopit( 71, status ); /* LCOV_EXCL_LINE */

   check_equal_transforms( (AstObject *) affs, affs2,
                           "Affine round-trip test failed", status );

   astAnnul( affs );
   astAnnul( affs2 );
   astAnnul( ch );
}



/* Write a FrameSet whose base-to-current Mapping is "map" to ASDF, read it
   back, and compare the two forward transformations on a grid spanning the
   box [lbnd,ubnd] on each of the "nin" axes (which may be descending).
   Reports "code" on any mismatch. */
static void roundtrip_check( AstMapping *map, int nin, const double *lbnd,
                             const double *ubnd, const char *file, int code,
                             int *status ){
   AstYamlChan *ch;
   AstFrame *frm_in;
   AstFrame *frm_out;
   AstFrameSet *fs;
   AstObject *fs2;
   double in[ 2*25 ], out1[ 2*25 ], out2[ 2*25 ];
   int npoint, ip, ax, i, j;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   if( nin == 1 ) {
      npoint = 5;
      for( i = 0; i < 5; i++ ) in[ i ] = lbnd[ 0 ] + ( ubnd[ 0 ] - lbnd[ 0 ] )*i/4.0;
   } else {
      npoint = 25;
      for( i = 0, ip = 0; i < 5; i++ ) {
         for( j = 0; j < 5; j++, ip++ ) {
            in[ ip ] = lbnd[ 0 ] + ( ubnd[ 0 ] - lbnd[ 0 ] )*i/4.0;
            in[ 25 + ip ] = lbnd[ 1 ] + ( ubnd[ 1 ] - lbnd[ 1 ] )*j/4.0;
         }
      }
   }

   frm_in = astFrame( nin, "Domain=PIXEL" );
   frm_out = astFrame( nin, "Domain=WORLD" );
   fs = astFrameSet( frm_in, " " );
   astAddFrame( fs, AST__BASE, map, frm_out );
   astAnnul( frm_in );
   astAnnul( frm_out );

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SinkFile=%s", file );
   if( astWrite( ch, fs ) != 1 ) stopit( code, status ); /* LCOV_EXCL_LINE */
   astClear( ch, "SinkFile" );
   astSet( ch, "SourceFile=%s", file );
   fs2 = astRead( ch );

   if( !fs2 ) {
      stopit( code + 1, status ); /* LCOV_EXCL_LINE */
   } else {
      astTranN( fs, npoint, nin, npoint, in, 1, nin, npoint, out1 );
      astTranN( fs2, npoint, nin, npoint, in, 1, nin, npoint, out2 );
      for( ax = 0; ax < nin && *status == SAI__OK; ax++ ) {
         for( ip = 0; ip < npoint; ip++ ) {
            double a = out1[ ax*npoint + ip ], b = out2[ ax*npoint + ip ];
            if( a == AST__BAD || b == AST__BAD || fabs( a - b ) > 1.0e-10 ) {
               printf( "%s: axis %d point %d: got %.17g, expected %.17g\n",
                       file, ax + 1, ip, b, a );
               stopit( code + 2, status );
               break;
            }
         }
      }
      astAnnul( fs2 );
   }

   astAnnul( fs );
   astAnnul( ch );
}

/* ChebyMaps written to ASDF and read back must reproduce their forward
   transformation. Three cases that each failed in the reader or writer:

   - A 1-D series. The writer emitted its coefficients as a flat list,
     which is the ASDF form for one input, but the reader never recorded
     such a list as one-dimensional and then overran the array. The box
     is given descending, which the writer must preserve: the reader
     rebuilds the normalisation from it, and a sorted box would change
     the sign of every odd term.

   - A 2-D series whose outputs each depend on one input. A row of
     coefficients holding a single value was written as a scalar, so an
     x-only output came back as a flat list indistinguishable from a 1-D
     polynomial while its domain still had two axes.

   - A 2-D series with a cross term and a constant output, whose
     coefficient array has a single row and a single column. */
void test_chebymap_roundtrips( int *status ){
   double c1[] = { 1.0, 1, 1,   0.25, 1, 3 };
   double lb1[] = { 10.0 }, ub1[] = { 0.0 };
   double c2[] = { 1.0, 1, 1, 0,   0.25, 1, 3, 0,   1.0, 2, 0, 1 };
   double lb2[] = { 10.0, -1.0 }, ub2[] = { 0.0, 1.0 };
   double c3[] = { 1.0, 1, 1, 0,   0.1, 1, 1, 1,   7.0, 2, 0, 0 };
   double lb3[] = { -2.0, 3.0 }, ub3[] = { 2.0, 5.0 };
   AstChebyMap *cm;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   cm = astChebyMap( 1, 1, 2, c1, 0, NULL, lb1, ub1, NULL, NULL, " " );
   roundtrip_check( (AstMapping *) cm, 1, lb1, ub1, "cheby_1d.asdf", 160, status );
   astAnnul( cm );

   cm = astChebyMap( 2, 2, 3, c2, 0, NULL, lb2, ub2, NULL, NULL, " " );
   roundtrip_check( (AstMapping *) cm, 2, lb2, ub2, "cheby_2d_separable.asdf", 163, status );
   astAnnul( cm );

   cm = astChebyMap( 2, 2, 3, c3, 0, NULL, lb3, ub3, NULL, NULL, " " );
   roundtrip_check( (AstMapping *) cm, 2, lb3, ub3, "cheby_2d_cross.asdf", 166, status );
   astAnnul( cm );
}

/* An ndarray with no data must be reported as an error, not read past the
   end of an array that was never allocated. */
void test_ndarray_without_data( int *status ){
   static const char *text =
      "#ASDF 1.0.0\n"
      "%YAML 1.1\n"
      "%TAG ! tag:stsci.edu:asdf/\n"
      "--- !core/asdf-1.1.0\n"
      "wcs: !<tag:stsci.edu:gwcs/wcs-1.0.0>\n"
      "  name: ''\n"
      "  steps:\n"
      "  - !<tag:stsci.edu:gwcs/step-1.0.0>\n"
      "    frame: !<tag:stsci.edu:gwcs/frame-1.0.0>\n"
      "      name: pixel\n"
      "    transform: !transform/ortho_polynomial-1.0.0\n"
      "      polynomial_type: chebyshev\n"
      "      coefficients: !core/ndarray-1.0.0\n"
      "        datatype: float64\n"
      "        shape: [4]\n"
      "      domain:\n"
      "      - [0.0, 10.0]\n"
      "  - !<tag:stsci.edu:gwcs/step-1.0.0>\n"
      "    frame: !<tag:stsci.edu:gwcs/frame-1.0.0>\n"
      "      name: world\n"
      "...\n";
   AstYamlChan *ch;
   AstObject *obj;
   FILE *fd;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   fd = fopen( "ndarray_nodata.asdf", "w" );
   if( !fd ) {
      stopit( 169, status ); /* LCOV_EXCL_LINE */
      return;               /* LCOV_EXCL_LINE */
   }
   fputs( text, fd );
   fclose( fd );

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=ndarray_nodata.asdf" );
   err_buf[0] = '\0';
   astSetPutErr( capture_err );
   obj = astRead( ch );
   astSetPutErr( NULL );
   if( obj || astOK ) {
      stopit( 170, status );
   } else {
      astClearStatus;

/* The error must say what is missing, rather than report a mismatch in
   the type of the ndarray itself. */
      if( !strstr( err_buf, "has no 'data' entry" ) ||
          strstr( err_buf, "Expected type" ) ) {
         printf( "  unexpected error text:\n%s", err_buf );
         stopit( 171, status );
      }
   }
   if( obj ) astAnnul( obj );
   astAnnul( ch );
}

/* A polynomial of one input with a single coefficient would be written as
   a flat list of one value, which becomes a scalar: the ASDF ndarray schema
   does not allow that for inline data. The writer pads it to two
   coefficients, and the round trip must still give the constant. The
   numbers that follow the "data" key are collected up to the next key,
   so the check does not depend on how the YAML library lays a sequence
   out: libyaml and libfyaml differ in that. */
void test_constant_polynomial( int *status ){
   double c[] = { 7.0, 1, 0 };
   double lb[] = { 0.0 }, ub[] = { 4.0 };
   double vals[ 4 ];
   AstPolyMap *pm;
   FILE *fd;
   char text[ 8192 ];
   char *p, *end;
   size_t nread;
   int nval = 0;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   pm = astPolyMap( 1, 1, 1, c, 0, NULL, " " );
   roundtrip_check( (AstMapping *) pm, 1, lb, ub, "poly_const.asdf", 172, status );
   astAnnul( pm );
   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   fd = fopen( "poly_const.asdf", "r" );
   if( !fd ) {
      stopit( 175, status ); /* LCOV_EXCL_LINE */
      return;               /* LCOV_EXCL_LINE */
   }
   nread = fread( text, 1, sizeof( text ) - 1, fd );
   fclose( fd );
   text[ nread ] = '\0';

/* The only ndarray in the file is the coefficient array. Each number after
   its "data" key may be introduced by a flow bracket, a comma or a block
   sequence marker; the first key that follows ends the array. */
   p = strstr( text, "data:" );
   if( p ) {
      p += 5;
      while( *p ) {
         if( isspace( (unsigned char) *p ) || *p == '[' || *p == ']' ||
             *p == ',' ) {
            p++;
         } else if( *p == '-' && isspace( (unsigned char) p[ 1 ] ) ) {
            p++;
         } else if( isdigit( (unsigned char) *p ) || *p == '.' ||
                    ( ( *p == '-' || *p == '+' ) && isdigit( (unsigned char) p[ 1 ] ) ) ) {
            if( nval < 4 ) vals[ nval ] = strtod( p, &end );
            nval++;
            p = end;
         } else {
            break;
         }
      }
   }
   if( !p || nval != 2 || vals[ 0 ] != 7.0 || vals[ 1 ] != 0.0 ) {
      printf( "  poly_const.asdf: the coefficients are not written as a "
              "sequence of two values (found %d)\n", nval );
      stopit( 176, status );
   }
}

/* Read an ASDF WCS whose current frame is an FK5 celestial frame carrying an
   equinox stored as an ASDF time object. Exercises GetTime and the FK5
   celestial-frame reading path. */
void test_time_equinox( int *status ){
   AstYamlChan *ch;
   AstFrameSet *fs;
   AstFrame *sf;
   const char *eqn;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/time_equinox.asdf",
           fixture_dir() );
   fs = (AstFrameSet *) astRead( ch );
   astAnnul( ch );

   if( !fs ) {
      stopit( 80, status ); return; /* LCOV_EXCL_LINE */
   }

   sf = astGetFrame( fs, AST__CURRENT );

   if( !chrMatch( astGetC( sf, "System" ), "FK5" ) )
      stopit( 81, status ); /* LCOV_EXCL_LINE */

/* The equinox came from a time object with value J2010, which AST formats as
   a Julian epoch (2009.999...;  after the timescale conversion).
   TODO: See if this can be fixed. */
   eqn = astGetC( sf, "Equinox" );
   if( ( !eqn || fabs( atof( eqn ) - 2010.0 ) > 0.01 ) && *status == SAI__OK ) {
      printf( "Equinox = %s\n", eqn ? eqn : "(null)" ); /* LCOV_EXCL_LINE */
      stopit( 82, status ); /* LCOV_EXCL_LINE */
   }

   astAnnul( sf );
   astAnnul( fs );
}



/* Read an ASDF WCS whose transform is an affine with matrix and translation
   stored as array unit/quantity objects, followed by a rotate2d whose angle
   is a scalar unit/quantity. Exercises GetQuantityV (the affine arrays), the
   scalar GetQuantity path (the rotation angle), ReadAffine and ReadRotate2d,
   and verifies the values were read correctly. */
void test_quantity( int *status ){
   AstYamlChan *ch;
   AstFrameSet *fs;
   double xin[1] = { 1.0 };
   double yin[1] = { 0.0 };
   double xout[1];
   double yout[1];

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/quantity.asdf",
           fixture_dir() );
   fs = (AstFrameSet *) astRead( ch );
   astAnnul( ch );

   if( !fs ) {
      stopit( 85, status ); return; /* LCOV_EXCL_LINE */
   }

/* matrix = [[0.6, -0.8],[0.8, 0.6]], translation = [100, -50], so the affine
   maps (1, 0) -> (100.6, -49.2); the following 90-degree rotation maps
   (x,y) -> (-y,x). */
   astTran2( fs, 1, xin, yin, 1, xout, yout );

   if( ( fabs( xout[0] - 49.2 ) > 1.0E-9 || fabs( yout[0] - 100.6 ) > 1.0E-9 )
       && *status == SAI__OK ) {
      printf( "quantity out = (%g,%g), expected (49.2,100.6)\n", xout[0], yout[0] ); /* LCOV_EXCL_LINE */
      stopit( 86, status ); /* LCOV_EXCL_LINE */
   }

   astAnnul( fs );
}



/* Read an ASDF WCS whose transform is a 1-D compose Const1D | Linear1D |
   Multiply. Exercises ReadConstant, ReadLinear1d and ReadMultiplyScale.
   Const1D outputs 2.5 for any input, Linear1D gives 2*2.5+1 = 6, and Multiply
   gives 6*3 = 18. */
void test_transforms_1d( int *status ){
   AstYamlChan *ch;
   AstFrameSet *fs;
   double xin[1] = { 7.0 };
   double xout[1];

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/transforms_1d.asdf",
           fixture_dir() );
   fs = (AstFrameSet *) astRead( ch );
   astAnnul( ch );

   if( !fs ) {
      stopit( 90, status ); return; /* LCOV_EXCL_LINE */
   }

   astTran1( fs, 1, xin, 1, xout );
   if( fabs( xout[0] - 18.0 ) > 1.0E-9 && *status == SAI__OK ) {
      printf( "transforms_1d out = %g, expected 18\n", xout[0] ); /* LCOV_EXCL_LINE */
      stopit( 91, status ); /* LCOV_EXCL_LINE */
   }

   astAnnul( fs );
}



/* Read an ASDF WCS whose transform is fix_inputs(Rotation2D(30), {0:1.5})
   followed by Planar2D. Exercises ReadFixInputs, ReadRotate2d and ReadPlanar2d.
   For input x, the rotation acts on (1.5, x); Planar2D then forms
   a + 2*b + 3 from the rotated (a,b). */
void test_transforms_2d( int *status ){
   AstYamlChan *ch;
   AstFrameSet *fs;
   double c = cos( 30.0*AST__DD2R );
   double s = sin( 30.0*AST__DD2R );
   double a = 1.5*c - 1.0*s;
   double b = 1.5*s + 1.0*c;
   double expected = a + 2.0*b + 3.0;
   double xin[1] = { 1.0 };
   double xout[1];

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/transforms_2d.asdf",
           fixture_dir() );
   fs = (AstFrameSet *) astRead( ch );
   astAnnul( ch );

   if( !fs ) {
      stopit( 92, status ); return; /* LCOV_EXCL_LINE */
   }

   astTran1( fs, 1, xin, 1, xout );
   if( fabs( xout[0] - expected ) > 1.0E-8 && *status == SAI__OK ) {
      printf( "transforms_2d out = %g, expected %g\n", xout[0], expected ); /* LCOV_EXCL_LINE */
      stopit( 93, status ); /* LCOV_EXCL_LINE */
   }

   astAnnul( fs );
}



/* Build an AZEL (azimuth-elevation) / AltAz SkyFrame with an observer
   location and epoch, write it t. ASDF and read it back. Exercises
   WriteAsdfEarthLocation, WriteAsdfQuantity and WriteAsdfTime; reading in
   exercises ReadEarthLocation and the scalar GetQuantity/GetTime paths.
   The geodetic latitude should survive the geocentric round trip. */
void test_earthlocation( int *status ){
   AstYamlChan *ch;
   AstFrame *pixfrm;
   AstSkyFrame *sky;
   AstFrameSet *fs;
   AstObject *fs2;
   AstMapping *um;
   AstFrame *sky2;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   sky = astSkyFrame( "System=AZEL,ObsLat=19.8,ObsLon=-155.5,"
                      "ObsAlt=4200,Epoch=2020.5" );

   pixfrm = astFrame( 2, "Domain=PIXEL" );
   um = (AstMapping *) astUnitMap( 2, " " );
   fs = astFrameSet( pixfrm, " " );
   astAddFrame( fs, AST__BASE, um, (AstFrame *) sky );
   astAnnul( pixfrm );
   astAnnul( um );
   astAnnul( sky );

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SinkFile=earthloc.asdf" );

   if( astWrite( ch, fs ) != 1 )
      stopit( 94, status ); /* LCOV_EXCL_LINE */

   astClear( ch, "SinkFile" );
   astSet( ch, "SourceFile=earthloc.asdf" );
   fs2 = astRead( ch );
   astAnnul( ch );

   if( !fs2 ) {
      stopit( 95, status ); astAnnul( fs ); return; /* LCOV_EXCL_LINE */
   }


/* The recovered frame should be an AZEL SkyFrame that still carries the
   observer location (ObsLat/ObsLon), confirming the earthlocation was
   written and read back. */
   sky2 = astGetFrame( (AstFrameSet *) fs2, AST__CURRENT );

   if( !chrMatch( astGetC( sky2, "System" ), "AZEL" ) )
      stopit( 96, status ); /* LCOV_EXC_LINE */

   if( ( !astTest( sky2, "ObsLat" ) || !astTest( sky2, "ObsLon" ) )
       && *status == SAI__OK ) stopit( 97, status ); /* LCOV_EXCL_LINE */

   astAnnul( sky2 );
   astAnnul( fs );
   astAnnul( fs2 );
}



/* Dump a YamlChan (with its attributes set to non-default values) to a string
   using the native AST serialisation and read it back, checking the
   attributes survive. Exercises the YamlChan Dump and astLoadYamlChan
   routines. */
void test_yamlchan_dump( int *status ){
   AstYamlChan *ch;
   AstObject *ch2;
   char *dump;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   ch = astYamlChan( NULL, NULL, "YamlEncoding=NATIVE" );

   dump = astToString( ch );
   ch2 = astFromString( dump );
   dump = astFree( dump );

   if( !ch2 ) {
      stopit( 100, status ); astAnnul( ch ); return; /* LCOV_EXCL_LINE */
   }

   if( !astIsAYamlChan( ch2 ) )
      stopit( 101, status ); /* LCOV_EXCL_LINE */

   if( !chrMatch( astGetC( ch2, "YamlEncoding" ), "NATIVE" ) )
      stopit( 102, status ); /* LCOV_EXCL_LINE */

   astAnnul( ch );
   astAnnul( ch2 );
}


/* Check a WCS equivalent to the Roman L3 sample GWCS fitswcs_imaging
   transform (which uses a gnomonic/TAN projection): evaluate pixel ->
   celestial for a set of points, and compare against reference RA/Dec values
   computed independently with the Python GWCS library.

   Note: the WCS current Frame is an ICRS SkyFrame, so astTran2 returns the
   sky coordinates in radians; the reference values below are therefore in
   radians. */
void check_fitswcs_imaging( AstObject *obj, const char *text, int *status ){
   int i;
   double xout[ 6 ];
   double yout[ 6 ];
   double xin[ 6 ] = { 0.0, 100.0, 2499.5, 1234.5, 4000.0, 4999.0 };
   double yin[ 6 ] = { 0.0, 4000.0, 2499.5, 678.25, 1000.0, 4999.0 };

/* Reference RA (radians) from the Python GWCS forward transform. */
   double lonT[ 6 ] = { 4.704472459148153, 4.704519279767015, 4.706098502804541,
                        4.705277294315075, 4.707086403913128, 4.707729398611457 };

/* Reference Dec (radians) from the Python GWCS forward transform. */
   double latT[ 6 ] = { 1.1511598141523738, 1.1522259402330988, 1.1518302230206918,
                        1.151342819228696, 1.1514327418783765, 1.1524996269399377 };

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   astTran2( obj, 6, xin, yin, 1, xout, yout );

   for( i = 0; i < 6; i++ ){
      if( fabs( angDiff( xout[ i ], lonT[ i ] ) ) > 1.0E-9 ){
         if( *status == SAI__OK )
            printf( "fitswcs_imaging lon[%d]: got %.15g expected %.15g (d=%g)\n",
                    i, xout[ i ], lonT[ i ], fabs( angDiff( xout[ i ], lonT[ i ] ) ) );
         stopit( 111 + i, status );
      } else if( fabs( yout[ i ] - latT[ i ] ) > 1.0E-9 ){
         if( *status == SAI__OK )
            printf( "fitswcs_imaging lat[%d]: got %.15g expected %.15g (d=%g)\n",
                    i, yout[ i ], latT[ i ], fabs( yout[ i ] - latT[ i ] ) );
         stopit( 117 + i, status );
      }
   }

   if( *status != SAI__OK )
      printf( "%s\n", text );
}



/* Read the fitswcs_imaging WCS and check it, then write it out to ASDF and
   read it back, twice. Each output file must still hold a fitswcs_imaging
   (because the WCS was read from one) and give the same results. */
void test_fitswcs_imaging_roundtrip( int *status ){
   AstObject *obj;
   AstObject *obj2;
   AstObject *obj3;
   AstYamlChan *ch;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/fitswcs_imaging.asdf,"
           "SinkFile=fitswcs_imaging_out.asdf", fixture_dir() );

   obj = astRead( ch );
   if( !obj ) {
      stopit( 110, status ); /* LCOV_EXCL_LINE */
      astAnnul( ch ); /* LCOV_EXCL_LINE */
      return; /* LCOV_EXCL_LINE */
   }

   check_fitswcs_imaging( obj, "Read tests failed for fitswcs_imaging.asdf",
                          status );

/* First write/read cycle. */
   if( astWrite( ch, obj ) != 1 )
      stopit( 123, status ); /* LCOV_EXCL_LINE */

   astClear( ch, "SourceFile,SinkFile" );

   if( !file_contains( "fitswcs_imaging_out.asdf", "gwcs/fitswcs_imaging-" ) )
      stopit( 124, status ); /* LCOV_EXCL_LINE */

   astSet( ch, "SourceFile=fitswcs_imaging_out.asdf,"
           "SinkFile=fitswcs_imaging_out2.asdf" );
   obj2 = astRead( ch );
   if( !obj2 ) {
      stopit( 125, status ); /* LCOV_EXCL_LINE */
   } else {
      check_fitswcs_imaging( obj2,
                             "Read tests failed for fitswcs_imaging_out.asdf",
                             status );

/* Second write/read cycle, writing the WCS read back from AST's own output. */
      if( astWrite( ch, obj2 ) != 1 )
         stopit( 126, status ); /* LCOV_EXCL_LINE */

      astClear( ch, "SourceFile,SinkFile" );

      if( !file_contains( "fitswcs_imaging_out2.asdf", "gwcs/fitswcs_imaging-" ) )
         stopit( 127, status ); /* LCOV_EXCL_LINE */

      astSet( ch, "SourceFile=fitswcs_imaging_out2.asdf" );
      obj3 = astRead( ch );
      if( !obj3 ) {
         stopit( 128, status ); /* LCOV_EXCL_LINE */
      } else {
         check_fitswcs_imaging( obj3,
                                "Read tests failed for fitswcs_imaging_out2.asdf",
                                status );
         astAnnul( obj3 );
      }
      astAnnul( obj2 );
   }

   astAnnul( obj );
   astAnnul( ch );
}



/* Build by hand a chain of Mappings with the same form as a fitswcs_imaging
   (shift by -crpix, pc matrix, cdelt scale, TAN projection and native to
   celestial rotation), using the parameters of the Roman L3 sample. It must
   give the GWCS reference results, and must survive a write/read cycle, but
   since it was not read from a fitswcs_imaging it should not be written as
   one. */
void test_fitswcs_imaging_handbuilt( int *status ){
   AstFrame *pixfrm;
   AstFrameSet *fs;
   AstMapping *map;
   AstMapping *parts[ 8 ];
   AstMapping *tmp;
   AstObject *fs2;
   AstSkyFrame *skyfrm;
   AstYamlChan *ch;
   double ca;
   double cd;
   double cdelt[ 2 ] = { 1.5277777777777777e-05, 1.5277777777777777e-05 };
   double crval[ 2 ] = { 270.0, 64.6023730065 };
   double negcrpix[ 2 ] = { -12099.5, 88700.5 };
   double pc[ 4 ] = { 1.0, 0.0, -0.0, 1.0 };
   double rot[ 9 ];
   double sa;
   double sd;
   int i;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

/* The native to celestial rotation for a native longitude of the celestial
   pole of 180 degrees is Rz(crval[0]) * Ry(90 - crval[1]), acting on unit
   Cartesian vectors. */
   ca = cos( crval[ 0 ]*AST__DD2R );
   sa = sin( crval[ 0 ]*AST__DD2R );
   cd = cos( crval[ 1 ]*AST__DD2R );
   sd = sin( crval[ 1 ]*AST__DD2R );
   rot[ 0 ] = ca*sd;
   rot[ 1 ] = -sa;
   rot[ 2 ] = ca*cd;
   rot[ 3 ] = sa*sd;
   rot[ 4 ] = ca;
   rot[ 5 ] = sa*cd;
   rot[ 6 ] = -cd;
   rot[ 7 ] = 0.0;
   rot[ 8 ] = sd;

   parts[ 0 ] = (AstMapping *) astShiftMap( 2, negcrpix, " " );
   parts[ 1 ] = (AstMapping *) astMatrixMap( 2, 2, 0, pc, " " );
   parts[ 2 ] = (AstMapping *) astMatrixMap( 2, 2, 1, cdelt, " " );
   parts[ 3 ] = (AstMapping *) astZoomMap( 2, AST__DD2R, " " );
   parts[ 4 ] = (AstMapping *) astWcsMap( 2, AST__TAN, 1, 2, "Invert=1" );
   parts[ 5 ] = (AstMapping *) astSphMap( "Invert=1" );
   parts[ 6 ] = (AstMapping *) astMatrixMap( 3, 3, 0, rot, " " );
   parts[ 7 ] = (AstMapping *) astSphMap( " " );

   map = astClone( parts[ 0 ] );
   for( i = 1; i < 8; i++ ) {
      tmp = (AstMapping *) astCmpMap( map, parts[ i ], 1, " " );
      astAnnul( map );
      map = tmp;
   }
   for( i = 0; i < 8; i++ ) {
      astAnnul( parts[ i ] );
   }

   pixfrm = astFrame( 2, "Domain=PIXEL" );
   skyfrm = astSkyFrame( "System=ICRS" );
   fs = astFrameSet( pixfrm, " " );
   astAddFrame( fs, AST__BASE, map, skyfrm );
   astAnnul( pixfrm );
   astAnnul( skyfrm );
   astAnnul( map );

   check_fitswcs_imaging( (AstObject *) fs,
                          "Tests failed for the hand-built fitswcs_imaging chain",
                          status );

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SinkFile=fitswcs_handbuilt.asdf" );
   if( astWrite( ch, fs ) != 1 )
      stopit( 130, status ); /* LCOV_EXCL_LINE */

   astClear( ch, "SinkFile" );

   if( file_contains( "fitswcs_handbuilt.asdf", "fitswcs_imaging" ) )
      stopit( 131, status ); /* LCOV_EXCL_LINE */

   astSet( ch, "SourceFile=fitswcs_handbuilt.asdf" );
   fs2 = astRead( ch );
   if( !fs2 ) {
      stopit( 132, status ); /* LCOV_EXCL_LINE */
   } else {
      check_fitswcs_imaging( fs2,
                             "Read tests failed for fitswcs_handbuilt.asdf",
                             status );
      astAnnul( fs2 );
   }

   astAnnul( fs );
   astAnnul( ch );
}



/* Test that feeding syntactically invalid YAML triggers an error with the
   expected message.  The first line of err_buf is "AST: Error in routine ...
   at line NNN in file ..." which embeds the source line number of astRead();
   skip that line and compare the remainder exactly against the backend-specific
   expected text.  This makes the test slightly sensitive to the exact wording
   used by each library version, which is intentional: changes in error
   formatting will show up immediately and can be re-pinned when needed. */
void test_parser_error( int *status ){
   AstYamlChan *ch;
   FILE *f;
   const char *first_nl;
   const char *msg_body;

#if defined(YAML)
   static const char *expected_body =
      "astRead(YamlChan): libyaml parse error:\n"
      "libyaml parser: did not find expected ',' or ']'"
      " (while parsing a flow sequence) at line 4, column 1\n";
#elif defined(FYAML)
   static const char *expected_body =
      "astRead(YamlChan): libfyaml parse error:\n"
      "libfyaml parser: flow sequence without a closing bracket"
      " at line 4, column 1\n";
#endif

   if( *status != SAI__OK )
      return; /* LCOV_EXCL_LINE */

   f = fopen( "testyamlchan_bad.yaml", "w" );

   if( !f ) {
      stopit( 50, status ); /* LCOV_EXCL_LINE */
      return; /* LCOV_EXCL_LINE */
   }

   fputs( "%YAML 1.1\n---\nkey: [unclosed bracket\n", f );
   fclose( f );

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=testyamlchan_bad.yaml" );

   /* Capture error messages so we can inspect them. */
   err_buf[0] = '\0';
   astSetPutErr( capture_err );
   astRead( ch );
   astSetPutErr( NULL );

   /* An error must have been produced. */
   if( astOK ) {
      astAnnul( ch ); /* LCOV_EXCL_LINE */
      remove( "testyamlchan_bad.yaml" ); /* LCOV_EXCL_LINE */
      stopit( 51, status ); /* LCOV_EXCL_LINE */
      return;
   }
   astClearStatus;

   printf( "  parser error message (expected):\n%s", err_buf );

   if( !err_buf[0] ) {
      stopit( 52, status ); /* LCOV_EXCL_LINE */
      goto cleanup; /* LCOV_EXCL_LINE */
   }

   /* Skip the "AST: Error in routine ... at line NNN ..." first line. */
   first_nl = strchr( err_buf, '\n' );
   if( !first_nl ) {
      stopit( 53, status ); /* LCOV_EXCL_LINE */
      goto cleanup; /* LCOV_EXCL_LINE */
   }
   msg_body = first_nl + 1;

   if( strcmp( msg_body, expected_body ) != 0 ) {
      printf( "  expected body:\n%s  got body:\n%s", expected_body, msg_body );
      stopit( 54, status ); /* LCOV_EXCL_LINE */
   }

cleanup:
   astAnnul( ch );
   remove( "testyamlchan_bad.yaml" );
}

/* Read the named ASDF fixture and check that astRead reports an error
   whose messages include "expect", without crashing. "num" is the stopit
   code used. */
static void read_corrupt_asdf( const char *label, const char *file,
                               const char *expect, int num, int *status ){
   AstObject *obj;
   AstYamlChan *ch;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/%s",
           fixture_dir(), file );

   err_buf[0] = '\0';
   astSetPutErr( capture_err );
   obj = astRead( ch );
   astSetPutErr( NULL );

   if( astOK || obj || !strstr( err_buf, expect ) ) {
      printf( "  %s: expected an error containing \"%s\" but got:\n%s",
              label, expect, err_buf );
      stopit( num, status );
   }
   astClearStatus;

   if( obj ) astAnnul( obj ); /* LCOV_EXCL_LINE */
   astAnnul( ch );
}

/* Read ASDF documents that are well-formed YAML but are not valid ASDF
   WCS descriptions. Each must give an error report rather than a crash:
   a rotate3d with no "phi" angle, a wcs whose steps are not objects, and
   a celestial frame whose equinox is a plain number rather than a time. */
void test_corrupt_asdf( int *status ){

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   read_corrupt_asdf( "rotate3d without phi",
      "corrupt_rotate3d_no_phi.asdf",
      "Failed to find property 'phi'", 180, status );

   read_corrupt_asdf( "steps that are not objects",
      "corrupt_wcs_step_not_object.asdf",
      "KeyMap key \"steps\"", 182, status );

   read_corrupt_asdf( "numerical equinox",
      "corrupt_time_as_number.asdf",
      "The format of the Time object 'equinox' is not supported", 184,
      status );
}

/* Write a SpecFrame using the ASDF encoding, which has no equivalent of
   it. astWrite should return zero without an error and write no object. */
void test_write_unsupported_frame( int *status ){
   AstSpecFrame *sf;
   AstYamlChan *ch;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   sf = astSpecFrame( " " );
   ch = astYamlChan( NULL, NULL, "YamlEncoding=ASDF,SinkFile=testyamlchan_specframe.asdf" );
   nobj = astWrite( ch, sf );
   if( !astOK ) {
      astClearStatus; /* LCOV_EXCL_LINE */
      stopit( 186, status ); /* LCOV_EXCL_LINE */
   } else if( nobj != 0 ) {
      printf( "  astWrite of a SpecFrame with ASDF encoding returned %d\n",
              nobj );
      stopit( 187, status );
   }
   astAnnul( ch );
   astAnnul( sf );
   remove( "testyamlchan_specframe.asdf" );
}

/* Return a clone of the first WcsMap found by descending through the
   CmpMaps that make up "map", or NULL if there is none. */
static AstMapping *find_wcsmap( AstMapping *map ){
   AstMapping *map1;
   AstMapping *map2;
   AstMapping *result;
   int series, inv1, inv2;

   if( astIsAWcsMap( map ) ) return astClone( map );
   if( !astIsACmpMap( map ) ) return NULL;

   astDecompose( map, &map1, &map2, &series, &inv1, &inv2 );
   result = find_wcsmap( map1 );
   if( !result ) result = find_wcsmap( map2 );
   astAnnul( map1 );
   astAnnul( map2 );
   return result;
}

/* Check that the base-to-current Mapping of "obj" (a FrameSet) contains
   an AZP WcsMap whose latitude-axis projection parameters are mu and
   gamma. "code" is the first of the three stopit codes used. */
static void check_azp_wcsmap( AstObject *obj, double mu, double gamma,
                              const char *label, int code, int *status ){
   AstMapping *map;
   AstMapping *wcsmap;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   map = astGetMapping( (AstFrameSet *) obj, AST__BASE, AST__CURRENT );
   wcsmap = find_wcsmap( map );
   astAnnul( map );

   if( !wcsmap ) {
      printf( "  %s: no WcsMap found\n", label ); /* LCOV_EXCL_LINE */
      stopit( code, status ); /* LCOV_EXCL_LINE */
      return; /* LCOV_EXCL_LINE */
   }

   if( astGetI( wcsmap, "WcsType" ) != AST__AZP ) {
      printf( "  %s: WcsType is %d, expected %d (AZP)\n", label,
              astGetI( wcsmap, "WcsType" ), AST__AZP ); /* LCOV_EXCL_LINE */
      stopit( code + 1, status ); /* LCOV_EXCL_LINE */

   } else if( fabs( astGetD( wcsmap, "PV2_1" ) - mu ) > 1.0E-12 ||
              fabs( astGetD( wcsmap, "PV2_2" ) - gamma ) > 1.0E-12 ) {
      printf( "  %s: PV2_1 = %.17g and PV2_2 = %.17g, expected %g and %g\n",
              label, astGetD( wcsmap, "PV2_1" ), astGetD( wcsmap, "PV2_2" ),
              mu, gamma ); /* LCOV_EXCL_LINE */
      stopit( code + 2, status ); /* LCOV_EXCL_LINE */
   }

   astAnnul( wcsmap );
}

/* Read an ASDF document whose transform is a zenithal_perspective
   projection (FITS-WCS AZP) with mu = 2 and gamma = 30 degrees. It must
   give an AZP WcsMap with PV2_1 = 2 and PV2_2 = 30. */
void test_zenithal_perspective_fixture( int *status ){
   AstObject *obj;
   AstYamlChan *ch;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/"
           "zenithal_perspective.asdf", fixture_dir() );
   obj = astRead( ch );
   astAnnul( ch );

   if( !obj ) {
      stopit( 190, status ); return; /* LCOV_EXCL_LINE */
   }

   check_azp_wcsmap( obj, 2.0, 30.0, "zenithal_perspective.asdf", 191,
                     status );
   astAnnul( obj );
}

/* Write a FrameSet whose Mapping holds a pixel-to-sky WcsMap of the given
   projection type and PV values to the named ASDF file. Returns the value
   returned by astWrite. */
static int write_wcsmap_asdf( int type, const char *pv, const char *file ){
   AstFrame *frm_in;
   AstFrame *frm_out;
   AstFrameSet *fs;
   AstMapping *map;
   AstYamlChan *ch;
   int nobj;

   map = (AstMapping *) astWcsMap( 2, type, 1, 2, "%s", pv );
   astInvert( map );
   frm_in = astFrame( 2, "Domain=PIXEL" );
   frm_out = astFrame( 2, "Domain=WORLD" );
   fs = astFrameSet( frm_in, " " );
   astAddFrame( fs, AST__BASE, map, frm_out );
   astAnnul( frm_in );
   astAnnul( frm_out );
   astAnnul( map );

   ch = astYamlChan( NULL, NULL, "YamlEncoding=ASDF" );
   astSet( ch, "SinkFile=%s", file );
   nobj = astWrite( ch, fs );
   astAnnul( ch );
   astAnnul( fs );
   return nobj;
}

/* Write an AZP WcsMap (mu = 2, gamma = 30 degrees) to ASDF. It must be
   written as a zenithal_perspective transform holding both parameters,
   and must read back as an AZP WcsMap with the same PV values. An SZP
   WcsMap must be written as a slant_zenithal_perspective transform. */
void test_zenithal_perspective_roundtrip( int *status ){
   AstObject *obj;
   AstYamlChan *ch;
   const char *file = "azp_roundtrip.asdf";
   const char *szpfile = "szp_write.asdf";

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   if( write_wcsmap_asdf( AST__AZP, "PV2_1=2.0,PV2_2=30.0", file ) != 1 ) {
      printf( "  astWrite of an AZP WcsMap with ASDF encoding failed\n" ); /* LCOV_EXCL_LINE */
      stopit( 194, status ); /* LCOV_EXCL_LINE */
      remove( file ); /* LCOV_EXCL_LINE */
      return; /* LCOV_EXCL_LINE */
   }

   if( !file_contains( file, "!transform/zenithal_perspective-1.3.0" ) ||
       file_contains( file, "slant_zenithal_perspective" ) ||
       !file_contains( file, "mu: 2.0" ) ||
       !file_contains( file, "gamma: 30.0" ) ) {
      printf( "  %s does not hold a zenithal_perspective transform with "
              "mu: 2.0 and gamma: 30.0\n", file ); /* LCOV_EXCL_LINE */
      stopit( 195, status ); /* LCOV_EXCL_LINE */
   }

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s", file );
   obj = astRead( ch );
   astAnnul( ch );

   if( !obj ) {
      stopit( 196, status ); /* LCOV_EXCL_LINE */
   } else {
      check_azp_wcsmap( obj, 2.0, 30.0, file, 197, status );
      astAnnul( obj );
   }
   remove( file );

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   if( write_wcsmap_asdf( AST__SZP, "PV2_1=2.0,PV2_2=10.0,PV2_3=60.0",
                          szpfile ) != 1 ||
       !file_contains( szpfile, "!transform/slant_zenithal_perspective-" ) ) {
      printf( "  An SZP WcsMap was not written as a "
              "slant_zenithal_perspective transform\n" ); /* LCOV_EXCL_LINE */
      stopit( 200, status ); /* LCOV_EXCL_LINE */
   }
   remove( szpfile );
}

/* Write "obj" with the ASDF encoding to "file", collecting any error
   messages in err_buf. Return the value astWrite returns, and set
   "*failed" non-zero if it reported an error, which is then cleared. */
static int write_asdf_file( AstObject *obj, const char *file, int *failed ){
   AstYamlChan *ch;
   int nobj;

   ch = astYamlChan( NULL, NULL, "YamlEncoding=ASDF" );
   astSet( ch, "SinkFile=%s", file );
   err_buf[0] = '\0';
   astSetPutErr( capture_err );
   nobj = astWrite( ch, obj );
   astSetPutErr( NULL );
   *failed = !astOK;
   astClearStatus;
   astAnnul( ch );
   return nobj;
}

/* Read an Object from the ASDF file "file", collecting any error
   messages in err_buf. Return NULL, with the error cleared, if none
   could be read. */
static AstObject *read_asdf_file( const char *file ){
   AstObject *obj;
   AstYamlChan *ch;

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s", file );
   err_buf[0] = '\0';
   astSetPutErr( capture_err );
   obj = astRead( ch );
   astSetPutErr( NULL );
   if( !astOK ) {
      astClearStatus;
      if( obj ) obj = astAnnul( obj ); /* LCOV_EXCL_LINE */
   }
   astAnnul( ch );
   return obj;
}

/* Check that the two-input Mappings "map" and "map2" give the same
   outputs, to within "tol", for three points, in the forward direction
   and, if "inverse" is non-zero, in the inverse direction. "nout" is the
   number of outputs (at most 3). "code" and "code" + 1 are the stopit
   codes used. */
static void check_same_tran( AstMapping *map, AstMapping *map2, int nout,
                             int inverse, double tol, const char *label,
                             int code, int *status ){
   double in[ 2 ][ 3 ] = { { 0.1, 1.0, 3.0 }, { 0.5, -0.2, 1.2 } };
   double out[ 3 ][ 3 ];
   double out2[ 3 ][ 3 ];
   double back[ 2 ][ 3 ];
   double back2[ 2 ][ 3 ];
   int i, j;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   astTranN( map, 3, 2, 3, (const double *) in, 1, nout, 3, (double *) out );
   astTranN( map2, 3, 2, 3, (const double *) in, 1, nout, 3, (double *) out2 );
   for( i = 0; i < nout; i++ ) {
      for( j = 0; j < 3; j++ ) {
         if( fabs( out[ i ][ j ] - out2[ i ][ j ] ) > tol ) {
            printf( "  %s: forward output %d of point %d is %.17g, "
                    "expected %.17g\n", label, i + 1, j + 1, out2[ i ][ j ],
                    out[ i ][ j ] );
            stopit( code, status );
            return;
         }
      }
   }

   if( !inverse ) return;
   astTranN( map, 3, nout, 3, (const double *) out, 0, 2, 3, (double *) back );
   astTranN( map2, 3, nout, 3, (const double *) out, 0, 2, 3, (double *) back2 );
   for( i = 0; i < 2; i++ ) {
      for( j = 0; j < 3; j++ ) {
         if( fabs( back[ i ][ j ] - back2[ i ][ j ] ) > tol ) {
            printf( "  %s: inverse output %d of point %d is %.17g, "
                    "expected %.17g\n", label, i + 1, j + 1, back2[ i ][ j ],
                    back[ i ][ j ] );
            stopit( code + 1, status );
            return;
         }
      }
   }
}

/* Write a FrameSet whose two ICRS SkyFrames are joined by a UnitMap. The
   conversions between degrees and radians that the writer puts either
   side of the step's transform cancel each other, leaving an identity,
   which must be written and read back to an equivalent FrameSet. */
void test_write_identity_step( int *status ){
   AstFrameSet *fs;
   AstMapping *map;
   AstMapping *map2;
   AstObject *obj;
   AstSkyFrame *sky1;
   AstSkyFrame *sky2;
   AstUnitMap *um;
   const char *file = "testyamlchan_identity_step.asdf";
   int failed;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   sky1 = astSkyFrame( "System=ICRS" );
   sky2 = astSkyFrame( "System=ICRS" );
   um = astUnitMap( 2, " " );
   fs = astFrameSet( sky1, " " );
   astAddFrame( fs, AST__BASE, um, sky2 );

   nobj = write_asdf_file( (AstObject *) fs, file, &failed );
   if( nobj != 1 || failed ) {
      printf( "  An identity step between SkyFrames gave %d with%s an "
              "error:\n%s", nobj, failed ? "" : "out", err_buf );
      stopit( 201, status );
   } else if( !file_contains( file, "!transform/identity-" ) ) {
      printf( "  An identity step between SkyFrames was not written as an "
              "identity transform\n" );
      stopit( 202, status );
   } else {
      obj = read_asdf_file( file );
      if( !obj || !astIsAFrameSet( obj ) ||
          astGetI( obj, "Nframe" ) != 2 ) {
         printf( "  An identity step between SkyFrames did not read back "
                 "as a FrameSet of two Frames:\n%s", err_buf );
         stopit( 203, status );
      } else {
         map = astGetMapping( fs, AST__BASE, AST__CURRENT );
         map2 = astGetMapping( (AstFrameSet *) obj, AST__BASE, AST__CURRENT );
         check_same_tran( map, map2, 2, 1, 1.0E-12,
                          "identity step between SkyFrames", 204, status );
         astAnnul( map );
         astAnnul( map2 );
      }
      if( obj ) astAnnul( obj );
   }

   remove( file );
   astAnnul( fs );
   astAnnul( um );
   astAnnul( sky1 );
   astAnnul( sky2 );
}

/* Write a FrameSet with a MathMap, which the ASDF encoding cannot
   describe, between a plain Frame and a SkyFrame and between two
   SkyFrames. The writer puts conversions between degrees and radians
   around the step's transform, and must not use the missing transform
   when it does so. As for the MathMap written alone, astWrite must return
   zero without an error. */
void test_write_unwritable_sky_step( int *status ){
   AstFrame *frm;
   AstFrameSet *fs;
   AstMathMap *mm;
   AstSkyFrame *sky1;
   AstSkyFrame *sky2;
   const char *fwd[] = { "y1 = x1 + x2", "y2 = x2" };
   const char *inv[] = { "x1 = y1 - y2", "x2 = y2" };
   const char *file = "testyamlchan_unwritable_sky_step.asdf";
   int failed;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   mm = astMathMap( 2, 2, 2, fwd, 2, inv, " " );
   frm = astFrame( 2, " " );
   sky1 = astSkyFrame( "System=ICRS" );
   sky2 = astSkyFrame( "System=ICRS" );

   fs = astFrameSet( frm, " " );
   astAddFrame( fs, AST__BASE, mm, sky1 );
   nobj = write_asdf_file( (AstObject *) fs, file, &failed );
   if( nobj != 0 || failed ) {
      printf( "  A MathMap from a Frame to a SkyFrame gave %d with%s an "
              "error:\n%s", nobj, failed ? "" : "out", err_buf );
      stopit( 205, status );
   }
   astAnnul( fs );

   fs = astFrameSet( sky1, " " );
   astAddFrame( fs, AST__BASE, mm, sky2 );
   nobj = write_asdf_file( (AstObject *) fs, file, &failed );
   if( nobj != 0 || failed ) {
      printf( "  A MathMap between SkyFrames gave %d with%s an error:\n%s",
              nobj, failed ? "" : "out", err_buf );
      stopit( 206, status );
   }
   astAnnul( fs );

   remove( file );
   astAnnul( mm );
   astAnnul( frm );
   astAnnul( sky1 );
   astAnnul( sky2 );
}

/* Write a FrameSet with a MathMap, which the ASDF encoding cannot
   describe, between two plain Frames. As for the MathMap written alone,
   astWrite must return zero without an error and write nothing. */
void test_write_unwritable_step( int *status ){
   AstFrame *frm1;
   AstFrame *frm2;
   AstFrameSet *fs;
   AstMathMap *mm;
   FILE *fd;
   const char *fwd[] = { "y1 = x1 + x2", "y2 = x2" };
   const char *inv[] = { "x1 = y1 - y2", "x2 = y2" };
   const char *file = "testyamlchan_unwritable_step.asdf";
   int failed;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   mm = astMathMap( 2, 2, 2, fwd, 2, inv, " " );
   frm1 = astFrame( 2, "Domain=PIXEL" );
   frm2 = astFrame( 2, "Domain=WORLD" );
   fs = astFrameSet( frm1, " " );
   astAddFrame( fs, AST__BASE, mm, frm2 );

   remove( file );
   nobj = write_asdf_file( (AstObject *) fs, file, &failed );
   if( nobj != 0 || failed ) {
      printf( "  A MathMap between Frames gave %d with%s an error:\n%s",
              nobj, failed ? "" : "out", err_buf );
      stopit( 207, status );
   } else {
      fd = fopen( file, "r" );
      if( fd && fgetc( fd ) != EOF ) {
         printf( "  A MathMap between Frames wrote text\n" );
         stopit( 208, status );
      }
      if( fd ) fclose( fd );
   }

   remove( file );
   astAnnul( fs );
   astAnnul( mm );
   astAnnul( frm1 );
   astAnnul( frm2 );
}

/* Write a FrameSet with an inverted PermMap of three inputs and two
   outputs, so of two inputs and three outputs as used, between two plain
   Frames. The writer must use the permutation of the direction in which
   the PermMap is used, for the transform and for its inverse. Read it
   back and check that it transforms points forward as before. (The reader
   folds the explicit inverse with the wrong permutation, so the inverse
   transformation read back is not checked.) */
void test_write_permmap_inverted( int *status ){
   AstFrame *frm1;
   AstFrame *frm2;
   AstFrameSet *fs;
   AstMapping *map;
   AstMapping *map2;
   AstObject *obj;
   AstPermMap *pm;
   const char *file = "testyamlchan_permmap_inverted.asdf";
   const char *label = "inverted PermMap";
   int inperm[ 3 ] = { 2, 1, 2 };
   int outperm[ 2 ] = { 2, 1 };
   int failed;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   frm1 = astFrame( 2, "Domain=PIXEL" );
   frm2 = astFrame( 3, "Domain=WORLD" );
   pm = astPermMap( 3, inperm, 2, outperm, NULL, " " );
   astInvert( pm );
   fs = astFrameSet( frm1, " " );
   astAddFrame( fs, AST__BASE, pm, frm2 );

   nobj = write_asdf_file( (AstObject *) fs, file, &failed );
   if( nobj != 1 || failed ) {
      printf( "  %s gave %d with%s an error:\n%s", label, nobj,
              failed ? "" : "out", err_buf );
      stopit( 209, status );
   } else if( !file_contains( file, "      n_inputs: 2\n"
                                    "      mapping: [1, 0, 1]\n" ) ||
              !file_contains( file, "        n_inputs: 3\n"
                                    "        mapping: [1, 0]\n" ) ) {
      printf( "  %s was not written as a remap_axes of [1, 0, 1] whose "
              "inverse is a remap_axes of [1, 0]\n", label );
      stopit( 213, status );
   } else {
      obj = read_asdf_file( file );
      if( !obj || !astIsAFrameSet( obj ) ) {
         printf( "  %s did not read back as a FrameSet:\n%s", label,
                 err_buf );
         stopit( 210, status );
      } else {
         map = astGetMapping( fs, AST__BASE, AST__CURRENT );
         map2 = astGetMapping( (AstFrameSet *) obj, AST__BASE,
                               AST__CURRENT );
         check_same_tran( map, map2, 3, 0, 0.0, label, 211, status );
         astAnnul( map );
         astAnnul( map2 );
      }
      if( obj ) astAnnul( obj );
   }

   remove( file );
   astAnnul( fs );
   astAnnul( pm );
   astAnnul( frm1 );
   astAnnul( frm2 );
}

/* Write a FrameSet with a PermMap whose only output is bad, given by a
   negative index with no constants, between two plain Frames. The output
   is written as an ASDF constant holding AST__BAD, as is an output given
   by an index beyond the last input. */
void test_write_permmap_bad_output( int *status ){
   AstFrame *frm1;
   AstFrame *frm2;
   AstFrameSet *fs;
   AstPermMap *pm;
   const char *file = "testyamlchan_permmap_bad_output.asdf";
   int inperm[ 2 ] = { 1, 0 };
   int outperm[ 1 ] = { -1 };
   int failed;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   frm1 = astFrame( 2, "Domain=PIXEL" );
   frm2 = astFrame( 1, "Domain=WORLD" );
   pm = astPermMap( 2, inperm, 1, outperm, NULL, " " );
   fs = astFrameSet( frm1, " " );
   astAddFrame( fs, AST__BASE, pm, frm2 );

   nobj = write_asdf_file( (AstObject *) fs, file, &failed );
   if( nobj != 1 || failed ) {
      printf( "  A PermMap with a bad output gave %d with%s an error:\n%s",
              nobj, failed ? "" : "out", err_buf );
      stopit( 214, status );
   } else if( !file_contains( file, "    transform: !transform/constant-" ) ) {
      printf( "  A PermMap with a bad output was not written as a "
              "constant transform\n" );
      stopit( 215, status );
   }

   remove( file );
   astAnnul( fs );
   astAnnul( pm );
   astAnnul( frm1 );
   astAnnul( frm2 );
}

/* Return non-zero if "line" starts with a key of the root mapping: a
   word at the left margin followed by a colon and a space or newline. */
static int root_key( const char *line ){
   size_t n = strspn( line, "abcdefghijklmnopqrstuvwxyz"
                            "ABCDEFGHIJKLMNOPQRSTUVWXYZ_" );
   return n > 0 && line[ n ] == ':' &&
          ( line[ n + 1 ] == ' ' || line[ n + 1 ] == '\n' );
}

/* Write FrameSets whose documents are longer than the 16 KB buffer of the
   yaml emitter: a PolyMap of many coefficients, and a long chain of
   ShiftMaps and ZoomMaps, between plain Frames. Every line of the
   document must be whole, so none may start at the left margin unless it
   is a directive, a document marker, the tag of the root mapping (which
   libfyaml writes on a line of its own after the document marker) or a
   key of the root mapping, and each must read back to a FrameSet that
   transforms points as before. */
void test_write_long_document( int *status ){
   AstFrame *frm1;
   AstFrame *frm2;
   AstFrameSet *fs;
   AstMapping *map;
   AstMapping *map2;
   AstObject *obj;
   FILE *fd;
   char line[ 4096 ];
   char label[ 40 ];
   const char *file = "testyamlchan_long_document.asdf";
   double *coeffs;
   double in[ 3 ] = { -0.5, 0.25, 0.75 };
   double out[ 3 ];
   double out2[ 3 ];
   double value;
   int failed;
   int i;
   int j;
   int lines;
   int nobj;
   int sizes[ 4 ] = { 1641, 1642, 5000, 0 };

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( j = 0; j < 4 && *status == SAI__OK; j++ ) {

/* A PolyMap of "sizes[ j ]" coefficients, or for the last, a series
   CmpMap of 120 alternating ShiftMaps and ZoomMaps. */
      if( sizes[ j ] ) {
         sprintf( label, "a PolyMap of %d coefficients", sizes[ j ] );
         coeffs = astMalloc( 3*sizes[ j ]*sizeof( *coeffs ) );
         for( i = 0; i < sizes[ j ]; i++ ) {
            coeffs[ 3*i ] = 1.5*i + 0.25;
            coeffs[ 3*i + 1 ] = 1;
            coeffs[ 3*i + 2 ] = i;
         }
         map = (AstMapping *) astPolyMap( 1, 1, sizes[ j ], coeffs, 0, NULL,
                                          " " );
         coeffs = astFree( coeffs );
      } else {
         strcpy( label, "a chain of 120 Mappings" );
         value = 0.5;
         map = (AstMapping *) astShiftMap( 1, &value, " " );
         for( i = 1; i < 120; i++ ) {
            value = i + ( ( i % 2 ) ? 2.0 : 0.5 );
            map2 = ( i % 2 ) ? (AstMapping *) astZoomMap( 1, value, " " )
                             : (AstMapping *) astShiftMap( 1, &value, " " );
            obj = (AstObject *) astCmpMap( map, map2, 1, " " );
            astAnnul( map );
            astAnnul( map2 );
            map = (AstMapping *) obj;
         }
      }
      frm1 = astFrame( 1, "Domain=PIXEL" );
      frm2 = astFrame( 1, "Domain=WORLD" );
      fs = astFrameSet( frm1, " " );
      astAddFrame( fs, AST__BASE, map, frm2 );

      nobj = write_asdf_file( (AstObject *) fs, file, &failed );
      if( nobj != 1 || failed ) {
         printf( "  %s gave %d with%s an error:\n%s", label, nobj,
                 failed ? "" : "out", err_buf );
         stopit( 216, status );
      }

/* Check each line that starts at the left margin. */
      lines = 0;
      fd = ( *status == SAI__OK ) ? fopen( file, "r" ) : NULL;
      while( fd && fgets( line, sizeof( line ), fd ) && *status == SAI__OK ) {
         lines++;
         if( line[ 0 ] != ' ' && line[ 0 ] != '#' && line[ 0 ] != '%' &&
             strncmp( line, "---", 3 ) && strcmp( line, "...\n" ) &&
             strcmp( line, "!core/asdf-1.1.0\n" ) && !root_key( line ) ) {
            printf( "  %s was written with line %d a fragment: %s", label,
                    lines, line );
            stopit( 217, status );
         }
         if( line[ 0 ] == '\n' ) {
            printf( "  %s was written with line %d empty\n", label, lines );
            stopit( 217, status );
         }
      }
      if( fd ) fclose( fd );

      if( *status == SAI__OK ) {
         obj = read_asdf_file( file );
         if( !obj || !astIsAFrameSet( obj ) ) {
            printf( "  %s did not read back as a FrameSet:\n%s", label,
                    err_buf );
            stopit( 218, status );
         } else {
            map2 = astGetMapping( (AstFrameSet *) obj, AST__BASE,
                                  AST__CURRENT );
            astTran1( map, 3, in, 1, out );
            astTran1( map2, 3, in, 1, out2 );
            for( i = 0; i < 3; i++ ) {
               if( fabs( out[ i ] - out2[ i ] ) >
                   1.0E-12*( fabs( out[ i ] ) + 1.0 ) ) {
                  printf( "  %s read back gives %.17g at %g, expected "
                          "%.17g\n", label, out2[ i ], in[ i ], out[ i ] );
                  stopit( 219, status );
                  break;
               }
            }
            astAnnul( map2 );
         }
         if( obj ) astAnnul( obj );
      }

      remove( file );
      astAnnul( fs );
      astAnnul( map );
      astAnnul( frm1 );
      astAnnul( frm2 );
   }
}

/* Return non-zero if "a" and "b" are the same value: equal, or each
   either bad or NaN, which AST takes to mean a bad value. */
static int same_value( double a, double b ){
   return a == b || ( ( a == AST__BAD || isnan( a ) ) &&
                      ( b == AST__BAD || isnan( b ) ) );
}

/* Write FrameSets holding a value in a ShiftMap and in a MatrixMap,
   between plain Frames, for values that test how a number is spelt: bad
   and NaN are written ".nan", the infinities ".inf" and "-.inf", a value
   with an exponent with a decimal point in its mantissa, and -0.0 as 0.0.
   A MatrixMap holds a NaN or an infinity as bad. Each must read back to a
   FrameSet that transforms points as before. Then read a document holding
   the spellings the Python asdf package writes, and the other YAML 1.1
   spellings of NaN and the infinities. */
void test_number_text( int *status ){
   AstFrame *frm1;
   AstFrame *frm2;
   AstFrameSet *fs;
   AstMapping *map;
   AstMapping *map2;
   AstObject *obj;
   char text[ 80 ];
   char label[ 80 ];
   const char *file = "testyamlchan_number_text.asdf";
   double in[ 3 ] = { 0.0, 1.0, -2.0 };
   double in2[ 2 ][ 3 ] = { { 0.0, 1.0, -2.0 }, { 0.5, -0.5, 3.0 } };
   double out[ 3 ];
   double out2[ 3 ];
   double out3[ 2 ][ 3 ];
   double out4[ 2 ][ 3 ];
   double matrix[ 4 ];
   double shifts[ 7 ];
   int failed;
   int i;
   int j;
   int k;
   int matrixmap;
   int nobj;
   int ok;
   struct {
      double value;
      const char *shift;
      const char *matrix;
   } cases[] = {
      { AST__BAD, ".nan", ".nan" },
      { 0.0, ".nan", ".nan" },        /* NaN */
      { 0.0, ".inf", ".nan" },        /* +infinity */
      { 0.0, "-.inf", ".nan" },       /* -infinity */
      { 1.0E20, "1.0e+20", "1.0e+20" },
      { 1.0E-20, "1.0e-20", "1.0e-20" },
      { 1.5E20, "1.5e+20", "1.5e+20" },
      { -0.0, "0.0", "0.0" },
      { 3.0, "3.0", "3.0" }
   };
   const char *document =
      "#ASDF 1.0.0\n"
      "%YAML 1.1\n"
      "%TAG ! tag:stsci.edu:asdf/\n"
      "--- !core/asdf-1.1.0\n"
      "wcs: !<tag:stsci.edu:gwcs/wcs-1.0.0>\n"
      "  name: ''\n"
      "  steps:\n"
      "  - !<tag:stsci.edu:gwcs/step-1.0.0>\n"
      "    frame: !<tag:stsci.edu:gwcs/frame-1.0.0>\n"
      "      name: pixel\n"
      "    transform: !transform/affine-1.2.0\n"
      "      matrix:\n"
      "      - [1.0e+20, 1.0e-20]\n"
      "      - [-0.0, 3.0]\n"
      "      translation: [.nan, .inf]\n"
      "  - !<tag:stsci.edu:gwcs/step-1.0.0>\n"
      "    frame: !<tag:stsci.edu:gwcs/frame-1.0.0>\n"
      "      name: world\n"
      "...\n";
   const char *spellings[] = { ".nan", ".NaN", ".NAN", ".inf", ".Inf",
                               ".INF", "+.inf", "-.inf", "-.Inf", "-.INF",
                               "1e+20", "2E-3", NULL };
   FILE *fd;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   cases[ 1 ].value = nan( "" );
   cases[ 2 ].value = INFINITY;
   cases[ 3 ].value = -INFINITY;

   for( k = 0; k < (int) ( sizeof( cases )/sizeof( cases[ 0 ] ) ) &&
               *status == SAI__OK; k++ ) {
      for( matrixmap = 0; matrixmap < 2 && *status == SAI__OK; matrixmap++ ) {
         if( matrixmap ) {
            sprintf( label, "a MatrixMap holding %s", cases[ k ].shift );
            matrix[ 0 ] = cases[ k ].value;
            matrix[ 1 ] = 1.0;
            matrix[ 2 ] = -1.0;
            matrix[ 3 ] = 2.0;
            map = (AstMapping *) astMatrixMap( 2, 2, 0, matrix, " " );
            sprintf( text, "- [%s, 1.0]\n", cases[ k ].matrix );
         } else {
            sprintf( label, "a ShiftMap of %s", cases[ k ].shift );
            map = (AstMapping *) astShiftMap( 1, &cases[ k ].value, " " );
            sprintf( text, "offset: %s\n", cases[ k ].shift );
         }
         frm1 = astFrame( matrixmap ? 2 : 1, "Domain=PIXEL" );
         frm2 = astFrame( matrixmap ? 2 : 1, "Domain=WORLD" );
         fs = astFrameSet( frm1, " " );
         astAddFrame( fs, AST__BASE, map, frm2 );

         nobj = write_asdf_file( (AstObject *) fs, file, &failed );
         if( nobj != 1 || failed ) {
            printf( "  %s gave %d with%s an error:\n%s", label, nobj,
                    failed ? "" : "out", err_buf );
            stopit( 220, status );
         } else if( !file_contains( file, text ) ) {
            printf( "  %s was not written with \"%s\"\n", label, text );
            stopit( 221, status );
         } else {
            obj = read_asdf_file( file );
            if( !obj || !astIsAFrameSet( obj ) ) {
               printf( "  %s did not read back as a FrameSet:\n%s", label,
                       err_buf );
               stopit( 222, status );
            } else {
               map2 = astGetMapping( (AstFrameSet *) obj, AST__BASE,
                                     AST__CURRENT );
               ok = 1;
               if( matrixmap ) {
                  astTranN( map, 3, 2, 3, (const double *) in2, 1, 2, 3,
                            (double *) out3 );
                  astTranN( map2, 3, 2, 3, (const double *) in2, 1, 2, 3,
                            (double *) out4 );
                  for( i = 0; i < 2; i++ ) {
                     for( j = 0; j < 3; j++ ) {
                        if( !same_value( out3[ i ][ j ], out4[ i ][ j ] ) ) ok = 0;
                     }
                  }
               } else {
                  astTran1( map, 3, in, 1, out );
                  astTran1( map2, 3, in, 1, out2 );
                  for( i = 0; i < 3; i++ ) {
                     if( !same_value( out[ i ], out2[ i ] ) ) ok = 0;
                  }
               }
               if( !ok ) {
                  printf( "  %s read back transforms points differently\n",
                          label );
                  stopit( 223, status );
               }
               astAnnul( map2 );
            }
            if( obj ) astAnnul( obj );
         }

         remove( file );
         astAnnul( fs );
         astAnnul( map );
         astAnnul( frm1 );
         astAnnul( frm2 );
      }
   }

/* A document holding the spellings of the Python asdf package. The
   affine maps (0, 0) to the translation, (.nan, .inf), so to (bad, inf). */
   if( *status == SAI__OK ) {
      fd = fopen( file, "w" );
      if( fd ) {
         fputs( document, fd );
         fclose( fd );
      }
      obj = read_asdf_file( file );
      if( !obj || !astIsAFrameSet( obj ) ) {
         printf( "  The asdf spellings did not read back as a FrameSet:\n%s",
                 err_buf );
         stopit( 224, status );
      } else {
         map2 = astGetMapping( (AstFrameSet *) obj, AST__BASE, AST__CURRENT );
         in2[ 0 ][ 0 ] = 0.0;
         in2[ 1 ][ 0 ] = 0.0;
         in2[ 0 ][ 1 ] = 1.0;
         in2[ 1 ][ 1 ] = 0.0;
         astTranN( map2, 2, 2, 3, (const double *) in2, 1, 2, 3,
                   (double *) out4 );
         if( out4[ 0 ][ 0 ] != AST__BAD || out4[ 1 ][ 0 ] != INFINITY ||
             out4[ 0 ][ 1 ] != AST__BAD || out4[ 1 ][ 1 ] != INFINITY ) {
            printf( "  The asdf spellings read back give (%g, %g) and "
                    "(%g, %g)\n", out4[ 0 ][ 0 ], out4[ 1 ][ 0 ],
                    out4[ 0 ][ 1 ], out4[ 1 ][ 1 ] );
            stopit( 225, status );
         }
         astAnnul( map2 );
      }
      if( obj ) astAnnul( obj );
      remove( file );
   }

/* Each other spelling, as the offset of a shift. */
   for( k = 0; spellings[ k ] && *status == SAI__OK; k++ ) {
      fd = fopen( file, "w" );
      if( fd ) {
         fprintf( fd, "#ASDF 1.0.0\n%%YAML 1.1\n%%TAG ! tag:stsci.edu:asdf/\n"
                  "--- !core/asdf-1.1.0\n"
                  "wcs: !<tag:stsci.edu:gwcs/wcs-1.0.0>\n  name: ''\n"
                  "  steps:\n  - !<tag:stsci.edu:gwcs/step-1.0.0>\n"
                  "    frame: !<tag:stsci.edu:gwcs/frame-1.0.0>\n"
                  "      name: pixel\n"
                  "    transform: !transform/shift-1.2.0\n"
                  "      offset: %s\n"
                  "  - !<tag:stsci.edu:gwcs/step-1.0.0>\n"
                  "    frame: !<tag:stsci.edu:gwcs/frame-1.0.0>\n"
                  "      name: world\n...\n", spellings[ k ] );
         fclose( fd );
      }
      shifts[ 0 ] = 0.0;
      obj = read_asdf_file( file );
      if( !obj || !astIsAFrameSet( obj ) ) {
         printf( "  A shift of %s did not read back as a FrameSet:\n%s",
                 spellings[ k ], err_buf );
         stopit( 226, status );
      } else {
         map2 = astGetMapping( (AstFrameSet *) obj, AST__BASE, AST__CURRENT );
         astTran1( map2, 1, shifts, 1, out );
         ok = ( k < 3 ) ? out[ 0 ] == AST__BAD :
              ( k < 7 ) ? out[ 0 ] == INFINITY :
              ( k < 10 ) ? out[ 0 ] == -INFINITY :
              ( k < 11 ) ? out[ 0 ] == 1.0E20 : out[ 0 ] == 2.0E-3;
         if( !ok ) {
            printf( "  A shift of %s reads back as %.17g\n", spellings[ k ],
                    out[ 0 ] );
            stopit( 227, status );
         }
         astAnnul( map2 );
      }
      if( obj ) astAnnul( obj );
      remove( file );
   }
}

/* Write inverted ZoomMaps of Zoom 4, which scale by 0.25: of one and of
   three inputs alone, which must be written with a factor of 0.25, and of
   one and of two inputs between plain Frames, which must also read back
   to FrameSets that transform points as before in both directions. */
void test_write_zoommap_inverted( int *status ){
   AstFrame *frm1;
   AstFrame *frm2;
   AstFrameSet *fs;
   AstMapping *map;
   AstMapping *map2;
   AstObject *obj;
   AstZoomMap *zm;
   char label[ 60 ];
   const char *file = "testyamlchan_zoommap_inverted.asdf";
   double in[ 3 ] = { 0.5, -1.0, 3.0 };
   double out[ 3 ];
   double out2[ 3 ];
   double back[ 3 ];
   double back2[ 3 ];
   int failed;
   int i;
   int k;
   int nin[ 4 ] = { 1, 3, 1, 2 };
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( k = 0; k < 4 && *status == SAI__OK; k++ ) {
      sprintf( label, "an inverted ZoomMap of %d input%s%s", nin[ k ],
               nin[ k ] > 1 ? "s" : "", k < 2 ? "" : " in a FrameSet" );
      zm = astZoomMap( nin[ k ], 4.0, " " );
      astInvert( zm );
      if( k < 2 ) {
         obj = astClone( zm );
      } else {
         frm1 = astFrame( nin[ k ], "Domain=PIXEL" );
         frm2 = astFrame( nin[ k ], "Domain=WORLD" );
         fs = astFrameSet( frm1, " " );
         astAddFrame( fs, AST__BASE, zm, frm2 );
         obj = (AstObject *) fs;
         astAnnul( frm1 );
         astAnnul( frm2 );
      }

      nobj = write_asdf_file( obj, file, &failed );
      astAnnul( obj );
      if( nobj != 1 || failed ) {
         printf( "  %s gave %d with%s an error:\n%s", label, nobj,
                 failed ? "" : "out", err_buf );
         stopit( 228, status );
      } else if( !file_contains( file, "factor: 0.25\n" ) ||
                 file_contains( file, "factor: 4.0\n" ) ) {
         printf( "  %s was not written with a factor of 0.25\n", label );
         stopit( 229, status );
      } else if( k >= 2 ) {
         obj = read_asdf_file( file );
         if( !obj || !astIsAFrameSet( obj ) ) {
            printf( "  %s did not read back as a FrameSet:\n%s", label,
                    err_buf );
            stopit( 230, status );
         } else {
            map = (AstMapping *) zm;
            map2 = astGetMapping( (AstFrameSet *) obj, AST__BASE,
                                  AST__CURRENT );
            astTranN( map, 1, nin[ k ], 1, in, 1, nin[ k ], 1, out );
            astTranN( map2, 1, nin[ k ], 1, in, 1, nin[ k ], 1, out2 );
            astTranN( map, 1, nin[ k ], 1, in, 0, nin[ k ], 1, back );
            astTranN( map2, 1, nin[ k ], 1, in, 0, nin[ k ], 1, back2 );
            for( i = 0; i < nin[ k ]; i++ ) {
               if( out[ i ] != out2[ i ] || back[ i ] != back2[ i ] ) {
                  printf( "  %s read back gives %g and %g on axis %d, "
                          "expected %g and %g\n", label, out2[ i ],
                          back2[ i ], i + 1, out[ i ], back[ i ] );
                  stopit( 231, status );
                  break;
               }
            }
            astAnnul( map2 );
         }
         if( obj ) astAnnul( obj );
      }

      remove( file );
      astAnnul( zm );
   }
}

/* Read documents holding a shift whose offset is a hexadecimal number:
   with a fraction, which is a floating point value, and without, which
   is an integer even if one of its digits is an "e". */
void test_hex_number( int *status ){
   AstMapping *map;
   AstObject *obj;
   FILE *fd;
   const char *file = "testyamlchan_hex_number.asdf";
   const char *texts[] = { "0x1.8p0", "0x1.8", "0x10", "0x1e" };
   double expect[] = { 1.5, 1.5, 16.0, 30.0 };
   double in;
   double out;
   int k;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( k = 0; k < 4 && *status == SAI__OK; k++ ) {
      fd = fopen( file, "w" );
      if( fd ) {
         fprintf( fd, "#ASDF 1.0.0\n%%YAML 1.1\n%%TAG ! tag:stsci.edu:asdf/\n"
                  "--- !core/asdf-1.1.0\n"
                  "wcs: !<tag:stsci.edu:gwcs/wcs-1.0.0>\n  name: ''\n"
                  "  steps:\n  - !<tag:stsci.edu:gwcs/step-1.0.0>\n"
                  "    frame: !<tag:stsci.edu:gwcs/frame-1.0.0>\n"
                  "      name: pixel\n"
                  "    transform: !transform/shift-1.2.0\n"
                  "      offset: %s\n"
                  "  - !<tag:stsci.edu:gwcs/step-1.0.0>\n"
                  "    frame: !<tag:stsci.edu:gwcs/frame-1.0.0>\n"
                  "      name: world\n...\n", texts[ k ] );
         fclose( fd );
      }
      obj = read_asdf_file( file );
      if( !obj || !astIsAFrameSet( obj ) ) {
         printf( "  A shift of %s did not read back as a FrameSet:\n%s",
                 texts[ k ], err_buf );
         stopit( 232, status );
      } else {
         map = astGetMapping( (AstFrameSet *) obj, AST__BASE, AST__CURRENT );
         in = 0.0;
         astTran1( map, 1, &in, 1, &out );
         astAnnul( map );
         if( out != expect[ k ] ) {
            printf( "  A shift of %s reads back as %.17g, expected %g\n",
                    texts[ k ], out, expect[ k ] );
            stopit( 233, status );
         }
      }
      if( obj ) astAnnul( obj );
      remove( file );
   }
}

/* Read documents whose world frame is named by a quoted YAML spelling of
   NaN or of infinity, which is a string, and must name the Frame as
   written. A plain spelling is a number. */
void test_quoted_special( int *status ){
   AstFrame *frm;
   AstObject *obj;
   FILE *fd;
   const char *file = "testyamlchan_quoted_special.asdf";
   const char *texts[] = { "'.nan'", "\".inf\"", "'-.Inf'" };
   const char *expect[] = { ".NAN", ".INF", "-.INF" };
   const char *domain;
   int k;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( k = 0; k < 3 && *status == SAI__OK; k++ ) {
      fd = fopen( file, "w" );
      if( fd ) {
         fprintf( fd, "#ASDF 1.0.0\n%%YAML 1.1\n%%TAG ! tag:stsci.edu:asdf/\n"
                  "--- !core/asdf-1.1.0\n"
                  "wcs: !<tag:stsci.edu:gwcs/wcs-1.0.0>\n  name: ''\n"
                  "  steps:\n  - !<tag:stsci.edu:gwcs/step-1.0.0>\n"
                  "    frame: !<tag:stsci.edu:gwcs/frame-1.0.0>\n"
                  "      name: pixel\n"
                  "    transform: !transform/shift-1.2.0\n"
                  "      offset: 1.0\n"
                  "  - !<tag:stsci.edu:gwcs/step-1.0.0>\n"
                  "    frame: !<tag:stsci.edu:gwcs/frame-1.0.0>\n"
                  "      name: %s\n...\n", texts[ k ] );
         fclose( fd );
      }
      obj = read_asdf_file( file );
      if( !obj || !astIsAFrameSet( obj ) ) {
         printf( "  A frame named %s did not read back as a FrameSet:\n%s",
                 texts[ k ], err_buf );
         stopit( 234, status );
      } else {
         frm = astGetFrame( (AstFrameSet *) obj, AST__CURRENT );
         domain = astGetC( frm, "Domain" );
         if( !domain || strcmp( domain, expect[ k ] ) ) {
            printf( "  A frame named %s reads back with Domain \"%s\", "
                    "expected \"%s\"\n", texts[ k ], domain ? domain : "",
                    expect[ k ] );
            stopit( 235, status );
         }
         astAnnul( frm );
      }
      if( obj ) astAnnul( obj );
      remove( file );
   }
}

/* Write inverted ZoomMaps whose Zoom attribute is within the tolerances
   that mark a conversion from radians to degrees (Zoom AST__DR2D) and
   from degrees to radians (Zoom AST__DD2R), though not equal to them.
   Each must be named as the reverse conversion, since it is inverted. */
void test_write_zoommap_angle_name( int *status ){
   AstZoomMap *zm;
   const char *file = "testyamlchan_zoommap_angle_name.asdf";
   double zoom[ 2 ];
   const char *expect[ 2 ] = { "name: AST__DD2R\n", "name: AST__DR2D\n" };
   int failed;
   int k;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   zoom[ 0 ] = AST__DR2D + 5.0E-9;
   zoom[ 1 ] = AST__DD2R + 5.0E-13;

   for( k = 0; k < 2 && *status == SAI__OK; k++ ) {
      zm = astZoomMap( 1, zoom[ k ], " " );
      astInvert( zm );
      nobj = write_asdf_file( (AstObject *) zm, file, &failed );
      if( nobj != 1 || failed ) {
         printf( "  An inverted ZoomMap of Zoom %.17g gave %d with%s an "
                 "error:\n%s", zoom[ k ], nobj, failed ? "" : "out", err_buf );
         stopit( 236, status );
      } else if( !file_contains( file, expect[ k ] ) ) {
         printf( "  An inverted ZoomMap of Zoom %.17g was not written with "
                 "\"%s\"\n", zoom[ k ], expect[ k ] );
         stopit( 237, status );
      }
      remove( file );
      astAnnul( zm );
   }
}

/* Copy a YamlChan that has read a document, delete the copy, and read
   with the original again. The copy must not share the buffers and the
   cache the original holds, which deleting the copy would free. */
void test_copy_yamlchan( int *status ){
   AstObject *obj;
   AstYamlChan *ch;
   AstYamlChan *copy;
   int k;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   ch = astYamlChan( NULL, NULL, " " );
   for( k = 0; k < 2 && *status == SAI__OK; k++ ) {
      astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/imaging_wcs.asdf",
              fixture_dir() );
      obj = astRead( ch );
      if( !obj || !astOK ) {
         printf( "  Read %d of a YamlChan whose copy was deleted failed\n",
                 k + 1 );
         stopit( 238, status );
      }
      if( obj ) astAnnul( obj );
      copy = astCopy( ch );
      astAnnul( copy );
   }
   astAnnul( ch );
   if( !astOK ) {
      printf( "  Deleting a YamlChan whose copy was deleted failed\n" );
      stopit( 239, status );
   }
}

/* Write a PermMap that passes on the second of two inputs as its one
   output. The ASDF remap_axes transform it becomes must hold its mapping
   as a sequence of one index, which the schema requires, not as a
   scalar. */
void test_write_remap_axes_one_output( int *status ){
   AstPermMap *pm;
   const char *file = "testyamlchan_remap_axes_one_output.asdf";
   int failed;
   int inperm[ 2 ] = { 0, 1 };
   int nobj;
   int outperm[ 1 ] = { 2 };

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   pm = astPermMap( 2, inperm, 1, outperm, NULL, " " );
   nobj = write_asdf_file( (AstObject *) pm, file, &failed );
   if( nobj != 1 || failed ) {
      printf( "  A PermMap of one output gave %d with%s an error:\n%s",
              nobj, failed ? "" : "out", err_buf );
      stopit( 240, status );
   } else if( !file_contains( file, "mapping: [1]\n" ) ||
              file_contains( file, "mapping: 1\n" ) ) {
      printf( "  A PermMap of one output was not written with "
              "\"mapping: [1]\"\n" );
      stopit( 241, status );
   }
   remove( file );
   astAnnul( pm );
}

/* Write FrameSets holding PermMaps that give some outputs constant values,
   in each arrangement: one constant and several, first, last and between
   inputs, more outputs than inputs and fewer, all outputs constant, an
   output beyond the last input, a single constant output of three inputs,
   inputs with and without an inperm array, an inverse that gives some
   inputs bad values, and inverted. Each must be written as a transform
   of as many inputs and outputs as the PermMap has, and read back to a
   FrameSet that transforms points as the PermMap does in both
   directions. */
void test_write_permmap_constants( int *status ){
   AstFrame *frm1;
   AstFrame *frm2;
   AstFrameSet *fs;
   AstMapping *map2;
   AstObject *obj;
   AstPermMap *pm;
   const char *file = "testyamlchan_permmap_constants.asdf";
   double c[ 2 ] = { 7.5, -1.25 };
   double in[ 3*4 ];
   double out[ 4*4 ];
   double out2[ 4*4 ];
   int failed;
   int i;
   int k;
   int nin;
   int nobj;
   int nout;
   int ok;
   struct {
      const char *label;
      int nin;
      int inperm[ 4 ];
      int nout;
      int outperm[ 4 ];
      int useinperm;
      int invert;
   } cases[] = {
      { "one constant", 2, { 3, 1 }, 3, { 2, -1, 1 }, 1, 0 },
      { "constants between inputs", 2, { 2, 4 }, 4, { -2, 1, -1, 2 }, 1, 0 },
      { "constants first", 2, { 3, 4 }, 4, { -1, -2, 1, 2 }, 1, 0 },
      { "constants last", 2, { 1, 2 }, 4, { 1, 2, -2, -1 }, 1, 0 },
      { "no inperm", 2, { 0 }, 3, { 2, 1, -1 }, 0, 0 },
      { "more outputs than inputs", 1, { 2 }, 3, { -1, 1, -2 }, 1, 0 },
      { "fewer outputs than inputs", 3, { -2, 2, -1 }, 2, { -1, 2 }, 1, 0 },
      { "all constant", 2, { -1, -2 }, 2, { -2, -1 }, 1, 0 },
      { "an output beyond the inputs", 1, { 1 }, 2, { 1, 3 }, 1, 0 },
      { "one constant of three inputs", 3, { -2, -2, -2 }, 1, { -1 }, 1, 0 },
      { "bad inverse", 2, { 9, 1 }, 3, { 2, -1, 1 }, 1, 0 },
      { "inverted", 2, { 2, 4 }, 4, { -2, 1, -1, 2 }, 1, 1 },
      { "inverted, fewer outputs", 3, { -2, 2, -1 }, 2, { -1, 2 }, 1, 1 },
   };

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 3*4; i++ ) in[ i ] = 0.5*i - 1.75;

   for( k = 0; k < (int) ( sizeof( cases )/sizeof( cases[ 0 ] ) ) &&
               *status == SAI__OK; k++ ) {
      pm = astPermMap( cases[ k ].nin,
                       cases[ k ].useinperm ? cases[ k ].inperm : NULL,
                       cases[ k ].nout, cases[ k ].outperm, c, " " );
      if( cases[ k ].invert ) astInvert( pm );
      nin = astGetI( pm, "Nin" );
      nout = astGetI( pm, "Nout" );
      frm1 = astFrame( nin, "Domain=PIXEL" );
      frm2 = astFrame( nout, "Domain=WORLD" );
      fs = astFrameSet( frm1, " " );
      astAddFrame( fs, AST__BASE, pm, frm2 );

      nobj = write_asdf_file( (AstObject *) fs, file, &failed );
      if( nobj != 1 || failed ) {
         printf( "  A PermMap with %s gave %d with%s an error:\n%s",
                 cases[ k ].label, nobj, failed ? "" : "out", err_buf );
         stopit( 242, status );
      } else {
         obj = read_asdf_file( file );
         if( !obj || !astIsAFrameSet( obj ) ) {
            printf( "  A PermMap with %s did not read back as a "
                    "FrameSet:\n%s", cases[ k ].label, err_buf );
            stopit( 243, status );
         } else {
            map2 = astGetMapping( (AstFrameSet *) obj, AST__BASE,
                                  AST__CURRENT );
            ok = astGetI( map2, "Nin" ) == nin &&
                 astGetI( map2, "Nout" ) == nout;
            if( ok ) {
               astTranN( pm, 3, nin, 3, in, 1,
                         nout, 4, out );
               astTranN( map2, 3, nin, 3, in, 1,
                         nout, 4, out2 );
               for( i = 0; i < 4*nout; i++ ) {
                  if( i % 4 < 3 && !same_value( out[ i ], out2[ i ] ) ) ok = 0;
               }
               astTranN( pm, 3, nout, 3, in, 0,
                         nin, 4, out );
               astTranN( map2, 3, nout, 3, in, 0,
                         nin, 4, out2 );
               for( i = 0; i < 4*nin; i++ ) {
                  if( i % 4 < 3 && !same_value( out[ i ], out2[ i ] ) ) ok = 0;
               }
            }
            if( !ok ) {
               printf( "  A PermMap with %s read back transforms points "
                       "differently\n", cases[ k ].label );
               stopit( 244, status );
            }
            astAnnul( map2 );
         }
         if( obj ) astAnnul( obj );
      }

      remove( file );
      astAnnul( fs );
      astAnnul( pm );
      astAnnul( frm1 );
      astAnnul( frm2 );
   }

/* A PermMap with no inputs has no input to feed its constant outputs
   through an ASDF transform, so it is not written, without an error. */
   if( *status == SAI__OK ) {
      pm = astPermMap( 0, NULL, 2, cases[ 7 ].outperm, c, " " );
      nobj = write_asdf_file( (AstObject *) pm, file, &failed );
      if( nobj != 0 || failed ) {
         printf( "  A PermMap with no inputs gave %d with%s an error:\n%s",
                 nobj, failed ? "" : "out", err_buf );
         stopit( 245, status );
      }
      remove( file );
      astAnnul( pm );
   }
}

/* A two-axis divide of the form the writer recognises: a PermMap that
   copies its two inputs to four outputs, "a" and "b" in parallel, a
   PermMap that interleaves their outputs, and two MathMaps "q=p/r" in
   parallel. "a" and "b" are annulled.

   "hide" makes the direction of an operand one that its own Invert
   attribute does not show: 1 has the parallel CmpMap use "a" inverted
   while "a" is left uninverted, 2 does the same with "b", and 3 has the
   chain use the parallel CmpMap inverted while it is left uninverted. */
static AstMapping *divide_of( AstMapping *a, AstMapping *b, int hide ){
   AstMapping *abmap;
   AstMapping *divmap;
   AstMapping *forkmap;
   AstMapping *intrlvmap;
   AstMapping *mm1;
   AstMapping *mm2;
   AstMapping *result;
   AstMapping *t1;
   AstMapping *t2;
   const char *fwd[ 1 ] = { "q=p/r" };
   const char *inv[ 2 ] = { "p", "r" };
   int fork_perm[ 4 ] = { 1, 2, 1, 2 };
   int intrlv_perm[ 4 ] = { 1, 3, 2, 4 };

   forkmap = (AstMapping *) astPermMap( 2, NULL, 4, fork_perm, NULL, " " );
   if( hide == 1 ) astInvert( a );
   if( hide == 2 ) astInvert( b );
   abmap = (AstMapping *) astCmpMap( a, b, 0, " " );
   if( hide == 1 ) astInvert( a );
   if( hide == 2 ) astInvert( b );
   if( hide == 3 ) astInvert( abmap );
   intrlvmap = (AstMapping *) astPermMap( 4, intrlv_perm, 4, intrlv_perm,
                                          NULL, " " );
   mm1 = (AstMapping *) astMathMap( 2, 1, 1, fwd, 2, inv,
                                    "SimpFI=0,SimpIF=0" );
   mm2 = (AstMapping *) astMathMap( 2, 1, 1, fwd, 2, inv,
                                    "SimpFI=0,SimpIF=0" );
   divmap = (AstMapping *) astCmpMap( mm1, mm2, 0, " " );
   t1 = (AstMapping *) astCmpMap( forkmap, abmap, 1, " " );
   if( hide == 3 ) astInvert( abmap );
   t2 = (AstMapping *) astCmpMap( t1, intrlvmap, 1, " " );
   result = (AstMapping *) astCmpMap( t2, divmap, 1, " " );
   astAnnul( a );
   astAnnul( b );
   astAnnul( forkmap );
   astAnnul( abmap );
   astAnnul( intrlvmap );
   astAnnul( mm1 );
   astAnnul( mm2 );
   astAnnul( divmap );
   astAnnul( t1 );
   astAnnul( t2 );
   return result;
}

/* Two LutMaps in parallel, a two-axis Mapping with no ASDF form. */
static AstMapping *lut_pair( void ){
   AstMapping *lut1;
   AstMapping *lut2;
   AstMapping *result;
   double lut[ 3 ] = { 1.0, 2.0, 4.0 };

   lut1 = (AstMapping *) astLutMap( 3, lut, 1.0, 1.0, " " );
   lut2 = (AstMapping *) astLutMap( 3, lut, 1.0, 1.0, " " );
   result = (AstMapping *) astCmpMap( lut1, lut2, 0, " " );
   astAnnul( lut1 );
   astAnnul( lut2 );
   return result;
}

/* Write a FrameSet whose Mapping is a divide with a numerator, and then
   one with a denominator, that has no ASDF form. Since a divide cannot
   be written without both, nothing must be written, and astWrite must
   return 0 without an error. */
void test_write_divide_unwritable_operand( int *status ){
   AstFrame *frm1;
   AstFrame *frm2;
   AstFrameSet *fs;
   AstMapping *map;
   const char *file = "testyamlchan_divide_unwritable.asdf";
   double shift[ 2 ] = { 3.0, 5.0 };
   int failed;
   int k;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( k = 0; k < 2 && *status == SAI__OK; k++ ) {
      if( k == 0 ) {
         map = divide_of( lut_pair(),
                          (AstMapping *) astShiftMap( 2, shift, " " ), 0 );
      } else {
         map = divide_of( (AstMapping *) astZoomMap( 2, 2.0, " " ),
                          lut_pair(), 0 );
      }
      frm1 = astFrame( 2, "Domain=PIXEL" );
      frm2 = astFrame( 2, "Domain=WORLD" );
      fs = astFrameSet( frm1, " " );
      astAddFrame( fs, AST__BASE, map, frm2 );

      nobj = write_asdf_file( (AstObject *) fs, file, &failed );
      if( nobj != 0 || failed || file_contains( file, "ASDF" ) ) {
         printf( "  A divide with an unwritable %s gave %d with%s an "
                 "error:\n%s", k ? "denominator" : "numerator", nobj,
                 failed ? "" : "out", err_buf );
         stopit( 246, status );
      }

      remove( file );
      astAnnul( fs );
      astAnnul( map );
      astAnnul( frm1 );
      astAnnul( frm2 );
   }
}

/* Write a TranMap whose forward transformation is a divide and whose
   inverse transformation has no ASDF form, alone and as the Mapping of a
   FrameSet. The divide would be written with the inverse as its
   "inverse" property, which cannot be written, so nothing must be
   written, and astWrite must return 0 without an error. */
void test_write_divide_unwritable_inverse( int *status ){
   AstFrame *frm1;
   AstFrame *frm2;
   AstFrameSet *fs;
   AstMapping *div;
   AstMapping *inv;
   AstObject *obj;
   AstTranMap *map;
   const char *file = "testyamlchan_divide_inverse.asdf";
   double shift[ 2 ] = { 3.0, 5.0 };
   int failed;
   int k;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   div = divide_of( (AstMapping *) astZoomMap( 2, 2.0, " " ),
                    (AstMapping *) astShiftMap( 2, shift, " " ), 0 );
   inv = lut_pair();
   astInvert( inv );
   map = astTranMap( div, inv, " " );
   frm1 = astFrame( 2, "Domain=PIXEL" );
   frm2 = astFrame( 2, "Domain=WORLD" );
   fs = astFrameSet( frm1, " " );
   astAddFrame( fs, AST__BASE, map, frm2 );

   for( k = 0; k < 2 && *status == SAI__OK; k++ ) {
      obj = k ? (AstObject *) fs : (AstObject *) map;
      nobj = write_asdf_file( obj, file, &failed );
      if( nobj != 0 || failed || file_contains( file, "ASDF" ) ) {
         printf( "  A divide with an unwritable inverse, written %s, gave "
                 "%d with%s an error:\n%s", k ? "in a FrameSet" : "alone",
                 nobj, failed ? "" : "out", err_buf );
         stopit( 247, status );
      }
      remove( file );
   }

   astAnnul( fs );
   astAnnul( map );
   astAnnul( div );
   astAnnul( inv );
   astAnnul( frm1 );
   astAnnul( frm2 );
}

/* Write FrameSets whose Mapping is a divide with an operand used in a
   direction that its own Invert attribute does not show: the numerator,
   the denominator, and the parallel CmpMap holding both. Each must read
   back as a FrameSet that transforms points as before. */
void test_write_divide_hidden_inversion( int *status ){
   AstFrame *frm1;
   AstFrame *frm2;
   AstFrameSet *fs;
   AstMapping *map;
   AstMapping *map2;
   AstObject *obj;
   char label[ 80 ];
   const char *file = "testyamlchan_divide_hidden.asdf";
   double shift[ 2 ] = { 3.0, 5.0 };
   int failed;
   int hide;
   int nobj;
   static const char *what[] = { "", "the numerator", "the denominator",
                                 "both operands" };

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( hide = 1; hide <= 3 && *status == SAI__OK; hide++ ) {
      map = divide_of( (AstMapping *) astZoomMap( 2, 2.0, " " ),
                       (AstMapping *) astShiftMap( 2, shift, " " ), hide );
      frm1 = astFrame( 2, "Domain=PIXEL" );
      frm2 = astFrame( 2, "Domain=WORLD" );
      fs = astFrameSet( frm1, " " );
      astAddFrame( fs, AST__BASE, map, frm2 );

      nobj = write_asdf_file( (AstObject *) fs, file, &failed );
      if( nobj != 1 || failed ) {
         printf( "  A divide with a hidden inversion of %s gave %d "
                 "with%s an error:\n%s", what[ hide ], nobj,
                 failed ? "" : "out", err_buf );
         stopit( 248, status );
      } else {
         obj = read_asdf_file( file );
         if( !obj || !astIsAFrameSet( obj ) ) {
            printf( "  A divide with a hidden inversion of %s did not "
                    "read back as a FrameSet:\n%s", what[ hide ], err_buf );
            stopit( 249, status );
         } else {
            map2 = astGetMapping( (AstFrameSet *) obj, AST__BASE,
                                  AST__CURRENT );
            snprintf( label, sizeof( label ), "A divide with a hidden "
                      "inversion of %s", what[ hide ] );
            check_same_tran( map, map2, 2, 0, 1.0E-12, label, 250, status );
            astAnnul( map2 );
         }
         if( obj ) astAnnul( obj );
      }

      remove( file );
      astAnnul( fs );
      astAnnul( map );
      astAnnul( frm1 );
      astAnnul( frm2 );
   }
}

/* Read back a written divide, which carries a summary of the divide, and
   write it inverted, alone and as the Mapping of a FrameSet. An ASDF
   divide has no inverse, so nothing must be written, and astWrite must
   return 0 without an error. */
void test_write_divide_inverted( int *status ){
   AstFrame *frm1;
   AstFrame *frm2;
   AstFrameSet *fs;
   AstFrameSet *fs2;
   AstMapping *map;
   AstMapping *map2;
   AstObject *obj;
   const char *file = "testyamlchan_divide_inverted.asdf";
   double shift[ 2 ] = { 3.0, 5.0 };
   int failed;
   int k;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   map = divide_of( (AstMapping *) astZoomMap( 2, 2.0, " " ),
                    (AstMapping *) astShiftMap( 2, shift, " " ), 0 );
   frm1 = astFrame( 2, "Domain=PIXEL" );
   frm2 = astFrame( 2, "Domain=WORLD" );
   fs = astFrameSet( frm1, " " );
   astAddFrame( fs, AST__BASE, map, frm2 );
   nobj = write_asdf_file( (AstObject *) fs, file, &failed );
   obj = ( nobj == 1 && !failed ) ? read_asdf_file( file ) : NULL;
   remove( file );
   if( !obj || !astIsAFrameSet( obj ) ) {
      printf( "  A divide did not read back as a FrameSet:\n%s", err_buf );
      stopit( 251, status );
   } else {
      map2 = astGetMapping( (AstFrameSet *) obj, AST__BASE, AST__CURRENT );
      astInvert( map2 );
      fs2 = astFrameSet( frm2, " " );
      astAddFrame( fs2, AST__BASE, map2, frm1 );
      for( k = 0; k < 2 && *status == SAI__OK; k++ ) {
         nobj = write_asdf_file( k ? (AstObject *) fs2 : (AstObject *) map2,
                                 file, &failed );
         if( nobj != 0 || failed || file_contains( file, "ASDF" ) ) {
            printf( "  An inverted divide, written %s, gave %d with%s an "
                    "error:\n%s", k ? "in a FrameSet" : "alone", nobj,
                    failed ? "" : "out", err_buf );
            stopit( 252, status );
         }
         remove( file );
      }
      astAnnul( fs2 );
      astAnnul( map2 );
   }

   if( obj ) astAnnul( obj );
   astAnnul( fs );
   astAnnul( map );
   astAnnul( frm1 );
   astAnnul( frm2 );
}

/* Write an inverted MatrixMap whose matrix is singular, so that it has
   no inverse matrix: alone, as the Mapping of a FrameSet, and as the
   matrix of an affine (followed by a ShiftMap) in a FrameSet. The
   transformation it would be written with is not defined, so nothing
   must be written, and astWrite must return 0 without an error. The
   same shapes made from a matrix that is not singular must be written
   with the inverse matrix, and those in a FrameSet must read back to
   the same transformation. */
void test_write_matrixmap_singular_inverted( int *status ){
   AstFrame *frm1;
   AstFrame *frm2;
   AstFrameSet *fs;
   AstMapping *map;
   AstMapping *map2;
   AstMatrixMap *mm;
   AstObject *obj;
   char label[ 80 ];
   const char *file = "testyamlchan_matrixmap_singular.asdf";
   double regular[ 4 ] = { 1.0, 2.0, 3.0, 4.0 };
   double shift[ 2 ] = { 3.0, 5.0 };
   double singular[ 4 ] = { 1.0, 2.0, 2.0, 4.0 };
   int failed;
   int k;
   int nobj;
   int sing;
   static const char *what[] = { "alone", "in a FrameSet",
                                 "as an affine in a FrameSet" };

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( sing = 1; sing >= 0 && *status == SAI__OK; sing-- ) {
      for( k = 0; k < 3 && *status == SAI__OK; k++ ) {
         mm = astMatrixMap( 2, 2, 0, sing ? singular : regular, " " );
         astInvert( mm );
         if( k == 2 ) {
            map = (AstMapping *) astCmpMap( mm, astShiftMap( 2, shift, " " ),
                                            1, " " );
         } else {
            map = (AstMapping *) astClone( mm );
         }
         frm1 = astFrame( 2, "Domain=PIXEL" );
         frm2 = astFrame( 2, "Domain=WORLD" );
         fs = astFrameSet( frm1, " " );
         astAddFrame( fs, AST__BASE, map, frm2 );

         nobj = write_asdf_file( k ? (AstObject *) fs : (AstObject *) map,
                                 file, &failed );
         if( sing ) {
            if( nobj != 0 || failed || file_contains( file, "ASDF" ) ) {
               printf( "  An inverted singular MatrixMap, written %s, gave "
                       "%d with%s an error:\n%s", what[ k ], nobj,
                       failed ? "" : "out", err_buf );
               stopit( 253, status );
            }
         } else if( nobj != 1 || failed ) {
            printf( "  An inverted MatrixMap, written %s, gave %d with%s "
                    "an error:\n%s", what[ k ], nobj, failed ? "" : "out",
                    err_buf );
            stopit( 254, status );
         } else if( k ) {
            obj = read_asdf_file( file );
            if( !obj || !astIsAFrameSet( obj ) ) {
               printf( "  An inverted MatrixMap, written %s, did not read "
                       "back as a FrameSet:\n%s", what[ k ], err_buf );
               stopit( 255, status );
            } else {
               map2 = astGetMapping( (AstFrameSet *) obj, AST__BASE,
                                     AST__CURRENT );
               snprintf( label, sizeof( label ), "An inverted MatrixMap "
                         "written %s", what[ k ] );
               check_same_tran( map, map2, 2, 1, 1.0E-12, label, 256,
                                status );
               astAnnul( map2 );
            }
            if( obj ) astAnnul( obj );
         }

         remove( file );
         astAnnul( fs );
         astAnnul( map );
         astAnnul( mm );
         astAnnul( frm1 );
         astAnnul( frm2 );
      }
   }
}

/* Return the number of times the supplied string occurs in the named
   file, once its flow sequences are each on one line. */
static int file_count( const char *path, const char *needle ){
   char *buf;
   char *p;
   int result = 0;

   buf = flow_text( path );
   if( buf ) {
      for( p = strstr( buf, needle ); p; p = strstr( p + 1, needle ) ) {
         result++;
      }
      buf = astFree( buf );
   }
   return result;
}

/* Return non-zero if the named file holds, "copies" times each, the
   Symbol "s<i>" and the Label "l<i>" of every axis i of a Frame of "nax"
   axes, as items of the axes_names and axis_physical_types sequences,
   and the unit "m" of each axis. */
static int file_has_axes( const char *path, int nax, int copies ){
   char item[ 20 ];
   int i;

   for( i = 1; i <= nax; i++ ) {
      snprintf( item, sizeof( item ), "%cs%d%c", i == 1 ? '[' : ' ', i,
                i < nax ? ',' : ']' );
      if( file_count( path, item ) != copies ) return 0;
      snprintf( item, sizeof( item ), "'l%d'", i );
      if( file_count( path, item ) != copies ) return 0;
   }
   return file_count( path, "!unit/unit-1.0.0 m" ) == nax*copies;
}

/* Write a Frame of 11 and of 15 axes, each with a Symbol, Unit and Label
   set on every axis, alone and as both Frames of a FrameSet. Every axis
   must be written, and the FrameSet must read back with every axis
   property and the ShiftMap between the Frames. */
void test_write_frame_many_axes( int *status ){
   AstFrame *frm1;
   AstFrame *frm2;
   AstFrameSet *fs;
   AstObject *obj;
   char attr[ 100 ];
   char value[ 20 ];
   const char *file = "testyamlchan_frame_many_axes.asdf";
   double in[ 15 ];
   double out[ 15 ];
   double shift[ 15 ];
   int failed;
   int i;
   int iframe;
   int infs;
   int ok;
   int n;
   int nax;
   int nobj;
   static const int naxes[] = { 11, 15 };

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( n = 0; n < 2 && *status == SAI__OK; n++ ) {
      nax = naxes[ n ];
      frm1 = astFrame( nax, "Domain=PIXEL" );
      frm2 = astFrame( nax, "Domain=WORLD" );
      for( i = 1; i <= nax; i++ ) {
         snprintf( attr, sizeof( attr ), "Symbol(%d)=s%d,Unit(%d)=m,"
                   "Label(%d)=l%d", i, i, i, i, i );
         astSet( frm1, "%s", attr );
         astSet( frm2, "%s", attr );
         shift[ i - 1 ] = i;
      }
      fs = astFrameSet( frm1, " " );
      astAddFrame( fs, AST__BASE, astShiftMap( nax, shift, " " ), frm2 );

      for( infs = 0; infs < 2 && *status == SAI__OK; infs++ ) {
         nobj = write_asdf_file( infs ? (AstObject *) fs : (AstObject *) frm1,
                                 file, &failed );
         if( nobj != 1 || failed || !file_has_axes( file, nax, infs + 1 ) ) {
            printf( "  A Frame of %d axes, written %s, gave %d with%s an "
                    "error, or did not write every axis:\n%s", nax,
                    infs ? "in a FrameSet" : "alone", nobj,
                    failed ? "" : "out", err_buf );
            stopit( 258, status );
         } else if( infs ) {
            obj = read_asdf_file( file );
            ok = ( obj && astIsAFrameSet( obj ) &&
                   astGetI( obj, "Nframe" ) == 2 &&
                   astGetI( obj, "Nin" ) == nax &&
                   astGetI( obj, "Nout" ) == nax );
            for( iframe = 1; iframe <= 2 && ok; iframe++ ) {
               astSetI( obj, "Current", iframe );
               for( i = 1; i <= nax && ok; i++ ) {
                  snprintf( attr, sizeof( attr ), "Symbol(%d)", i );
                  snprintf( value, sizeof( value ), "s%d", i );
                  ok = !strcmp( astGetC( obj, attr ), value );
                  snprintf( attr, sizeof( attr ), "Label(%d)", i );
                  snprintf( value, sizeof( value ), "l%d", i );
                  ok = ok && !strcmp( astGetC( obj, attr ), value );
                  snprintf( attr, sizeof( attr ), "Unit(%d)", i );
                  ok = ok && !strcmp( astGetC( obj, attr ), "m" );
               }
            }
            if( ok ) {
               for( i = 0; i < nax; i++ ) in[ i ] = 0.5*i;
               astTranN( obj, 1, nax, 1, in, 0, nax, 1, out );
               for( i = 0; i < nax && ok; i++ ) {
                  ok = ( fabs( out[ i ] - ( 0.5*i - i - 1.0 ) ) < 1.0E-12 );
               }
            }
            if( !ok ) {
               printf( "  A FrameSet of %d-axis Frames was not read back "
                       "with every axis:\n%s", nax, err_buf );
               stopit( 259, status );
            }
            if( obj ) astAnnul( obj );
         }
         remove( file );
      }

      astAnnul( fs );
      astAnnul( frm1 );
      astAnnul( frm2 );
   }
}

/* Write a parallel CmpMap of a MatrixMap of two inputs and three outputs
   and a ShiftMap of two axes. A MatrixMap and a ShiftMap in parallel are
   not an affine, so the write must not try to join them into one (which
   reports an error, as they cannot be joined in series), and as the
   MatrixMap cannot be written, it must write nothing, without an
   error. */
void test_write_cmpmap_pattern_error( int *status ){
   AstMapping *map;
   const char *file = "testyamlchan_cmpmap_pattern_error.asdf";
   double m6[ 6 ] = { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0 };
   double shift[ 2 ] = { 3.0, 5.0 };
   int failed;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   map = (AstMapping *) astCmpMap( astMatrixMap( 2, 3, 0, m6, " " ),
                                   astShiftMap( 2, shift, " " ), 0, " " );
   nobj = write_asdf_file( (AstObject *) map, file, &failed );
   if( nobj != 0 || failed || file_contains( file, "ASDF" ) ) {
      printf( "  A parallel CmpMap of a 2-to-3 MatrixMap and a ShiftMap gave "
              "%d with%s an error:\n%s", nobj, failed ? "" : "out", err_buf );
      stopit( 260, status );
   }
   remove( file );
   astAnnul( map );
}

/* Write the FrameSet "fs" to the ASDF file "file", read it back and
   check that the Mapping from its base Frame to its current Frame
   transforms points as that of "fs" does, in each direction that "fs"
   defines. The stopit codes "code" to "code" + 3 are used. */
static void check_written_fs( AstFrameSet *fs, const char *file,
                              const char *label, int code, int *status ){
   AstMapping *map;
   AstMapping *map2;
   AstObject *obj;
   double in[ 8 ][ 3 ];
   double out[ 2 ][ 8 ][ 3 ];
   int dir;
   int failed;
   int i;
   int j;
   int k;
   int nin;
   int nobj;
   int nout;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   nobj = write_asdf_file( (AstObject *) fs, file, &failed );
   if( nobj != 1 || failed ) {
      printf( "  %s gave %d with%s an error:\n%s", label, nobj,
              failed ? "" : "out", err_buf );
      stopit( code, status );
   } else {
      obj = read_asdf_file( file );
      if( !obj || !astIsAFrameSet( obj ) ) {
         printf( "  %s did not read back as a FrameSet:\n%s", label,
                 err_buf );
         stopit( code + 1, status );
      } else {
         map = astGetMapping( fs, AST__BASE, AST__CURRENT );
         map2 = astGetMapping( (AstFrameSet *) obj, AST__BASE,
                               AST__CURRENT );

/* Transform three points with each Mapping, in each direction the
   Mapping of "fs" defines. */
         for( dir = 1; dir >= 0 && *status == SAI__OK; dir-- ) {
            if( !astGetL( map, dir ? "TranForward" : "TranInverse" ) ) continue;
            nin = astGetI( map, dir ? "Nin" : "Nout" );
            nout = astGetI( map, dir ? "Nout" : "Nin" );
            for( i = 0; i < nin; i++ ) {
               for( j = 0; j < 3; j++ ) in[ i ][ j ] = 0.1 + 0.4*j + 0.13*i;
            }
            astTranN( map, 3, nin, 3, (const double *) in, dir, nout, 3,
                      (double *) out[ 0 ] );
            astTranN( map2, 3, nin, 3, (const double *) in, dir, nout, 3,
                      (double *) out[ 1 ] );
            for( i = 0; i < nout && *status == SAI__OK; i++ ) {
               for( j = 0; j < 3 && *status == SAI__OK; j++ ) {
                  k = ( out[ 0 ][ i ][ j ] == AST__BAD ) ?
                      ( out[ 1 ][ i ][ j ] != AST__BAD ) :
                      ( fabs( out[ 0 ][ i ][ j ] - out[ 1 ][ i ][ j ] ) >
                        1.0E-9*( 1.0 + fabs( out[ 0 ][ i ][ j ] ) ) );
                  if( k ) {
                     printf( "  %s: %s output %d of point %d is %.17g, "
                             "expected %.17g\n", label,
                             dir ? "forward" : "inverse", i + 1, j + 1,
                             out[ 1 ][ i ][ j ], out[ 0 ][ i ][ j ] );
                     stopit( code + 3 - dir, status );
                  }
               }
            }
         }
         astAnnul( map );
         astAnnul( map2 );
      }
      if( obj ) astAnnul( obj );
   }
   remove( file );
}

/* Write FrameSets whose steps from an ICRS SkyFrame to a pixel Frame have
   transforms into which the conversion from degrees to radians that the
   writer puts before the transform is merged: a ZoomMap, a TranMap of two
   ZoomMaps, whose custom inverse takes the opposite conversion, a parallel
   CmpMap of such a TranMap of one axis and a ZoomMap, the TranMap written
   as a scale with a custom inverse, and a TranMap of two affine CmpMaps,
   written as an affine with a custom inverse. Last, a TranMap of a ZoomMap
   whose inverse Mapping is a ZoomMap and a ShiftMap in series, written as
   a scale whose custom inverse is a compose, into which no conversion can
   be merged, so the conversion is written as a step of its own. Each must
   read back transforming points as the FrameSet does, in both
   directions. */
void test_write_merged_scaling( int *status ){
   AstFrameSet *fs;
   AstMapping *map;
   AstMapping *map1;
   AstMapping *map2;
   const char *file = "testyamlchan_merged_scaling.asdf";
   const char *label[ 5 ] = { "A ZoomMap from a SkyFrame",
                              "A TranMap of ZoomMaps from a SkyFrame",
                              "A parallel TranMap and ZoomMap from a "
                              "SkyFrame",
                              "A TranMap of affine CmpMaps from a SkyFrame",
                              "A TranMap of a ZoomMap whose inverse is a "
                              "compose from a SkyFrame" };
   double m1[ 4 ] = { 0.6, -0.8, 0.8, 0.6 };
   double m2[ 4 ] = { 2.0, 0.0, 0.0, 2.0 };
   double shift[ 2 ] = { 1.0, -2.0 };
   int i;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 5 && *status == SAI__OK; i++ ) {
      if( i == 0 ) {
         map = (AstMapping *) astZoomMap( 2, 3.0, " " );
      } else if( i == 4 ) {
         map1 = (AstMapping *) astZoomMap( 2, 3.0, " " );
         map2 = (AstMapping *) astCmpMap( astZoomMap( 2, 0.5, " " ),
                                          astShiftMap( 2, shift, " " ), 1,
                                          " " );
         map = (AstMapping *) astTranMap( map1, map2, " " );
         astAnnul( map1 );
         astAnnul( map2 );
      } else if( i < 3 ) {
         map1 = (AstMapping *) astZoomMap( 3 - i, 3.0, " " );
         map2 = (AstMapping *) astZoomMap( 3 - i, 0.5, " " );
         map = (AstMapping *) astTranMap( map1, map2, " " );
         astAnnul( map1 );
         astAnnul( map2 );
         if( i == 2 ) {
            map1 = map;
            map2 = (AstMapping *) astZoomMap( 1, 4.0, " " );
            map = (AstMapping *) astCmpMap( map1, map2, 0, " " );
            astAnnul( map1 );
            astAnnul( map2 );
         }
      } else {
         map1 = (AstMapping *) astCmpMap( astMatrixMap( 2, 2, 0, m1, " " ),
                                          astShiftMap( 2, shift, " " ), 1,
                                          " " );
         map2 = (AstMapping *) astCmpMap( astMatrixMap( 2, 2, 0, m2, " " ),
                                          astShiftMap( 2, shift, " " ), 1,
                                          " " );
         map = (AstMapping *) astTranMap( map1, map2, " " );
         astAnnul( map1 );
         astAnnul( map2 );
      }
      fs = astFrameSet( astSkyFrame( "System=ICRS" ), " " );
      astAddFrame( fs, AST__BASE, map, astFrame( 2, "Domain=PIXEL" ) );
      check_written_fs( fs, file, label[ i ], 261, status );
      astAnnul( fs );
      astAnnul( map );
   }
}

/* Write FrameSets joining two plain Frames by a CmpMap of a UnitMap and a
   ZoomMap, with an Ident written as its name, and by a TranMap whose
   forward Mapping is that CmpMap and whose inverse is a ZoomMap that is
   not its inverse. Each step is written as a compose that simplifies to
   the transform of the ZoomMap alone, which must take the name of the
   CmpMap and the custom inverse of the TranMap. */
void test_write_compose_one_left( int *status ){
   AstFrameSet *fs;
   AstMapping *fwd;
   AstMapping *inv;
   AstMapping *map;
   AstYamlChan *ch;
   const char *file = "testyamlchan_compose_one_left.asdf";
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   fwd = (AstMapping *) astCmpMap( astUnitMap( 2, " " ),
                                   astZoomMap( 2, 3.0, " " ), 1, " " );
   astSetC( fwd, "Ident", "named" );
   fs = astFrameSet( astFrame( 2, "Domain=PIXEL" ), " " );
   astAddFrame( fs, AST__BASE, fwd, astFrame( 2, "Domain=WORLD" ) );
   ch = astYamlChan( NULL, NULL, "YamlEncoding=ASDF,PreserveName=1" );
   astSet( ch, "SinkFile=%s", file );
   nobj = astWrite( ch, fs );
   astAnnul( ch );
   if( nobj != 1 || file_count( file, "name: named" ) != 1 ||
       file_count( file, "!transform/scale-" ) != 2 ) {
      printf( "  A CmpMap of a UnitMap and a ZoomMap, with an Ident, was "
              "not written as named scales\n" );
      stopit( 265, status );
   }
   remove( file );
   astAnnul( fs );

   inv = (AstMapping *) astZoomMap( 2, 0.25, " " );
   map = (AstMapping *) astTranMap( fwd, inv, " " );
   fs = astFrameSet( astFrame( 2, "Domain=PIXEL" ), " " );
   astAddFrame( fs, AST__BASE, map, astFrame( 2, "Domain=WORLD" ) );
   check_written_fs( fs, file, "A TranMap of a compose of one transform",
                     266, status );

   astAnnul( fs );
   astAnnul( map );
   astAnnul( inv );
   astAnnul( fwd );
}

/* Write FrameSets whose paths from the base Frame to the current Frame use
   Mappings in different directions: in a tree of four Frames, a path up
   from a leaf to the root and down two links to another leaf, and the
   same path the other way, and a FrameSet merged in at a Frame that is
   not its base Frame, so that a link on the path records the inverse of
   the Mapping it is used for. Each must read back transforming points as
   the FrameSet does, in both directions. */
void test_write_frameset_paths( int *status ){
   AstFrameSet *fs;
   AstFrameSet *other;
   const char *file = "testyamlchan_frameset_paths.asdf";
   const char *label[ 3 ] = { "A path up and then down a tree",
                              "A path up a tree and then down",
                              "A path along a link merged reversed" };
   double m[ 4 ] = { 0.6, -0.8, 0.8, 0.6 };
   double shift[ 2 ] = { 1.0, 2.0 };
   int i;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 3 && *status == SAI__OK; i++ ) {
      if( i < 2 ) {
         fs = astFrameSet( astFrame( 2, "Domain=ROOT" ), " " );
         astAddFrame( fs, 1, astShiftMap( 2, shift, " " ),
                      astFrame( 2, "Domain=LEFT" ) );
         astAddFrame( fs, 1, astZoomMap( 2, 3.0, " " ),
                      astFrame( 2, "Domain=MIDDLE" ) );
         astAddFrame( fs, 3, astMatrixMap( 2, 2, 0, m, " " ),
                      astFrame( 2, "Domain=RIGHT" ) );
         astSetI( fs, "Base", i ? 4 : 2 );
         astSetI( fs, "Current", i ? 2 : 4 );
      } else {
         other = astFrameSet( astFrame( 2, "Domain=B1" ), " " );
         astAddFrame( other, AST__BASE, astZoomMap( 2, 3.0, " " ),
                      astFrame( 2, "Domain=B2" ) );
         fs = astFrameSet( astFrame( 2, "Domain=PIXEL" ), " " );
         astAddFrame( fs, AST__BASE, astShiftMap( 2, shift, " " ), other );
         astAnnul( other );
         astSetI( fs, "Base", 1 );
         astSetI( fs, "Current", 2 );
      }
      check_written_fs( fs, file, label[ i ], 267, status );
      astAnnul( fs );
   }
}

/* Write two chains in the form of a two-axis divide of a ZoomMap by a
   ShiftMap, as divide_of makes, but one with a first PermMap that gives
   the numerator its inputs swapped, and one with a second PermMap that
   leaves the outputs of the two operands in order rather than
   interleaving them. Neither divides the outputs of one operand by those
   of the other, so neither may be written as a divide. */
void test_write_divide_permuted( int *status ){
   AstMapping *abmap;
   AstMapping *divmap;
   AstMapping *map;
   AstMapping *t1;
   AstMapping *t2;
   const char *file = "testyamlchan_divide_permuted.asdf";
   const char *fwd[ 1 ] = { "q=p/r" };
   const char *inv[ 2 ] = { "p", "r" };
   double shift[ 2 ] = { 3.0, 5.0 };
   int fork_perm[ 2 ][ 4 ] = { { 2, 1, 1, 2 }, { 1, 2, 1, 2 } };
   int intrlv_perm[ 2 ][ 4 ] = { { 1, 3, 2, 4 }, { 1, 2, 3, 4 } };
   int failed;
   int i;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 2 && *status == SAI__OK; i++ ) {
      abmap = (AstMapping *) astCmpMap( astZoomMap( 2, 2.0, " " ),
                                        astShiftMap( 2, shift, " " ), 0,
                                        " " );
      t1 = (AstMapping *) astCmpMap( astPermMap( 2, NULL, 4, fork_perm[ i ],
                                                 NULL, " " ),
                                     abmap, 1, " " );
      t2 = (AstMapping *) astCmpMap( t1, astPermMap( 4, intrlv_perm[ i ], 4,
                                                     intrlv_perm[ i ], NULL,
                                                     " " ),
                                     1, " " );
      divmap = (AstMapping *) astCmpMap( astMathMap( 2, 1, 1, fwd, 2, inv,
                                                     "SimpFI=0,SimpIF=0" ),
                                         astMathMap( 2, 1, 1, fwd, 2, inv,
                                                     "SimpFI=0,SimpIF=0" ),
                                         0, " " );
      map = (AstMapping *) astCmpMap( t2, divmap, 1, " " );

      nobj = write_asdf_file( (AstObject *) map, file, &failed );
      if( failed || file_contains( file, "transform/divide-" ) ) {
         printf( "  A chain whose %s PermMap is not that of a divide gave "
                 "%d with%s an error, and was%s written as a divide:\n%s",
                 i ? "second" : "first", nobj, failed ? "" : "out",
                 file_contains( file, "transform/divide-" ) ? "" : " not",
                 err_buf );
         stopit( 271, status );
      }
      remove( file );
      astAnnul( map );
      astAnnul( divmap );
      astAnnul( t2 );
      astAnnul( t1 );
      astAnnul( abmap );
   }
}

/* Write SkyFrames whose System has neither an ASDF reference frame nor
   UCDs, alone and as the base and current Frames of a FrameSet. As for
   any other Object the ASDF encoding cannot describe, astWrite must
   return zero without an error. */
void test_write_skyframe_no_asdf( int *status ){
   AstFrameSet *fs;
   AstObject *obj;
   AstSkyFrame *sky;
   const char *file = "testyamlchan_skyframe_no_asdf.asdf";
   const char *system[ 2 ] = { "HELIOECLIPTIC", "UNKNOWN" };
   int failed;
   int i;
   int k;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 2 && *status == SAI__OK; i++ ) {
      for( k = 0; k < 3 && *status == SAI__OK; k++ ) {
         sky = astSkyFrame( "System=%s", system[ i ] );
         if( k == 0 ) {
            obj = astClone( sky );
         } else {
            fs = astFrameSet( k == 1 ? (AstFrame *) sky :
                              astFrame( 2, "Domain=PIXEL" ), " " );
            astAddFrame( fs, AST__BASE, astUnitMap( 2, " " ),
                         k == 1 ? astFrame( 2, "Domain=PIXEL" ) :
                         (AstFrame *) sky );
            obj = (AstObject *) fs;
         }
         nobj = write_asdf_file( obj, file, &failed );
         if( nobj != 0 || failed ) {
            printf( "  A %s SkyFrame written %s gave %d with%s an "
                    "error:\n%s", system[ i ], k == 0 ? "alone" :
                    k == 1 ? "as a base Frame" : "as a current Frame",
                    nobj, failed ? "" : "out", err_buf );
            stopit( 272, status );
         }
         remove( file );
         astAnnul( obj );
         astAnnul( sky );
      }
   }
}

/* Write PolyMaps of two inputs and two outputs, one of whose outputs has
   no terms and so cannot be written as an ASDF polynomial, first the
   second output and then the first. As for any other Object the ASDF
   encoding cannot describe, astWrite must return zero without an
   error. */
void test_write_polymap_empty_output( int *status ){
   AstPolyMap *pm;
   const char *file = "testyamlchan_polymap_empty_output.asdf";
   double coeff[ 2 ][ 8 ] = { { 1.0, 1.0, 1.0, 0.0, 2.0, 1.0, 0.0, 1.0 },
                              { 1.0, 2.0, 1.0, 0.0, 2.0, 2.0, 0.0, 1.0 } };
   int failed;
   int i;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 2 && *status == SAI__OK; i++ ) {
      pm = astPolyMap( 2, 2, 2, coeff[ i ], 0, NULL, " " );
      nobj = write_asdf_file( (AstObject *) pm, file, &failed );
      if( nobj != 0 || failed ) {
         printf( "  A PolyMap with no terms for output %d gave %d with%s "
                 "an error:\n%s", 2 - i, nobj, failed ? "" : "out",
                 err_buf );
         stopit( 273, status );
      }
      remove( file );
      astAnnul( pm );
   }
}

/* Write FrameSets joining two plain Frames by an inverted diagonal
   MatrixMap with a zero on its diagonal, whose matrix has an element of
   AST__BAD, alone and followed by a ShiftMap, which makes an affine of
   them. The bad element stands for the reciprocal of the zero, and an
   affine holding it would not invert as the MatrixMap does, so astWrite
   must return zero without an error. */
void test_write_matrixmap_bad_element( int *status ){
   AstFrameSet *fs;
   AstMapping *map;
   AstMapping *mm;
   const char *file = "testyamlchan_matrixmap_bad_element.asdf";
   double diag[ 2 ] = { 2.0, 0.0 };
   double shift[ 2 ] = { 1.0, 2.0 };
   int failed;
   int i;
   int nobj;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 2 && *status == SAI__OK; i++ ) {
      mm = (AstMapping *) astMatrixMap( 2, 2, 1, diag, " " );
      astInvert( mm );
      if( i ) {
         map = (AstMapping *) astCmpMap( mm, astShiftMap( 2, shift, " " ),
                                         1, " " );
      } else {
         map = astClone( mm );
      }
      fs = astFrameSet( astFrame( 2, "Domain=PIXEL" ), " " );
      astAddFrame( fs, AST__BASE, map, astFrame( 2, "Domain=WORLD" ) );
      nobj = write_asdf_file( (AstObject *) fs, file, &failed );
      if( nobj != 0 || failed ) {
         printf( "  An inverted diagonal MatrixMap with a zero on its "
                 "diagonal%s gave %d with%s an error:\n%s",
                 i ? ", followed by a ShiftMap," : "", nobj,
                 failed ? "" : "out", err_buf );
         stopit( 274, status );
      }
      remove( file );
      astAnnul( fs );
      astAnnul( map );
      astAnnul( mm );
   }
}

/* Write a FrameSet joining a pixel Frame to an ICRS SkyFrame whose axes
   are permuted, latitude first, by a gnomonic projection. The
   celestial_frame is written with its latitude axis first, and must read
   back to a FrameSet that transforms points as this one does. */
void test_write_skyframe_permuted( int *status ){
   AstFrameSet *fs;
   AstMapping *map;
   AstSkyFrame *sky;
   const char *file = "testyamlchan_skyframe_permuted.asdf";
   int perm[ 2 ] = { 2, 1 };

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   sky = astSkyFrame( "System=ICRS" );
   astPermAxes( sky, perm );
   map = (AstMapping *) astWcsMap( 2, AST__TAN, 1, 2, "Invert=1" );
   fs = astFrameSet( astFrame( 2, "Domain=PIXEL" ), " " );
   astAddFrame( fs, AST__BASE, map, sky );
   check_written_fs( fs, file, "A SkyFrame with permuted axes", 275,
                     status );
   astAnnul( fs );
   astAnnul( map );
   astAnnul( sky );
}

/* Write FrameSets joining a pixel Frame to an ICRS SkyFrame by HPX and
   XPH projections, which are written as healpix and healpix_polar
   transforms. Each must read back to a FrameSet that transforms points
   as the one written does. */
void test_write_healpix( int *status ){
   AstFrameSet *fs;
   AstMapping *map;
   const char *file = "testyamlchan_healpix.asdf";
   const char *label[ 2 ] = { "An HPX projection", "An XPH projection" };
   int i;
   int type[ 2 ] = { AST__HPX, AST__XPH };

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 2 && *status == SAI__OK; i++ ) {
      map = (AstMapping *) astWcsMap( 2, type[ i ], 1, 2, "Invert=1" );
      fs = astFrameSet( astFrame( 2, "Domain=PIXEL" ), " " );
      astAddFrame( fs, AST__BASE, map, astSkyFrame( "System=ICRS" ) );
      check_written_fs( fs, file, label[ i ], 279, status );
      astAnnul( fs );
      astAnnul( map );
   }
}

/* Write a FrameSet joining a pixel Frame to an ECLIPTIC SkyFrame by a
   gnomonic projection. The reference frame is written as astropy's
   barycentricmeanecliptic, and the FrameSet must read back with an
   ECLIPTIC SkyFrame of the same equinox, transforming points as the one
   written does. */
void test_write_ecliptic( int *status ){
   AstFrameSet *fs;
   AstMapping *map;
   AstObject *obj;
   const char *file = "testyamlchan_ecliptic.asdf";
   int failed;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   map = (AstMapping *) astWcsMap( 2, AST__TAN, 1, 2, "Invert=1" );
   fs = astFrameSet( astFrame( 2, "Domain=PIXEL" ), " " );
   astAddFrame( fs, AST__BASE, map,
                astSkyFrame( "System=ECLIPTIC,Equinox=J2010" ) );
   check_written_fs( fs, file, "An ECLIPTIC SkyFrame", 281, status );

   if( *status == SAI__OK ) {
      write_asdf_file( (AstObject *) fs, file, &failed );
      obj = read_asdf_file( file );
      if( !obj || strcmp( astGetC( obj, "System" ), "ECLIPTIC" ) ||
          fabs( astGetD( obj, "Equinox" ) - 2010.0 ) > 1.0E-9 ) {
         printf( "  An ECLIPTIC SkyFrame did not read back with its System "
                 "and Equinox:\n%s", err_buf );
         stopit( 285, status );
      }
      if( obj ) astAnnul( obj );
      remove( file );
   }

   astAnnul( fs );
   astAnnul( map );
}

/* Write FrameSets joining plain Frames of four axes by a parallel CmpMap
   of a 2-by-2 MatrixMap and a ShiftMap of two axes, which is not an
   affine, alone and inside a longer parallel CmpMap. Each must read back
   transforming points as the one written does. */
void test_write_parallel_affine( int *status ){
   AstFrameSet *fs;
   AstMapping *map;
   const char *file = "testyamlchan_parallel_affine.asdf";
   const char *label[ 2 ] = { "A MatrixMap and a ShiftMap in parallel",
                              "A MatrixMap and a ShiftMap in a longer "
                              "parallel CmpMap" };
   double m[ 4 ] = { 0.6, -0.8, 0.8, 0.6 };
   double shift[ 2 ] = { 1.0, -2.0 };
   double shift1 = 3.0;
   int i;
   int nax;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 2 && *status == SAI__OK; i++ ) {
      map = (AstMapping *) astCmpMap( astMatrixMap( 2, 2, 0, m, " " ),
                                      astShiftMap( 2, shift, " " ), 0, " " );
      if( i ) {
         map = (AstMapping *) astCmpMap( astCmpMap( map,
                                                    astZoomMap( 1, 2.0, " " ),
                                                    0, " " ),
                                         astShiftMap( 1, &shift1, " " ), 0,
                                         " " );
      }
      nax = astGetI( map, "Nin" );
      fs = astFrameSet( astFrame( nax, "Domain=PIXEL" ), " " );
      astAddFrame( fs, AST__BASE, map, astFrame( nax, "Domain=WORLD" ) );
      check_written_fs( fs, file, label[ i ], 286, status );
      astAnnul( fs );
      astAnnul( map );
   }
}

/* Write a CmpMap of a MatrixMap and a ShiftMap while it is inverted, so
   that it is written as a compose, then invert it back and write it
   again. The second write must find the affine the CmpMap is in its
   forward direction, as a write of a copy does. */
void test_write_affine_after_inverted_write( int *status ){
   AstMapping *map;
   const char *file = "testyamlchan_affine_after_inverted.asdf";
   double m[ 4 ] = { 0.6, -0.8, 0.8, 0.6 };
   double shift[ 2 ] = { 100.0, -50.0 };
   int failed;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   map = (AstMapping *) astCmpMap( astMatrixMap( 2, 2, 0, m, " " ),
                                   astShiftMap( 2, shift, " " ), 1, " " );
   astInvert( map );
   if( write_asdf_file( (AstObject *) map, file, &failed ) != 1 || failed ) {
      stopit( 290, status );
   } else if( !file_contains( file, "compose" ) ) {
      stopit( 291, status );
   }

   astInvert( map );
   if( *status != SAI__OK ) {
   } else if( write_asdf_file( (AstObject *) map, file, &failed ) != 1 ||
              failed ) {
      stopit( 292, status );
   } else if( !file_contains( file, "affine" ) ||
              file_contains( file, "compose" ) ) {
      printf( "      An inverted-back CmpMap was not written as an affine\n" );
      stopit( 293, status );
   }
   astAnnul( map );
   remove( file );
}

/* Return a CmpMap of a ShiftMap and a MatrixMap in series, which,
   inverted, is an affine. */
static AstMapping *shift_matrix( void ){
   double m[ 4 ] = { 0.6, -0.8, 0.8, 0.6 };
   double shift[ 2 ] = { 1.0, 2.0 };
   return (AstMapping *) astCmpMap( astShiftMap( 2, shift, " " ),
                                    astMatrixMap( 2, 2, 0, m, " " ), 1,
                                    " " );
}

/* Return a series CmpMap of a parallel CmpMap, which holds the inverse
   of "g" and a UnitMap, and a ZoomMap. The parallel CmpMap is inverted
   when the series CmpMap is made, and then given back its own Invert
   attribute if "reset" is non-zero, which does not change what the series
   CmpMap does. */
static AstMapping *holding_affine( AstMapping *g, int reset ){
   AstMapping *c;
   AstMapping *p;
   c = (AstMapping *) astCmpMap( g, astUnitMap( 1, " " ), 0, " " );
   astInvert( c );
   p = (AstMapping *) astCmpMap( c, astZoomMap( 3, 2.0, " " ), 1, " " );
   if( reset ) astInvert( c );
   astAnnul( c );
   return p;
}

/* Write an affine held, through a parallel CmpMap, in a series CmpMap
   that is no ASDF transform: as built, after the parallel CmpMap's own
   Invert attribute has been changed, and as read back from a Native
   dump, which gives the parallel CmpMap no Invert attribute. Each must
   write the affine. Then write the affine's CmpMap, inverted, alone,
   after writing the series CmpMap, which must write it as the affine it
   is. */
void test_write_component_affine( int *status ){
   AstMapping *g;
   AstMapping *p;
   AstObject *obj;
   char *text;
   const char *file = "testyamlchan_component_affine.asdf";
   const char *label[ 3 ] = { "as built", "with its Invert changed",
                              "read from a Native dump" };
   int failed;
   int i;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 3 && *status == SAI__OK; i++ ) {
      g = shift_matrix();
      p = holding_affine( g, i > 0 );
      if( i == 2 ) {
         text = astToString( p );
         obj = astFromString( text );
         text = astFree( text );
         astAnnul( p );
         p = (AstMapping *) obj;
      }
      if( write_asdf_file( (AstObject *) p, file, &failed ) != 1 || failed ) {
         printf( "      A CmpMap holding an affine %s was not written\n",
                 label[ i ] );
         stopit( 294, status );
      } else if( !file_contains( file, "affine" ) ||
                 file_count( file, "shift-" ) != 0 ) {
         printf( "      An affine in a CmpMap %s was not written as an "
                 "affine\n", label[ i ] );
         stopit( 295, status );
      }
      astAnnul( p );
      astAnnul( g );
   }

   if( *status == SAI__OK ) {
      g = shift_matrix();
      p = holding_affine( g, 0 );
      if( write_asdf_file( (AstObject *) p, file, &failed ) != 1 || failed ) {
         stopit( 296, status );
      }
      astInvert( g );
      if( *status != SAI__OK ) {
      } else if( write_asdf_file( (AstObject *) g, file, &failed ) != 1 ||
                 failed ) {
         stopit( 297, status );
      } else if( !file_contains( file, "affine" ) ||
                 file_contains( file, "compose" ) ) {
         printf( "      An affine written before in a CmpMap was not "
                 "written alone as an affine\n" );
         stopit( 298, status );
      }
      astAnnul( p );
      astAnnul( g );
   }
   remove( file );
}

/* Write FrameSets whose steps hold a transform that SimplifyAsdf would
   remove, were it not for its custom inverse: from an ICRS SkyFrame, a
   TranMap whose forward Mapping is a ZoomMap converting radians to
   degrees, which the conversion from degrees to radians before it would
   cancel, and, between plain Frames, a TranMap whose forward Mapping is a
   UnitMap, after a ShiftMap, which would be removed as an identity. Each
   must read back transforming points as the FrameSet does, in both
   directions. */
void test_write_conversion_inverse( int *status ){
   AstFrameSet *fs;
   AstMapping *map;
   const char *file = "testyamlchan_conversion_inverse.asdf";
   const char *label[ 2 ] = { "A TranMap of an angle conversion from a "
                              "SkyFrame",
                              "A ShiftMap and a TranMap of a UnitMap" };
   double shift[ 2 ] = { 0.1, 0.2 };
   int i;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 2 && *status == SAI__OK; i++ ) {
      if( i == 0 ) {
         map = (AstMapping *) astTranMap( astZoomMap( 2, AST__DR2D, " " ),
                                          astZoomMap( 2, 0.5, " " ), " " );
         fs = astFrameSet( astSkyFrame( "System=ICRS" ), " " );
      } else {
         map = (AstMapping *) astCmpMap( astShiftMap( 2, shift, " " ),
                                         astTranMap( astUnitMap( 2, " " ),
                                                     astZoomMap( 2, 0.5, " " ),
                                                     " " ), 1, " " );
         fs = astFrameSet( astFrame( 2, "Domain=PIXEL" ), " " );
      }
      astAddFrame( fs, AST__BASE, map, astFrame( 2, "Domain=WORLD" ) );
      check_written_fs( fs, file, label[ i ], 299 + 4*i, status );
      astAnnul( fs );
      astAnnul( map );
   }
}

/* Write a FrameSet whose current Frame has three axes, of which only the
   second has a Symbol and a Label set. The other axes must be written,
   and so read back, with their own default Symbols and Labels. */
void test_write_frame_default_axes( int *status ){
   AstFrame *frame;
   AstFrame *frame2;
   AstFrameSet *fs;
   AstObject *obj;
   char attr[ 20 ];
   char value[ 100 ];
   const char *file = "testyamlchan_frame_default_axes.asdf";
   const char *name[ 2 ] = { "Symbol", "Label" };
   int failed;
   int iaxis;
   int iname;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   frame = astFrame( 3, "Domain=PIX,Symbol(2)=b,Label(2)=Bee" );
   fs = astFrameSet( astFrame( 3, "Domain=GRID" ), " " );
   astAddFrame( fs, AST__BASE, astUnitMap( 3, " " ), frame );
   if( write_asdf_file( (AstObject *) fs, file, &failed ) != 1 || failed ) {
      stopit( 307, status );
   } else {
      obj = read_asdf_file( file );
      if( !obj || !astIsAFrameSet( obj ) ) {
         stopit( 308, status );
      } else {
         frame2 = astGetFrame( (AstFrameSet *) obj, AST__CURRENT );
         for( iaxis = 1; iaxis <= 3 && *status == SAI__OK; iaxis++ ) {
            for( iname = 0; iname < 2 && *status == SAI__OK; iname++ ) {
               sprintf( attr, "%s(%d)", name[ iname ], iaxis );
               strcpy( value, astGetC( frame, attr ) );
               if( strcmp( astGetC( frame2, attr ), value ) ) {
                  printf( "      %s read back as '%s', expected '%s'\n",
                          attr, astGetC( frame2, attr ), value );
                  stopit( 309, status );
               }
            }
         }
         astAnnul( frame2 );
      }
      if( obj ) astAnnul( obj );
   }
   astAnnul( fs );
   astAnnul( frame );
   remove( file );
}

/* Write a FrameSet of one Frame of one axis, whose Symbol, Unit and Label
   are set. The steps of the wcs, and the axis properties of the frame,
   are sequences in the ASDF schemas, and must be written as sequences of
   one element, not as single values. The FrameSet must read back with
   the one Frame and its axis. */
void test_write_one_element_sequences( int *status ){
   AstFrame *frame;
   AstFrameSet *fs;
   AstObject *obj;
   const char *file = "testyamlchan_one_element_sequences.asdf";
   const char *needle[ 4 ] = { "  steps:\n  - !<tag:stsci.edu:gwcs/step-",
                               "axes_names: [p]",
                               "unit: [!unit/unit-1.0.0 m]",
                               "axis_physical_types: ['Pee']" };
   int failed;
   int i;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   fs = astFrameSet( astFrame( 1, "Domain=PIXEL,Symbol(1)=p,Unit(1)=m,"
                                  "Label(1)=Pee" ), " " );
   if( write_asdf_file( (AstObject *) fs, file, &failed ) != 1 || failed ) {
      stopit( 310, status );
   } else {
      for( i = 0; i < 4 && *status == SAI__OK; i++ ) {
         if( !file_contains( file, needle[ i ] ) ) {
            printf( "      The document does not contain \"%s\"\n",
                    needle[ i ] );
            stopit( 311, status );
         }
      }
      obj = read_asdf_file( file );
      if( *status != SAI__OK ) {
      } else if( !obj || !astIsAFrameSet( obj ) ) {
         stopit( 312, status );
      } else {
         frame = astGetFrame( (AstFrameSet *) obj, AST__CURRENT );
         if( astGetI( obj, "Nframe" ) != 1 || astGetI( frame, "Naxes" ) != 1 ||
             strcmp( astGetC( frame, "Symbol(1)" ), "p" ) ||
             strcmp( astGetC( frame, "Unit(1)" ), "m" ) ||
             strcmp( astGetC( frame, "Label(1)" ), "Pee" ) ) {
            stopit( 313, status );
         }
         astAnnul( frame );
      }
      if( obj ) astAnnul( obj );
   }
   astAnnul( fs );
   remove( file );
}

/* Write FrameSets of one Frame, of two and of three axes, with no axis
   attributes set, so that nothing in the document but the frame's class
   or its "naxes" property gives its number of axes, and a FrameSet of
   two such Frames of three axes. Each must read back with the axes and
   Domain of its Frames. */
void test_write_one_frame( int *status ){
   AstFrame *frame;
   AstFrameSet *fs;
   AstObject *obj;
   const char *file = "testyamlchan_one_frame.asdf";
   int failed;
   int i;
   int nax;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 3 && *status == SAI__OK; i++ ) {
      nax = ( i == 0 ) ? 2 : 3;
      fs = astFrameSet( astFrame( nax, "Domain=PIXEL" ), " " );
      if( i == 2 ) {
         astAddFrame( fs, AST__BASE, astUnitMap( 3, " " ),
                      astFrame( 3, "Domain=CUBE" ) );
      }
      if( write_asdf_file( (AstObject *) fs, file, &failed ) != 1 ||
          failed ) {
         stopit( 314, status );
      } else {
         obj = read_asdf_file( file );
         if( !obj || !astIsAFrameSet( obj ) ) {
            printf( "      A FrameSet of %d axes did not read back:\n%s",
                    nax, err_buf );
            stopit( 315, status );
         } else {
            frame = astGetFrame( (AstFrameSet *) obj, AST__CURRENT );
            if( astGetI( obj, "Nframe" ) != ( i == 2 ? 2 : 1 ) ||
                astGetI( frame, "Naxes" ) != nax ||
                strcmp( astGetC( frame, "Domain" ),
                        i == 2 ? "CUBE" : "PIXEL" ) ) {
               printf( "      A FrameSet of %d axes read back with %d "
                       "Frames of %d axes\n", nax, astGetI( obj, "Nframe" ),
                       astGetI( frame, "Naxes" ) );
               stopit( 316, status );
            }
            astAnnul( frame );
         }
         if( obj ) astAnnul( obj );
      }
      astAnnul( fs );
   }
   remove( file );
}

/* Write a FrameSet holding a PermMap that permutes three axes cyclically,
   which is written as a remap_axes with a custom inverse remap_axes, and
   which, unlike a PermMap that swaps axes, is not its own inverse. It must
   read back transforming points as the FrameSet does, in both
   directions. */
void test_permmap_cycle_roundtrip( int *status ){
   AstFrameSet *fs;
   AstPermMap *map;
   const char *file = "testyamlchan_permmap_cycle.asdf";
   int inperm[ 3 ] = { 3, 1, 2 };
   int outperm[ 3 ] = { 2, 3, 1 };

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   map = astPermMap( 3, inperm, 3, outperm, NULL, " " );
   fs = astFrameSet( astFrame( 3, "Domain=PIXEL" ), " " );
   astAddFrame( fs, AST__BASE, map, astFrame( 3, "Domain=WORLD" ) );
   check_written_fs( fs, file, "A cyclic PermMap", 321, status );
   astAnnul( fs );
   astAnnul( map );
}

/* Write FrameSets holding an inverted TAN WcsMap whose longitude axis is
   not its first: of two axes, with the latitude axis first, to an ICRS
   SkyFrame, and of three axes, with the longitude and latitude axes the
   second and third, and the third and first. Each must read back
   transforming points as the FrameSet does, in both directions. */
void test_write_wcsmap_axes( int *status ){
   AstFrameSet *fs;
   AstWcsMap *map;
   const char *file = "testyamlchan_wcsmap_axes.asdf";
   const char *label[ 3 ] = { "A WcsMap with its latitude axis first",
                              "A WcsMap of three axes, longitude second",
                              "A WcsMap of three axes, longitude third" };
   int axes[ 3 ][ 3 ] = { { 2, 2, 1 }, { 3, 2, 3 }, { 3, 3, 1 } };
   int i;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 3 && *status == SAI__OK; i++ ) {
      map = astWcsMap( axes[ i ][ 0 ], AST__TAN, axes[ i ][ 1 ],
                       axes[ i ][ 2 ], " " );
      astInvert( map );
      fs = astFrameSet( astFrame( axes[ i ][ 0 ], "Domain=PIXEL" ), " " );
      if( i == 0 ) {
         astAddFrame( fs, AST__BASE, map, astSkyFrame( "System=ICRS" ) );
      } else {
         astAddFrame( fs, AST__BASE, map, astFrame( 3, "Domain=WORLD" ) );
      }
      check_written_fs( fs, file, label[ i ], 325, status );
      astAnnul( fs );
      astAnnul( map );
   }
}

/* Read documents of the YAML corpus whose transform or reference frame
   has a tag whose name is cut short, or lengthened, from the name of a
   class the reader reads. A tag names a class only if its whole name is
   the class's name, so each must be refused. */
void test_read_class_names( int *status ){
   AstObject *obj;
   AstYamlChan *ch;
   const char *name[ 3 ] = { "class-truncated-transform",
                             "class-truncated-reference-frame",
                             "class-longer-transform" };
   int i;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 3 && *status == SAI__OK; i++ ) {
      ch = astYamlChan( NULL, NULL, " " );
      astSet( ch, "SourceFile=%s/fixtures/yaml/rejected/%s.asdf",
              fixture_dir(), name[ i ] );
      err_buf[0] = '\0';
      astSetPutErr( capture_err );
      obj = astRead( ch );
      astSetPutErr( NULL );
      if( astOK || obj || !strstr( err_buf, "which is not of the required "
                                            "class" ) ) {
         printf( "  %s was not refused for its class:\n%s", name[ i ],
                 err_buf );
         stopit( 326, status );
      }
      astClearStatus;
      if( obj ) astAnnul( obj );
      astAnnul( ch );
   }
}

/* Return the contents of the named file in memory obtained with
   astMalloc, or NULL if it cannot be read. */
static char *file_text( const char *path ){
   FILE *fd;
   char *buf = NULL;
   long size;
   size_t nread;

   fd = fopen( path, "rb" );
   if( !fd ) return NULL;
   fseek( fd, 0, SEEK_END );
   size = ftell( fd );
   rewind( fd );
   if( size >= 0 ) {
      buf = astMalloc( (size_t) size + 1 );
      if( buf ) {
         nread = fread( buf, 1, (size_t) size, fd );
         buf[ nread ] = 0;
      }
   }
   fclose( fd );
   return buf;
}

/* Write CmpMaps that have an Ident, which stops astMapList expanding
   them. The SphMap, MatrixMap and SphMap of a rotation held in a CmpMap
   with an Ident must still be written as a rotate3d, and a MatrixMap and
   ShiftMap as one affine. Then write a CmpMap with an Ident holding an
   affine, write another CmpMap holding the same affine in the other
   direction, and write the first again: the two writes of the first must
   give the same document. */
void test_write_ident_cmpmap( int *status ){
   AstMapping *g;
   AstMapping *map;
   AstMapping *p;
   AstMapping *q;
   AstMapping *rot;
   char *text1;
   char *text2;
   const char *file = "testyamlchan_ident_cmpmap.asdf";
   double m[ 4 ] = { 0.6, -0.8, 0.8, 0.6 };
   double r[ 9 ] = { 0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, 0.0, 1.0 };
   double shift[ 2 ] = { 1.0, 2.0 };
   int failed;
   int i;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

/* A rotation, with an Ident on the CmpMap holding it or on the rotation
   itself. */
   for( i = 0; i < 2 && *status == SAI__OK; i++ ) {
      rot = (AstMapping *) astCmpMap( astCmpMap( astSphMap( "Invert=1" ),
                                                 astMatrixMap( 3, 3, 0, r, " " ),
                                                 1, " " ),
                                      astSphMap( " " ), 1,
                                      i ? "Ident=rotation" : " " );
      map = (AstMapping *) astCmpMap( rot, astZoomMap( 2, 2.0, " " ), 1,
                                      i ? " " : "Ident=outer" );
      if( write_asdf_file( (AstObject *) map, file, &failed ) != 1 || failed ) {
         printf( "      A rotation in a CmpMap with an Ident was not "
                 "written\n" );
         stopit( 327, status );
      } else if( !file_contains( file, "rotate3d" ) ) {
         printf( "      A rotation in a CmpMap with an Ident was not "
                 "written as a rotate3d\n" );
         stopit( 328, status );
      }
      astAnnul( map );
      astAnnul( rot );
   }

/* A MatrixMap and a ShiftMap in a CmpMap with an Ident. */
   if( *status == SAI__OK ) {
      map = (AstMapping *) astCmpMap( astCmpMap( astMatrixMap( 2, 2, 0, m, " " ),
                                                 astShiftMap( 2, shift, " " ),
                                                 1, " " ),
                                      astZoomMap( 2, 2.0, " " ), 1,
                                      "Ident=outer" );
      if( write_asdf_file( (AstObject *) map, file, &failed ) != 1 || failed ) {
         stopit( 329, status );
      } else if( !file_contains( file, "affine" ) ||
                 file_count( file, "shift-" ) != 0 ) {
         printf( "      An affine in a CmpMap with an Ident was not written "
                 "as one affine\n" );
         stopit( 330, status );
      }
      astAnnul( map );
   }

/* The same CmpMap written before and after another that shares its
   affine. */
   if( *status == SAI__OK ) {
      g = (AstMapping *) astCmpMap( astShiftMap( 2, shift, " " ),
                                    astMatrixMap( 2, 2, 0, m, " " ), 1, " " );
      astInvert( g );
      p = (AstMapping *) astCmpMap( g, astZoomMap( 2, 2.0, " " ), 1,
                                    "Ident=keep" );
      astInvert( g );
      q = (AstMapping *) astCmpMap( g, astZoomMap( 2, 3.0, " " ), 1, " " );
      text1 = NULL;
      text2 = NULL;
      if( write_asdf_file( (AstObject *) p, file, &failed ) != 1 || failed ) {
         stopit( 331, status );
      } else {
         text1 = file_text( file );
         if( write_asdf_file( (AstObject *) q, file, &failed ) != 1 ||
             failed ||
             write_asdf_file( (AstObject *) p, file, &failed ) != 1 ||
             failed ) {
            stopit( 332, status );
         } else {
            text2 = file_text( file );
            if( !text1 || !text2 || strcmp( text1, text2 ) ) {
               printf( "      A CmpMap with an Ident was written "
                       "differently after another write\n" );
               stopit( 333, status );
            }
         }
      }
      text1 = astFree( text1 );
      text2 = astFree( text2 );
      astAnnul( p );
      astAnnul( q );
      astAnnul( g );
   }
   remove( file );
}

/* Write a Mapping that holds one diagonal MatrixMap in two places, in
   its two directions, next to each other, followed by a MatrixMap and a
   ShiftMap that form an affine. The MatrixMap must be written once with
   its forward matrix and once with its inverse matrix. */
void test_write_repeated_mapping( int *status ){
   AstMapping *d;
   AstMapping *h;
   AstMapping *h1;
   AstMapping *map;
   const char *file = "testyamlchan_repeated_mapping.asdf";
   double diag[ 2 ] = { 2.0, 3.0 };
   double m[ 4 ] = { 0.6, -0.8, 0.8, 0.6 };
   double shift[ 2 ] = { 1.0, 2.0 };
   int failed;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   d = (AstMapping *) astMatrixMap( 2, 2, 1, diag, " " );
   astInvert( d );
   h1 = (AstMapping *) astCmpMap( d, astMatrixMap( 2, 2, 0, m, " " ), 1, " " );
   astInvert( d );
   h = (AstMapping *) astCmpMap( h1, astShiftMap( 2, shift, " " ), 1, " " );
   map = (AstMapping *) astCmpMap( d, h, 1, " " );
   if( write_asdf_file( (AstObject *) map, file, &failed ) != 1 || failed ) {
      stopit( 334, status );
   } else if( file_count( file, "[2.0, 0.0]" ) != 1 ||
              file_count( file, "[0.5, 0.0]" ) != 1 ) {
      printf( "      A Mapping held twice in a CmpMap was not written in "
              "each of its directions\n" );
      stopit( 335, status );
   }
   astAnnul( map );
   astAnnul( h );
   astAnnul( h1 );
   astAnnul( d );
   remove( file );
}

/* Write CmpMaps none of whose Invert attributes is set: one that is no
   single ASDF transform, holding an affine; one holding a TranMap; and
   one holding a rotation. After each write no Invert attribute of the
   CmpMap or of the Mappings it holds may be set, and its Native dump must
   be as before. */
void test_write_keeps_invert( int *status ){
   AstMapping *map;
   AstMapping *maps[ 3 ];
   AstMapping *parts[ 6 ];
   char *after;
   char *before;
   const char *file = "testyamlchan_keeps_invert.asdf";
   double m[ 4 ] = { 0.6, -0.8, 0.8, 0.6 };
   double r[ 9 ] = { 0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, 0.0, 1.0 };
   double shift[ 2 ] = { 1.0, 2.0 };
   int failed;
   int i;
   int j;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   parts[ 0 ] = (AstMapping *) astShiftMap( 2, shift, " " );
   parts[ 1 ] = (AstMapping *) astMatrixMap( 2, 2, 0, m, " " );
   parts[ 2 ] = (AstMapping *) astZoomMap( 2, 2.0, " " );
   parts[ 3 ] = (AstMapping *) astSphMap( " " );
   parts[ 4 ] = (AstMapping *) astMatrixMap( 3, 3, 0, r, " " );
   parts[ 5 ] = (AstMapping *) astSphMap( " " );
   maps[ 0 ] = (AstMapping *) astCmpMap( astCmpMap( parts[ 0 ], parts[ 1 ],
                                                    1, " " ),
                                         parts[ 2 ], 1, " " );
   maps[ 1 ] = (AstMapping *) astCmpMap( astTranMap( parts[ 2 ], parts[ 0 ],
                                                     " " ),
                                         parts[ 1 ], 1, " " );
   astSetI( parts[ 3 ], "Invert", 1 );
   map = (AstMapping *) astCmpMap( parts[ 3 ], parts[ 4 ], 1, " " );
   astClear( parts[ 3 ], "Invert" );
   maps[ 2 ] = (AstMapping *) astCmpMap( map, parts[ 5 ], 1, " " );
   astAnnul( map );

   for( i = 0; i < 3 && *status == SAI__OK; i++ ) {
      before = astToString( maps[ i ] );
      if( write_asdf_file( (AstObject *) maps[ i ], file, &failed ) != 1 ||
          failed ) {
         stopit( 336, status );
      } else {
         if( astTest( maps[ i ], "Invert" ) ) {
            printf( "      A write set the Invert attribute of the CmpMap "
                    "written (case %d)\n", i );
            stopit( 337, status );
         }
         for( j = 0; j < 6 && *status == SAI__OK; j++ ) {
            if( astTest( parts[ j ], "Invert" ) ) {
               printf( "      A write set the Invert attribute of a Mapping "
                       "the CmpMap holds (case %d, Mapping %d)\n", i, j );
               stopit( 338, status );
            }
         }
         after = astToString( maps[ i ] );
         if( *status == SAI__OK && ( !before || !after ||
                                     strcmp( before, after ) ) ) {
            printf( "      A write changed the Native dump of the CmpMap "
                    "written (case %d)\n", i );
            stopit( 339, status );
         }
         after = astFree( after );
      }
      before = astFree( before );
   }
   for( i = 0; i < 3; i++ ) astAnnul( maps[ i ] );
   for( j = 0; j < 6; j++ ) astAnnul( parts[ j ] );
   remove( file );
}

/* Write "obj" to "file" through a YamlChan in the NATIVE encoding, and
   return the Object a YamlChan reads back from it, or NULL. */
AstObject *native_roundtrip( AstObject *obj, const char *file ){
   AstObject *result = NULL;
   AstYamlChan *ch;

   ch = astYamlChan( NULL, NULL, "YamlEncoding=NATIVE,SinkFile=%s", file );
   if( astWrite( ch, obj ) == 1 ) {
      astAnnul( ch );
      ch = astYamlChan( NULL, NULL, "YamlEncoding=NATIVE,SourceFile=%s",
                        file );
      result = astRead( ch );
   }
   astAnnul( ch );
   remove( file );
   return result;
}

/* Read back a SpecFrame with an Ident and a standard of rest written in
   the NATIVE encoding. The SpecFrame's items follow the second IsA, and
   the first of them, SoR, has a name as long as IsA's. */
void test_native_item_after_isa( int *status ){
   AstObject *obj;
   AstObject *obj2;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   obj = (AstObject *) astSpecFrame( "Ident=spec,StdOfRest=Bary,"
                                     "RestFreq=1.4204 GHz" );
   obj2 = native_roundtrip( obj, "testyamlchan_item_after_isa.yaml" );
   if( !obj2 ) {
      stopit( 340, status );
   } else {
      if( !astTest( obj2, "StdOfRest" ) ||
          !chrMatch( astGetC( obj2, "StdOfRest" ), "Barycentric" ) ) {
         printf( "      The SoR item after the second IsA was lost\n" );
         stopit( 341, status );
      }
      if( !chrMatch( astGetC( obj2, "Ident" ), "spec" ) ||
          astGetD( obj2, "RestFreq" ) != astGetD( obj, "RestFreq" ) ) {
         stopit( 342, status );
      }
      astAnnul( obj2 );
   }
   astAnnul( obj );
}

/* Read string items whose text looks like a number from the NATIVE
   encoding, which writes them quoted, and read a document that quotes a
   numeric item, which the reader accepts. */
void test_native_quoted_text( int *status ){
   AstObject *obj;
   AstObject *obj2;
   AstYamlChan *ch;
   FILE *fd;
   const char *file = "testyamlchan_quoted_numbers.yaml";
   const char *document =
      "%YAML 1.1\n"
      "%TAG ! tag:starlink.ac.uk:ast/\n"
      "---\n"
      "ZoomMap: !ZoomMap\n"
      "  Nin: '2'\n"
      "  IsA: Mapping\n"
      "  Zoom: '3.0'\n"
      "...\n";
   const char *repeated =
      "%YAML 1.1\n"
      "%TAG ! tag:starlink.ac.uk:ast/\n"
      "---\n"
      "ZoomMap: !ZoomMap\n"
      "  Nin: 2\n"
      "  IsA: Mapping\n"
      "  Zoom: 3.0\n"
      "  Zoom: '4.0'\n"
      "...\n";

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   obj = (AstObject *) astFrame( 2, "Title=2300.0,Label(1)=1.0,"
                                 "Label(2)=1e3" );
   obj2 = native_roundtrip( obj, "testyamlchan_quoted_text.yaml" );
   if( !obj2 ) {
      stopit( 343, status );
   } else {
      if( !chrMatch( astGetC( obj2, "Title" ), "2300.0" ) ||
          !chrMatch( astGetC( obj2, "Label(1)" ), "1.0" ) ||
          !chrMatch( astGetC( obj2, "Label(2)" ), "1e3" ) ) {
         printf( "      A string that looks like a number lost its text: "
                 "\"%s\", \"%s\", \"%s\"\n", astGetC( obj2, "Title" ),
                 astGetC( obj2, "Label(1)" ), astGetC( obj2, "Label(2)" ) );
         stopit( 344, status );
      }
      astAnnul( obj2 );
   }
   astAnnul( obj );

   fd = fopen( file, "w" );
   if( !fd ) {
      stopit( 345, status ); /* LCOV_EXCL_LINE */
      return; /* LCOV_EXCL_LINE */
   }
   fputs( document, fd );
   fclose( fd );
   ch = astYamlChan( NULL, NULL, "SourceFile=%s", file );
   obj = astRead( ch );
   if( !obj ) {
      stopit( 346, status );
   } else {
      if( astGetI( obj, "Nin" ) != 2 || astGetD( obj, "Zoom" ) != 3.0 ) {
         stopit( 347, status );
      }
      astAnnul( obj );
   }
   astAnnul( ch );
   remove( file );

/* An item repeated in a mapping is read from its first value, which is
   plain here, not from the quoted text of a later one. */
   fd = fopen( file, "w" );
   if( !fd ) {
      stopit( 352, status ); /* LCOV_EXCL_LINE */
      return; /* LCOV_EXCL_LINE */
   }
   fputs( repeated, fd );
   fclose( fd );
   ch = astYamlChan( NULL, NULL, "SourceFile=%s", file );
   obj = astRead( ch );
   if( !obj ) {
      stopit( 353, status );
   } else {
      if( astGetD( obj, "Zoom" ) != 3.0 ) {
         printf( "      A repeated item was read as %.17g, not its first "
                 "value 3\n", astGetD( obj, "Zoom" ) );
         stopit( 354, status );
      }
      astAnnul( obj );
   }
   astAnnul( ch );
   remove( file );
}

/* Write doubles that need all their significant digits in the NATIVE
   encoding, each of which must read back exactly, and write one in an
   ASDF document, which drops the last two digits as rounding error. */
void test_native_double_digits( int *status ){
   AstFrameSet *fs;
   AstMapping *map;
   AstObject *obj2;
   const char *file = "testyamlchan_double_digits.asdf";
   double values[ 5 ];
   double zoom;
   int failed;
   int i;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   values[ 0 ] = nextafter( 0.5, 1.0 );
   values[ 1 ] = nextafter( 0.17, 0.0 );
   values[ 2 ] = nextafter( 20.0, 21.0 );
   values[ 3 ] = nextafter( 1.0E-26, 1.0 );
   values[ 4 ] = -nextafter( 50.0, 0.0 );

   for( i = 0; i < 5 && *status == SAI__OK; i++ ) {
      map = (AstMapping *) astZoomMap( 2, values[ i ], " " );
      obj2 = native_roundtrip( (AstObject *) map,
                               "testyamlchan_double_digits.yaml" );
      if( !obj2 ) {
         stopit( 348, status );
      } else {
         zoom = astGetD( obj2, "Zoom" );
         if( zoom != values[ i ] ) {
            printf( "      Zoom %.17g read back as %.17g\n", values[ i ],
                    zoom );
            stopit( 349, status );
         }
         astAnnul( obj2 );
      }
      astAnnul( map );
   }

   fs = astFrameSet( astFrame( 1, "Domain=A" ), " " );
   map = (AstMapping *) astZoomMap( 1, values[ 0 ], " " );
   astAddFrame( fs, AST__BASE, map, astFrame( 1, "Domain=B" ) );
   if( write_asdf_file( (AstObject *) fs, file, &failed ) != 1 || failed ) {
      stopit( 350, status );
   } else if( !file_contains( file, "factor: 0.5\n" ) ||
              file_contains( file, "0.50000000000000011" ) ) {
      printf( "      An ASDF document did not drop the last two digits of "
              "0.50000000000000011\n" );
      stopit( 351, status );
   }
   astAnnul( map );
   astAnnul( fs );
   remove( file );
}


/* A YamlChan dump holding an item whose name is too long for a Channel
   (PreserveName) is refused with an error. When the dump also held an
   item of the Channel class, the YamlChan loader went on to compare the
   YamlEnc text it could not read, and crashed. */
void test_load_long_item_name( int *status ){
   AstObject *obj;
   AstYamlChan *ch;
   char *dump;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   ch = astYamlChan( NULL, NULL, "Indent=3,PreserveName=1,YamlEncoding=NATIVE" );
   dump = astToString( ch );
   astAnnul( ch );
   if( !dump ) {
      stopit( 355, status ); /* LCOV_EXCL_LINE */
      return; /* LCOV_EXCL_LINE */
   }

   err_buf[0] = '\0';
   astSetPutErr( capture_err );
   obj = astFromString( dump );
   astSetPutErr( NULL );
   if( astOK ) {
      if( obj ) astAnnul( obj ); /* LCOV_EXCL_LINE */
      stopit( 356, status ); /* LCOV_EXCL_LINE */
   } else {
      astClearStatus;
      if( !strstr( err_buf, "PreserveName = 1" ) ) {
         printf( "      Unexpected error: %s", err_buf ); /* LCOV_EXCL_LINE */
         stopit( 357, status ); /* LCOV_EXCL_LINE */
      }
   }
   dump = astFree( dump );
}


/* An item of a NATIVE Object whose value is a YAML mapping with no AST
   class tag, whether the item is a scalar or an Object, is refused with
   an error. The read took the class of such a mapping to be a NULL
   string, and crashed. */
void test_native_untagged_object( int *status ){
   AstObject *obj;
   AstYamlChan *ch;
   FILE *fd;
   const char *file = "testyamlchan_untagged.yaml";
   const char *documents[] = {
      "%YAML 1.1\n"
      "%TAG ! tag:starlink.ac.uk:ast/\n"
      "---\n"
      "ZoomMap: !ZoomMap\n"
      "  Nin: 1\n"
      "  IsA: Mapping\n"
      "  Zoom:\n"
      "    value: 2.5\n"
      "...\n",
      "%YAML 1.1\n"
      "%TAG ! tag:starlink.ac.uk:ast/\n"
      "---\n"
      "CmpMap: !CmpMap\n"
      "  Nin: 1\n"
      "  IsA: Mapping\n"
      "  MapA: !<tag:stsci.edu:asdf/transform/shift-1.2.0>\n"
      "    offset: 4.0\n"
      "  MapB: !ZoomMap\n"
      "    Nin: 1\n"
      "    IsA: Mapping\n"
      "    Zoom: 2.0\n"
      "...\n"
   };
   int i;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 2 && *status == SAI__OK; i++ ) {
      fd = fopen( file, "w" );
      if( !fd ) {
         stopit( 358, status ); /* LCOV_EXCL_LINE */
         return; /* LCOV_EXCL_LINE */
      }
      fputs( documents[ i ], fd );
      fclose( fd );

      ch = astYamlChan( NULL, NULL, "SourceFile=%s", file );
      err_buf[0] = '\0';
      astSetPutErr( capture_err );
      obj = astRead( ch );
      astSetPutErr( NULL );
      if( astOK ) {
         if( obj ) astAnnul( obj ); /* LCOV_EXCL_LINE */
         stopit( 359, status ); /* LCOV_EXCL_LINE */
      } else {
         astClearStatus;
         if( !strstr( err_buf, "is a YAML mapping or sequence that is not "
                      "tagged as an AST Object" ) ) {
            printf( "      Unexpected error: %s", err_buf ); /* LCOV_EXCL_LINE */
            stopit( 360, status ); /* LCOV_EXCL_LINE */
         }
      }
      astAnnul( ch );
      remove( file );
   }
}


/* A 64-bit integer that a double cannot hold, or that is beyond the
   range of a double's exact integers, is read back exactly from the
   NATIVE encoding. The reading layer holds a plain integer too large for
   an int as a double, and the integer was given to the Channel as that
   double. */
void test_native_large_integer( int *status ){
   AstKeyMap *km;
   AstObject *obj2;
   const char *keys[] = { "Above2To53", "Max", "Min", "AboveInt" };
   int64_t values[ 4 ];
   int64_t value;
   int i;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   values[ 0 ] = INT64_C( 9007199254740993 );
   values[ 1 ] = INT64_MAX;
   values[ 2 ] = INT64_MIN;
   values[ 3 ] = INT64_C( 3000000000 );

   km = astKeyMap( " " );
   for( i = 0; i < 4; i++ ) astMapPut0K( km, keys[ i ], values[ i ], NULL );
   obj2 = native_roundtrip( (AstObject *) km,
                            "testyamlchan_large_integer.yaml" );
   if( !obj2 ) {
      stopit( 361, status );
   } else {
      for( i = 0; i < 4; i++ ) {
         if( !astMapGet0K( (AstKeyMap *) obj2, keys[ i ], &value ) ||
             value != values[ i ] ) {
            printf( "      %s %lld read back as %lld\n", keys[ i ],
                    (long long) values[ i ], (long long) value );
            stopit( 362, status );
         }
      }
      astAnnul( obj2 );
   }
   astAnnul( km );
}


/* Write the YAML document "text" to the file "file" and read an Object
   from it, collecting any error messages in err_buf. Return NULL, with
   the error cleared, if none could be read. The file is removed. */
static AstObject *read_yaml_text( const char *text, const char *file ){
   AstObject *obj;
   FILE *fd;

   fd = fopen( file, "w" );
   if( !fd ) return NULL; /* LCOV_EXCL_LINE */
   fputs( text, fd );
   fclose( fd );
   obj = read_asdf_file( file );
   remove( file );
   return obj;
}


/* An item of a NATIVE Object named IsA or End whose value is an Object
   is read as any other Object item, so a CmpMap with such an item in
   place of its MapA cannot be loaded. The read crashed taking the item
   for the end of a class, whose class name it compared. */
void test_native_isa_end_object( int *status ){
   AstObject *obj;
   const char *documents[] = {
      "%YAML 1.1\n"
      "%TAG ! tag:starlink.ac.uk:ast/\n"
      "---\n"
      "CmpMap: !CmpMap\n"
      "  Nin: 1\n"
      "  IsA: !ZoomMap\n"
      "    Nin: 1\n"
      "    IsA: Mapping\n"
      "    Zoom: 2.0\n"
      "...\n",
      "%YAML 1.1\n"
      "%TAG ! tag:starlink.ac.uk:ast/\n"
      "---\n"
      "CmpMap: !CmpMap\n"
      "  Nin: 1\n"
      "  IsA: Mapping\n"
      "  End: !ZoomMap\n"
      "    Nin: 1\n"
      "    IsA: Mapping\n"
      "    Zoom: 2.0\n"
      "...\n"
   };
   int i;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 2 && *status == SAI__OK; i++ ) {
      obj = read_yaml_text( documents[ i ], "testyamlchan_isa_end.yaml" );
      if( obj ) {
         astAnnul( obj ); /* LCOV_EXCL_LINE */
         stopit( 363, status ); /* LCOV_EXCL_LINE */
      } else if( !strstr( err_buf, "The first component Mapping is "
                          "missing" ) ) {
         printf( "      Unexpected error: %s", err_buf ); /* LCOV_EXCL_LINE */
         stopit( 364, status ); /* LCOV_EXCL_LINE */
      }
   }
}



/* A document whose mapping has an item of its own named SOURCE_TEXT, the
   name of the entry that holds the texts of the mapping's quoted
   scalars, is read, ASDF or NATIVE. No texts are kept for that mapping,
   so a NATIVE item in it is given as its value. The read failed when the
   mapping also held a quoted scalar. */
void test_source_text_key( int *status ){
   AstFrame *frm;
   AstObject *obj;
   double zoom;
   const char *asdf =
      "#ASDF 1.0.0\n"
      "%YAML 1.1\n"
      "%TAG ! tag:stsci.edu:asdf/\n"
      "--- !core/asdf-1.1.0\n"
      "wcs: !<tag:stsci.edu:gwcs/wcs-1.0.0>\n"
      "  name: ''\n"
      "  steps:\n"
      "  - !<tag:stsci.edu:gwcs/step-1.0.0>\n"
      "    frame: !<tag:stsci.edu:gwcs/frame-1.0.0>\n"
      "      SOURCE_TEXT: 5\n"
      "      name: 'pixel'\n"
      "    transform: !transform/shift-1.2.0\n"
      "      offset: 4.0\n"
      "  - !<tag:stsci.edu:gwcs/step-1.0.0>\n"
      "    frame: !<tag:stsci.edu:gwcs/frame-1.0.0>\n"
      "      name: world\n"
      "...\n";
   const char *native =
      "%YAML 1.1\n"
      "%TAG ! tag:starlink.ac.uk:ast/\n"
      "---\n"
      "ZoomMap: !ZoomMap\n"
      "  SOURCE_TEXT: 5\n"
      "  Ident: '1.0'\n"
      "  IsA: Object\n"
      "  Nin: 1\n"
      "  IsA: Mapping\n"
      "  Zoom: '2.5'\n"
      "...\n";

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   obj = read_yaml_text( asdf, "testyamlchan_source_text.asdf" );
   if( !obj || !astIsAFrameSet( obj ) ) {
      printf( "      ASDF document not read: %s", err_buf ); /* LCOV_EXCL_LINE */
      stopit( 365, status ); /* LCOV_EXCL_LINE */
   } else {
      frm = astGetFrame( (AstFrameSet *) obj, AST__BASE );
      if( strcmp( astGetC( frm, "Domain" ), "PIXEL" ) ) {
         stopit( 366, status ); /* LCOV_EXCL_LINE */
      }
      frm = astAnnul( frm );
   }
   if( obj ) obj = astAnnul( obj );

   obj = read_yaml_text( native, "testyamlchan_source_text.yaml" );
   if( !obj || !astIsAZoomMap( obj ) ) {
      printf( "      NATIVE document not read: %s", err_buf ); /* LCOV_EXCL_LINE */
      stopit( 367, status ); /* LCOV_EXCL_LINE */
   } else {
      zoom = astGetD( obj, "Zoom" );
      if( zoom != 2.5 || strcmp( astGetC( obj, "Ident" ), "1" ) ) {
         printf( "      Zoom %g Ident %s\n", zoom, /* LCOV_EXCL_LINE */
                 astGetC( obj, "Ident" ) ); /* LCOV_EXCL_LINE */
         stopit( 368, status ); /* LCOV_EXCL_LINE */
      }
   }
   if( obj ) obj = astAnnul( obj );
}

/* Write a CmpMap that is, as a whole, one affine, and one that is one
   rotate3d, each with an ID and each with an Ident. The affine or
   rotate3d written takes the CmpMap's Ident as its name when the
   PreserveName attribute of the YamlChan is set, and its ID otherwise.
   Then write a FrameSet holding the affine with an Ident, which must read
   back holding a Mapping with that Ident. */
void test_write_whole_cmpmap_name( int *status ){
   AstFrameSet *fs;
   AstMapping *map;
   AstObject *obj;
   AstYamlChan *ch;
   char *dump;
   const char *attr[ 2 ] = { "ID", "Ident" };
   const char *file = "testyamlchan_whole_cmpmap_name.asdf";
   const char *kind[ 2 ] = { "affine", "rotate3d" };
   const char *tag[ 2 ] = { "!transform/affine-", "!transform/rotate3d-" };
   double m[ 4 ] = { 0.6, -0.8, 0.8, 0.6 };
   double r[ 9 ] = { 0.0, 1.0, 0.0, -1.0, 0.0, 0.0, 0.0, 0.0, 1.0 };
   double shift[ 2 ] = { 1.0, 2.0 };
   int imap;
   int nobj;
   int preserve;

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( imap = 0; imap < 2; imap++ ) {
      for( preserve = 0; preserve < 2 && *status == SAI__OK; preserve++ ) {
         if( imap == 0 ) {
            map = (AstMapping *) astCmpMap( astMatrixMap( 2, 2, 0, m, " " ),
                                            astShiftMap( 2, shift, " " ),
                                            1, " " );
         } else {
            map = (AstMapping *) astCmpMap( astCmpMap( astSphMap( "Invert=1" ),
                                                       astMatrixMap( 3, 3, 0,
                                                                     r, " " ),
                                                       1, " " ),
                                            astSphMap( " " ), 1, " " );
         }
         astSetC( map, attr[ preserve ], "whole" );

         ch = astYamlChan( NULL, NULL, "YamlEncoding=ASDF,PreserveName=%d",
                           preserve );
         astSet( ch, "SinkFile=%s", file );
         nobj = astWrite( ch, map );
         astAnnul( ch );
         if( nobj != 1 || file_count( file, tag[ imap ] ) != 1 ||
             file_count( file, "name: whole\n" ) != 1 ) {
            printf( "  A CmpMap that is one %s, with an %s, was not "
                    "written as one %s with that name\n", kind[ imap ],
                    attr[ preserve ], kind[ imap ] );
            stopit( 369, status );
         }
         astAnnul( map );
      }
   }

   if( *status == SAI__OK ) {
      map = (AstMapping *) astCmpMap( astMatrixMap( 2, 2, 0, m, " " ),
                                      astShiftMap( 2, shift, " " ), 1,
                                      "Ident=whole" );
      fs = astFrameSet( astFrame( 2, "Domain=PIXEL" ), " " );
      astAddFrame( fs, AST__BASE, map, astFrame( 2, "Domain=WORLD" ) );
      ch = astYamlChan( NULL, NULL, "YamlEncoding=ASDF,PreserveName=1" );
      astSet( ch, "SinkFile=%s", file );
      nobj = astWrite( ch, fs );
      astAnnul( ch );

      ch = astYamlChan( NULL, NULL, "PreserveName=1" );
      astSet( ch, "SourceFile=%s", file );
      obj = astRead( ch );
      astAnnul( ch );
      dump = obj ? astToString( obj ) : NULL;
      if( nobj != 1 || !dump || !strstr( dump, "Ident = \"whole\"" ) ) {
         printf( "  A FrameSet holding an affine with an Ident was not "
                 "read back holding a Mapping with that Ident\n" );
         stopit( 370, status );
      }
      dump = astFree( dump );
      if( obj ) astAnnul( obj );
      astAnnul( fs );
      astAnnul( map );
   }
   remove( file );
}

/* Read an ASDF constant whose "dimensions" property, the number of
   inputs of the PermMap it is read as, is 1, which must be read, and is
   0, negative, one more than a Mapping may have (AST__MXAXES) and a
   thousand million, each of which must be refused for that property. */
void test_read_constant_dimensions( int *status ){
   AstObject *obj;
   char text[ 1200 ];
   int i;
   static const char *dims[] = { "1", "0", "-1", "65537", "1000000000" };

   if( *status != SAI__OK ) return; /* LCOV_EXCL_LINE */

   for( i = 0; i < 5 && *status == SAI__OK; i++ ) {
      snprintf( text, sizeof( text ),
                "#ASDF 1.0.0\n"
                "%%YAML 1.1\n"
                "%%TAG ! tag:stsci.edu:asdf/\n"
                "--- !core/asdf-1.1.0\n"
                "wcs: !<tag:stsci.edu:gwcs/wcs-1.4.0>\n"
                "  name: ''\n"
                "  steps:\n"
                "  - !<tag:stsci.edu:gwcs/step-1.3.0>\n"
                "    frame: !<tag:stsci.edu:gwcs/frame-1.2.0>\n"
                "      axes_names: [x]\n"
                "      name: pixel\n"
                "    transform: !transform/constant-1.4.0\n"
                "      dimensions: %s\n"
                "      value: 2.5\n"
                "  - !<tag:stsci.edu:gwcs/step-1.3.0>\n"
                "    frame: !<tag:stsci.edu:gwcs/frame-1.2.0>\n"
                "      axes_names: [y]\n"
                "      name: world\n"
                "    transform: null\n"
                "...\n", dims[ i ] );
      obj = read_yaml_text( text, "testyamlchan_constant_dimensions.asdf" );
      if( i == 0 ) {
         if( !obj || !astIsAFrameSet( obj ) ) {
            printf( "  A constant of 1 dimension was not read:\n%s",
                    err_buf );
            stopit( 371, status );
         }
      } else if( obj || !strstr( err_buf, "Property 'dimensions'" ) ) {
         printf( "  A constant of %s dimensions was not refused for its "
                 "dimensions:\n%s", dims[ i ], err_buf );
         stopit( 372, status );
      }
      if( obj ) obj = astAnnul( obj );
   }
}

void test_jyear_equinox( int *status ){
/* An equinox given as {value: 2000.0, format: jyear} must come back as
   epoch 2000. GetTime() has to prepend the "J" that the TimeFrame needs,
   and its guard tested the format string rather than the value; since
   "jyear" itself starts with a "j" the prefix was never added and the bare
   number was read as an MJD, giving epoch 1864 - wrong by the best part of
   two degrees of precession, with nothing reported. */
   AstFrameSet *fs;
   AstYamlChan *ch;
   double equinox;

   if( *status != SAI__OK )
      return;

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/"
           "fk5_jyear_equinox.asdf", fixture_dir() );
   fs = (AstFrameSet *) astRead( ch );
   ch = astAnnul( ch );
   if( !fs ) {
      stopit( 373, status );
      return;
   }

   equinox = astGetD( fs, "Equinox" );
   fs = astAnnul( fs );

   if( fabs( equinox - 2000.0 ) > 1.0E-6 ){
      if( *status == SAI__OK )
         printf( "Equinox: got %.10g expected 2000\n", equinox );
      stopit( 374, status );
   }

   if( *status != SAI__OK )
      printf( "jyear equinox regression test failed\n" );
}

void test_ortho_polynomial_basis( int *status ){
/* A chebyshev ortho_polynomial must read; any other basis must be refused
   rather than evaluated with Chebyshev basis functions. The two fixtures
   differ only in polynomial_type and hold a single degree-2 term, so at
   x = 0.3 the value is 10 + T2(0.3) = 9.18 for chebyshev and would be
   10 + P2(0.3) = 9.635 for legendre. Before this check both returned 9.18. */
   AstFrameSet *fs;
   AstMapping *map;
   AstYamlChan *ch;
   double in[ 2 ] = { 0.3, 0.0 };
   double out[ 1 ];

   if( *status != SAI__OK )
      return;

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/"
           "ortho_chebyshev.asdf", fixture_dir() );
   fs = (AstFrameSet *) astRead( ch );
   ch = astAnnul( ch );
   if( !fs ) {
      stopit( 140, status );
      return;
   }
   map = astGetMapping( fs, AST__BASE, AST__CURRENT );
   fs = astAnnul( fs );
   astTranN( map, 1, 2, 1, in, 1, 1, 1, out );
   map = astAnnul( map );

   if( fabs( out[ 0 ] - 9.18 ) > 1.0E-10 ){
      if( *status == SAI__OK )
         printf( "chebyshev ortho_polynomial: got %.15g expected 9.18\n",
                 out[ 0 ] );
      stopit( 141, status );
      return;
   }

/* The legendre fixture must be refused. The read is meant to fail, so it
   reports an error; say so first, then check astOK (an AST error does not
   reach this file's own status variable) and clear it before carrying on. */
   printf( " The following YamlChan error is expected:\n" );
   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/"
           "ortho_legendre.asdf", fixture_dir() );
   fs = (AstFrameSet *) astRead( ch );
   ch = astAnnul( ch );
   if( astOK ) {
      printf( "a legendre ortho_polynomial was read as a Chebyshev\n" );
      if( fs ) fs = astAnnul( fs );
      stopit( 142, status );
   }
   astClearStatus;

   if( *status != SAI__OK )
      printf( "ortho_polynomial basis regression test failed\n" );
}

void test_ndarray_1_2( int *status ){
/* An inline core/ndarray tagged 1.2.0 must be accepted. The ceiling was
   1.1, so the whole WCS was refused with "unsupported minor version
   number 2" rather than degrading; asdf-standard 1.5.0 publishes 1.2.0,
   which only factors the datatype definitions out into their own schema
   and references them, leaving the enums and the structured-field shape
   unchanged. Every other tag here is at a version the old ceilings
   already accepted, so this fixture isolates that one. */
   double xin[ 2 ] = { 1.0, 1.0 };
   double yin[ 2 ] = { 1.0, 2.0 };
   double xout[ 2 ];
   double yout[ 2 ];
   double xexp[ 2 ] = { 7.0, 7.0 };
   double yexp[ 2 ] = { 10.0, 13.0 };
   AstFrameSet *fs;
   AstMapping *map;
   AstYamlChan *ch;
   int i;

   if( *status != SAI__OK )
      return;

   ch = astYamlChan( NULL, NULL, " " );
   astSet( ch, "SourceFile=%s/fixtures/programs/testyamlchan/ndarray_1_2.asdf",
           fixture_dir() );
   fs = (AstFrameSet *) astRead( ch );
   ch = astAnnul( ch );
   if( !fs ) {
      printf( "could not read a WCS using core/ndarray-1.2.0\n" );
      stopit( 375, status );
      return;
   }

   map = astGetMapping( fs, AST__BASE, AST__CURRENT );
   fs = astAnnul( fs );
   astTran2( map, 2, xin, yin, 1, xout, yout );
   map = astAnnul( map );

   for( i = 0; i < 2; i++ ){
      if( fabs( xout[ i ] - xexp[ i ] ) > 1.0E-10 ||
          fabs( yout[ i ] - yexp[ i ] ) > 1.0E-10 ){
         if( *status == SAI__OK )
            printf( "ndarray_1_2 point %d: got (%.15g,%.15g) expected "
                    "(%.15g,%.15g)\n", i, xout[ i ], yout[ i ], xexp[ i ],
                    yexp[ i ] );
         stopit( 376 + i, status );
         break;
      }
   }

   if( *status != SAI__OK )
      printf( "core/ndarray-1.2.0 regression test failed\n" );
}

#endif /* YAML_BACKEND */
