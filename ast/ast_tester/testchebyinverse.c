/* Test the protected building blocks of ChebyMap's iterative inverse. */
#define astCLASS testchebyinverse
#include "error.h"
#include "ast_err.h"
#include "object.h"
#include "mapping.h"
#include "polymap.h"
#include "chebymap.h"
#include "memory.h"
#include <math.h>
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

static void near( double got, double want, const char *message ) {
   if( got == AST__BAD || !isfinite( got ) ||
       fabs( got - want ) > 1.0e-11*(1.0 + fabs( want )) ) {
      fprintf( stderr, "%s: got %.17g, expected %.17g\n", message, got, want );
      failures++;
   }
}

/* Independent derivative reference: T_n' = n U_(n-1). */
static double tprime( int n, double z ) {
   double prev = 1.0, value = 2*z, next;
   int i;
   if( n == 0 ) return 0.0;
   if( n == 1 ) return 1.0;
   for( i = 2; i < n; i++ ) {
      next = 2*z*value - prev;
      prev = value;
      value = next;
   }
   return n*value;
}

static void derivatives( int *status ) {
   double lbnd = -3.0, ubnd = 13.0;
   double x[] = { -3.0, -1.0, 5.0, 9.0, 13.0 };
   double got[10], own[5];
   int n, i;

   for( n = 0; n <= 12 && astOK; n++ ) {
      double coeffs[] = { 2.5, 1, n };
      AstChebyMap *cm = astChebyMap( 1, 1, 1, coeffs, 0, NULL,
                                     &lbnd, &ubnd, NULL, NULL, "", status );
      AstPolyMap *jac = astGetJacobian( cm );
      const double *in[1];
      double *out[2];
      if( !astOK ) break;
      in[0] = x;
      out[0] = got;
      out[1] = got + 5;
      check( astGetTranForward( jac ), "Zero derivative must be defined" );
      check( !astGetIterInverse( jac ), "Derivative inverse must be disabled" );
      check( astGetNout( jac ) == 2, "One output and one derivative" );
      astTran1( cm, 5, x, 1, own );
      astTranP( jac, 5, 1, in, 1, 2, out );
      for( i = 0; i < 5; i++ ) {
         check( got[i] == own[i], "Same values as the ChebyMap's own" );
         near( got[5+i], 2.5/8*tprime( n, (x[i]-5)/8 ), "Scaled derivative" );
      }
      astInvert( cm );
      check( astGetJacobian( cm ) == jac, "Jacobian describes original forward" );
      cm = astAnnul( cm );
   }

/* Cross terms, duplicate orders, cancellation and a constant output.
   F = (3*T3(z)*T2(w), 2*T4(t), 7), with different axis normalisations. */
   {
      double lo[] = { 0, -3, 10 }, hi[] = { 10, 5, 12 };
      double coeffs[] = { 4, 1, 3, 2, 0, -1, 1, 3, 2, 0,
                         2, 2, 0, 0, 4,  7, 3, 0, 0, 0,
                         5, 1, 1, 0, 0, -5, 1, 1, 0, 0 };
      double at[] = { 6, 2, 10.5 }, value[12], own[3];
      double z = .2, w = .25, t = -.5;
      AstChebyMap *cm = astChebyMap( 3, 3, 6, coeffs, 0, NULL,
                                     lo, hi, NULL, NULL, "", status );
      AstPolyMap *jac = astGetJacobian( cm );
      astTranN( cm, 1, 3, 1, at, 1, 3, 1, own );
      astTranN( jac, 1, 3, 1, at, 1, 12, 1, value );
      for( i = 0; i < 3 && astOK; i++ ) {
         check( value[i] == own[i], "Same values as the ChebyMap's own" );
         near( value[3+i], i == 0 ? 3*.2*tprime(3,z)*(2*w*w-1) :
                        i == 1 ? 3*.25*(4*z*z*z-3*z)*tprime(2,w) : 0,
               "Mixed derivative" );
         near( value[6+i], i == 2 ? 2*tprime(4,t) : 0, "Independent axis" );
         near( value[9+i], 0, "Constant output" );
      }
      cm = astAnnul( cm );
   }
}

static void seeds( int *status ) {
   double lo = 0, hi = 10;
   double coeffs[] = { 2, 1, 1 };
   double target[] = { -2, -1.6, 2 }, got[3], dlo, dhi;
   AstChebyMap *cm = astChebyMap( 1, 1, 1, coeffs, 0, NULL,
                                  &lo, &hi, NULL, NULL, "", status );
   AstMapping *guess = astLinearGuess( cm );
   astTran1( guess, 3, target, 0, got );
   near( got[0], 0, "Affine seed lower endpoint" );
   near( got[1], 1, "Affine seed physical normalisation" );
   near( got[2], 10, "Affine seed upper endpoint" );
   guess = astAnnul( guess );
   astInvert( cm );
   astChebyDomain( cm, 0, &dlo, &dhi );
   near( dlo, lo, "Original forward lower bound" );
   near( dhi, hi, "Original forward upper bound" );
   guess = astLinearGuess( cm );
   astTran1( guess, 3, target, 0, got );
   near( got[1], 1, "Seed ignores Invert" );
   guess = astAnnul( guess );
   cm = astAnnul( cm );

/* T3 has slope -3 at the centre although it has no T1 coefficient. */
   coeffs[2] = 3;
   cm = astChebyMap( 1, 1, 1, coeffs, 0, NULL,
                     &lo, &hi, NULL, NULL, "", status );
   guess = astLinearGuess( cm );
   target[0] = 1.2;
   astTran1( guess, 1, target, 0, got );
   near( got[0], 4, "Higher-order contribution to centre Jacobian" );
   guess = astAnnul( guess );
   cm = astAnnul( cm );

/* A singular constant map has a usable midpoint seed, not an AST error. */
   coeffs[2] = 0;
   cm = astChebyMap( 1, 1, 1, coeffs, 0, NULL,
                     &lo, &hi, NULL, NULL, "", status );
   guess = astLinearGuess( cm );
   astTran1( guess, 1, target, 0, got );
   near( got[0], 5, "Midpoint fallback" );
   guess = astAnnul( guess );
   cm = astAnnul( cm );

/* A pure T2 series has zero slope at the midpoint. On this box rounding
   leaves a slope of order 1e-17 rather than exactly zero, which must not
   be mistaken for a usable affine approximation: the seed is the midpoint,
   not a position far outside the box. */
   coeffs[2] = 2;
   cm = astChebyMap( 1, 1, 1, coeffs, 0, NULL,
                     &lo, &hi, NULL, NULL, "", status );
   guess = astLinearGuess( cm );
   got[0] = AST__BAD;
   astTran1( guess, 1, target, 0, got );
   near( got[0], 5, "Near-singular affine seed falls back to the midpoint" );
   guess = astAnnul( guess );
   cm = astAnnul( cm );

/* A constant term far larger than the variation of the output across the
   box must not make its slope look negligible: the seed is the affine
   inverse, not the midpoint fallback. The target is resolved only to the
   spacing of the doubles near the constant, which bounds the seed. */
   {
      double big[] = { 1e10, 1, 0,  .5, 1, 1 };
      cm = astChebyMap( 1, 1, 2, big, 0, NULL, &lo, &hi, NULL, NULL, "", status );
      guess = astLinearGuess( cm );
      target[0] = 1e10 + .25;
      got[0] = AST__BAD;
      astTran1( guess, 1, target, 0, got );
      check( got[0] != AST__BAD && fabs( got[0] - 7.5 ) < 1e-4,
             "Large constant term does not hide the slope from the seed" );
      guess = astAnnul( guess );
      cm = astAnnul( cm );
   }
}

static void caches( int *status ) {
   double lo = -1, hi = 1, ilo = -3, ihi = 3;
   double forward[] = { 2, 1, 1 }, inverse[] = { 1, 1, 1 };
   double target = .6, got;
   size_t before;
   char *dump;
   AstChebyMap *cm = astChebyMap( 1, 1, 1, forward, 1, inverse,
                                  &lo, &hi, &ilo, &ihi, "", status );
   AstChebyMap *copy, *fitted, *loaded;
   AstMapping *guess;
   (void) astGetJacobian( cm );
   before = astGetObjSize( cm );
   guess = astLinearGuess( cm );
   check( astGetObjSize(cm) > before, "Object size includes the affine cache" );
   guess = astAnnul( guess );

   copy = astCopy( cm );
   astSet( copy, "IterInverse=1,NiterInverse=0", status );
   astTran1( copy, 1, &target, 0, &got );
   near( got, .3, "Copy retains original forward transformation" );
   dump = astToString( copy );
   loaded = astFromString( dump );
   dump = astFree( dump );
   copy = astAnnul( copy );
   astTran1( loaded, 1, &target, 0, &got );
   near( got, .3, "Reload reconstructs inverse caches" );
   loaded = astAnnul( loaded );

/* Fitting the forward transformation to the explicit inverse changes
   2*x to 3*x. Zero iterations expose any stale affine initial guess. */
   fitted = astPolyTran( cm, 1, 1e-12, 1e-12, 2, &ilo, &ihi );
   check( fitted != NULL, "Forward fit succeeded" );
   if( fitted ) {
      astSet( fitted, "IterInverse=1,NiterInverse=0", status );
      astTran1( fitted, 1, &target, 0, &got );
      near( got, .2, "Forward fit invalidates the copied seed" );
      fitted = astAnnul( fitted );
   }
   cm = astAnnul( cm );

/* Legacy ChebyMap dumps can define ordinary polynomials by omitting
   normalisation coefficients. Their inverse uses the parent hooks. */
   loaded = astFromString( " Begin ChebyMap\n Nin = 1\n IsA Mapping\n"
                          " MPF1 = 1\n NCF1 = 1\n CF1 = 2\n PF1 = 1\n"
                          " IsA PolyMap\n End ChebyMap\n" );
   check( loaded != NULL, "Load ordinary-polynomial ChebyMap" );
   if( loaded ) {
      target = 4;
      astTran1( loaded, 1, &target, 0, &got );
      near( got, 2, "Ordinary-polynomial fallback outside Chebyshev interval" );
      check( astGetI( loaded, "NiterInverse" ) == 4,
             "Ordinary-polynomial ChebyMap keeps the PolyMap iteration default" );
      loaded = astAnnul( loaded );
   }

/* A normalisation whose evaluable interval is narrower than the spacing of
   the representable values around it has no usable domain: the bounds
   recovered from it cannot be moved to positions the forward evaluator
   accepts. */
   loaded = astFromString( " Begin ChebyMap\n Nin = 1\n IsA Mapping\n"
                          " MPF1 = 1\n NCF1 = 1\n CF1 = 2\n PF1 = 1\n"
                          " IsA PolyMap\n"
                          " FSCL1 = 368727204320.32996\n"
                          " FOFF1 = -15386044096693470\n"
                          " End ChebyMap\n" );
   check( loaded != NULL, "Load ChebyMap with an unresolvable box" );
   if( loaded ) {
      double dlo = -99, dhi = 99;
      astChebyDomain( loaded, 1, &dlo, &dhi );
      check( dlo == AST__BAD && dhi == AST__BAD,
             "Unresolvable box has no evaluable domain" );

/* The forward series can be evaluated nowhere, so no target has an
   inverse. The unbounded algorithm must not be used in its place. */
      target = 0.0;
      got = 0.0;
      astTran1( loaded, 1, &target, 0, &got );
      check( astOK && got == AST__BAD,
             "Unresolvable box gives a bad inverse without error" );
      loaded = astAnnul( loaded );
   }

/* A zero scale describes no bounding box, so there is no finite domain to
   restrict iteration to. */
   loaded = astFromString( " Begin ChebyMap\n Nin = 1\n IsA Mapping\n"
                          " MPF1 = 1\n NCF1 = 1\n CF1 = 2\n PF1 = 1\n"
                          " IsA PolyMap\n FSCL1 = 0\n FOFF1 = 0\n"
                          " End ChebyMap\n" );
   check( loaded != NULL, "Load ChebyMap with a zero scale" );
   if( loaded ) {
      double dlo = -99, dhi = 99;
      astChebyDomain( loaded, 1, &dlo, &dhi );
      check( dlo == AST__BAD && dhi == AST__BAD,
             "Zero scale has no evaluable domain" );
      loaded = astAnnul( loaded );
   }

/* With no usable box on either axis of a two-axis ChebyMap, fitting an
   inverse makes astPolyTran report the first axis. The second axis also
   fails to recover a box, and must not be examined once the status is
   set. The error message is expected in the test output. */
   loaded = astFromString( " Begin ChebyMap\n Nin = 2\n IsA Mapping\n"
                          " MPF1 = 1\n MPF2 = 1\n NCF1 = 1\n NCF2 = 1\n"
                          " CF1 = 2\n CF2 = 3\n PF1 = 1\n PF4 = 1\n"
                          " IsA PolyMap\n FSCL1 = 0\n FSCL2 = 0\n"
                          " FOFF1 = 0\n FOFF2 = 0\n End ChebyMap\n" );
   check( loaded != NULL, "Load two-axis ChebyMap with zero scales" );
   if( loaded ) {
      fitted = astPolyTran( loaded, 0, 1e-8, 1e-8, 2, NULL, NULL );
      check( !fitted && *status == AST__NOBOX,
             "Two axes with no box report AST__NOBOX" );
      astClearStatus;
      if( fitted ) fitted = astAnnul( fitted );
      loaded = astAnnul( loaded );
   }
}

/* The bounded solver, driven through a ChebyMap on [-1,1]. The monomial
   -0.125 + x + 0.25 x^2 is 0 T0 + 1 T1 + 0.125 T2 because x^2 = (T0+T2)/2. */
static void bounded_solver( int *status ) {
   double lo = -1, hi = 1;
   double coeffs[] = { 1, 1, 1, .125, 1, 2 };
   double target[] = { -.875, -.125, 0, .3, 1.125, -1, 2, AST__BAD, NAN, INFINITY };
   double mono[] = { -.125, 1, 0, 1, 1, 1, .25, 1, 2 };
   double got[10];
   AstChebyMap *cm = astChebyMap( 1, 1, 2, coeffs, 0, NULL, &lo, &hi,
                                  NULL, NULL, "", status );
   AstPolyMap *pm;
   int i;
   astSet( cm, "NiterInverse=20,TolInverse=1e-12", status );
   astTran1( cm, 10, target, 0, got );
   for( i = 0; i < 5; i++ ) {
      near( got[i], 2*(target[i]+.125)/(1+sqrt(1+target[i]+.125)),
            "Bounded quadratic inverse" );
   }
   for( i = 5; i < 10; i++ ) {
      check( got[i] == AST__BAD, "Unsolved bounded input must return BAD" );
   }
   astSet( cm, "NiterInverse=1", status );
   astTran1( cm, 1, target+3, 0, got );
   check( got[0] == AST__BAD, "Exhaustion must not return the last iterate" );
   cm = astAnnul( cm );

/* The same polynomial as an unbounded PolyMap retains its historical
   last-iterate behaviour. */
   pm = astPolyMap( 1, 1, 3, mono, 0, NULL, "NiterInverse=1", status );
   astTran1( pm, 1, target+3, 0, got );
   check( got[0] != AST__BAD && isfinite(got[0]), "Legacy PolyMap exhaustion" );
   pm = astAnnul( pm );
}

/* A constant term far larger than the variation of the output across the
   box must not make a usable slope look singular: 1e10 + 0.5*T1(z) on
   [0,10] is exactly invertible, and the inverse of C + 0.25 is 7.5 for any
   constant C. The target is resolved only to the spacing of the doubles
   near C, which bounds the residual the iteration can reach, so the
   tolerance is relaxed as C grows. */
static void large_offset( int *status ) {
   double lo = 0, hi = 10;
   double consts[] = { 1e10, 1e12 };
   double tols[] = { 1e-5, 1e-3 };
   double coeffs[] = { 0, 1, 0,  .5, 1, 1 };
   double target, got;
   AstChebyMap *cm;
   int i;

   for( i = 0; i < 2; i++ ) {
      coeffs[0] = consts[i];
      cm = astChebyMap( 1, 1, 2, coeffs, 0, NULL, &lo, &hi, NULL, NULL, "", status );
      astSetD( cm, "TolInverse", tols[i] );
      check( astGetI( cm, "TranInverse" ) == 1, "Offset series offers an inverse" );
      target = consts[i] + .25;
      got = AST__BAD;
      astTran1( cm, 1, &target, 0, &got );
      check( got != AST__BAD && fabs( got - 7.5 ) < 10*tols[i],
             "Large constant term does not make the slope singular" );
      cm = astAnnul( cm );
   }
}

/* The bounded solver against inverses known in closed form. The cubic z^3
   is (3 T1(z) + T3(z))/4 and is inverted by the cube root; the shear
   u = T1(z) + T2(w)/10, v = T1(w) is inverted by w = v, z = u - (2w^2-1)/10.
   At a tolerance of 1e-12 the answers are exact to rounding. At the default
   tolerance the solver stops once the step is below TolInverse and then
   applies the converged correction, so the cubic is still recovered to
   about the square of the tolerance times the half-width.

   The cubic has zero slope at the midpoint of its box, where Newton's
   method converges only linearly, so the grid of targets keeps away from
   it: a target a rounding error from zero is not solved within the default
   number of iterations, and whether a grid point lands exactly on zero
   depends on whether the compiler fuses the multiply and add that form it.
   The midpoint itself is reached by the exact-residual test. */
static void analytic_inverses( int *status ) {
   double lo = -2, hi = 2;
   double cubic[] = { .75, 1, 1,  .25, 1, 3 };
   double lo2[] = { 0, -3 }, hi2[] = { 10, 5 };
   double shear[] = { 1, 1, 1, 0,   .1, 1, 0, 2,   1, 2, 0, 1 };
   double target[21], got[21], want[21];
   double u[25], v[25], gx[25], gy[25], wx[25], wy[25];
   AstChebyMap *cm;
   int i, j, n;

   cm = astChebyMap( 1, 1, 2, cubic, 0, NULL, &lo, &hi, NULL, NULL, "", status );
   for( i = 0; i < 20; i++ ) {
      double z = -0.95 + 0.1*i;
      want[i] = 2*z;
      target[i] = z*z*z;
   }
   want[20] = 0.0;
   target[20] = 0.0;
   astTran1( cm, 21, target, 0, got );
   for( i = 0; i < 21; i++ ) {
      check( got[i] != AST__BAD && fabs( got[i] - want[i] ) < 1e-9,
             "Cubic inverse at the default tolerance" );
   }
   astSet( cm, "TolInverse=1e-12", status );
   astTran1( cm, 21, target, 0, got );
   for( i = 0; i < 21; i++ ) near( got[i], want[i], "Cubic inverse" );
   cm = astAnnul( cm );

/* The box is [0,10] by [-3,5], so z = 0.2 x - 1 and w = 0.25 y - 0.25. */
   cm = astChebyMap( 2, 2, 3, shear, 0, NULL, lo2, hi2, NULL, NULL, "", status );
   astSet( cm, "TolInverse=1e-12", status );
   n = 0;
   for( i = 0; i < 5; i++ ) {
      for( j = 0; j < 5; j++, n++ ) {
         double z = -1 + 0.5*i, w = -1 + 0.5*j;
         wx[n] = 5*( z + 1 );
         wy[n] = 4*w + 1;
         u[n] = z + .1*( 2*w*w - 1 );
         v[n] = w;
      }
   }
   astTran2( cm, n, u, v, 0, gx, gy );
   for( i = 0; i < n; i++ ) {
      near( gx[i], wx[i], "Quadratic shear inverse, axis 1" );
      near( gy[i], wy[i], "Quadratic shear inverse, axis 2" );
   }
   cm = astAnnul( cm );
}

/* A forward series with no linear term has a singular Jacobian at the
   domain midpoint, which is where the fallback seed lands. The solver must
   step off that point rather than report every target as unsolved. */
static void singular_seed( int *status ) {
   double lo = 0, hi = 10;
   double coeffs[] = { 1, 1, 2 };
   double target[] = { 0, .5, -.5, .9, -.99 };
   double got[5], back[5];
   double lo2[] = { 0, 0 }, hi2[] = { 10, 10 };
   double coeffs2[] = { 1, 1, 2, 0,  1, 2, 0, 1 };
   double tx[] = { 0, .5, -.5 }, ty[] = { .2, -.4, .9 };
   double gx[3], gy[3], bx[3], by[3];
   AstChebyMap *cm;
   int i;

   cm = astChebyMap( 1, 1, 1, coeffs, 0, NULL, &lo, &hi, NULL, NULL, "", status );
   astSet( cm, "TolInverse=1e-12", status );
   check( astGetI( cm, "TranInverse" ) == 1, "Pure T2 offers an inverse" );
   astTran1( cm, 5, target, 0, got );
   astTran1( cm, 5, got, 1, back );
   for( i = 0; i < 5; i++ ) {
      check( got[i] != AST__BAD, "Pure T2 target solved" );
      near( back[i], target[i], "Pure T2 round trip" );
   }
   cm = astAnnul( cm );

/* Pin the singular-seed path against a closed-form root. A series with no
   odd terms has zero slope at the midpoint, so both affine seeds are
   rejected and every target starts from the midpoint, where the Jacobian
   is singular. T2 + T4/8 is z^4 + z^2 - 7/8, a quadratic in z^2 whose
   positive root is known in closed form, and the nudge moves upward, so
   that is the root the solver must find. On [0,10] rounding leaves the
   midpoint a slope of order 1e-17 rather than an exact zero, which must
   take the same path. A cubic cannot be used here: zero slope at the
   midpoint needs a T1 term to cancel the slope of T3, and the linear-term
   seed then takes over before the midpoint fallback is reached. */
   {
      double quart[] = { 1, 1, 2, .125, 1, 4 };
      double y[] = { -.75, -.5, 0, .5, 1 };
      double boxlo[] = { -1, 0 }, boxhi[] = { 1, 10 };
      int ibox;
      for( ibox = 0; ibox < 2; ibox++ ) {
         double centre = 0.5*( boxlo[ibox] + boxhi[ibox] );
         double half = 0.5*( boxhi[ibox] - boxlo[ibox] );
         AstMapping *guess;
         cm = astChebyMap( 1, 1, 2, quart, 0, NULL, boxlo + ibox, boxhi + ibox,
                           NULL, NULL, "NiterInverse=40,TolInverse=1e-12",
                           status );
         guess = astLinearGuess( cm );
         got[0] = AST__BAD;
         astTran1( guess, 1, y, 0, got );
         near( got[0], centre, "Even series seeds at the midpoint" );
         guess = astAnnul( guess );
         astTran1( cm, 5, y, 0, got );
         for( i = 0; i < 5; i++ ) {
            double s = 0.5*( -1 + sqrt( 1 + 4*( y[i] + .875 ) ) );
            near( got[i], centre + half*sqrt( s ),
                  "Known positive root of an even quartic" );
         }
         cm = astAnnul( cm );
      }
   }

/* On a symmetric box the midpoint slope is exactly zero, so the seed is
   singular and gets nudged. With no updates allowed, the nudged position
   has not been checked against the target and must not be returned. */
   {
      double slo = -1, shi = 1;
      cm = astChebyMap( 1, 1, 1, coeffs, 0, NULL, &slo, &shi, NULL, NULL,
                        "NiterInverse=0", status );
      astTran1( cm, 1, target + 1, 0, got );
      check( got[0] == AST__BAD, "Singular seed with no updates is unsolved" );
      cm = astAnnul( cm );
   }

   cm = astChebyMap( 2, 2, 2, coeffs2, 0, NULL, lo2, hi2, NULL, NULL, "", status );
   astSet( cm, "TolInverse=1e-12", status );
   astTran2( cm, 3, tx, ty, 0, gx, gy );
   astTran2( cm, 3, gx, gy, 1, bx, by );
   for( i = 0; i < 3; i++ ) {
      check( gx[i] != AST__BAD && gy[i] != AST__BAD, "T2,T1 target solved" );
      near( bx[i], tx[i], "T2,T1 round trip x" );
      near( by[i], ty[i], "T2,T1 round trip y" );
   }
   cm = astAnnul( cm );
}

/* A two-dimensional map with every attribute left at its default must use
   ChebyMap's default of ten Newton iterations, not PolyMap's four, and a
   30 by 30 grid spanning the box must round trip with no BAD points. */
static void default_attributes( int *status ) {
   double lo[] = { 0, 0 }, hi[] = { 10, 10 };
   double coeffs[] = { 1, 1, 1, 0,   .2, 1, 2, 0,
                       1, 2, 0, 1,   .1, 2, 2, 1 };
   double u[900], v[900], x[900], y[900], bu[900], bv[900];
   int i, j, n = 0, nbad = 0;
   AstChebyMap *cm = astChebyMap( 2, 2, 4, coeffs, 0, NULL, lo, hi,
                                  NULL, NULL, "", status );
   check( astGetI( cm, "NiterInverse" ) == 10, "ChebyMap NiterInverse default" );
   for( i = 0; i < 30; i++ ) {
      for( j = 0; j < 30; j++ ) {
         u[n] = 10.0*i/29.0;
         v[n] = 10.0*j/29.0;
         n++;
      }
   }
   astTran2( cm, n, u, v, 1, x, y );
   astTran2( cm, n, x, y, 0, bu, bv );
   for( i = 0; i < n; i++ ) {
      if( bu[i] == AST__BAD || bv[i] == AST__BAD ) {
         nbad++;
      } else if( fabs( bu[i] - u[i] ) > 1e-5 || fabs( bv[i] - v[i] ) > 1e-5 ) {
         check( 0, "Default-attribute round trip accuracy" );
      }
   }
   check( nbad == 0, "Default-attribute round trip leaves no BAD points" );
   cm = astAnnul( cm );
}

int main( void ) {
   int status_value = 0;
   int *status = &status_value;
   astWatch( status );
   astBegin_();
   derivatives( status );
   seeds( status );
   bounded_solver( status );
   large_offset( status );
   analytic_inverses( status );
   singular_seed( status );
   default_attributes( status );
   caches( status );
   astEnd_( status );
   astFlushMemory( 1 );
   check( astOK, "Unexpected AST error" );
   if( !failures ) puts( "All ChebyMap inverse tests passed" );
   return failures ? 1 : 0;
}
