/*
*  Name:
*     gen_proj_heads
*  Purpose:
*     Write the FITS headers of the projection sweep used by testgridgeom.
*  Description:
*     Writes one small header for every projection that the WcsMap class
*     supports, at a reference point on the Galactic equator and at an
*     oblique one, into the directory named on the command line (the
*     current directory by default), and prints the matching rows of
*     fixtures/plot/geometry.txt to standard output.
*
*     The headers are committed under fixtures/plot/proj; this program
*     exists so that they can be regenerated, or the set extended,
*     reproducibly.  Whole-sky projections cover the whole sphere at 0.45
*     degrees per pixel; zenithal projections cover a 120 degree field at
*     0.3 degrees per pixel.  Projections that need PV parameters are given
*     conventional values.  NCP is undefined at a reference latitude of
*     zero (FitsChan rewrites it as SIN with PV2_2 = cot CRVAL2), so it has
*     only the oblique header.
*  Usage:
*     gen_proj_heads [DIR] > rows.txt
*  Notes:
*     - This is a native C program with no Fortran original.
*     - It uses no AST functions; it is a check program only so that it is
*       built and distributed with the other test sources.
*/
#include <stdio.h>
#include <string.h>

typedef struct Proj {
   const char *code;       /* Projection code as in CTYPE */
   int n1;                 /* NAXIS1 */
   int n2;                 /* NAXIS2 */
   double cdelt;           /* Pixel size in degrees */
   int oblique_only;       /* Non-zero if there is no equatorial header */
   const char *pv[ 9 ];    /* Projection parameter cards, NULL terminated */
} Proj;

/* Whole sky at 0.45 degrees per pixel. */
#define SKY 800, 400, 0.45

/* A 120 degree field at 0.3 degrees per pixel. */
#define FIELD 400, 400, 0.3

static const Proj projs[] = {
   /* Zenithal */
   { "AZP", FIELD, 0, { "PV2_1   = 2.0", "PV2_2   = 30.0", NULL } },
   { "SZP", FIELD, 0, { "PV2_1   = 2.0", "PV2_2   = 180.0", "PV2_3   = 60.0", NULL } },
   { "TAN", FIELD, 0, { NULL } },
   { "STG", FIELD, 0, { NULL } },
   { "SIN", FIELD, 0, { "PV2_1   = 0.0", "PV2_2   = 0.0", NULL } },
   { "ARC", FIELD, 0, { NULL } },
   { "ZPN", FIELD, 0, { "PV2_1   = 1.0", "PV2_3   = -0.05", NULL } },
   { "ZEA", FIELD, 0, { NULL } },
   { "AIR", FIELD, 0, { "PV2_1   = 45.0", NULL } },
   { "NCP", FIELD, 1, { NULL } },
   { "TPN", FIELD, 0, { "PV1_1   = 1.0", "PV2_1   = 1.0", "PV1_7   = 1.0E-6", "PV2_10  = 1.0E-6", NULL } },
   /* Cylindrical */
   { "CYP", SKY, 0, { "PV2_1   = 1.0", "PV2_2   = 1.0", NULL } },
   { "CEA", SKY, 0, { "PV2_1   = 1.0", NULL } },
   { "CAR", SKY, 0, { NULL } },
   { "MER", SKY, 0, { NULL } },
   /* Pseudo-cylindrical */
   { "SFL", SKY, 0, { NULL } },
   { "GLS", SKY, 0, { NULL } },
   { "PAR", SKY, 0, { NULL } },
   { "MOL", SKY, 0, { NULL } },
   { "AIT", SKY, 0, { NULL } },
   /* Conic.  The reference point of a conic is at native latitude theta_a
      and of Bonne's projection at theta_1, so these must differ from the
      oblique CRVAL2 of 45 or the native pole would coincide with the
      Galactic pole and the oblique header would not be oblique. */
   { "COP", SKY, 0, { "PV2_1   = 25.0", "PV2_2   = 15.0", NULL } },
   { "COE", SKY, 0, { "PV2_1   = 25.0", "PV2_2   = 15.0", NULL } },
   { "COD", SKY, 0, { "PV2_1   = 25.0", "PV2_2   = 15.0", NULL } },
   { "COO", SKY, 0, { "PV2_1   = 25.0", "PV2_2   = 15.0", NULL } },
   /* Polyconic and Bonne */
   { "PCO", SKY, 0, { NULL } },
   { "BON", SKY, 0, { "PV2_1   = 25.0", NULL } },
   /* Quad-cube */
   { "TSC", 800, 600, 0.45, 0, { NULL } },
   { "CSC", 800, 600, 0.45, 0, { NULL } },
   { "QSC", 800, 600, 0.45, 0, { NULL } },
   /* HEALPix */
   { "HPX", SKY, 0, { NULL } },
   { "XPH", 800, 800, 0.45, 0, { NULL } },
   { NULL, 0, 0, 0.0, 0, { NULL } }
};

/* Write one header and print its two table rows. Returns non-zero on
   failure. */
static int write_header( const char *dir, const Proj *p, int oblique ) {
   char path[ 1024 ];
   char lower[ 8 ];
   char name[ 32 ];
   const char *const *pv;
   FILE *fp;
   int i;

   for ( i = 0; p->code[ i ] && i < 7; i++ ) {
      lower[ i ] = (char) ( p->code[ i ] + ( 'a' - 'A' ) );
   }
   lower[ i ] = '\0';
   snprintf( name, sizeof( name ), "%s%s", lower, oblique ? "-oblique" : "" );
   snprintf( path, sizeof( path ), "%s/%s.head", dir, name );

   fp = fopen( path, "w" );
   if ( !fp ) {
      fprintf( stderr, "gen_proj_heads: cannot write %s\n", path );
      return 1;
   }
   fprintf( fp, "NAXIS   = 2\n" );
   fprintf( fp, "NAXIS1  = %d\n", p->n1 );
   fprintf( fp, "NAXIS2  = %d\n", p->n2 );
   fprintf( fp, "CTYPE1  = 'GLON-%s'\n", p->code );
   fprintf( fp, "CTYPE2  = 'GLAT-%s'\n", p->code );
   fprintf( fp, "CRVAL1  = %g\n", oblique ? 120.0 : 0.0 );
   fprintf( fp, "CRVAL2  = %g\n", oblique ? 45.0 : 0.0 );
   fprintf( fp, "CRPIX1  = %g\n", p->n1 / 2.0 + 0.5 );
   fprintf( fp, "CRPIX2  = %g\n", p->n2 / 2.0 + 0.5 );
   fprintf( fp, "CDELT1  = %g\n", -p->cdelt );
   fprintf( fp, "CDELT2  = %g\n", p->cdelt );
   for ( pv = p->pv; *pv; pv++ ) fprintf( fp, "%s\n", *pv );
   fclose( fp );

   printf( "%s-galactic | plot/proj/%s.head | Grid=1,System=Galactic |  |  | residual\n", name, name );
   printf( "%s-fk5 | plot/proj/%s.head | Grid=1,System=FK5 |  |  | residual\n", name, name );
   return 0;
}

int main( int argc, char **argv ) {
   const char *dir = argc > 1 ? argv[ 1 ] : ".";
   const Proj *p;
   int nfail = 0;

   for ( p = projs; p->code; p++ ) {
      if ( !p->oblique_only ) nfail += write_header( dir, p, 0 );
      nfail += write_header( dir, p, 1 );
   }
   return nfail ? 1 : 0;
}
