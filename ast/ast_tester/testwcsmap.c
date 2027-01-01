/*
*  Purpose:
*     Exercise WcsMap projections at the points where the wcslib code AST
*     carries has differed from upstream wcslib: face centres, poles,
*     longitude edges and non-default projection parameters.
*
*  Notes:
*     - Public C API only, with astWatch/astOK for error checking.
*     - A WcsMap works in radians on both sides.  The cases here are written
*       in degrees, as wcslib's own tests are, and converted at the call.
*     - Unless a comment says otherwise, every wanted value is the output of
*       upstream wcslib 8.10's prjs2x or prjx2s for the same projection and
*       parameters, printed with %.17g.
*/
#include "ast.h"

#include <math.h>
#include <stdio.h>

/* "status" is the AST status watched by astWatch; "failed" records a test
   failure, so one failed case does not stop AST working for the next. */
static int status = 0;
static int failed = 0;

static void fail( const char *text ) {
   failed = 1;
   printf( "%s\n", text );
}

/* Compare one output (radians, or AST__BAD) with a wanted value (degrees,
   or AST__BAD to require a bad output).  A zero tolerance asks for the
   converted value to equal the wanted one.  That is tested with "!=" rather
   than as a zero difference, because a compiler may fuse got*AST__DR2D - want
   into one multiply-add, which skips the rounding of the product and leaves
   a difference of an ULP or less where the rounded value is exact. */
static void check_value( const char *label, const char *which, double got,
                         double want, double tol ) {
   char text[ 200 ];
   int bad;

   if( want == AST__BAD ) {
      if( got != AST__BAD ) {
         snprintf( text, sizeof text, "testwcsmap: %s: %s is %.17g, wanted "
                   "bad", label, which, got*AST__DR2D );
         fail( text );
      }
   } else if( got == AST__BAD ) {
      snprintf( text, sizeof text, "testwcsmap: %s: %s is bad, wanted %.17g",
                label, which, want );
      fail( text );
   } else {
      if( tol == 0.0 ) {
         /* Round the conversion to double before an exact comparison on x87. */
         volatile double degrees = got*AST__DR2D;
         bad = ( degrees != want );
      } else {
         /* Written so that a NaN fails. */
         bad = !( fabs( got*AST__DR2D - want ) <= tol );
      }
      if( bad ) {
         snprintf( text, sizeof text, "testwcsmap: %s: %s is %.17g, wanted "
                   "%.17g (tolerance %g)", label, which, got*AST__DR2D, want,
                   tol );
         fail( text );
      }
   }
}

/* Transform one point through a 2-axis WcsMap, forward when "forward" is
   non-zero, and check both outputs. */
static void check_tran( const char *label, int type, const char *pv,
                        int forward, double a_deg, double b_deg,
                        double a_want, double b_want, double a_tol,
                        double b_tol,
                        const char *a_name, const char *b_name ) {
   AstWcsMap *map;
   double ain, bin, aout, bout;

   astBegin;
   map = astWcsMap( 2, type, 1, 2, "%s", pv );
   if( !astOK ) {
      astClearStatus;
      fail( "testwcsmap: could not create the WcsMap" );
      printf( "   (case: %s)\n", label );
      astEnd;
      return;
   }

   ain = a_deg*AST__DD2R;
   bin = b_deg*AST__DD2R;
   astTran2( map, 1, &ain, &bin, forward, &aout, &bout );
   if( !astOK ) {
      astClearStatus;
      fail( "testwcsmap: astTran2 failed" );
      printf( "   (case: %s)\n", label );
   } else {
      check_value( label, a_name, aout, a_want, a_tol );
      check_value( label, b_name, bout, b_want, b_tol );
   }
   astEnd;
}

/* Native spherical (phi, theta) to projection plane (x, y). */
static void check_fwd( const char *label, int type, const char *pv,
                       double phi_deg, double theta_deg, double x_want,
                       double y_want, double tol ) {
   check_tran( label, type, pv, 1, phi_deg, theta_deg, x_want, y_want, tol,
               tol, "x", "y" );
}

/* As check_fwd, with separate tolerances on x and y. */
static void check_fwd_xy( const char *label, int type, const char *pv,
                          double phi_deg, double theta_deg, double x_want,
                          double x_tol, double y_want, double y_tol ) {
   check_tran( label, type, pv, 1, phi_deg, theta_deg, x_want, y_want, x_tol,
               y_tol, "x", "y" );
}

/* Projection plane (x, y) to native spherical (phi, theta). */
static void check_rev( const char *label, int type, const char *pv,
                       double x_deg, double y_deg, double phi_want,
                       double theta_want, double tol ) {
   check_tran( label, type, pv, 0, x_deg, y_deg, phi_want, theta_want, tol,
               tol, "phi", "theta" );
}

/* Forward then reverse, passing the forward's radians straight back, and
   check the reverse's (phi, theta). */
static void check_round_trip( const char *label, int type, const char *pv,
                              double phi_deg, double theta_deg,
                              double phi_want, double theta_want,
                              double tol ) {
   AstWcsMap *map;
   double ain, bin, x, y, aout, bout;

   astBegin;
   map = astWcsMap( 2, type, 1, 2, "%s", pv );
   if( !astOK ) {
      astClearStatus;
      fail( "testwcsmap: could not create the WcsMap" );
      printf( "   (case: %s)\n", label );
      astEnd;
      return;
   }

   ain = phi_deg*AST__DD2R;
   bin = theta_deg*AST__DD2R;
   astTran2( map, 1, &ain, &bin, 1, &x, &y );
   astTran2( map, 1, &x, &y, 0, &aout, &bout );
   if( !astOK ) {
      astClearStatus;
      fail( "testwcsmap: round trip failed" );
      printf( "   (case: %s)\n", label );
   } else if( x == AST__BAD || y == AST__BAD ) {
      fail( "testwcsmap: round trip: the forward projection was bad" );
      printf( "   (case: %s)\n", label );
   } else {
      check_value( label, "phi", aout, phi_want, tol );
      check_value( label, "theta", bout, theta_want, tol );
   }
   astEnd;
}

/* Forward then reverse at a pole, as check_round_trip.  The longitude of a
   pole is arbitrary, so only theta is compared; phi must not be bad or a
   NaN. */
static void check_pole_round_trip( const char *label, int type,
                                   const char *pv, double phi_deg,
                                   double theta_deg, double tol ) {
   AstWcsMap *map;
   double ain, bin, x, y, aout, bout;

   astBegin;
   map = astWcsMap( 2, type, 1, 2, "%s", pv );
   if( !astOK ) {
      astClearStatus;
      fail( "testwcsmap: could not create the WcsMap" );
      printf( "   (case: %s)\n", label );
      astEnd;
      return;
   }

   ain = phi_deg*AST__DD2R;
   bin = theta_deg*AST__DD2R;
   astTran2( map, 1, &ain, &bin, 1, &x, &y );
   astTran2( map, 1, &x, &y, 0, &aout, &bout );
   if( !astOK ) {
      astClearStatus;
      fail( "testwcsmap: round trip failed" );
      printf( "   (case: %s)\n", label );
   } else if( x == AST__BAD || y == AST__BAD ) {
      fail( "testwcsmap: round trip: the forward projection was bad" );
      printf( "   (case: %s)\n", label );
   } else if( aout == AST__BAD || isnan( aout ) ) {
      fail( "testwcsmap: round trip: phi at the pole is bad or a NaN" );
      printf( "   (case: %s)\n", label );
   } else {
      check_value( label, "theta", bout, theta_deg, tol );
   }
   astEnd;
}

/* Project a grid of 5 by 5 positions on the plane (degrees) to native
   coordinates and back, and check that each is recovered. */
static void check_plane_grid( const char *label, int type, const char *pv,
                              double x0, double x1, double y0, double y1,
                              double tol ) {
   AstWcsMap *map;
   double x, y, xin, yin, phi, theta, xout, yout;
   int i, j;

   astBegin;
   map = astWcsMap( 2, type, 1, 2, "%s", pv );
   for( i = 0; i < 5 && astOK; i++ ) {
      for( j = 0; j < 5 && astOK; j++ ) {
         x = x0 + 0.25*i*( x1 - x0 );
         y = y0 + 0.25*j*( y1 - y0 );
         xin = x*AST__DD2R;
         yin = y*AST__DD2R;
         astTran2( map, 1, &xin, &yin, 0, &phi, &theta );
         astTran2( map, 1, &phi, &theta, 1, &xout, &yout );
         if( astOK ) {
            check_value( label, "x", xout, x, tol );
            check_value( label, "y", yout, y, tol );
         }
      }
   }
   if( !astOK ) {
      astClearStatus;
      fail( "testwcsmap: could not transform the grid" );
      printf( "   (case: %s)\n", label );
   }
   astEnd;
}

int main( void ) {
   astWatch( &status );

/* QSC, face 4.  Within about 0.008 degrees of the face centre the forward
   projection takes a small-angle branch, which squared the longitude
   offset where it should have taken it once. */
   check_fwd( "qsc face 4 centre", AST__QSC, "", -90.005, 0.0,
              269.99486913923511, 0.0, 1.0E-10 );
   check_rev( "qsc face 4 centre reverse", AST__QSC, "",
              269.99486913923511, 0.0, -90.005, 0.0, 1.0E-9 );
   check_fwd( "qsc face 4 near", AST__QSC, "", -89.995, 0.004,
              270.00573448754045, 0.0047579971900078627, 1.0E-10 );
   check_rev( "qsc face 4 near reverse", AST__QSC, "",
              270.00573448754045, 0.0047579971900078627, -89.995, 0.004,
              1.0E-9 );

/* HPX polar zone with an odd H: the facet centre was computed with
   floor(... + 1/2), an integer division that added nothing. */
   check_fwd( "hpx H=3 K=3 south pole", AST__HPX, "PV2_1=3,PV2_2=3",
              -180.0, -90.0, -120.0, -120.0, 1.0E-10 );
   check_fwd( "hpx H=4 K=4 south pole", AST__HPX, "PV2_1=4,PV2_2=4",
              -131.9, -90.0, -90.0, -112.5, 1.0E-10 );

/* HPX reverse: the polar zone extends to (K+1)/2 facets of 180/H degrees,
   not to a fixed 90 degrees, which is only right for H = 4. */
   check_rev( "hpx H=3 K=3 polar zone", AST__HPX, "PV2_1=3,PV2_2=3",
              -0.4, -119.5, -48.000000000000171, -89.610150847356522,
              1.0E-9 );

/* HPX reverse: a point on a facet edge, where (x - x_c)/sigma reaches
   180/H only up to rounding. */
   check_fwd( "hpx facet edge", AST__HPX, "", 90.0, -89.26,
              134.28818979161747, -89.288189791617469, 1.0E-10 );
   check_rev( "hpx facet edge reverse", AST__HPX, "",
              134.28818979161747, -89.288189791617469, 90.0, -89.26,
              1.0E-9 );

/* HPX at the pole: the forward projection puts it at the apex of the
   facet, and the reverse must accept it rather than reject sigma = 0. */
   check_fwd( "hpx pole phi=-180", AST__HPX, "", -180.0, -90.0,
              -135.0, -90.0, 1.0E-10 );
   check_rev( "hpx pole phi=-180 reverse", AST__HPX, "", -135.0, -90.0,
              -135.0, -90.0, 1.0E-10 );
   check_fwd( "hpx pole phi=-45", AST__HPX, "", -45.0, -90.0,
              -45.0, -90.0, 1.0E-10 );
   check_rev( "hpx pole phi=-45 reverse", AST__HPX, "", -45.0, -90.0,
              -45.0, -90.0, 1.0E-10 );
   check_fwd( "hpx pole phi=0", AST__HPX, "", 0.0, -90.0,
              45.0, -90.0, 1.0E-10 );
   check_rev( "hpx pole phi=0 reverse", AST__HPX, "", 45.0, -90.0,
              45.0, -90.0, 1.0E-10 );
   check_fwd( "hpx pole phi=90", AST__HPX, "", 90.0, -90.0,
              135.0, -90.0, 1.0E-10 );
   check_rev( "hpx pole phi=90 reverse", AST__HPX, "", 135.0, -90.0,
              135.0, -90.0, 1.0E-10 );

/* HPX pole through a WcsMap, which converts x and y to radians and back:
   for these H and K that leaves y a few ULP from the pole's, so sigma is
   about 1e-16 rather than 0, or y is just beyond the polar zone. */
   check_pole_round_trip( "hpx H=3 K=3 north pole", AST__HPX,
                          "PV2_1=3,PV2_2=3", 60.0, 90.0, 1.0E-10 );
   check_pole_round_trip( "hpx H=3 K=1 south pole", AST__HPX,
                          "PV2_1=3,PV2_2=1", -120.0, -90.0, 1.0E-10 );
   check_pole_round_trip( "hpx H=3 K=6 north pole", AST__HPX,
                          "PV2_1=3,PV2_2=6", 0.0, 90.0, 1.0E-10 );
   check_pole_round_trip( "hpx H=6 K=1 north pole", AST__HPX,
                          "PV2_1=6,PV2_2=1", 30.0, 90.0, 1.0E-10 );

/* HPX polar zone at native longitude +180, which palDrange leaves at +180:
   the facet arithmetic puts it beyond x = 180, and wcslib (8.10) folds it
   back to 360 - x so that it lands on the facet it belongs to. */
   check_fwd( "hpx phi=+180 north pole", AST__HPX, "", 180.0, 90.0,
              135.0, 90.0, 1.0E-10 );
   check_fwd( "hpx phi=+180 north", AST__HPX, "", 180.0, 60.0,
              163.52885682970026, 61.471143170299726, 1.0E-10 );
   check_fwd( "hpx phi=+180 south", AST__HPX, "", 180.0, -60.0,
              163.52885682970026, -61.471143170299726, 1.0E-10 );
   check_fwd( "hpx phi=+180 south pole", AST__HPX, "", 180.0, -90.0,
              135.0, -90.0, 1.0E-10 );
   check_fwd( "hpx H=3 K=3 phi=+180", AST__HPX, "PV2_1=3,PV2_2=3", 180.0,
              60.0, 158.03847577293368, 81.961524227066306, 1.0E-10 );
   check_fwd( "hpx H=4 K=4 phi=+180", AST__HPX, "PV2_1=4,PV2_2=4", 180.0,
              -60.0, 180.0, -79.55771365940052, 1.0E-10 );

/* XPH at the last native longitude below +180: adding 180 to find the facet
   gives a sum that rounds to 360, but the point is still on the far edge of
   the last facet.  wcslib (8.6) puts it on the near edge, at longitude 90.
   The wanted values are wcslib's for the previous longitude,
   179.99999999999994. */
   check_fwd( "xph phi just below +180, north", AST__XPH, "",
              179.99999999999997, 60.0, 0.0, 40.345896247562393, 1.0E-10 );
   check_fwd( "xph phi just below +180, equator", AST__XPH, "",
              179.99999999999997, 0.0, 31.819805153394675, 95.459415460183862,
              1.0E-10 );
   check_fwd( "xph phi just below +180, south", AST__XPH, "",
              179.99999999999997, -60.0, 86.933324366016166,
              127.27922061357852, 1.0E-10 );

/* XPH reverse next to the centre, which is the north pole.  The distance from
   the pole must not be found by subtracting from 90, since that gives zero and
   then a NaN for the longitude, as it does in wcslib (8.6).  The reference pixel
   of an image is often this close to the centre because of rounding errors. */
   check_rev( "xph next to the centre, x=y", AST__XPH, "", 1.0E-15, 1.0E-15,
              135.0, 90.0, 1.0E-10 );
   check_rev( "xph next to the centre", AST__XPH, "", -3.0E-15, 1.0E-15,
              -112.5, 90.0, 1.0E-10 );
   check_rev( "xph centre", AST__XPH, "", 0.0, 0.0, 0.0, 90.0, 1.0E-10 );

/* XPH at the south pole, which is at the tip of each facet, and close to it,
   where the sine of the latitude does not define the latitude accurately. The
   wanted value 5e-7 degrees from the pole was found using 50 digits. */
   check_pole_round_trip( "xph south pole phi=-135", AST__XPH, "", -135.0,
                          -90.0, 1.0E-10 );
   check_pole_round_trip( "xph south pole phi=45", AST__XPH, "", 45.0, -90.0,
                          1.0E-10 );
   check_fwd( "xph near the south pole", AST__XPH, "", -135.0, -89.9999995,
              -127.27922027349117, 127.27922027349117, 1.0E-12 );
   check_rev( "xph near the south pole reverse", AST__XPH, "",
              -127.27922027349117, 127.27922027349117, -135.0, -89.9999995,
              1.0E-10 );
   check_rev( "xph 1e-13 beyond the south pole", AST__XPH, "",
              127.27922061357866, 127.27922061357866, 135.0, -90.0, 1.0E-10 );

/* ZPN with a degree-2 polynomial: beyond the turning point of r(theta)
   the projection folds back on itself, and the point is on the far side.
   wcslib 8.10 reports it as bad at every degree. */
   check_fwd( "zpn degree 2 far side", AST__ZPN,
              "PV2_1=1.27118,PV2_2=-0.210643", 5.4085552, -89.2063216,
              AST__BAD, AST__BAD, 0.0 );

/* PCO within 1e-4 degrees of the equator: cot(theta) is huge and
   1 - cos(phi*sin(theta)) cancels, so y must come from a series instead
   (upstream 4.22). */
   check_fwd( "pco near equator", AST__PCO, "", 90.0, 1.0E-9,
              90.0, 2.2337005501361701e-09, 1.0E-15 );
   check_fwd( "pco near equator, far from the meridian", AST__PCO, "",
              -170.0, -5.0E-5, -169.99999999993526, -0.0002700860857957293,
              1.0E-12 );

/* COP at the poles.  The pole on the same side of the equator as the
   standard parallels is the apex of the cone, r = 0, and is returned
   exactly; the other pole is on the far side of the projection and is
   bad. */
   check_fwd( "cop opposite pole, north parallels", AST__COP,
              "PV2_1=60,PV2_2=0", -180.0, -90.0, AST__BAD, AST__BAD, 0.0 );
   check_fwd( "cop opposite pole, south parallels", AST__COP,
              "PV2_1=-45,PV2_2=5", 0.0, 90.0, AST__BAD, AST__BAD, 0.0 );
/* At the apex r is exactly zero, so x is exactly zero on any platform;
   y = Y0 depends on libm and is given a margin of a few hundred ULP. */
   check_fwd_xy( "cop apex, north parallels", AST__COP, "PV2_1=60,PV2_2=0",
                 37.0, 90.0, 0.0, 0.0, 33.079733725307534, 1.0E-12 );
   check_rev( "cop apex, north parallels, reverse", AST__COP,
              "PV2_1=60,PV2_2=0", 0.0, 33.079733725307534, 0.0, 90.0,
              1.0E-12 );
   check_fwd_xy( "cop apex, south parallels", AST__COP, "PV2_1=-45,PV2_2=5",
                 30.0, -90.0, 0.0, 0.0, -57.077751773966277, 1.0E-12 );

/* MER close to the pole, where y = ln(tan(45 + theta/2)) magnifies any
   error in theta: wcslib's D2R must be (PI/180.0), so that theta*D2R is
   theta*(pi/180) rather than (theta*pi)/180.  Without the parentheses y is
   1.5e-6 larger; the tolerance allows for libm differences between
   platforms. */
   check_fwd( "mer near pole", AST__MER, "", 0.0, 89.999999,
              0.0, 1063.2311737965763, 1.0E-9 );

/* Native coordinates a little past a limit.  wcslib sets a longitude or
   latitude within a per-projection tolerance of a limit to the limit, and
   rejects one beyond it; the tolerance is 1e-13 degrees for ARC, 1e-12 for
   PAR and 1e-11 for MOL.  Wanted values are wcslib 8.10's prjx2s results
   with bounds checking on. */

/* ARC beyond the antipode: r = 180 + 6e-14 gives a latitude 4 ULP below
   -90, which is the pole; r = 180 + 2e-13 is beyond the tolerance. */
   check_rev( "arc 4 ulp past the antipode", AST__ARC, "",
              -180.00000000000006, 0.0, -90.0, -90.0, 0.0 );
   check_rev( "arc 2e-13 past the antipode", AST__ARC, "",
              -180.0000000000002, 0.0, AST__BAD, AST__BAD, 0.0 );

/* PAR and MOL at phi = -180: the reverse of the forward lands about
   9e-14 degrees below -180, three ULP, through rounding alone. */
   check_round_trip( "par round trip at -180", AST__PAR, "", -180.0, -58.68,
                     -180.0, -58.68, 1.0E-9 );
   check_round_trip( "mol round trip at -180", AST__MOL, "", -180.0, -59.76,
                     -180.0, -59.76, 1.0E-9 );
   check_rev( "par 5.5e-12 below -180", AST__PAR, "",
              -99.29743646562997, -60.262885419193012, AST__BAD, AST__BAD,
              0.0 );

/* CSC: the polynomials which approximate the projection are evaluated in
   single precision, but the geometry around them needs double precision. In
   single precision it is wrong by up to 3 arc-seconds close to a pole, where
   the latitude is the arc-sine of a value close to 1. The tolerance of 0.02
   arc-seconds allows for the rounding of the polynomials, which depends on
   whether the compiler uses fused multiply-adds. */
   check_rev( "csc reverse near the south pole", AST__CSC, "", 0.05, -89.93,
              35.537556454941594, -89.920364783482313, 5.6E-6 );
   check_rev( "csc reverse near the north pole", AST__CSC, "", -0.25, 89.95,
              -78.689784583875991, 89.763981304378987, 5.6E-6 );
   check_rev( "csc reverse past the north pole", AST__CSC, "", 0.05, 90.4,
              172.87520974630823, 89.626817533598398, 5.6E-6 );
   check_rev( "csc reverse face 1", AST__CSC, "", 20.0, -30.0,
              18.991375293932919, -27.308024113752509, 5.6E-6 );
   check_rev( "csc reverse face 2", AST__CSC, "", 100.0, 25.0,
              99.355921211155291, 23.339353809539261, 5.6E-6 );
   check_fwd( "csc near the north pole", AST__CSC, "", 40.0, 89.9,
              0.06940846040379256, 89.917280673980713, 5.6E-6 );
   check_fwd( "csc face 5", AST__CSC, "", 200.0, -70.0,
              -7.6289373636245728, -110.13409852981567, 5.6E-6 );
   check_fwd( "csc face 2", AST__CSC, "", 100.0, 20.0,
              100.72489857673645, 21.587959080934525, 5.6E-6 );

/* TPN, whose polynomial is inverted by iteration.  In the first case the
   polynomial is that of a chip half a degree from the reference point.  The
   correction is at most 0.04 degrees in the chip, but the individual terms are
   much larger, so the linear part of the polynomial does not describe it there
   and the iteration must not begin from the solution of the linear part.  In
   the second the cross terms are larger than the linear ones, and the
   iteration must not begin from the uncorrected position.  The last has the
   scale of a photographic plate in degrees per millimetre.  The grids of the
   last two include positions where one or both of the coordinates are zero,
   which can only be found to be some rounding error. */
   check_plane_grid( "tpn chip far from the reference point", AST__TPN,
                     "PV1_0=-0.295878504077707,PV1_1=0.866011183676709,"
                     "PV1_2=2.26750342356808,PV1_4=0.219348000270931,"
                     "PV1_5=0.580325418698329,PV1_6=-6.12064826098557,"
                     "PV1_7=-0.400748913633612,PV1_8=0.199777012808791,"
                     "PV1_9=-0.91899841611033,PV1_10=5.39787916372972,"
                     "PV2_0=0.248275105477227,PV2_1=-0.966265659677964,"
                     "PV2_2=-0.0419135875361023,PV2_4=5.40170768186432,"
                     "PV2_5=-0.00614867079910255,PV2_6=0.161238624870791,"
                     "PV2_7=-4.83609948306927,PV2_8=0.305525497073842,"
                     "PV2_9=-0.458337350267591,PV2_10=0.013775093888852",
                     0.003, 0.489, 0.24, 0.5, 1.0E-9 );
   check_plane_grid( "tpn large cross terms", AST__TPN,
                     "PV1_1=1,PV1_2=3,PV1_10=0.3,PV2_1=1,PV2_2=-3,PV2_10=0.3",
                     -0.5, 0.5, -0.5, 0.5, 1.0E-9 );
   check_plane_grid( "tpn plate scale", AST__TPN,
                     "PV1_0=0.05,PV1_1=0.0187,PV1_2=1E-5,PV1_7=1E-8,"
                     "PV2_0=-0.02,PV2_1=0.0187,PV2_2=-2E-5,PV2_7=1E-8",
                     -170.0, 170.0, -170.0, 170.0, 1.0E-6 );

   if( !failed && astOK ) {
      printf( " All WcsMap tests passed\n" );
      return 0;
   }
   printf( "WcsMap tests failed\n" );
   return 1;
}
