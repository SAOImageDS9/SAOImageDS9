/* Shared declarations for the transform-output oracle programs. */
#ifndef TRANSFORM_ORACLE_H
#define TRANSFORM_ORACLE_H

#include "ast.h"
#include <stddef.h>

#define ORACLE_BAD_TOKEN "BAD"

/* Golden comparison tolerance: live outputs vs the recorded oracle values.
   Set to absorb cross-architecture floating-point differences while still
   flagging real algorithmic change (orders of magnitude larger, >= ~1e-6
   relative).  ARM vs x86 `libm` differences reach ~5e-9 for transcendental
   inverses sampled near a singularity (e.g. a relativistic spectral
   inverse at beta ~ 1), well above the ~2e-12 seen merely across compilers
   on one machine.

   The absolute term is for values that cancel toward zero, whose noise is
   proportional to the magnitude of the values on their axis rather than to
   1.  Every comparison therefore passes it through oracle_axis_atol, which
   scales it down for an axis whose recorded values are all smaller than 1:
   without that, an axis in meters (a wavelength of 5e-7) would be allowed an
   error of 20%, and one in joules (1e-24) any error at all. */
#define ORACLE_DEF_RTOL        1e-7
#define ORACLE_DEF_ATOL        1e-7

/* Equivalence tolerance: a live .map transform vs its live .simp partner
   (check C).  Tighter than the golden tolerance because both sides are
   computed in the same run on the same machine, so there is no
   cross-architecture spread to absorb; the bound only has to cover the
   accumulated-rounding difference between a compound mapping chain and
   its collapsed simplification. */
#define ORACLE_DEF_EQUIV_RTOL  1e-9
#define ORACLE_DEF_EQUIV_ATOL  1e-9

/* Round-trip accuracy (inverse(forward(P)) vs P) for GRID-domain corpora.
   The inputs are pixel coordinates, so the criterion is an *absolute*
   pixel tolerance (a relative bound is meaningless near pixel 1): the
   inverse must recover the pixel to better than this many pixels.  Loose
   enough to admit iterative distortion inverses (SIP ~0.01 px), tight
   enough to flag inverses that do not recover the pixel at all. */
#define ORACLE_DEF_RTRIP_RTOL  1e-6
#define ORACLE_DEF_RTRIP_ATOL  5e-2

/* Return 1 if got and ref agree within |got-ref| <= atol + rtol*|ref|.
   AST__BAD matches only AST__BAD; any NaN never matches. */
int oracle_within_tol( double got, double ref, double rtol, double atol );

/* As oracle_within_tol, but also matches angles (radians) that are equal
   modulo 2*pi -- a longitude may emerge as 0 vs 2*pi or +pi vs -pi across
   architectures or normalization conventions.  Use for angle-bearing
   outputs (golden, equivalence); not for pixel comparisons (round-trip). */
int oracle_within_tol_wrap( double got, double ref, double rtol, double atol );

/* Largest |value| among the n values of one axis, ignoring AST__BAD and
   non-finite values; 0 if there is none.  Callers pass recorded values, so
   that the tolerance does not depend on the output being checked. */
double oracle_axis_scale( const double *v, int n );

/* The absolute tolerance for an axis of the given scale: atol*scale when the
   scale is below 1, so that the tolerance is relative to the axis's own
   magnitude, and atol otherwise.  An axis whose recorded values are all zero
   has no magnitude to measure against and also gets atol. */
double oracle_axis_atol( double atol, double scale );

double oracle_halton( unsigned index, unsigned base );
int    oracle_sample_axis_count( void );
void   oracle_sample_points( int naxis, const double *lo, const double *hi,
                             int npoint, double **out );

/* Sample npoint points whose coordinates have either sign and magnitudes
   spread logarithmically between minabs and maxabs (0 < minabs < maxabs),
   so that every decade in between is visited.  Rows 0-3 are all -maxabs,
   all +maxabs, all zero and all +sqrt(minabs*maxabs); the rest are a Halton
   spread. */
void   oracle_sample_points_log( int naxis, double minabs, double maxabs,
                                 int npoint, double **out );

/* Load the mapping for a fixture.  When the fixture is a FrameSet (.head via
   FitsChan, or a .ast FrameSet dump), the base and current Frames are
   returned via out_base/out_cur (each NULL-able; the caller astAnnuls any it
   requested).  For a bare Mapping they are set to NULL.  The base/current
   frames let the checker decide which output axes are angular. */
/* Register the IntraMap transformation functions the simplify fixtures name.
   Both the generator and the checker must call this before reading a fixture,
   or the generator writes sections the checker cannot load. */
void oracle_register_intramaps( int *status );

AstMapping *oracle_load_mapping( const char *root, const char *relpath,
                                 AstFrame **out_base, AstFrame **out_cur );

/* List the fixtures below root/subdir whose names end in suffix, recursing
   into subdirectories, as paths relative to root sorted with strcmp so the
   order is the same on every host.  subdir may be "" for the whole tree; a
   directory that does not exist gives an empty list.  The generator builds
   each oracle's corpus from this list and the checker uses the same list to
   find fixtures the oracle no longer covers.  Returns a malloc'd array of
   count malloc'd strings; release it with oracle_free_strings. */
char **oracle_scan_tree( const char *root, const char *subdir,
                         const char *suffix, int *count );
void   oracle_free_strings( char **list, int count );

/* Describe the axes of a FrameSet's current Frame for the oracle's
   "# axes:" metadata line: "# axes: <kind>|<unit> ..." with one entry per
   axis and no trailing newline.  Kinds are lon and lat for SkyFrame axes
   (lonoff and latoff when the SkyFrame reports offsets, SkyRefIs other than
   Ignored), spec, dsb, time and flux from the Domain of the axis picked on
   its own (SPECTRUM, DSBSPECTRUM, TIME, FLUX), and other for the rest.  The
   unit is rad for sky axes, else the Frame's Unit(i) with spaces written as
   "_", or "-" when empty.  Returns 1 when the whole line fits; 0 for a NULL
   frame (buf is then empty), for a buffer too small for the line (buf holds
   a terminated prefix) or when memory runs out. */
int oracle_axes_line( AstFrame *frame, char *buf, size_t buflen );
void   oracle_format_double( char *buf, size_t buflen, double v );
double oracle_parse_double( const char *tok, int *ok );

#endif
