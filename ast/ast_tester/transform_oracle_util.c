/*
 * transform_oracle_util.c
 *
 * Shared helpers for gen_transform_oracle and check_transform_oracle:
 * tolerance comparison, low-discrepancy sampling, fixture loading, and
 * full-precision double formatting/parsing.  Public AST API only.
 */
#include "transform_oracle.h"
#include <dirent.h>
#include <sys/stat.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int oracle_within_tol( double got, double ref, double rtol, double atol ) {
    int got_bad = ( got == AST__BAD );
    int ref_bad = ( ref == AST__BAD );
    if ( got_bad || ref_bad ) return ( got_bad && ref_bad );
    if ( isnan( got ) || isnan( ref ) ) return 0;
    /* An overflow (e.g. a MathMap exp) yields an infinity, and no tolerance
       expression can compare one: got - ref is NaN for two infinities.  Two
       infinities of the same sign are an exact match; anything else is not. */
    if ( isinf( got ) || isinf( ref ) ) return ( got == ref );
    return fabs( got - ref ) <= atol + rtol * fabs( ref );
}

int oracle_within_tol_wrap( double got, double ref, double rtol, double atol ) {
    if ( oracle_within_tol( got, ref, rtol, atol ) ) return 1;
    if ( got == AST__BAD || ref == AST__BAD ) return 0;
    if ( isnan( got ) || isnan( ref ) ) return 0;
    /* Angles in radians are periodic: a longitude can emerge as 0 vs 2*pi
       or +pi vs -pi across architectures.  Accept a difference of one full
       turn. */
    double twopi = 2.0 * acos( -1.0 );
    return fabs( fabs( got - ref ) - twopi ) <= atol + rtol * fabs( ref );
}

double oracle_axis_scale( const double *v, int n ) {
    double scale = 0.0;
    for ( int i = 0; i < n; i++ ) {
        if ( v[i] == AST__BAD || !isfinite( v[i] ) ) continue;
        if ( fabs( v[i] ) > scale ) scale = fabs( v[i] );
    }
    return scale;
}

double oracle_axis_atol( double atol, double scale ) {
    return ( scale > 0.0 && scale < 1.0 ) ? atol * scale : atol;
}

/* Number of sampled points per fixture (tunable). */
#define ORACLE_NPOINT 24

/* Distinct prime bases per axis; extended cyclically beyond the table. */
static const unsigned oracle_primes[] = {
    2u, 3u, 5u, 7u, 11u, 13u, 17u, 19u, 23u, 29u, 31u, 37u
};

double oracle_halton( unsigned index, unsigned base ) {
    double f = 1.0, r = 0.0;
    while ( index > 0u ) {
        f /= (double) base;
        r += f * (double) ( index % base );
        index /= base;
    }
    return r;
}

int oracle_sample_axis_count( void ) { return ORACLE_NPOINT; }

void oracle_sample_points( int naxis, const double *lo, const double *hi,
                           int npoint, double **out ) {
    /* First four rows are deterministic edge/structure points. */
    for ( int a = 0; a < naxis; a++ ) {
        double zero = 0.0 < lo[a] ? lo[a] : ( 0.0 > hi[a] ? hi[a] : 0.0 );
        if ( npoint > 0 ) out[a][0] = lo[a];                 /* all-lo  */
        if ( npoint > 1 ) out[a][1] = hi[a];                 /* all-hi  */
        if ( npoint > 2 ) out[a][2] = zero;                  /* zero    */
        if ( npoint > 3 ) out[a][3] = 0.5 * ( lo[a] + hi[a] ); /* mid   */
    }
    /* Remaining rows: Halton spread, distinct prime base per axis. */
    int nedge = npoint < 4 ? npoint : 4;
    for ( int a = 0; a < naxis; a++ ) {
        unsigned base = oracle_primes[ (size_t) a % ( sizeof(oracle_primes)
                                       / sizeof(oracle_primes[0]) ) ];
        for ( int i = nedge; i < npoint; i++ ) {
            double u = oracle_halton( (unsigned)( i - nedge + 1 ), base );
            out[a][i] = lo[a] + u * ( hi[a] - lo[a] );
        }
    }
}

void oracle_sample_points_log( int naxis, double minabs, double maxabs,
                               int npoint, double **out ) {
    /* First four rows are deterministic: all -maxabs, all +maxabs, zero, and
       the geometric mid-point of the magnitudes. */
    double mid = sqrt( minabs * maxabs );
    for ( int a = 0; a < naxis; a++ ) {
        if ( npoint > 0 ) out[a][0] = -maxabs;
        if ( npoint > 1 ) out[a][1] = maxabs;
        if ( npoint > 2 ) out[a][2] = 0.0;
        if ( npoint > 3 ) out[a][3] = mid;
    }
    /* Remaining rows: the same Halton spread as oracle_sample_points, with
       each u in (0,1) mapped to v = 2u-1 in (-1,1), whose sign is the
       value's sign and whose magnitude places it logarithmically between
       minabs and maxabs. */
    int nedge = npoint < 4 ? npoint : 4;
    double ratio = maxabs / minabs;
    for ( int a = 0; a < naxis; a++ ) {
        unsigned base = oracle_primes[ (size_t) a % ( sizeof(oracle_primes)
                                       / sizeof(oracle_primes[0]) ) ];
        for ( int i = nedge; i < npoint; i++ ) {
            double u = oracle_halton( (unsigned)( i - nedge + 1 ), base );
            double v = 2.0 * u - 1.0;
            double mag = minabs * pow( ratio, fabs( v ) );
            out[a][i] = v < 0.0 ? -mag : mag;
        }
    }
}

void oracle_format_double( char *buf, size_t buflen, double v ) {
    if ( v == AST__BAD ) { snprintf( buf, buflen, "%s", ORACLE_BAD_TOKEN ); }
    else                 { snprintf( buf, buflen, "%.17g", v ); }
}

double oracle_parse_double( const char *tok, int *ok ) {
    if ( strcmp( tok, ORACLE_BAD_TOKEN ) == 0 ) { *ok = 1; return AST__BAD; }
    char *end = NULL;
    double v = strtod( tok, &end );
    *ok = ( end != tok && *end == '\0' );
    return v;
}

/* A fixture holding an IntraMap names a private transformation function, and its
   dump cannot be read until that function is registered.  Both the generator and
   the checker need the same four registrations simplify.c makes: if only one of
   them had them, the generator would write sections the checker could not load.
   Registering here keeps the two in step by construction. */
static void OracleIntraTran( AstMapping *mapping, int npoint, int ncoord_in,
                             const double *ptr_in[], int forward,
                             int ncoord_out, double *ptr_out[] ) {
    int icoord;
    int ipoint;

    (void) mapping;
    (void) forward;

    for( icoord = 0; icoord < ncoord_out; icoord++ ) {
        for( ipoint = 0; ipoint < npoint; ipoint++ ) {
            ptr_out[ icoord ][ ipoint ] = ( icoord < ncoord_in ) ?
                ptr_in[ icoord ][ ipoint ] : AST__BAD;
        }
    }
}

void oracle_register_intramaps( int *status ) {
    astIntraReg_( "simplifyidentity", 1, 1, OracleIntraTran,
                  AST__SIMPFI | AST__SIMPIF,
                  "Identity IntraMap for simplify fixtures",
                  "AST test suite", "starlink-ast", status );
    astIntraReg_( "simplifyidentity2", 1, 1, OracleIntraTran,
                  AST__SIMPFI | AST__SIMPIF,
                  "Second identity IntraMap for simplify fixtures",
                  "AST test suite", "starlink-ast", status );
    astIntraReg_( "nosimpfi", 1, 1, OracleIntraTran, AST__SIMPIF,
                  "IntraMap without SIMPFI for simplify fixtures",
                  "AST test suite", "starlink-ast", status );
    astIntraReg_( "nosimpif", 1, 1, OracleIntraTran, AST__SIMPFI,
                  "IntraMap without SIMPIF for simplify fixtures",
                  "AST test suite", "starlink-ast", status );
}

AstMapping *oracle_load_mapping( const char *root, const char *relpath,
                                 AstFrame **out_base, AstFrame **out_cur ) {
    char path[1024];
    snprintf( path, sizeof path, "%s/%s", root, relpath );

    const char *dot = strrchr( relpath, '.' );
    int is_head = ( dot && strcmp( dot, ".head" ) == 0 );

    AstMapping *result = NULL;
    if ( out_base ) *out_base = NULL;
    if ( out_cur )  *out_cur  = NULL;

    if ( is_head ) {
        AstFitsChan *fc = astFitsChan( NULL, NULL, " " );
        FILE *fp = fopen( path, "r" );
        if ( fp ) {
            char line[256];
            while ( fgets( line, (int) sizeof line, fp ) ) {
                size_t n = strlen( line );
                while ( n > 0 && ( line[n-1] == '\n' || line[n-1] == '\r' ) )
                    line[--n] = '\0';
                astPutFits( fc, line, 0 );
            }
            fclose( fp );
            astClear( fc, "Card" );
            AstObject *obj = astRead( fc );
            if ( obj ) {
                if ( astIsAFrameSet( obj ) ) {
                    AstFrameSet *fs = (AstFrameSet *) obj;
                    result = astGetMapping( fs, AST__BASE, AST__CURRENT );
                    if ( out_base ) *out_base = astGetFrame( fs, AST__BASE );
                    if ( out_cur )  *out_cur  = astGetFrame( fs, AST__CURRENT );
                }
                obj = astAnnul( obj );
            }
        }
        fc = astAnnul( fc );
    } else {
        AstChannel *chan = astChannel( NULL, NULL, "SourceFile=%s", path );
        AstObject *obj = astRead( chan );
        chan = astAnnul( chan );
        if ( obj ) {
            if ( astIsAFrameSet( obj ) ) {
                AstFrameSet *fs = (AstFrameSet *) obj;
                result = (AstMapping *) obj;
                if ( out_base ) *out_base = astGetFrame( fs, AST__BASE );
                if ( out_cur )  *out_cur  = astGetFrame( fs, AST__CURRENT );
            } else if ( astIsAMapping( obj ) ) {
                result = (AstMapping *) obj;
            } else {
                obj = astAnnul( obj );
            }
        }
    }

    if ( !astOK ) astClearStatus;   /* a bad/unsupported fixture is not fatal */
    return result;
}

/* Abort rather than return a short list: a fixture missing from an oracle
   silently stops being tested. */
static void *scan_alloc( void *p, size_t size ) {
    void *q = realloc( p, size );
    if ( !q ) {
        fprintf( stderr, "oracle_scan_tree: out of memory\n" );
        exit( 1 );
    }
    return q;
}

static int scan_cmp( const void *a, const void *b ) {
    return strcmp( *(const char *const *) a, *(const char *const *) b );
}

static void scan_tree_into( const char *root, const char *subdir,
                            const char *suffix, char ***list, size_t *n,
                            size_t *cap ) {
    char path[1024];
    if ( snprintf( path, sizeof path, "%s%s%s",
                   root, subdir[0] ? "/" : "", subdir )
         >= (int) sizeof path ) {
        fprintf( stderr, "oracle_scan_tree: path too long, not scanned: "
                         "%s/%s\n", root, subdir );
        return;
    }
    DIR *d = opendir( path );
    if ( !d ) return;
    struct dirent *e;
    size_t slen = strlen( suffix );
    while ( ( e = readdir( d ) ) ) {
        if ( strcmp( e->d_name, "." ) == 0 ||
             strcmp( e->d_name, ".." ) == 0 ) continue;
        char rel[1024];
        char child[1024];
        /* Truncation would leave a path that no longer names the fixture, so
           report it instead of letting the stat() below quietly drop it. */
        if ( snprintf( rel, sizeof rel, "%s%s%s", subdir,
                       subdir[0] ? "/" : "", e->d_name )
             >= (int) sizeof rel ||
             snprintf( child, sizeof child, "%s/%s", root, rel )
             >= (int) sizeof child ) {
            fprintf( stderr, "oracle_scan_tree: path too long, skipped: "
                             "%s/%s%s%s\n", root, subdir,
                             subdir[0] ? "/" : "", e->d_name );
            continue;
        }
        struct stat st;
        if ( stat( child, &st ) != 0 ) continue;
        if ( S_ISDIR( st.st_mode ) ) {
            scan_tree_into( root, rel, suffix, list, n, cap );
            continue;
        }
        size_t nlen = strlen( e->d_name );
        if ( nlen <= slen || strcmp( e->d_name + nlen - slen, suffix ) != 0 )
            continue;
        if ( *n == *cap ) {
            *cap *= 2;
            *list = scan_alloc( *list, sizeof(char *) * *cap );
        }
        char *copy = scan_alloc( NULL, strlen( rel ) + 1 );
        strcpy( copy, rel );
        (*list)[(*n)++] = copy;
    }
    closedir( d );
}

char **oracle_scan_tree( const char *root, const char *subdir,
                         const char *suffix, int *count ) {
    size_t cap = 64, n = 0;
    char **list = scan_alloc( NULL, sizeof(char *) * cap );
    scan_tree_into( root, subdir, suffix, &list, &n, &cap );
    qsort( list, n, sizeof(char *), scan_cmp );
    *count = (int) n;
    return list;
}

void oracle_free_strings( char **list, int count ) {
    if ( !list ) return;
    for ( int i = 0; i < count; i++ ) free( list[i] );
    free( list );
}

/* Is axis "axis" (1-based) of frame a sky longitude (1), latitude (2) or
   neither (0)?  Only a SkyFrame axis has the IsLonAxis and IsLatAxis
   attributes, so their absence, tested without raising an error, means
   neither. */
static int sky_axis_role( AstFrame *frame, int axis ) {
    char attr[32];
    snprintf( attr, sizeof attr, "IsLonAxis(%d)", axis );
    if ( !astHasAttribute( frame, attr ) ) return 0;
    if ( astGetI( frame, attr ) ) return 1;
    snprintf( attr, sizeof attr, "IsLatAxis(%d)", axis );
    if ( !astHasAttribute( frame, attr ) ) return 0;
    return astGetI( frame, attr ) ? 2 : 0;
}

int oracle_axes_line( AstFrame *frame, char *buf, size_t buflen ) {
    if ( buflen ) buf[0] = 0;
    if ( !frame || !buflen ) return 0;
    int naxes = astGetI( frame, "Naxes" );
    int lon = 0, lat = 0;
    int *role = calloc( (size_t) naxes + 1, sizeof(int) );
    if ( !role ) return 0;
    for ( int i = 1; i <= naxes; i++ ) {
        role[i] = sky_axis_role( frame, i );
        if ( role[i] == 1 ) lon = i;
        if ( role[i] == 2 ) lat = i;
    }

    /* Offsets are a property of the SkyFrame, so ask the one picked from
       the two sky axes rather than the (possibly compound) frame. */
    int offset = 0;
    if ( lon && lat ) {
        int axes[2] = { lon, lat };
        AstFrame *sky = astPickAxes( frame, 2, axes, NULL );
        const char *ref = astGetC( sky, "SkyRefIs" );
        offset = ( astOK && ref && strcmp( ref, "Ignored" ) != 0 );
        if ( !astOK ) astClearStatus;
        sky = astAnnul( sky );
    }

    /* snprintf keeps the text bounded and terminated; a return value that
       does not fit means the line was truncated, which is reported so a
       caller never writes a partial line. */
    int complete = 1;
    size_t used = (size_t) snprintf( buf, buflen, "# axes:" );
    if ( used >= buflen ) complete = 0;
    for ( int i = 1; i <= naxes && complete; i++ ) {
        const char *kind;
        char unit[128] = "-";
        if ( role[i] ) {
            kind = role[i] == 1 ? ( offset ? "lonoff" : "lon" )
                                : ( offset ? "latoff" : "lat" );
            strcpy( unit, "rad" );
        } else {
            int one[1] = { i };
            AstFrame *picked = astPickAxes( frame, 1, one, NULL );
            const char *dom = astGetC( picked, "Domain" );
            if ( !astOK || !dom ) { astClearStatus; dom = ""; }
            if ( strcmp( dom, "SPECTRUM" ) == 0 )         kind = "spec";
            else if ( strcmp( dom, "DSBSPECTRUM" ) == 0 ) kind = "dsb";
            else if ( strcmp( dom, "TIME" ) == 0 )        kind = "time";
            else if ( strcmp( dom, "FLUX" ) == 0 )        kind = "flux";
            else                                          kind = "other";
            picked = astAnnul( picked );
            char attr[32];
            snprintf( attr, sizeof attr, "Unit(%d)", i );
            const char *u = astGetC( frame, attr );
            if ( !astOK ) { astClearStatus; u = NULL; }
            if ( u && u[0] ) {
                snprintf( unit, sizeof unit, "%s", u );
                for ( char *c = unit; *c; c++ ) if ( *c == ' ' ) *c = '_';
            }
        }
        int n = snprintf( buf + used, buflen - used, " %s|%s", kind, unit );
        if ( n < 0 || (size_t) n >= buflen - used ) complete = 0;
        else used += (size_t) n;
    }
    free( role );
    return complete;
}
