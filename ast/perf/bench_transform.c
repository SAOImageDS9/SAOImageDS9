/* Enable POSIX 2008 (clock_gettime) and glibc extensions (drand48). */
#define _DEFAULT_SOURCE

/*
 * bench_transform.c
 *
 * Benchmark AST transforms over a sweep of point counts, and compare the
 * results with a baseline run.
 *
 * Benchmarks:
 *   sphmap_fwd:   SphMap (x,y,z) -> (lon,lat): atan2/sqrt
 *   sphmap_inv:   SphMap (lon,lat) -> (x,y,z): sin/cos
 *   poly2_fwd:    degree-2 2-D PolyMap (Roman WCS SIP-like distortion)
 *   poly2_inv:    the iterative inverse of poly2_fwd
 *   poly1_fwd:    degree-1 2-D PolyMap (Roman WCS rotation/scale)
 *   poly5_fwd:    degree-5 2-D PolyMap, every term up to total degree 5
 *   cheby3_fwd:   degree-3 2-D ChebyMap
 *   cheby3_inv:   the iterative inverse of cheby3_fwd
 *   spline4_fwd:  cubic SplineMap of 30 by 30 coefficients, for the pixels of
 *                 an image in order, 4096 to a row
 *   spline4_inv:  the iterative inverse of spline4_fwd
 *   spline4r_fwd: spline4_fwd for the random positions that the others use
 *   spline4r_inv: the iterative inverse of spline4r_fwd
 *   matdiag2_fwd: 2x2 diagonal MatrixMap (scale)
 *   matfull2_fwd: 2x2 full MatrixMap (rotation)
 *   matfull3_fwd: 3x3 full MatrixMap (rotation)
 *   pipe_fwd:     series CmpMap of matfull2, poly5 and matfull2, not
 *                 simplified, so each component sees the batches of at
 *                 most 8,192 points into which a series CmpMap splits a
 *                 transformation
 *
 * CSV output:
 *   transform,n_points,rep,time_s
 * where time_s is the amortised time for one transform of n_points points
 * (each rep times a calibrated batch of repeated calls; see run_sweep).
 *
 * A baseline is the CSV written by an earlier run, typically of a build of
 * the commit being compared against. With --baseline, the summary table
 * gives the median throughput of the baseline beside that of this run, and
 * their ratio, for every transform and point count the two runs share.
 *
 * Usage:
 *   bench_transform [-o output.csv] [-r nreps] [-N maxpoints]
 *                   [-t name[,name...]] [-v default|scalar|simd]
 *                   [--baseline baseline.csv] [--markdown]
 *                   [--values file]
 *
 * --values times nothing. It writes the values that each transform gives, and
 * the coefficients that define it, for perf/compare_versions.py to compare
 * with exact values. See write_values.
 *
 * A transform that the library does not provide, such as the iterative
 * inverse of a ChebyMap in version 9.6.0, is skipped.
 *
 * -v selects the code path through the UseSIMD attribute, where the library
 * has one: "scalar" sets UseSIMD=0 and "simd" sets UseSIMD=1 on every
 * Mapping timed, and "default" (the default) leaves the attribute alone.
 * A library without the attribute accepts only "default".
 */

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "ast.h"

/* N sweep: 1 through 4088x4088 (full Roman WFI science area). */
static const size_t N_SWEEP[] = {
    1, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 4096, 16384, 65536,
    262144, 1048576, 4194304, 16711744
};
static const size_t N_N_SWEEP = sizeof(N_SWEEP) / sizeof(N_SWEEP[0]);

#define RAND_SEED 42UL
#define DEFAULT_REPS 5
#define IMAGE_HALF 2048.0   /* pixel coord half-range for poly/matrix */

/*
 * At small N a single astTranP call is dominated by call overhead and clock
 * resolution rather than transform throughput. Each measurement therefore
 * times a batch of repeated calls, growing the batch until it runs for at
 * least MIN_BATCH_S, and reports the amortised per-call time. MAX_BATCH_CALLS
 * bounds the batch so the tiniest N values do not run unboundedly.
 */
#define MIN_BATCH_S 0.02
#define MAX_BATCH_CALLS ( 1 << 22 )

/*
 * Degree-2 2-D PolyMap (Roman WCS SIP-like distortion, 10 terms: the
 * linear and quadratic terms of each output, so the highest power of
 * either input is 2).
 * Row format: { coeff, out_coord (1-based), pow_x, pow_y }.
 */
#define POLY2_NCOEFF 10
static const double POLY2_COEFF_F[POLY2_NCOEFF * 4] = {
     0.11034133, 1, 1, 0,
    -3.0e-8,     1, 2, 0,
     3.4168e-4,  1, 0, 1,
    -1.0e-8,     1, 0, 2,
     1.4e-7,     1, 1, 1,
     3.1436e-4,  2, 1, 0,
     7.0e-8,     2, 2, 0,
     0.10828278, 2, 0, 1,
     2.1e-7,     2, 0, 2,
    -2.0e-8,     2, 1, 1,
};

/*
 * Degree-5 2-D PolyMap: the linear and quadratic terms of the degree-2
 * PolyMap plus a constant and every cubic, quartic and quintic term, 21
 * terms per output. At the edge of the image each term of degree 3 to 5
 * changes an output by at most about 0.2, where the linear terms give about
 * 225: a mild distortion. The highest power of each input is 5, so a block
 * of points needs six rows of powers per input.
 */
#define POLY5_NCOEFF 42
static const double POLY5_COEFF_F[POLY5_NCOEFF * 4] = {
    -2.1e-3,     1, 0, 0,
     0.11034133, 1, 1, 0,
     3.4168e-4,  1, 0, 1,
    -3.0e-8,     1, 2, 0,
     1.4e-7,     1, 1, 1,
    -1.0e-8,     1, 0, 2,
     2.1e-11,    1, 3, 0,
    -1.3e-11,    1, 2, 1,
     8.0e-12,    1, 1, 2,
    -4.0e-12,    1, 0, 3,
     5.0e-15,    1, 4, 0,
    -2.0e-15,    1, 3, 1,
     3.0e-15,    1, 2, 2,
     1.0e-15,    1, 1, 3,
    -6.0e-15,    1, 0, 4,
     2.0e-18,    1, 5, 0,
    -1.0e-18,    1, 4, 1,
     7.0e-19,    1, 3, 2,
    -3.0e-19,    1, 2, 3,
     1.5e-18,    1, 1, 4,
    -9.0e-19,    1, 0, 5,
     1.3e-3,     2, 0, 0,
     3.1436e-4,  2, 1, 0,
     0.10828278, 2, 0, 1,
     7.0e-8,     2, 2, 0,
    -2.0e-8,     2, 1, 1,
     2.1e-7,     2, 0, 2,
    -9.0e-12,    2, 3, 0,
     1.7e-11,    2, 2, 1,
    -5.0e-12,    2, 1, 2,
     2.4e-11,    2, 0, 3,
    -3.0e-15,    2, 4, 0,
     4.0e-15,    2, 3, 1,
    -1.0e-15,    2, 2, 2,
     2.0e-15,    2, 1, 3,
     5.0e-15,    2, 0, 4,
    -1.2e-18,    2, 5, 0,
     8.0e-19,    2, 4, 1,
     2.5e-18,    2, 3, 2,
    -6.0e-19,    2, 2, 3,
     1.0e-18,    2, 1, 4,
    -2.0e-18,    2, 0, 5,
};

/* Degree-1 2-D PolyMap (Roman WCS linear transform, 4 terms). */
#define POLY1_NCOEFF 4
static const double POLY1_COEFF_F[POLY1_NCOEFF * 4] = {
    -0.5,       1, 1, 0,
    -0.8660254, 1, 0, 1,
    -0.8660254, 2, 1, 0,
     0.5,       2, 0, 1,
};

/*
 * Degree-3 2-D ChebyMap over the image (12 terms): a mild distortion of
 * the same linear transform as poly1_fwd, in the Chebyshev basis.
 */
#define CHEBY3_NCOEFF 12
static const double CHEBY3_COEFF_F[CHEBY3_NCOEFF * 4] = {
    -1024.0,    1, 1, 0,
    -1773.6,    1, 0, 1,
     0.9,       1, 2, 0,
    -0.4,       1, 1, 1,
     0.3,       1, 0, 2,
     0.05,      1, 3, 0,
    -1773.6,    2, 1, 0,
     1024.0,    2, 0, 1,
    -0.7,       2, 2, 0,
     0.2,       2, 1, 1,
     0.6,       2, 0, 2,
    -0.04,      2, 0, 3,
};
static const double CHEBY3_LBND[2] = { -IMAGE_HALF, -IMAGE_HALF };
static const double CHEBY3_UBND[2] = {  IMAGE_HALF,  IMAGE_HALF };

/* 2x2 diagonal scale */
static const double DIAG2X2[2] = { 2.0, 0.5 };

/*
 * 2x2 full rotation matrix (same linear transform as poly1_fwd, row-major):
 */
static const double ROT2X2[4] = {
    -0.5,       -0.8660254,
    -0.8660254,  0.5
};

/* 3x3 rotation: 30 degrees about z after 20 degrees about y. */
static const double ROT3X3[9] = {
     0.81379768, -0.50000000,  0.29619813,
     0.46984631,  0.86602540,  0.17101007,
    -0.34202014,  0.00000000,  0.93969262
};

#define MAX_SUM_ENTRIES 512
#define LABEL_LEN 64

typedef struct {
    char label[LABEL_LEN];
    size_t N;
    double mpxs;   /* median throughput in Mpx/s */
} SumEntry;

static SumEntry g_sum[MAX_SUM_ENTRIES];
static int g_nsum = 0;

/* The baseline, in the same form, read from a CSV by read_baseline. */
static SumEntry g_base[MAX_SUM_ENTRIES];
static int g_nbase = 0;

/* The code path requested with -v. */
enum { VARIANT_DEFAULT, VARIANT_SCALAR, VARIANT_SIMD };
static int g_variant = VARIANT_DEFAULT;

/* The point counts to run: N_SWEEP[0 .. g_nsweep-1]. */
static size_t g_nsweep = 0;

/* The transforms to run, from -t; NULL runs them all. */
static const char *g_only = NULL;

/* The file for --values, or NULL to time the transforms. */
static FILE *g_values = NULL;

/* The number of points for which --values writes values, and the smaller
   number for an inverse, whose exact values take longer to find. */
#define VALUES_N 16384
#define VALUES_NINV 4096

static void record_entry( SumEntry *table, int *n, const char *label,
                          size_t N, double median_s ) {
    if( *n >= MAX_SUM_ENTRIES )
        return;
    strncpy( table[*n].label, label, LABEL_LEN - 1 );
    table[*n].label[ LABEL_LEN - 1 ] = '\0';
    table[*n].N = N;
    table[*n].mpxs = ( median_s > 0.0 ) ? (double)N / median_s / 1e6 : 0.0;
    (*n)++;
}

static double lookup_mpxs( const SumEntry *table, int n, const char *label,
                           size_t N ) {
    for( int i = 0; i < n; i++ ) {
        if( strcmp( table[i].label, label ) == 0 && table[i].N == N )
            return table[i].mpxs;
    }
    return -1.0;
}

/* Return the set of unique labels in insertion order. */
static void unique_labels( char labels[][LABEL_LEN], int *n ) {
    *n = 0;
    for( int i = 0; i < g_nsum; i++ ) {
        int found = 0;
        for( int j = 0; j < *n; j++ ) {
            if( strcmp( labels[j], g_sum[i].label ) == 0 ) {
                found = 1;
                break;
            }
        }
        /* record_entry terminates every label within LABEL_LEN, so the
           whole field can be copied, terminator included. */
        if( !found && *n < MAX_SUM_ENTRIES )
            memcpy( labels[(*n)++], g_sum[i].label, LABEL_LEN );
    }
}

/* Whether -t selected the transform with this label. */
static int selected( const char *label ) {
    const char *p = g_only;
    size_t len = strlen( label );
    if( !p )
        return 1;
    while( *p ) {
        const char *q = strchr( p, ',' );
        size_t n = q ? (size_t)( q - p ) : strlen( p );
        if( n == len && strncmp( p, label, n ) == 0 )
            return 1;
        if( !q )
            break;
        p = q + 1;
    }
    return 0;
}

static double now_s( void ) {
    struct timespec ts;
    clock_gettime( CLOCK_MONOTONIC, &ts );
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

static int cmp_double( const void *a, const void *b ) {
    double x = *(const double *)a;
    double y = *(const double *)b;
    return ( x > y ) - ( x < y );
}

/*
 * Read a baseline CSV written by an earlier run: for every (transform, N)
 * the median over its reps becomes the baseline throughput. Returns 0 on
 * success.
 */
static int read_baseline( const char *path ) {
    FILE *fp = fopen( path, "r" );
    char line[256];
    char label[LABEL_LEN];
    char cur_label[LABEL_LEN] = "";
    size_t cur_N = 0;
    double times[64];
    int ntimes = 0;
    unsigned long N;
    int rep;
    double t;

    if( !fp ) {
        fprintf( stderr, "error: cannot open baseline %s\n", path );
        return 1;
    }

    /* The reps of one (transform, N) are consecutive lines. */
    while( fgets( line, sizeof line, fp ) ) {
        if( sscanf( line, "%63[^,],%lu,%d,%lf", label, &N, &rep, &t ) != 4 )
            continue;   /* the header line */
        if( strcmp( label, cur_label ) != 0 || (size_t)N != cur_N ) {
            if( ntimes > 0 ) {
                qsort( times, (size_t)ntimes, sizeof times[0], cmp_double );
                record_entry( g_base, &g_nbase, cur_label, cur_N,
                              times[ ntimes / 2 ] );
            }
            snprintf( cur_label, sizeof cur_label, "%s", label );
            cur_N = (size_t)N;
            ntimes = 0;
        }
        if( ntimes < (int)( sizeof times / sizeof times[0] ) )
            times[ ntimes++ ] = t;
    }
    if( ntimes > 0 ) {
        qsort( times, (size_t)ntimes, sizeof times[0], cmp_double );
        record_entry( g_base, &g_nbase, cur_label, cur_N, times[ ntimes / 2 ] );
    }
    fclose( fp );

    if( g_nbase == 0 ) {
        fprintf( stderr, "error: no measurements in baseline %s\n", path );
        return 1;
    }
    return 0;
}

/* Run `ncalls` transforms of N points and return the elapsed seconds, or
   -1.0 if a transform failed. */
static double time_batch( AstMapping *map, int ncalls, int forward, size_t N,
                          int nin, const double **ptr_in,
                          int nout, double **ptr_out ) {
    double t0 = now_s();
    for( int k = 0; k < ncalls; k++ ) {
        astTranP( map, (int)N, nin, ptr_in, forward, nout, ptr_out );
        if( !astOK )
            return -1.0;
    }
    return now_s() - t0;
}

/*
 * Apply the -v variant to a Mapping. Returns 0 on success.
 */
static int apply_variant( AstMapping *map ) {
    if( g_variant == VARIANT_DEFAULT )
        return 0;
    if( !astHasAttribute( map, "UseSIMD" ) ) {
        fprintf( stderr, "error: this library has no UseSIMD attribute, so "
                 "only -v default is available\n" );
        return 1;
    }
    astSet( map, g_variant == VARIANT_SIMD ? "UseSIMD=1" : "UseSIMD=0" );
    if( !astOK ) {
        fprintf( stderr, "error: astSet(UseSIMD) failed\n" );
        return 1;
    }
    return 0;
}

/*
 * Write one array of the numbers that define the transforms that follow it
 * in the --values file. They are in hexadecimal, and so are exact.
 */
static void write_params( const char *name, int n, const double *values ) {
    if( !g_values )
        return;
    fprintf( g_values, "param %s %d", name, n );
    for( int i = 0; i < n; i++ )
        fprintf( g_values, " %a", values[i] );
    fprintf( g_values, "\n" );
}

/*
 * Write the inputs and outputs of one transform to the --values file, one
 * point to a line. The inputs of an inverse come from the forward
 * transformation, so two versions of the library may give inputs that differ
 * in the last digit. They are rounded to single precision, so that both
 * versions are given the same ones. Returns 0 on success.
 */
static int write_values( AstMapping *map, const char *label, int forward,
                         int nin, const double **ptr_in,
                         int nout, double **ptr_out ) {
    static double work[3][VALUES_N];
    const double *in[3];
    int n = forward ? VALUES_N : VALUES_NINV;

    for( int j = 0; j < nin; j++ ) {
        for( int i = 0; i < n; i++ )
            work[j][i] = forward ? ptr_in[j][i] : (double)(float)ptr_in[j][i];
        in[j] = work[j];
    }

    astTranP( map, n, nin, in, forward, nout, ptr_out );
    if( !astOK ) {
        fprintf( stderr, "error: astTranP failed\n" );
        return 1;
    }

    fprintf( g_values, "transform %s %d %d %d\n", label, nin, nout, n );
    for( int i = 0; i < n; i++ ) {
        for( int j = 0; j < nin; j++ )
            fprintf( g_values, "%a ", in[j][i] );
        for( int j = 0; j < nout; j++ )
            fprintf( g_values, "%a%c", ptr_out[j][i], j < nout - 1 ? ' ' : '\n' );
    }
    return 0;
}

/*
 * Run the N-sweep for one transform, or write its values if --values was
 * given.
 * Records medians in g_sum for the summary table.
 */
static int run_sweep( FILE *fout, AstMapping *map,
                      const char *label, int forward,
                      int nin, const double **ptr_in,
                      int nout, double **ptr_out,
                      int nreps, double *rep_times ) {
    if( !selected( label ) )
        return 0;

    if( apply_variant( map ) )
        return 1;

    if( !astGetI( map, forward ? "TranForward" : "TranInverse" ) ) {
        fprintf( stderr, "=== %s: not provided by this library ===\n", label );
        return 0;
    }

    if( g_values )
        return write_values( map, label, forward, nin, ptr_in, nout, ptr_out );

    fprintf( stderr, "=== %s ===\n", label );

    for( size_t ni = 0; ni < g_nsweep; ni++ ) {
        size_t N = N_SWEEP[ni];

        /* Calibrate the batch size so a batch runs for at least MIN_BATCH_S.
           This also serves as a warm-up for the rep measurements below. */
        int ncalls = 1;
        for( ;; ) {
            double dt = time_batch( map, ncalls, forward, N,
                                    nin, ptr_in, nout, ptr_out );
            if( dt < 0.0 ) {
                fprintf( stderr, "error: astTranP failed\n" );
                return 1;
            }
            if( dt >= MIN_BATCH_S || ncalls >= MAX_BATCH_CALLS )
                break;
            ncalls *= 2;
        }

        for( int rep = 0; rep < nreps; rep++ ) {
            double dt = time_batch( map, ncalls, forward, N,
                                    nin, ptr_in, nout, ptr_out );
            if( dt < 0.0 ) {
                fprintf( stderr, "error: astTranP failed\n" );
                return 1;
            }

            /* Amortised per-call time (one call transforms N points). */
            rep_times[rep] = dt / ncalls;
            fprintf( fout, "%s,%zu,%d,%.9e\n", label, N, rep, rep_times[rep] );
        }
        fflush( fout );

        qsort( rep_times, (size_t)nreps, sizeof rep_times[0], cmp_double );
        double median = rep_times[ nreps / 2 ];

        record_entry( g_sum, &g_nsum, label, N, median );

        fprintf( stderr,
                 "  %-30s  N=%-8zu  x%-8d  median=%10.6f ms  (%6.1f Mpx/s)\n",
                 label, N, ncalls, median * 1e3, (double)N / median / 1e6 );
    }
    return 0;
}

static int bench_sphmap( FILE *fout, AstSphMap *sphmap,
                         const double *x, const double *y, const double *z,
                         const double *lon, const double *lat,
                         double *out0, double *out1, double *out2,
                         int nreps, double *rep_times ) {
    const double *fwd_in[3] = { x, y, z };
    double *fwd_out[2] = { out0, out1 };
    const double *inv_in[2] = { lon, lat };
    double *inv_out[3] = { out0, out1, out2 };
    int rc;

    rc = run_sweep( fout, (AstMapping *)sphmap, "sphmap_fwd", 1,
                    3, fwd_in, 2, fwd_out, nreps, rep_times );
    if( rc )
        return rc;

    return run_sweep( fout, (AstMapping *)sphmap, "sphmap_inv", 0,
                      2, inv_in, 3, inv_out, nreps, rep_times );
}

/*
 * Time the forward transformation of a PolyMap and, if "inv_label" is not
 * NULL, its iterative inverse, fed with the forward transformation of the
 * same points (so the inverse has a solution to find at every point).
 */
static int bench_polymap( FILE *fout, const char *fwd_label,
                          const char *inv_label,
                          int ncoeff, const double *coeff_f,
                          const double *in0, const double *in1,
                          double *out0, double *out1,
                          double *win0, double *win1,
                          int nreps, double *rep_times ) {
    AstPolyMap *polymap = astPolyMap( 2, 2, ncoeff, coeff_f, 0, NULL, " " );
    if( !astOK ) {
        fprintf( stderr, "error: failed to create PolyMap '%s'\n", fwd_label );
        return 1;
    }

    const double *ptr_in[2] = { in0, in1 };
    double *ptr_out[2] = { out0, out1 };

    write_params( "poly", 4*ncoeff, coeff_f );
    int rc = run_sweep( fout, (AstMapping *)polymap, fwd_label, 1,
                        2, ptr_in, 2, ptr_out, nreps, rep_times );

    if( !rc && inv_label && selected( inv_label ) ) {
        double *ptr_w[2] = { win0, win1 };
        const double *ptr_win[2] = { win0, win1 };
        astTranP( (AstMapping *)polymap, (int)N_SWEEP[g_nsweep - 1], 2, ptr_in,
                  1, 2, ptr_w );
        if( !astOK ) {
            fprintf( stderr, "error: failed to prepare inputs for '%s'\n",
                     inv_label );
            rc = 1;
        } else {
            rc = run_sweep( fout, (AstMapping *)polymap, inv_label, 0,
                            2, ptr_win, 2, ptr_out, nreps, rep_times );
        }
    }

    astAnnul( polymap );
    return rc;
}

/*
 * Time the forward transformation of a degree-3 ChebyMap and its iterative
 * inverse, fed with the forward transformation of the same points (so the
 * inverse has a solution to find at every point).
 */
static int bench_chebymap( FILE *fout,
                           const double *in0, const double *in1,
                           double *out0, double *out1,
                           double *win0, double *win1,
                           int nreps, double *rep_times ) {
    AstChebyMap *chebymap = astChebyMap( 2, 2, CHEBY3_NCOEFF, CHEBY3_COEFF_F,
                                         0, NULL, CHEBY3_LBND, CHEBY3_UBND,
                                         NULL, NULL, " " );
    if( !astOK ) {
        fprintf( stderr, "error: failed to create ChebyMap\n" );
        return 1;
    }

    const double *ptr_in[2] = { in0, in1 };
    double *ptr_out[2] = { out0, out1 };

    write_params( "cheby", 4*CHEBY3_NCOEFF, CHEBY3_COEFF_F );
    write_params( "lbnd", 2, CHEBY3_LBND );
    write_params( "ubnd", 2, CHEBY3_UBND );
    int rc = run_sweep( fout, (AstMapping *)chebymap, "cheby3_fwd", 1,
                        2, ptr_in, 2, ptr_out, nreps, rep_times );

    if( !rc && selected( "cheby3_inv" ) ) {
        double *ptr_w[2] = { win0, win1 };
        const double *ptr_win[2] = { win0, win1 };
        astTranP( (AstMapping *)chebymap, (int)N_SWEEP[g_nsweep - 1], 2, ptr_in,
                  1, 2, ptr_w );
        if( !astOK ) {
            fprintf( stderr, "error: failed to prepare inputs for "
                     "'cheby3_inv'\n" );
            rc = 1;
        } else {
            rc = run_sweep( fout, (AstMapping *)chebymap, "cheby3_inv", 0,
                            2, ptr_win, 2, ptr_out, nreps, rep_times );
        }
    }

    astAnnul( chebymap );
    return rc;
}

/*
 * Benchmark a cubic SplineMap, forward and iterative inverse, as
 * bench_chebymap does. The spline covers (-IMAGE_HALF:IMAGE_HALF) with
 * SPLINE_N coefficients on each axis, and displaces a position by a few
 * pixels. "fwd_label" and "inv_label" name the two benchmarks.
 */
#define SPLINE_N 30
#define SPLINE_K 4
static int bench_splinemap( FILE *fout, const char *fwd_label,
                            const char *inv_label,
                            const double *in0, const double *in1,
                            double *out0, double *out1,
                            double *win0, double *win1,
                            int nreps, double *rep_times ) {
    static double cu[SPLINE_N*SPLINE_N];
    static double cv[SPLINE_N*SPLINE_N];
    double t[SPLINE_N + SPLINE_K];
    double g[SPLINE_N];

    /* Evenly spaced knots, with those at each end coincident, and the
       coefficients on one axis that reproduce the position. The coefficients
       are rounded so that they are the same on every platform. */
    for( int i = 0; i < SPLINE_N + SPLINE_K; i++ ) {
        int j = i - SPLINE_K + 1;
        if( j < 0 ) j = 0;
        if( j > SPLINE_N - SPLINE_K + 1 ) j = SPLINE_N - SPLINE_K + 1;
        t[i] = IMAGE_HALF*( 2.0*j/( SPLINE_N - SPLINE_K + 1 ) - 1.0 );
    }
    for( int i = 0; i < SPLINE_N; i++ )
        g[i] = ( t[i + 1] + t[i + 2] + t[i + 3] )/3.0;

    for( int i = 0; i < SPLINE_N; i++ ) {
        for( int j = 0; j < SPLINE_N; j++ ) {
            double a = g[i]/IMAGE_HALF;
            double b = g[j]/IMAGE_HALF;
            cu[j + SPLINE_N*i] = (float)( g[i] + 5.0*sin( 2.0*a + 1.5*b ) );
            cv[j + SPLINE_N*i] = (float)( g[j] + 5.0*cos( 1.2*a - 2.2*b ) );
        }
    }

    AstSplineMap *splinemap = astSplineMap( SPLINE_K, SPLINE_K, SPLINE_N,
                                            SPLINE_N, t, t, cu, cv, " " );
    if( !astOK ) {
        fprintf( stderr, "error: failed to create SplineMap\n" );
        return 1;
    }

    const double *ptr_in[2] = { in0, in1 };
    double *ptr_out[2] = { out0, out1 };

    write_params( "knots", SPLINE_N + SPLINE_K, t );
    write_params( "cu", SPLINE_N*SPLINE_N, cu );
    write_params( "cv", SPLINE_N*SPLINE_N, cv );
    int rc = run_sweep( fout, (AstMapping *)splinemap, fwd_label, 1,
                        2, ptr_in, 2, ptr_out, nreps, rep_times );

    if( !rc && selected( inv_label ) ) {
        double *ptr_w[2] = { win0, win1 };
        const double *ptr_win[2] = { win0, win1 };
        astTranP( (AstMapping *)splinemap, (int)N_SWEEP[g_nsweep - 1], 2,
                  ptr_in, 1, 2, ptr_w );
        if( !astOK ) {
            fprintf( stderr, "error: failed to prepare inputs for '%s'\n",
                     inv_label );
            rc = 1;
        } else {
            rc = run_sweep( fout, (AstMapping *)splinemap, inv_label, 0,
                            2, ptr_win, 2, ptr_out, nreps, rep_times );
        }
    }

    astAnnul( splinemap );
    return rc;
}

static int bench_matrixmap( FILE *fout,
                            const double *in0, const double *in1,
                            const double *in2,
                            double *out0, double *out1, double *out2,
                            int nreps, double *rep_times ) {
    const double *ptr_in[3] = { in0, in1, in2 };
    double *ptr_out[3] = { out0, out1, out2 };
    int rc;

    /* Diagonal 2x2. */
    AstMatrixMap *diag = astMatrixMap( 2, 2, 1, DIAG2X2, " " );
    if( !astOK ) {
        fprintf( stderr, "error: failed to create diagonal MatrixMap\n" );
        return 1;
    }
    write_params( "matrix", 2, DIAG2X2 );
    rc = run_sweep( fout, (AstMapping *)diag, "matdiag2_fwd", 1,
                    2, ptr_in, 2, ptr_out, nreps, rep_times );
    astAnnul( diag );
    if( rc )
        return rc;

    /* Full 2x2 rotation. */
    AstMatrixMap *rot = astMatrixMap( 2, 2, 0, ROT2X2, " " );
    if( !astOK ) {
        fprintf( stderr, "error: failed to create rotation MatrixMap\n" );
        return 1;
    }
    write_params( "matrix", 4, ROT2X2 );
    rc = run_sweep( fout, (AstMapping *)rot, "matfull2_fwd", 1,
                    2, ptr_in, 2, ptr_out, nreps, rep_times );
    astAnnul( rot );
    if( rc )
        return rc;

    /* Full 3x3 rotation. */
    AstMatrixMap *rot3 = astMatrixMap( 3, 3, 0, ROT3X3, " " );
    if( !astOK ) {
        fprintf( stderr, "error: failed to create 3x3 rotation MatrixMap\n" );
        return 1;
    }
    write_params( "matrix", 9, ROT3X3 );
    rc = run_sweep( fout, (AstMapping *)rot3, "matfull3_fwd", 1,
                    3, ptr_in, 3, ptr_out, nreps, rep_times );
    astAnnul( rot3 );
    return rc;
}

/*
 * Time a series CmpMap of a full 2x2 MatrixMap, the degree-5 PolyMap and
 * another full 2x2 MatrixMap. The CmpMap is not simplified, so the three
 * Mappings are applied in turn to each batch of at most 8,192 points into
 * which a series CmpMap splits a transformation, as in a WCS pipeline.
 */
static int bench_pipeline( FILE *fout,
                           const double *in0, const double *in1,
                           double *out0, double *out1,
                           int nreps, double *rep_times ) {
    const double *ptr_in[2] = { in0, in1 };
    double *ptr_out[2] = { out0, out1 };

    AstMatrixMap *pre = astMatrixMap( 2, 2, 0, ROT2X2, " " );
    AstPolyMap *poly = astPolyMap( 2, 2, POLY5_NCOEFF, POLY5_COEFF_F,
                                   0, NULL, " " );
    AstMatrixMap *post = astMatrixMap( 2, 2, 0, ROT2X2, " " );
    AstCmpMap *first = astCmpMap( pre, poly, 1, " " );
    AstCmpMap *pipe = astCmpMap( first, post, 1, " " );
    if( !astOK ) {
        fprintf( stderr, "error: failed to create pipeline CmpMap\n" );
        return 1;
    }
    int rc = run_sweep( fout, (AstMapping *)pipe, "pipe_fwd", 1,
                        2, ptr_in, 2, ptr_out, nreps, rep_times );
    astAnnul( pipe );
    astAnnul( first );
    astAnnul( post );
    astAnnul( poly );
    astAnnul( pre );
    return rc;
}

static void print_summary( int markdown ) {
    char labels[MAX_SUM_ENTRIES][LABEL_LEN];
    int nlabels;
    int have_base = ( g_nbase > 0 );

    unique_labels( labels, &nlabels );

    if( markdown ) {
        printf( "\n### Transform benchmark summary\n\n" );
        if( have_base )
            printf( "| Transform | N | Baseline Mpx/s | Mpx/s | Speedup |\n"
                    "|-----------|--:|---------------:|------:|--------:|\n" );
        else
            printf( "| Transform | N | Mpx/s |\n"
                    "|-----------|--:|------:|\n" );
    } else {
        printf( "\n=== Summary ===\n" );
        if( have_base ) {
            printf( "%-22s  %8s  %14s  %10s  %7s\n",
                    "Transform", "N", "Baseline Mpx/s", "Mpx/s", "Speedup" );
            printf( "%-22s  %8s  %14s  %10s  %7s\n",
                    "----------------------", "--------", "--------------",
                    "----------", "-------" );
        } else {
            printf( "%-22s  %8s  %10s\n", "Transform", "N", "Mpx/s" );
            printf( "%-22s  %8s  %10s\n",
                    "----------------------", "--------", "----------" );
        }
    }

    for( int b = 0; b < nlabels; b++ ) {
        for( size_t ni = 0; ni < g_nsweep; ni++ ) {
            size_t N = N_SWEEP[ni];
            double cur = lookup_mpxs( g_sum, g_nsum, labels[b], N );
            if( cur < 0.0 )
                continue;

            if( !have_base ) {
                if( markdown )
                    printf( "| %s | %zu | %.1f |\n", labels[b], N, cur );
                else
                    printf( "%-22s  %8zu  %10.1f\n", labels[b], N, cur );
                continue;
            }

            double base = lookup_mpxs( g_base, g_nbase, labels[b], N );
            if( markdown ) {
                if( base > 0.0 )
                    printf( "| %s | %zu | %.1f | %.1f | %.2fx |\n",
                            labels[b], N, base, cur, cur / base );
                else
                    printf( "| %s | %zu | - | %.1f | - |\n",
                            labels[b], N, cur );
            } else {
                if( base > 0.0 )
                    printf( "%-22s  %8zu  %14.1f  %10.1f  %6.2fx\n",
                            labels[b], N, base, cur, cur / base );
                else
                    printf( "%-22s  %8zu  %14s  %10.1f  %7s\n",
                            labels[b], N, "-", cur, "-" );
            }
        }
    }
}

static void usage( const char *prog ) {
    fprintf( stderr,
             "Usage: %s [-o output.csv] [-r nreps] [-N maxpoints]\n"
             "       [-t name[,name...]] [-v default|scalar|simd]\n"
             "       [--baseline baseline.csv] [--markdown]\n"
             "       [--values file]\n", prog );
}

int main( int argc, char *argv[] ) {
    const char *outpath = NULL;
    const char *basepath = NULL;
    const char *valpath = NULL;
    int nreps = DEFAULT_REPS;
    int markdown = 0;
    FILE *fout = stdout;
    int status = 0;
    int rc = 0;
    size_t max_n = N_SWEEP[N_N_SWEEP - 1];
    double *x = NULL;
    double *y = NULL;
    double *z = NULL;
    double *lon = NULL;
    double *lat = NULL;
    double *out0 = NULL;
    double *out1 = NULL;
    double *out2 = NULL;
    double *rep_times = NULL;
    AstSphMap *sphmap = NULL;

    for( int i = 1; i < argc; i++ ) {
        if( strcmp( argv[i], "-o" ) == 0 && i + 1 < argc ) {
            outpath = argv[++i];
        } else if( strcmp( argv[i], "-r" ) == 0 && i + 1 < argc ) {
            nreps = atoi( argv[++i] );
            if( nreps < 1 )
                nreps = 1;
        } else if( strcmp( argv[i], "-N" ) == 0 && i + 1 < argc ) {
            unsigned long n = strtoul( argv[++i], NULL, 10 );
            max_n = ( n < 1 ) ? 1 : (size_t)n;
        } else if( strcmp( argv[i], "-t" ) == 0 && i + 1 < argc ) {
            g_only = argv[++i];
        } else if( strcmp( argv[i], "-v" ) == 0 && i + 1 < argc ) {
            const char *v = argv[++i];
            if( strcmp( v, "default" ) == 0 ) {
                g_variant = VARIANT_DEFAULT;
            } else if( strcmp( v, "scalar" ) == 0 ) {
                g_variant = VARIANT_SCALAR;
            } else if( strcmp( v, "simd" ) == 0 ) {
                g_variant = VARIANT_SIMD;
            } else {
                usage( argv[0] );
                return 1;
            }
        } else if( strcmp( argv[i], "--baseline" ) == 0 && i + 1 < argc ) {
            basepath = argv[++i];
        } else if( strcmp( argv[i], "--markdown" ) == 0 ) {
            markdown = 1;
        } else if( strcmp( argv[i], "--values" ) == 0 && i + 1 < argc ) {
            valpath = argv[++i];
        } else {
            usage( argv[0] );
            return 1;
        }
    }

    if( valpath ) {
        g_values = fopen( valpath, "w" );
        if( !g_values ) {
            fprintf( stderr, "error: cannot open %s for writing\n", valpath );
            return 1;
        }
        max_n = VALUES_N;
    }

    /* The point counts up to -N, and at least the smallest. */
    g_nsweep = 0;
    while( g_nsweep < N_N_SWEEP && N_SWEEP[g_nsweep] <= max_n )
        g_nsweep++;
    if( g_nsweep == 0 )
        g_nsweep = 1;
    max_n = N_SWEEP[g_nsweep - 1];

    if( basepath && read_baseline( basepath ) )
        return 1;

    if( outpath ) {
        fout = fopen( outpath, "w" );
        if( !fout ) {
            fprintf( stderr, "error: cannot open %s for writing\n", outpath );
            return 1;
        }
    }

    astWatch( &status );
    astBegin;

    sphmap = astSphMap( "UnitRadius=1" );
    if( !astOK ) {
        fprintf( stderr, "error: failed to create SphMap (status=%d)\n", status );
        rc = 1;
        goto done;
    }

    fprintf( stderr, "UseSIMD attribute: %s; variant: %s\n",
             astHasAttribute( sphmap, "UseSIMD" ) ? "yes" : "no",
             g_variant == VARIANT_DEFAULT ? "default" :
             g_variant == VARIANT_SCALAR ? "scalar" : "simd" );

    x = malloc( max_n * sizeof(double) );
    y = malloc( max_n * sizeof(double) );
    z = malloc( max_n * sizeof(double) );
    lon = malloc( max_n * sizeof(double) );
    lat = malloc( max_n * sizeof(double) );
    out0 = malloc( max_n * sizeof(double) );
    out1 = malloc( max_n * sizeof(double) );
    out2 = malloc( max_n * sizeof(double) );
    rep_times = malloc( (size_t)nreps * sizeof(double) );

    if( !x || !y || !z || !lon || !lat || !out0 || !out1 || !out2 || !rep_times ) {
        fprintf( stderr, "error: out of memory\n" );
        rc = 1;
        goto done;
    }

    /* Random unit-sphere Cartesian points and matching spherical coords. The
       former are rounded to single precision, since the sine and cosine that
       a system gives may differ in the last digit from those of another, and
       every platform should be given the same positions. */
    srand48( (long)RAND_SEED );
    for( size_t i = 0; i < max_n; i++ ) {
        double lo = drand48() * 2.0 * M_PI;
        double la = (drand48() - 0.5) * M_PI;
        double cp = cos( la );
        x[i] = (float)( cos( lo ) * cp );
        y[i] = (float)( sin( lo ) * cp );
        z[i] = (float)sin( la );
        lon[i] = lo;
        lat[i] = la;
    }

    if( !g_values )
        fprintf( fout, "transform,n_points,rep,time_s\n" );

    rc = bench_sphmap( fout, sphmap, x, y, z, lon, lat,
                       out0, out1, out2, nreps, rep_times );
    if( rc )
        goto done;

    /* Reinitialise x/y as centred pixel coordinates. */
    srand48( (long)RAND_SEED );
    for( size_t i = 0; i < max_n; i++ ) {
        x[i] = (drand48() - 0.5) * 2.0 * IMAGE_HALF;
        y[i] = (drand48() - 0.5) * 2.0 * IMAGE_HALF;
    }

    /* The lon/lat arrays are free now, so they hold the inputs of the
       iterative inverse. */
    rc = bench_polymap( fout, "poly2_fwd", "poly2_inv",
                        POLY2_NCOEFF, POLY2_COEFF_F,
                        x, y, out0, out1, lon, lat, nreps, rep_times );
    if( rc )
        goto done;

    rc = bench_polymap( fout, "poly1_fwd", NULL, POLY1_NCOEFF, POLY1_COEFF_F,
                        x, y, out0, out1, NULL, NULL, nreps, rep_times );
    if( rc )
        goto done;

    rc = bench_polymap( fout, "poly5_fwd", NULL, POLY5_NCOEFF, POLY5_COEFF_F,
                        x, y, out0, out1, NULL, NULL, nreps, rep_times );
    if( rc )
        goto done;

    rc = bench_chebymap( fout, x, y, out0, out1, lon, lat, nreps, rep_times );
    if( rc )
        goto done;

    rc = bench_splinemap( fout, "spline4r_fwd", "spline4r_inv", x, y,
                          out0, out1, lon, lat, nreps, rep_times );
    if( rc )
        goto done;

    rc = bench_matrixmap( fout, x, y, z, out0, out1, out2, nreps, rep_times );
    if( rc )
        goto done;

    rc = bench_pipeline( fout, x, y, out0, out1, nreps, rep_times );
    if( rc )
        goto done;

    /* The pixels of an image in order. */
    for( size_t i = 0; i < max_n; i++ ) {
        x[i] = (double)(i % 4096) + 0.5 - IMAGE_HALF;
        y[i] = (double)((i / 4096) % 4096) + 0.5 - IMAGE_HALF;
    }
    rc = bench_splinemap( fout, "spline4_fwd", "spline4_inv", x, y,
                          out0, out1, lon, lat, nreps, rep_times );

done:
    free( rep_times );
    free( x );
    free( y );
    free( z );
    free( lon );
    free( lat );
    free( out0 );
    free( out1 );
    free( out2 );

    astEnd;

    if( outpath )
        fclose( fout );

    if( g_values )
        fclose( g_values );
    else if( !rc && !status )
        print_summary( markdown );

    return (rc || status) ? 1 : 0;
}
