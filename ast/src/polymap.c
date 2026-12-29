/*
*class++
*  Name:
*     PolyMap

*  Purpose:
*     Map coordinates using polynomial functions.

*  Constructor Function:
c     astPolyMap
f     AST_POLYMAP

*  Description:
*     A PolyMap is a form of Mapping which performs a general polynomial
*     transformation.  Each output coordinate is a polynomial function of
*     all the input coordinates. The coefficients are specified separately
*     for each output coordinate. The forward and inverse transformations
*     are defined independantly by separate sets of coefficients. If no
*     inverse transformation is supplied, the default behaviour is to use
*     an iterative method to evaluate the inverse based only on the forward
*     transformation (see attribute IterInverse).

*  Inheritance:
*     The PolyMap class inherits from the Mapping class.

*  Attributes:
*     In addition to those attributes common to all Mappings, every
*     PolyMap also has the following attributes:
*
*     - IterInverse: Provide an iterative inverse transformation?
*     - NiterInverse: Maximum number of iterations for iterative inverse
*     - TolInverse: Target relative error for iterative inverse

*  Functions:
c     In addition to those functions applicable to all Objects, the
c     following functions may also be applied to all Mappings:
f     In addition to those routines applicable to all Objects, the
f     following routines may also be applied to all Mappings:
*
c     - astPolyCoeffs: Retrieve the coefficients of a PolyMap transformation
c     - astPolyTran: Fit a PolyMap inverse or forward transformation
f     - AST_POLYCOEFFS: Retrieve the coefficients of a PolyMap transformation
f     - AST_POLYTRAN: Fit a PolyMap inverse or forward transformation

*  Copyright:
*     Copyright (C) 2017 East Asian Observatory.
*     Copyright (C) 1997-2006 Council for the Central Laboratory of the
*     Research Councils
*     Copyright (C) 2011 Science & Technology Facilities Council.
*     All Rights Reserved.

*  Licence:
*     This program is free software: you can redistribute it and/or
*     modify it under the terms of the GNU Lesser General Public
*     License as published by the Free Software Foundation, either
*     version 3 of the License, or (at your option) any later
*     version.
*
*     This program is distributed in the hope that it will be useful,
*     but WITHOUT ANY WARRANTY; without even the implied warranty of
*     MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
*     GNU Lesser General Public License for more details.
*
*     You should have received a copy of the GNU Lesser General
*     License along with this program.  If not, see
*     <http://www.gnu.org/licenses/>.

*  Authors:
*     DSB: D.S. Berry (Starlink)

*  History:
*     27-SEP-2003 (DSB):
*        Original version.
*     13-APR-2005 (DSB):
*        Changed the keys used by the Dump/astLoadPolyMap functions. They
*        used to exceed 8 characters and consequently caused problems for
*        FitsChans.
*     20-MAY-2005 (DSB):
*        Correct the indexing of keywords produced in the Dump function.
*     20-APR-2006 (DSB):
*        Guard against undefined transformations in Copy.
*     10-MAY-2006 (DSB):
*        Override astEqual.
*     4-JUL-2008 (DSB):
*        Fixed loop indexing problems in Equal function.
*     27-MAY-2011 (DSB):
*        Added public method astPolyTran.
*     18-JUL-2011 (DSB):
*        - Added attributes IterInverse, NiterInverse and TolInverse.
*        - Do not report an error if astPolyTran fails to fit an inverse.
*     15-OCT-2011 (DSB):
*        Improve argument checking and error reporting in PolyTran
*     8-MAY-2014 (DSB):
*        Move to using CMinPack for minimisations.
*     11-NOV-2016 (DSB):
*        - Fix bug in MapMerge that could cause a seg fault. It did not
*        check that the PolyMap had a defined transformation before accessing
*        the transformation's coefficient array.
*        - Fix similar bugs in Equal that could cause seg faults.
*     15-MAR-2017 (DSB):
*        - Change the GetTranForward and GetTranInverse functions so that they
*        take into account the state of the Invert attribute.
*        - Improve docs for the IterInverse attribute to explain that the
*        inverse transformation replaced is always the original inverse
*        transformation, as defined by the arguments supplied to the PolyMap
*        constructor, regardless of the state of the Invert attribute.
*     17-MAR-2017 (DSB):
*        - Add the astPolyCoeffs method.
*     30-MAR-2017 (DSB):
*        Modify the astPolyTran method so that it can be used by the
*        ChebyMap class to determine new transformations implemented as
*        Chebyshev polynomials.
*     27-JUN-2017 (DSB):
*        In SamplePoly1D/2D ensure the final sample on each axis does not
*        go above the supplied upper bound. This can happen due to rounding
*        error. This is important for ChebyMaps since points outside the
*        bounds are set bad when transformed using a ChebyMap, causing NaNs
*        to be generated in lmder1 (cminpack minimisation function).
*     3-JUL-2017 (DSB):
*        Within FitPoly1D and FitPoly2D, use an initial guess that represents
*        a unit mapping between normalised input and output values, rather
*        than unnormalised PolyMap values. This is in case the PolyMap being
*        fitted includes a change of scale (e.g. the PolyMap input is in "mm"
*        but the output is in "rads" and includes some large scaling factor
*        to do the conversion).
*     9-JAN-2018 (DSB):
*        Correct Transform to take account of AST__BAD coeffs correctly.
*        Previously bad coeffs could generate NaN output values.
*     27-APR-2018 (DSB):
*        When calculating the iterative inverse, use an initial guess based
*        on the linear truncation of the PolyMap rather than a UnitMap.
*     3-MAY-2018 (DSB):
*        Clear the IterInverse attribute in the PolyMap returned by
*        astPolyTran (why would you want to use the iterative inverse if
*        you have just created an inverse fit?).
*     4-MAY-2018 (DSB):
*        Fix various places where there was confusion over whether the
*        "forward transformation" refers to the forward transformation
*        of the original uninverted PolyMap, or the current forward
*        transformation of the PolyMap (i.e. taking the "Invert" flag into
*        account).
*     20-JUN-2025 (DSB):
*        Modify MapMerge to 1) check for multiple coefficients that
*        relate to the same set of input powers and combine them, 2)
*        check for PolyMaps that represent a simple linear transformation,
*        optionally with a shift of origin.
*     26-JUL-2025 (DSB):
*        Ignore zero-valued coefficients in the PolyMap constructor. This
*        means they will not be returned by astPolyCoeffs or written out
*        when the PolyMap is dumped.
*     28-JUL-2025 (DSB):
*        - Add protected virtual method astMergeShift.
*        - Add public static method astShowPoly.
*     2-JUN-2026 (EMB):
*        Factor the point loop out of Transform into TransformLoopScalar,
*        and add TransformLoopBlocked, which evaluates the polynomials
*        over blocks of points with the loop over points innermost: it
*        forms each power of each input for the whole block, then adds
*        each term of each output across the block, so that the innermost
*        loops run over independent points that the compiler can vectorise
*        and the block's powers stay in cache. Transform uses it for 16 or
*        more points when the powers are plain powers; a subclass that
*        over-rides astPolyPowers, such as ChebyMap, uses the per-point
*        loop.
*     2-JUL-2026 (TIMJ):
*        The default for IterInverse is now zero if the PolyMap has
*        unequal numbers of inputs and outputs, since an iterative
*        inverse cannot be used in that case.  Previously such a PolyMap
*        reported TranInverse as non-zero by default and then reported an
*        error when the inverse transformation was used.
*     8-AUG-2026 (TIMJ):
*        Use round() rather than (int)(x+0.5) for rounding, so that the
*        library uses a single rounding idiom that is correct for
*        negative values.
*     15-AUG-2026 (TIMJ):
*        Discard the record that the PolyMap has been simplified when
*        IterInverse, NiterInverse or TolInverse is set or cleared, and in
*        the copies made by astPolyTran and astMergeShift, whose
*        transformations are replaced after the copy is taken. The
*        astMergeShift copy is then simplified to amalgamate coefficients
*        referring to the same powers, which the inherited record
*        suppressed.
*     17-AUG-2026 (TIMJ):
*        Report an error if IterInverse, NiterInverse or TolInverse is set or
*        cleared once the PolyMap has been cloned, as SUN/210 says AST does
*        for the attributes of any Mapping. Use the guarded astMAKE_SET1 and
*        astMAKE_CLEAR1 macros.
*     8-SEP-2026 (TIMJ):
*        Equal: compare the inverse transformation's own coefficients and
*        powers, and index every array by the axis count it was allocated
*        with. The inverse block compared the forward arrays a second time,
*        and "mxpow_f" and "ncoeff_i" were indexed to the wrong axis count,
*        which read past the end of both.
*     9-SEP-2026 (TIMJ):
*        MapMerge: fold a ChebyMap's input normalisation into the MatrixMap
*        and ShiftMap that replace a linear polynomial. The coefficients of a
*        ChebyMap apply to the normalised input z = scale*x + offset, so the
*        reduction of 2*T1(z) over [0,10] is 0.4x - 2, not 2x.
*     8-SEP-2026 (TIMJ):
*        Add the protected astGetJacobian, astLinearGuess and
*        astIterInverse virtual methods, so that a subclass can supply
*        its own derivative Mappings, initial guesses and iterative
*        inverse algorithm. The PolyMap implementation of astIterInverse
*        is the unbounded Newton iteration; the ChebyMap class supplies a
*        bounded one.
*     9-SEP-2026 (TIMJ):
*        Cache the Jacobian of the forward transformation and the linear
*        truncation used for initial guesses. The copy constructor copies
*        the linear truncation and leaves the Jacobian to be rebuilt on
*        demand; astManageLock manages the locks of both, and both are
*        discarded when the coefficients are replaced.
*     9-SEP-2026 (TIMJ):
*        Sample the transformation being fitted from an uninitialised copy
*        in ReplaceTransformation, so that the normalisation stored by
*        astFitPoly1DInit and astFitPoly2DInit for one polynomial order
*        cannot change what later orders sample.
*     9-SEP-2026 (TIMJ):
*        Discard a partly built Jacobian if an error occurs while creating
*        it, so that a later call rebuilds it rather than returning an
*        array holding NULL Mapping pointers.
*     10-SEP-2026 (TIMJ):
*        Apply one IterInverse validity rule in the getter, setter and
*        loader: a non-zero value requires forward coefficients and equal
*        numbers of inputs and outputs, whichever subclass is involved.
*        A recorded value that cannot be honoured is loaded as unset
*        rather than rejected. ChebyMap no longer needs its own
*        astGetIterInverse and astSetIterInverse overrides.
*     10-SEP-2026 (TIMJ):
*        Reject a negative NiterInverse and a TolInverse that is not
*        positive and finite, with AST__ATTIN, in the setters.
*     10-SEP-2026 (TIMJ):
*        Sample the caller's original PolyMap directly in
*        ReplaceTransformation, passed in as a new "source" parameter,
*        instead of taking a second copy of the PolyMap being fitted.
*     7-OCT-2026 (TIMJ):
*        PolyCoeffs takes the numbers of polynomials and axes from the
*        uninverted PolyMap, whose coefficients it returns. It took them
*        from the PolyMap as inverted, so for an inverted PolyMap with
*        different numbers of inputs and outputs it read beyond the
*        coefficient arrays.
*     11-NOV-2026 (TIMJ):
*        astLoadPolyMap now checks that the axis powers read from a dump do
*        not exceed the maximum powers that are also read from the dump.
*        Otherwise a corrupt dump could make the transformation index its
*        work array out of bounds. It also rejects a negative coefficient
*        count or maximum power, which were used to size arrays without
*        being checked.
*     11-NOV-2026 (TIMJ):
*        An iterative inverse is no longer offered by default, and cannot
*        be requested, for a PolyMap that has no forward transformation.
*        The iterative inverse evaluates the forward transformation, so
*        using it for such a PolyMap read the missing coefficient arrays.
*     14-NOV-2026 (TIMJ):
*        MapMerge: restore the Invert attribute of a PolyMap that is
*        cancelled against its own inverse. The PolyMap may be in use
*        elsewhere, and was left with the value used in the Mapping list.
*     16-NOV-2026 (TIMJ):
*        MergeShift: get the number of outputs from Nout rather than Nin.
*     27-NOV-2026 (TIMJ):
*        astLoadPolyMap treats a recorded NiterInverse or TolInverse value
*        that the setters now refuse as unset, as it already does for
*        IterInverse, so that dumps written by earlier versions still load.
*     27-NOV-2026 (TIMJ):
*        GetJacobian describes a derivative with no terms by a single zero
*        coefficient. It created a PolyMap with no forward transformation,
*        so the iterative inverse of a PolyMap whose outputs all ignore one
*        input reported an error instead of returning bad positions.
*     2-DEC-2026 (TIMJ):
*        The blocked evaluation is taken from the SIMD-vectorised PolyMap
*        of Starlink/ast pull request 51 with its pragmas, build gate and
*        UseSIMD switch removed, since the loop order alone is faster in
*        the default build. On extraction: a point with a bad input is
*        evaluated again by TransformLoopScalar after its block, so that
*        an output whose terms use no non-zero power of the bad input
*        stays good, as in the per-point loop; a zero coefficient is not
*        skipped, so that a term that overflows gives the same result as
*        the per-point loop; the rows of powers and the term are one
*        allocation; and Transform uses the per-point loop when an output
*        array is also an input array, which the blocked loop cannot
*        handle.
*     9-DEC-2026 (TIMJ):
*        TransformLoopBlocked forms the rows of powers of each block through
*        the new protected virtual method astPolyPowersBlock, which also
*        flags the points to evaluate again one at a time and returns their
*        number, so that the usual block, with none, is not scanned, and a
*        sub-class that over-rides astPolyPowers can use the blocked loop
*        by over-riding astPolyPowersBlock as well.
*     9-DEC-2026 (TIMJ):
*        TransformLoopScalar tests the powers of a point once and, when
*        they are all good, accumulates its terms with no per-input tests,
*        multiplying by the exact 1.0 of a zero power, which leaves the
*        results unchanged bit for bit.
*     22-DEC-2026 (TIMJ):
*        IterInverse: use astMtrSolveVec in place of palDmat, which took the
*        Jacobian matrix to be singular, and so returned bad positions, if
*        its determinant was below 1.0E-20. That depends on the units of the
*        axes. Do not solve for a position that has a bad value.
*     23-DEC-2026 (TIMJ):
*        TransformLoopBlocked takes a bad input value as zero when it forms
*        the powers of a block. It formed the powers of the AST__BAD flag
*        value, which overflow, so a program that traps floating-point
*        exceptions was stopped by a bad input.
*     24-DEC-2026 (TIMJ):
*        TransformLoopBlocked passes a block in which every point is flagged
*        by astPolyPowersBlock to TransformLoopScalar in one call, without
*        adding up its terms first. The sums were not used, so the results
*        are unchanged, and large areas of bad positions take less time.
*     26-DEC-2026 (TIMJ):
*        Do the arithmetic of polynomials in vpoly.c, which adds each term
*        to a block of points in one pass, and rounds every product and sum
*        on every processor.
*        Transform uses blocks for eight or more points, not sixteen.
*     26-DEC-2026 (TIMJ):
*        GetJacobian returns a single PolyMap that gives the outputs of the
*        forward transformation and all their derivatives, and IterInverse
*        uses it to evaluate them together in each iteration. A derivative
*        of a term with a bad coefficient is bad.
*     26-DEC-2026 (TIMJ):
*        IterInverse solves the equations of one or two axes in its own
*        loop, without calling astMtrSolveVec.
*     27-DEC-2026 (TIMJ):
*        TransformLoopBlocked aligns the rows of powers in memory.
*     27-DEC-2026 (TIMJ):
*        Transform evaluates an iterative inverse, of a PolyMap or of a
*        sub-class, in batches of points. The results are unchanged.
*        astIterInverse has a new argument for work space, so that the
*        batches share it.
*     27-DEC-2026 (TIMJ):
*        Copy the supplied positions before an iterative inverse, of a
*        PolyMap or of a sub-class, if the returned positions are to be
*        stored in the same memory. The results were wrong.
*     28-DEC-2026 (TIMJ):
*        Use astSaveParent to save the pointers to inherited methods, so that
*        threads that initialise the class at the same time do not write to
*        the same variables.
*     28-DEC-2026 (TIMJ):
*        In MergeShifts, free the coefficients and powers that are replaced
*        when the shift is applied after the polynomial transformation.
*class--
*/

/* Module Macros. */
/* ============== */
/* Set the name of the class we are implementing. This indicates to
   the header files that define class interfaces that they should make
   "protected" symbols available. */
#define astCLASS PolyMap

/* Include files. */
/* ============== */
/* Interface definitions. */
/* ---------------------- */

#include "globals.h"             /* Thread-safe global data access */
#include "error.h"               /* Error reporting facilities */
#include "memory.h"              /* Memory allocation facilities */
#include "object.h"              /* Base Object class */
#include "pointset.h"            /* Sets of points/coordinates */
#include "matrixmap.h"           /* Matrix multiplication mappings */
#include "shiftmap.h"            /* Shift of origin mappings */
#include "mapping.h"             /* Coordinate mappings (parent class) */
#include "cmpmap.h"              /* Compound mappings */
#include "polymap.h"             /* Interface definition for this class */
#include "chebymap.h"            /* Chebyshev polynomial mappings (subclass) */
#include "unitmap.h"             /* Unit mappings */
#include "shiftmap.h"            /* Shift of origin mappings */
#include "vpoly.h"               /* Arithmetic of polynomials */
#include "cminpack/cminpack.h"   /* Levenberg - Marquardt minimization */

/* Error code definitions. */
/* ----------------------- */
#include "ast_err.h"             /* AST error codes */

/* C header files. */
/* --------------- */
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <float.h>
#include <stdint.h>

/* The blocked transformation (see TransformLoopBlocked) evaluates the
   polynomials over this many points at a time. The rows of powers for a
   block of this size fit in a level-1 cache for the polynomials in common
   use. */
#define POLYMAP_BLOCK_POINTS AST__VPOLY_BLOCK

/* Below this many points the per-point loop is faster than the blocked
   loop, whose buffers cost more to set up than its arithmetic saves. */
#define POLYMAP_BLOCK_MIN 8

/* The rows of powers start at a multiple of this many bytes, which is the
   size of the longest vectors and of a line of the cache of most processors,
   so that no vector of a row is split between two lines. */
#define POLYMAP_ALIGN 64

/* The iterative inverse is evaluated over this many points at a time (see
   InverseBatches), so that the arrays it uses in each iteration stay in
   the last level of cache.
   It is not a power of two, since arrays of such a length can start at
   addresses that compete for the same lines of a cache. */
#define POLYMAP_INVERSE_POINTS 12000

/* Module Variables. */
/* ================= */

/* Address of this static variable is used as a unique identifier for
   member of this class. */
static int class_check;

/* Pointers to parent class methods which are extended by this class. */
static AstPointSet *(* parent_transform)( AstMapping *, AstPointSet *, int, AstPointSet *, int * );
static const char *(* parent_getattrib)( AstObject *, const char *, int * );
static int (* parent_testattrib)( AstObject *, const char *, int * );
static void (* parent_clearattrib)( AstObject *, const char *, int * );
static void (* parent_setattrib)( AstObject *, const char *, int * );
static size_t (* parent_getobjsize)( AstObject *, int * );

#if defined(THREAD_SAFE)
static int (* parent_managelock)( AstObject *, int, int, AstObject **, int * );
#endif


#ifdef THREAD_SAFE
/* Create the function that initialises global data for this module. */
astMAKE_INITGLOBALS(PolyMap) {
   globals->Class_Init = 0;
   globals->GetAttrib_Buff[ 0 ] = 0;
}

/* Define macros for accessing each item of thread specific global data. */
#define class_init astGLOBAL(PolyMap,Class_Init)
#define class_vtab astGLOBAL(PolyMap,Class_Vtab)
#define getattrib_buff astGLOBAL(PolyMap,GetAttrib_Buff)

#include <pthread.h>


#else

static char getattrib_buff[ 101 ];

/* Define the class virtual function table and its initialisation flag
   as static variables. */
static AstPolyMapVtab class_vtab;   /* Virtual function table */
static int class_init = 0;       /* Virtual function table initialised? */

#endif



/* External Interface Function Prototypes. */
/* ======================================= */
/* The following functions have public prototypes only (i.e. no
   protected prototypes), so we must provide local prototypes for use
   within this module. */
AstPolyMap *astPolyMapId_( int, int, int, const double[], int, const double[], const char *, ... );


/* Prototypes for Private Member Functions. */
/* ======================================== */
static AstMapping *LinearGuess( AstPolyMap *, int * );
static AstPointSet *Transform( AstMapping *, AstPointSet *, int, AstPointSet *, int * );
static void TransformLoopBlocked( AstPolyMap *, int, int, int, int, double **, double **, int * );
static void TransformLoopScalar( AstPolyMap *, int, int, int, int, int, double **, double **, double **, int * );
static void InverseBatches( AstPolyMap *, AstPointSet *, AstPointSet *, int * );
static AstPolyMap *GetJacobian( AstPolyMap *, int * );
static AstPolyMap *MergeShift( AstPolyMap *, AstShiftMap *, int, int, int * );
static AstPolyMap *PolyTran( AstPolyMap *, int, double, double, int, const double *, const double *, int * );
static double **SamplePoly1D( AstPolyMap *, int, double **, double, double, int, int *, double[2], int * );
static double **SamplePoly2D( AstPolyMap *, int, double **, const double *, const double *, int, int *, double[4], int * );
static double *FitPoly1D( AstPolyMap *, int, int, double, int, double **, double[2], int *, double *, int * );
static double *FitPoly2D( AstPolyMap *, int, int, double, int, double **, double[4], int *, double *, int * );
static int Equal( AstObject *, AstObject *, int * );
static size_t GetObjSize( AstObject *, int * );
static int GetTranForward( AstMapping *, int * );
static int GetTranInverse( AstMapping *, int * );
static int MPFunc1D( void *, int, int, const double *, double *, double *, int, int );
static int MPFunc2D( void *, int, int, const double *, double *, double *, int, int );
static int MapMerge( AstMapping *, int, int, int *, AstMapping ***, int **, int * );
static int ReplaceTransformation( AstPolyMap *, AstPolyMap *, int, double, double, int, const double *, const double *, int * );
static void AddCoeff( int, int, double, int *, int *, double **, int ***, int *, int * );
static void CheckLoadedCounts( const char *, const char *, int, int, const int *, const int *, int * );
static void CheckLoadedPowers( const char *, int, int, const int *, int ***, const int *, int * );
static void Copy( const AstObject *, AstObject *, int * );
static void CopyArrays( int, int, int *, double **, int ***, int *, int **, double ***, int ****, int **, int * );
static void Delete( AstObject *obj, int * );
static void Dump( AstObject *, AstChannel *, int * );
static void ExpandTerm( int, double, int *, double *, int *, double **, int ***, int * );
static void FitPoly1DInit( AstPolyMap *, int, double **, AstMinPackData *, double *, int *);
static void FitPoly2DInit( AstPolyMap *, int, double **, AstMinPackData *, double *, int *);
static void FreeArrays( AstPolyMap *, int, int * );
static void FreeJacobian( AstPolyMap *, int * );
static void IterInverse( AstPolyMap *, AstPointSet *, AstPointSet *, double **, int * );
static void LMFunc1D(  const double *, double *, int, int, void * );
static void LMFunc2D(  const double *, double *, int, int, void * );
static void LMJacob1D( const double *, double *, int, int, void * );
static void LMJacob2D( const double *, double *, int, int, void * );
static void MergeShifts( int, int, int, int *, double **, int ***, int *, double *, int, int **, double ***, int ****, int **, int * );
static void PolyCoeffs( AstPolyMap *, int, int, double *, int *, int * );
static void PolyPowers( AstPolyMap *, double **, int, const int *, double **, int, int, int * );
static int PolyPowersBlock( AstPolyMap *, double **, int, int, const int *, double **, int, int, int, int *, int * );
static void StoreArrays( AstPolyMap *, int, int, const double *, int * );

#if defined(THREAD_SAFE)
static int ManageLock( AstObject *, int, int, AstObject **, int * );
#endif

static const char *GetAttrib( AstObject *, const char *, int * );
static int TestAttrib( AstObject *, const char *, int * );
static void ClearAttrib( AstObject *, const char *, int * );
static void SetAttrib( AstObject *, const char *, int * );

static int GetIterInverse( AstPolyMap *, int * );
static int TestIterInverse( AstPolyMap *, int * );
static void ClearIterInverse( AstPolyMap *, int * );
static void SetIterInverse( AstPolyMap *, int, int * );

static int GetNiterInverse( AstPolyMap *, int * );
static int TestNiterInverse( AstPolyMap *, int * );
static void ClearNiterInverse( AstPolyMap *, int * );
static void SetNiterInverse( AstPolyMap *, int, int * );

static double GetTolInverse( AstPolyMap *, int * );
static int TestTolInverse( AstPolyMap *, int * );
static void ClearTolInverse( AstPolyMap *, int * );
static void SetTolInverse( AstPolyMap *, double, int * );


/* Member functions. */
/* ================= */

static void AddCoeff( int nin, int iout, double c, int *pows,
                      int *ncoeff, double **coeff, int ***power,
                      int *mxpow, int *status ){
/*
*  Name:
*     AddCoeff

*  Purpose:
*     Append a new coefficient to the supplied arrays defining a
*     polynomial transformation.

*  Type:
*     Private function.

*  Synopsis:
*     void AddCoeff( int nin, int iout, double c, int *pows,
*                    int *ncoeff, double **coeff, int ***power,
*                    int *mxpow, int *status )

*  Description:
*     This function appends a new coefficient to the supplied arrays defining a
*     polynomial transformation.

*  Parameters:
*     nin
*        The number of inputs to the polynomial transformation
*     iout
*        The zero-based index of the transformation output to which the
*        new coefficient refers.
*     c
*        The value of the new coefficient.
*     pows
*        Pointer to an array holding the power of each input used by the
*        new polynomial term. The length of this array should be "nin".
*     ncoeff
*        A pointer to an array holding the number of coefficients defining each
*        output of the transformation.
*     coeff
*        A pointer to an array holding the coefficient values defining
*        each output of the transformation.
*     power
*        A pointer to an array holding the power of each input used by
*        each coefficient of the transformation.
*     mxpow
*        A pointer to an array holding the max power of each i/p axis used by any
*        output of the transformation.
*     status
*        Pointer to inherited status.

*/

/* Local Variables: */
   int nco;
   int iin;

/* Check inherited status */
   if( !astOK ) return;

/* Return without action if the coefficient value is zero. */
   if( c != 0.0 ){

/* Increment the number of coefficients for the specified output. Note
   the new number of coefficients. */
      nco = ++(ncoeff[ iout ]);

/* Increase the length of the coefficient array relating to the required
   output by one and append the new coefficient value. */
      coeff[ iout ] = astRealloc( coeff[ iout ], nco*sizeof(**coeff) );
      if( astOK ) coeff[ iout ][ nco - 1 ] = c;

/* Increase the length of the powers array by one (i.e. one extra set of
   "nin" values), and then copy the supplied set of "nin" powers. */
      power[ iout ] = astRealloc( power[ iout ], nco*sizeof(**power) );
      if( astOK ) power[ iout ][ nco - 1 ] = astStore( NULL, pows,
                                                       nin*sizeof(*pows) );

/* Check if the new powers exceed the currently stored maximum powers for
   each input. If so, update the maximum powers. */
      for( iin = 0; iin < nin; iin++ ){
         if( pows[ iin ] > mxpow[ iin ] ){
            mxpow[ iin ] = pows[ iin ];
         }
      }
   }
}

static void ClearAttrib( AstObject *this_object, const char *attrib, int *status ) {
/*
*  Name:
*     ClearAttrib

*  Purpose:
*     Clear an attribute value for a PolyMap.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     void ClearAttrib( AstObject *this, const char *attrib, int *status )

*  Class Membership:
*     PolyMap member function (over-rides the astClearAttrib protected
*     method inherited from the Mapping class).

*  Description:
*     This function clears the value of a specified attribute for a
*     PolyMap, so that the default value will subsequently be used.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     attrib
*        Pointer to a null-terminated string specifying the attribute
*        name.  This should be in lower case with no surrounding white
*        space.
*     status
*        Pointer to the inherited status variable.
*/

/* Local Variables: */
   AstPolyMap *this;             /* Pointer to the PolyMap structure */

/* Check the global error status. */
   if ( !astOK ) return;

/* Obtain a pointer to the PolyMap structure. */
   this = (AstPolyMap *) this_object;

/* Check the attribute name and clear the appropriate attribute. */

/* IterInverse. */
/* ------------ */
   if ( !strcmp( attrib, "iterinverse" ) ) {
      astClearIterInverse( this );

/* NiterInverse. */
/* ------------- */
   } else if ( !strcmp( attrib, "niterinverse" ) ) {
      astClearNiterInverse( this );

/* TolInverse. */
/* ----------- */
   } else if ( !strcmp( attrib, "tolinverse" ) ) {
      astClearTolInverse( this );

/* If the attribute is still not recognised, pass it on to the parent
   method for further interpretation. */
   } else {
      (*parent_clearattrib)( this_object, attrib, status );
   }
}

static void CopyArrays( int nin, int nout, int *ncoeff, double **coeff,
                        int ***power, int *mxpow, int **ncoeff_new,
                        double ***coeff_new, int ****power_new, int **mxpow_new,
                        int *status ){
/*
*  Name:
*     CopyArrays

*  Purpose:
*     Returns copies of the supplied arrays defining a transformation of
*     a PolyMap.

*  Type:
*     Private function.

*  Synopsis:
*     void CopyArrays( int nin, int nout, int *ncoeff, double **coeff,
*                      int ***power, int *mxpow, int **ncoeff_new,
*                      double ***coeff_new,  int ****power_new, int **mxpow_new,
*                      int *status )

*  Description:
*     This function returns dynamically allocated arrays holding copies
*     of the supplied arrays.

*  Parameters:
*     nin
*        The number of inputs to the polynomial transformation
*     nout
*        The number of outputs from the polynomial transformation
*     ncoeff
*        Pointer to an array holding the number of coefficients defining
*        each transformation output, as stored within a PolyMap (see function
*        StoreArrays).
*     coeff
*        Pointer to an array holding the coefficient values defining each
*        transformation output, as stored within a PolyMap (see function
*        StoreArrays).
*     power
*        Pointer to an array holding the power of each input used by each
*        coefficient of the supplied transformation, as stored within a PolyMap
*        (see function StoreArrays).
*     mxpow
*        Pointer to an array holding the max power of each i/p axis for each
*        transformation output, as stored within a PolyMap (see function
*        StoreArrays).
*     ncoeff_new
*        Address at which to return a pointer to a dynamically allocated array
*        holding the number of coefficients defining each output of the returned
*        transformation.
*     coeff_new
*        Address at which to return a pointer to a dynamically allocated array
*        holding the coefficient values defining each output of the returned
*        transformation.
*     power_new
*        Address at which to return a pointer to a dynamically allocated array
*        holding the power of each input used by each coefficient of the
*        returned transformation.
*     mxpow_new
*        Address at which to return a pointer to a dynamically allocated array
*        holding the max power of each i/p axis for each output of the
*        returned transformation.
*     status
*        Pointer to inherited status.

*/

/* Local Variables: */
   int i;
   int j;

/* Initialise safe returned values */
   if( ncoeff_new ) *ncoeff_new = NULL;
   if( coeff_new ) *coeff_new = NULL;
   if( power_new ) *power_new = NULL;
   if( mxpow_new ) *mxpow_new = NULL;

/* Check inherited status */
   if( !astOK ) return;

/* Copy the number of coefficients associated with each output of the
   transformation. */
   if( ncoeff && ncoeff_new ) {
      *ncoeff_new = (int *) astStore( NULL, (void *) ncoeff,
                                      sizeof( int )*(size_t) nout );
   }

/* Copy the maximum power of each input axis value used by the transformation. */
   if( mxpow && mxpow_new ){
      *mxpow_new = (int *) astStore( NULL, (void *) mxpow,
                                     sizeof( int )*(size_t) nin );
   }

/* Copy the coefficient values used by the transformation. */
   if( coeff && coeff_new ) {
      *coeff_new = astMalloc( sizeof( double * )*(size_t) nout );
      if( astOK ) {
         for( i = 0; i < nout; i++ ) {
            (*coeff_new)[ i ] = (double *) astStore( NULL, (void *) coeff[ i ],
                                                     sizeof( double )*(size_t) ncoeff[ i ] );
         }
      }
   }

/* Copy the input axis powers associated with each coefficient of the transformation. */
   if( power && power_new ) {
      *power_new = astMalloc( sizeof( int ** )*(size_t) nout );
      if( astOK ) {
         for( i = 0; i < nout; i++ ) {
            (*power_new)[ i ] = astMalloc( sizeof( int * )*(size_t) ncoeff[ i ] );
            if( astOK ) {
               for( j = 0; j < ncoeff[ i ]; j++ ) {
                  (*power_new)[ i ][ j ] = (int *) astStore( NULL, (void *) power[ i ][ j ],
                                                             sizeof( int )*(size_t) nin );
               }
            }
         }
      }
   }
}

static int Equal( AstObject *this_object, AstObject *that_object, int *status ) {
/*
*  Name:
*     Equal

*  Purpose:
*     Test if two PolyMaps are equivalent.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     int Equal( AstObject *this, AstObject *that, int *status )

*  Class Membership:
*     PolyMap member function (over-rides the astEqual protected
*     method inherited from the astMapping class).

*  Description:
*     This function returns a boolean result (0 or 1) to indicate whether
*     two PolyMaps are equivalent.

*  Parameters:
*     this
*        Pointer to the first Object (a PolyMap).
*     that
*        Pointer to the second Object.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     One if the PolyMaps are equivalent, zero otherwise.

*  Notes:
*     - A value of zero will be returned if this function is invoked
*     with the global status set, or if it should fail for any reason.
*/

/* Local Variables: */
   AstPolyMap *that;
   AstPolyMap *this;
   int i, j, k;
   int nin;
   int nout;
   int result;
   int tmp;

/* Initialise. */
   result = 0;

/* Check the global error status. */
   if ( !astOK ) return result;

/* Obtain pointers to the two PolyMap structures. */
   this = (AstPolyMap *) this_object;
   that = (AstPolyMap *) that_object;

/* Check the second object is a PolyMap. We know the first is a
   PolyMap since we have arrived at this implementation of the virtual
   function. */
   if( astIsAPolyMap( that ) ) {

/* Get the number of inputs and outputs and check they are the same for both. */
      nin = astGetNin( this );
      nout = astGetNout( this );
      if( astGetNin( that ) == nin && astGetNout( that ) == nout ) {

/* If the Invert flags for the two PolyMaps differ, it may still be possible
   for them to be equivalent. First compare the PolyMaps if their Invert
   flags are the same. In this case all the attributes of the two PolyMaps
   must be identical. */
         if( astGetInvert( this ) == astGetInvert( that ) ) {

/* Assume they are the same until we find a difference. */
            result = 1;

/* The "_f" and "_i" suffixes in the PolyMap structure array names refer
   to the forward and inverse transformations of the original uninverted
   PolyMap. So we need to ensure the "nout" and "nin" values also refer
   to the uninverted values. So if the PolyMaps are inverted, swap nout
   and nin. */
            if(  astGetInvert( this ) ) {
               tmp = nin;
               nin = nout;
               nout = tmp;
            }

/* Check properties of the forward transformation. */
            if( this->ncoeff_f && that->ncoeff_f ) {
               for( i = 0; i < nout && result; i++ ) {
                  if( this->ncoeff_f[ i ] != that->ncoeff_f[ i ] ){
                     result = 0;
                  }
               }
            } else if( this->ncoeff_f || that->ncoeff_f ) {
               result = 0;
            }

/* "mxpow_f" holds the maximum power of each Mapping input, so it has "nin"
   elements, unlike the other three forward arrays which have one element per
   output. */
            if( this->mxpow_f && that->mxpow_f ) {
               for( i = 0; i < nin && result; i++ ) {
                  if( this->mxpow_f[ i ] != that->mxpow_f[ i ] ){
                     result = 0;
                  }
               }
            } else if( this->mxpow_f || that->mxpow_f ) {
               result = 0;
            }

            if( this->coeff_f && that->coeff_f ) {
               for( i = 0; i < nout && result; i++ ) {
                  for( j = 0; j < this->ncoeff_f[ i ] && result; j++ ) {
                     if( !astEQUAL( this->coeff_f[ i ][ j ],
                                    that->coeff_f[ i ][ j ] ) ) {
                        result = 0;
                     }
                  }
               }
            } else if( this->coeff_f || that->coeff_f ) {
               result = 0;
            }

            if( this->power_f && that->power_f ) {
               for( i = 0; i < nout && result; i++ ) {
                  for( j = 0; j < this->ncoeff_f[ i ] && result; j++ ) {
                     for( k = 0; k < nin && result; k++ ) {
                        if( this->power_f[ i ][ j ][ k ] !=
                            that->power_f[ i ][ j ][ k ] ) {
                           result = 0;
                        }
                     }
                  }
               }
            } else if( this->power_f || that->power_f ) {
               result = 0;
            }

/* Check properties of the inverse transformation. The inverse maps "nout"
   values to "nin" values, so "ncoeff_i", "coeff_i" and "power_i" have one
   element per Mapping input while "mxpow_i" - the maximum power of each of the
   inverse transformation's own inputs - has one per Mapping output. */
            if( this->ncoeff_i && that->ncoeff_i ) {
               for( i = 0; i < nin && result; i++ ) {
                  if( this->ncoeff_i[ i ] != that->ncoeff_i[ i ] ){
                     result = 0;
                  }
               }
            } else if( this->ncoeff_i || that->ncoeff_i ) {
               result = 0;
            }

            if( this->mxpow_i && that->mxpow_i ) {
               for( i = 0; i < nout && result; i++ ) {
                  if( this->mxpow_i[ i ] != that->mxpow_i[ i ] ){
                     result = 0;
                  }
               }
            } else if( this->mxpow_i || that->mxpow_i ) {
               result = 0;
            }

            if( this->coeff_i && that->coeff_i ) {
               for( i = 0; i < nin && result; i++ ) {
                  for( j = 0; j < this->ncoeff_i[ i ] && result; j++ ) {
                     if( !astEQUAL( this->coeff_i[ i ][ j ],
                                    that->coeff_i[ i ][ j ] ) ) {
                        result = 0;
                     }
                  }
               }
            } else if( this->coeff_i || that->coeff_i ) {
               result = 0;
            }

            if( this->power_i && that->power_i ) {
               for( i = 0; i < nin && result; i++ ) {
                  for( j = 0; j < this->ncoeff_i[ i ] && result; j++ ) {
                     for( k = 0; k < nout && result; k++ ) {
                        if( this->power_i[ i ][ j ][ k ] !=
                            that->power_i[ i ][ j ][ k ] ) {
                           result = 0;
                        }
                     }
                  }
               }
            } else if( this->power_i || that->power_i ) {
               result = 0;
            }

/* If the Invert flags for the two PolyMaps differ, the attributes of the two
   PolyMaps must be inversely related to each other. */
         } else {

/* In the specific case of a PolyMap, Invert flags must be equal. */
            result = 0;

         }
      }
   }

/* If an error occurred, clear the result value. */
   if ( !astOK ) result = 0;

/* Return the result, */
   return result;
}

static void ExpandTerm( int nin, double c, int *p, double *s, int *nco,
                        double **ks, int ***qs, int *status ){
/*
*  Name:
*     ExpandTerm

*  Purpose:
*     Expand a single polynomial term representing a product of shifted axis
*     values.

*  Type:
*     Private function.

*  Synopsis:
*     void ExpandTerm( int nin, double c, int *p, double *s, int *nco,
*                      double **ks, int ***qs, int *status )

*  Description:
*     This function expands a single term of a polynomial transformation,
*     of the form "c*(x0-s0)^p0*(x1-s1)^p1*...", where "c" is the
*     supplied coefficient value, "(x0,x1,...)" is a vector of input axis
*     values, "(s0,s1,...)" is a vector of constant shifts and
*     "(p0,p1,...)" is a vector of integer powers. All the vectors have
*     length "nin". The expansion consists of multiple terms of the form
*     "k*x0^q0*x1^q1*..." where "k" is a constant coefficient and
*     "(q0,q1,...)" is a vector of powers.
*
*     In other words, the supplied term uses shifted input axis values
*     but the returned expansion uses unshifted input axis values.

*  Parameters:
*     nin
*        The number of input axes.
*     c
*        The value of the coefficient in the term to be expanded.
*     p
*        Pointer to an array holding the power of each input used by the
*        term to be expanded. The length of this array should be "nin".
*     s
*        Pointer to an array holding the value to be added to each input
*        axis before using it to calculate the value of the term to be
*        expanded. The length of this array should be "nin".
*     nco
*        Address of an int in which to return the number of terms in the
*        expansion.
*     ks
*        Address at which to return a pointer to a dynamically allocated array
*        holding the coefficients of the terms in the expansion. The length of
*        this array will be "*nco".
*     qs
*        Address at which to return a pointer to a dynamically allocated array
*        holding pointers to set of secondary arrays, one for each term
*        in the expansion. The length of this array will be "*nco". Each
*        secondary array is dynamically allocated and is of length "nin".
*        The "i"th element in each secondary array holds "q_i" - the power of
*        input axis "i" used by the corresponding term in the expansion.
*     status
*        Pointer to inherited status.

*/

/* Local Variables: */
   double *ks1;
   double k;
   int **qs1;
   int *q;
   int i;
   int ico;
   int iin;
   int nco1;

/* Initialise safe returned values. */
   *nco = 0;
   *ks = NULL;
   *qs = NULL;

/* Check inherited status */
   if( !astOK ) return;

/* Find the first input axis for which the power is greater than zero. */
   i = -1;
   for( iin = 0; iin < nin; iin++ ){
      if( p[ iin ] > 0 ) {
         i = iin;
         break;
      }
   }

/* If all the powers are zero, the expansion has just one term, a constant
   equal to the supplied cooeficient. Using astCalloc to allocate the
   returned array of powers causes them to be initialised to zero. */
   if( i == -1 ){
      *nco = 1;
      *ks = astMalloc( sizeof( **ks ) );
      *qs = astMalloc( sizeof( **qs ) );
      if( astOK ) {
         (*ks)[ 0 ] = c;
         (*qs)[ 0 ] = astCalloc( nin, sizeof(***qs) );
      }

/* If a non-zero power was found, we factor out one power on that axis.
   That is, if the first non-zero power is for axis 0, we expand the
   supplied term "c*(x0-s0)^p0*(x1-s1)^p1*..." as

   c*(x0-s0)*(x0-s0)^(p0-1)*(x1-s1)^p1*..."

   which is equal to

   c*x0*(x0-s0)^(p0-1)*(x1-s1)^p1*... - c*s0*(x0-s0)^(p0-1)*(x1-s1)^p1*...

   We then call this function recursively to get an expansion of

   c*(x0-s0)^(p0-1)*(x1-s1)^p1*...

   The first of the two additive expressions above is then obtained by
   increasing the power of x0 by one in all the terms of its expansion.

   The second of the two additive expressions above is obtained by scaling all
   the coefficients in its expansion by "s0".

   All these terms are returned to the caller (terms with equal powers
   will be amalgamated when the PolyMap is simplified). */
   } else {

/* Reduce the power on the axis "i" by one. */
      p[ i ] -= 1;

/* Get the expansion of the modified term */
      ExpandTerm( nin, c, p, s, &nco1, &ks1, &qs1, status );

/* Return the power on the axis "i" to its original value. */
      p[ i ] += 1;

/* Loop round all the terms in the expansion. */
      for( ico = 0; ico < nco1; ico++ ){

/* Get the coefficient value for the current term in the expansion. */
         k = ks1[ ico ];

/* Get a pointer to the secondary array (which holds the power for each
   input) for the current term in the expansion. */
         q = qs1[ ico ];

/* Add a term to the returned full expansion describing the first of the two
   additive expressions in the comment above. We do this by increasing
   the power of axis "i" by one. */
         q[ i ] += 1;

/* Now extend the returned arrays describing the full expansion by one
   element and append the new term. */
         (*nco) += 1;
         *ks = astRealloc( *ks, (*nco)*sizeof(**ks) );
         *qs = astRealloc( *qs, (*nco)*sizeof(**qs) );
         if( astOK ) {
            (*ks)[ (*nco) - 1 ] = k;
            (*qs)[ (*nco) - 1 ] = astStore( NULL, q, nin*sizeof(*q) );
         }

/* Revert the power on axis "i" to its original value. */
         q[ i ] -= 1;

/* Add a term to the returned full expansion describing the second of the two
   additive expressions in the comment above. We do this by multiplying
   the coefficient by the shift on axis "i". Extend the returned arrays
   describing the full expansion by one element and append the new term. */
         (*nco) += 1;
         *ks = astRealloc( *ks, (*nco)*sizeof(**ks) );
         *qs = astRealloc( *qs, (*nco)*sizeof(**qs) );
         if( astOK ) {
            (*ks)[ (*nco) - 1 ] = k*s[ i ];
            (*qs)[ (*nco) - 1 ] = astStore( NULL, q, nin*sizeof(*q) );
         }
      }

/* Free the arrays returned by the recursive call to ExpandTerm. */
      ks1 = astFree( ks1 );
      if( qs1 ){
         for( ico = 0; ico < nco1; ico++ ){
            qs1[ ico ] = astFree( qs1[ ico ] );
         }
      }
      qs1 = astFree( qs1 );
   }
}

static double *FitPoly1D( AstPolyMap *this, int forward, int nsamp, double acc,
                          int order, double **table, double scales[2], int *ncoeff,
                          double *racc, int *status ){
/*
*  Name:
*     FitPoly1D

*  Purpose:
*     Fit a (1-in,1-out) polynomial to a supplied set of data.

*  Type:
*     Private function.

*  Synopsis:
*     double *FitPoly1D( AstPolyMap *this, int forward, int nsamp, double acc,
*                        int order, double **table, double scales[2], int *ncoeff,
*                        double *racc, int *status )

*  Description:
*     This function fits a least squares 1D polynomial curve to the
*     positions in a supplied table, and returns the coefficients of a
*     PolyMap to describe the fit. For the purposes of this function,
*     the input to the fit is refered to as x1 and the output as y1. So
*     the returned coefficients describe a PolyMap with forward
*     transformation:
*
*     y1 = P1( x1 )

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     forward
*        Non-zero if the forward transformation of "this" is being
*        replaced. Zero if the inverse transformation of "this" is being
*        replaced.
*     nsamp
*        The number of (x1,y1) positions in the supplied table.
*     acc
*        The required accuracy, expressed as a geodesic distance within
*        the polynomials output space (not the normalised tabular space).
*     order
*        The maximum power (plus one) of x1 within P1. So for instance, a
*        value of 3 refers to a quadratic polynomial.
*     table
*        Pointer to an array of 2 pointers. Each of these pointers points
*        to an array of "nsamp" doubles, being the normalised and sampled
*        values for x1 and y1 in that order.
*     scales
*        Array holding the scaling factors used to produced the normalised
*        values in the two columns of the table. Multiplying the normalised
*        table values by the scale factor produces input or output axis
*        values for the returned PolyMap
*     ncoeff
*        Pointer to an int in which to return the number of coefficients
*        described by the returned array.
*     racc
*        Pointer to a double in which to return the achieved accuracy
*        (which may be greater than "acc").
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     A pointer to an array of doubles defining the polynomial in the
*     form required by the PolyMap contructor. The number of coefficients
*     is returned via "ncoeff". If the polynomial could not be found,
*     then NULL is returned. The returned pointer should be freed using
*     astFree when no longer needed.

*/

/* Local Variables: */
   AstMinPackData data;
   double *coeffs;
   double *pc;
   double *pr;
   double *pxp1;
   double *result;
   double *work1;
   double *work2;
   double *work4;
   double f1;
   double f2;
   double maxterm;
   double term;
   double tv;
   int *work3;
   int info;
   int k;
   int ncof;
   int w1;

/* Initialise returned value */
   result = NULL;
   *ncoeff = 0;
   *racc = 10*acc;

/* Check inherited status */
   if( !astOK ) return result;

/* Number of coefficients per poly. */
   ncof = order;

/* Initialise the elements of the structure. */
   data.order = order;
   data.nsamp = nsamp;
   data.init_jac = 1;
   data.xp1 = astMalloc( nsamp*order*sizeof( double ) );
   data.xp2 = NULL;
   data.y[ 0 ] = table[ 1 ];
   data.y[ 1 ] = NULL;

/* Work space to hold coefficients. */
   coeffs = astMalloc( ncof*sizeof( double ) );

/* Other work space. */
   work1 = astMalloc( nsamp*sizeof( double ) );
   work2 = astMalloc( ncof*nsamp*sizeof( double ) );
   work3 = astMalloc( ncof*sizeof( int ) );
   work4 = astMalloc( (5*ncof+nsamp)*sizeof( double ) );
   if( astOK ) {

/* Find all the required powers of x1 and store them in the "xp1"
   component of the data structure. The required initialisation is done
   differently for different subclasses of PolyMap, so we need to wrap
   it up in a virtual function. */
      astFitPoly1DInit( this, forward, table, &data, scales );

/* The initial guess at the coefficient values represents a unit
   transformation in (normalised) tabulated (x,y) values. Using normalised
   values means that we are, effectively, including a guess at the linear
   scaling factor between input and output of the PolyMap (e.g. the PolyMap
   may have inputs in mm and outputs in radians). */
      for( k = 0; k < ncof; k++ ) coeffs[ k ] = 0.0;
      coeffs[ 1 ] = 1.0;

/* Find the best coefficients */
      info = lmder1( MPFunc1D, &data, nsamp, ncof, coeffs, work1, work2, nsamp,
                     sqrt(DBL_EPSILON), work3, work4, (5*ncof+nsamp) );
      if( info == 0 ) astError( AST__MNPCK, "astPolyMap(PolyTran): Minpack error "
                                "detected (possible programming error).", status );

/* Return the achieved accuracy. The "work1" array holds the normalised Y
   residuals at each tabulated point. */
      pr = work1;
      tv = 0.0;
      for( k = 0; k < nsamp; k++,pr++ ) tv += (*pr)*(*pr);
      *racc = scales[ 1 ]*sqrt( tv/nsamp );

/* The best fitting polynomial coefficient found above relate to the
   polynomial between the scaled positions stored in "table". These
   scaled positions are related to PolyMap input/output axis values via
   the scale factors supplied in "scales". Find the initial factor for the
   current output. */
      f1 = scales[ 1 ];
      f2 = 1.0;

/* Look at each coefficient. */
      pc = coeffs;
      for( w1 = 0; w1 < order; w1++,pc++ ) {

/* Get a pointer to the powers of X1 appropriate for the current coefficient,
    at the first sample. */
         pxp1 = data.xp1 + w1;

/* We find the contribution which this coefficient makes to the total
   polynomial value. Find the maximum contribution made at any sample
   points. */
         maxterm = 0.0;
         for( k = 0; k < nsamp; k++ ) {

/* Get the absolute value of the polynomial term that uses the current
   coefficient. */
            term = fabs( ( *pc )*( *pxp1 ) );

/* Update the maximum term found at any sample. */
            if( term > maxterm ) maxterm = term;

/* Increment the pointers to refer to the next sample. */
            pxp1 += order;
         }

/* If the maximum contribution made by this term is less than the
   required accuracy, set the coefficient value to zero. */
         if( maxterm*f1 < acc ) {
            *pc = 0.0;

/* Scale the best fitting polynomial coefficient found above to take
   account of the fact that the tabulated input and output positions in
   "table" were are not actual PolyMap input and output axis values, but
   are scaled by the factors stored in "scales". */
         } else {
            *pc *= f1/f2;
         }

         f2 *= scales[ 0 ];
      }

/* Convert the array of coefficients into PolyMap form. */
      result = astMalloc( ncof*3*sizeof( double ) );

      *ncoeff = 0;
      pr = result;
      pc = coeffs;
      for( w1 = 0; w1 < order; w1++,pc++ ) {
         if( *pc != 0.0 ) {
            *(pr++) = *pc;
            *(pr++) = 1;
            *(pr++) = w1;
            (*ncoeff)++;
         }
      }

/* Truncate the returned array. */
      result = astRealloc( result, (*ncoeff)*3*sizeof( double ) );
   }

/* Free resources. */
   coeffs = astFree( coeffs );
   data.xp1 = astFree( data.xp1 );
   work1 = astFree( work1 );
   work2 = astFree( work2 );
   work3 = astFree( work3 );
   work4 = astFree( work4 );

/* Return the coefficient array. */
   return result;

}

static void FitPoly1DInit( AstPolyMap *this, int forward, double **table,
                           AstMinPackData *data, double *scales, int *status ){
/*
*+
*  Name:
*     astFitPoly1DInit

*  Purpose:
*     Perform initialisation needed for FitPoly1D

*  Type:
*     Protected function.

*  Synopsis:
*     #include "polymap.h"
*     void astFitPoly1DInit( AstPolyMap *this, int forward, double **table,
*                            AstMinPackData *data, double *scales,
*                            int *status )

*  Class Membership:
*     PolyMap virtual function.

*  Description:
*     This function performs initialisation needed for FitPoly1D.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     forward
*        Non-zero if the forward transformation of "this" is being
*        replaced. Zero if the inverse transformation of "this" is being
*        replaced.
*     table
*        Pointer to an array of 2 pointers. Each of these pointers points
*        to an array of "nsamp" doubles, being the scaled and sampled values
*        for x1 and y1 in that order.
*     data
*        Pointer to a structure holding information to pass the the
*        service function invoked by the minimisation function.
*     scales
*        Array holding the scaling factors for the two columns of the table.
*        Multiplying the table values by the scale factor produces PolyMap
*        input or output axis values.
*-
*/

/* Local Variables; */
   double *px1;
   double *pxp1;
   double tv;
   double x1;
   int k;
   int w1;

/* Check the local error status. */
   if ( !astOK ) return;

/* Get pointers to the supplied x1 values. */
   px1 = table[ 0 ];

/* Get pointers to the location for the next power of x1. */
   pxp1 = data->xp1;

/* Loop round all samples. */
   for( k = 0; k < data->nsamp; k++ ) {

/* Get the current x1 value. */
      x1 = *(px1++);

/* Find all the required powers of x1 and store them in the "xp1"
   component of the data structure. */
      tv = 1.0;
      for( w1 = 0; w1 < data->order; w1++ ) {
         *(pxp1++) = tv;
         tv *= x1;
      }
   }
}

static double *FitPoly2D( AstPolyMap *this, int forward, int nsamp, double acc,
                          int order, double **table, double scales[4],
                          int *ncoeff, double *racc, int *status ){
/*
*  Name:
*     FitPoly2D

*  Purpose:
*     Fit a (2-in,2-out) polynomial to a supplied set of data.

*  Type:
*     Private function.

*  Synopsis:
*     double *FitPoly2D( AstPolyMap *this, int forward, int nsamp, double acc,
*                        int order, double **table, double scales[4],
*                        int *ncoeff, double *racc, int *status )

*  Description:
*     This function fits a pair of least squares 2D polynomial surfaces
*     to the positions in a supplied table, and returns the coefficients
*     of a PolyMap to describe the fit. For the purposes of this function,
*     the inputs to the fit is refered to as (x1,x2) and the output as
*     (y1,y2). So the returned coefficients describe a PolyMap with forward
*     transformations:
*
*     y1 = P1( x1, x2 )
*     y2 = P2( x1, x2 )
*
*     P1 and P2 have the same maximum power on each input (specified by
*     the "order" parameter).

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     forward
*        Non-zero if the forward transformation of "this" is being
*        replaced. Zero if the inverse transformation of "this" is being
*        replaced.
*     nsamp
*        The number of (x1,x2,y1,y2) positions in the supplied table.
*     acc
*        The required accuracy, expressed as a geodesic distance within
*        the polynomials output space (not the normalised tabular space).
*     order
*        The maximum power (plus one) of x1 or x2 within P1 and P2. So for
*        instance, a value of 3 refers to a quadratic polynomial. Note, cross
*        terms with total powers greater than or equal to "order" are not
*        included in the fit. So the maximum number of terms in the fitted
*        polynomial is order*(order+1)/2.
*     table
*        Pointer to an array of 4 pointers. Each of these pointers points
*        to an array of "nsamp" doubles, being the normalised and sampled
*        values for x1, x2, y1 or y2 in that order.
*     scales
*        Array holding the scaling factors used to produced the normalised
*        values in the four columns of the table. Multiplying the normalised
*        table values by the scale factor produces input or output axis
*        values for the returned PolyMap
*     ncoeff
*        Pointer to an ant in which to return the number of coefficients
*        described by the returned array.
*     racc
*        Pointer to a double in which to return the achieved accuracy
*        (which may be greater than "acc").
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     A pointer to an array of doubles defining the polynomial in the
*     form required by the PolyMap contructor. The number of coefficients
*     is returned via "ncoeff". If the polynomial could not be found with
*     sufficient accuracy , then NULL is returned. The returned pointer
*     should be freed using astFree when no longer needed.

*/

/* Local Variables: */
   AstMinPackData data;
   double *coeffs;
   double *pc;
   double *pr;
   double *pxp1;
   double *pxp2;
   double *result;
   double *work1;
   double *work2;
   double *work4;
   double f1;
   double f20;
   double f2;
   double f3;
   double facc;
   double maxterm;
   double term;
   double tv;
   int *work3;
   int info;
   int iout;
   int k;
   int ncof;
   int w12;
   int w1;
   int w2;

/* Initialise returned value */
   result = NULL;
   *ncoeff = 0;
   *racc = 10*acc;

/* Check inherited status */
   if( !astOK ) return result;

/* Number of coefficients per poly. */
   ncof = order*( order + 1 )/2;

/* Initialise the elements of the structure. */
   data.order = order;
   data.nsamp = nsamp;
   data.init_jac = 1;
   data.xp1 = astMalloc( nsamp*order*sizeof( double ) );
   data.xp2 = astMalloc( nsamp*order*sizeof( double ) );
   data.y[ 0 ] = table[ 2 ];
   data.y[ 1 ] = table[ 3 ];

/* Work space to hold coefficients. */
   coeffs = astMalloc( 2*ncof*sizeof( double ) );

/* Other work space. */
   work1 = astMalloc( 2*nsamp*sizeof( double ) );
   work2 = astMalloc( 4*ncof*nsamp*sizeof( double ) );
   work3 = astMalloc( 2*ncof*sizeof( int ) );
   work4 = astMalloc( 2*(5*ncof+nsamp)*sizeof( double ) );
   if( astOK ) {

/* Find all the required powers of x1 and x2 and store them in the "xp1"
   and "xp2" components of the data structure. The required initialisation
   is done differently for different subclasses of PolyMap, so we need to
   wrap it up in a virtual function. */
      astFitPoly2DInit( this, forward, table, &data, scales );

/* The initial guess at the coefficient values represents a unit
   transformation in (normalised) tabulated (x,y) values. Using normalised
   values means that we are, effectively, including a guess at the linear
   scaling factor between input and output of the PolyMap (e.g. the PolyMap
   may have inputs in mm and outputs in radians). */
      for( k = 0; k < 2*ncof; k++ ) coeffs[ k ] = 0.0;
      coeffs[ 1 ] = 1.0;
      coeffs[ 5 ] = 1.0;

/* Find the best coefficients */
      info = lmder1( MPFunc2D, &data, 2*nsamp, 2*ncof, coeffs, work1, work2,
                     2*nsamp, sqrt(DBL_EPSILON), work3, work4, 2*(5*ncof+nsamp) );
      if( info == 0 ) astError( AST__MNPCK, "astPolyMap(PolyTran): Minpack error "
                                "detected (possible programming error).", status );

/* Return the achieved accuracy. */
      pr = work1;
      tv = 0.0;
      for( k = 0; k < 2*nsamp; k++,pr++ ) tv += (*pr)*(*pr);
      facc = 1.0/(scales[2]*scales[2]) + 1.0/(scales[3]*scales[3]);
      *racc = sqrt( tv/(2*nsamp*facc) );

/* Pointer to the first coefficient. */
      pc = coeffs;

/* Look at coefficients for each output in turn. */
      for( iout = 0; iout < 2 && astOK; iout++ ) {

/* The best fitting polynomial coefficient found above relate to the
   polynomial between the scaled positions stored in "table". These
   scaled positions are related to PolyMap input/output axis values via
   the scale factors supplied in "scales". Find the initial factor for the
   current output. */
         f1 = scales[ 2 + iout ];

/* Look at each coefficient for the current output. */
         f20 = 1.0;
         for( w12 = 0; w12 < order; w12++ ) {
            f3 = 1.0;
            f2 = f20;
            for( w2 = 0; w2 <= w12; w2++,pc++ ) {
               w1 = w12 - w2;

/* Get pointers to the powers of X1 and X2 appropriate for the current
   coefficient, at the first sample. */
               pxp1 = data.xp1 + w1;
               pxp2 = data.xp2 + w2;

/* We find the contribution which this coefficient makes to the total
   polynomial value. Find the maximum contribution made at any sample
   points. */
               maxterm = 0.0;
               for( k = 0; k < nsamp; k++ ) {

/* Get the absolute value of the polynomial term that uses the current
   coefficient. */
                  term = fabs( ( *pc )*( *pxp1 )*( *pxp2 ) );

/* Update the maximum term found at any sample. */
                  if( term > maxterm ) maxterm = term;

/* Increment the pointers to refer to the next sample. */
                  pxp1 += order;
                  pxp2 += order;
               }

/* If the maximum contribution made by this term is less than the
   required accuracy, set the coefficient value to zero. */
               if( maxterm*f1 < acc ) {
                  *pc = 0.0;

/* Scale the best fitting polynomial coefficient found above to take
   account of the fact that the tabulated input and output positions in
   "table" were are not actual PolyMap input and output axis values, but
   are scaled by the factors stored in "scales". */
               } else {
                  *pc *= f1/( f2*f3 );
               }

               f2 /= scales[ 0 ];
               f3 *= scales[ 1 ];
            }

            f20 *= scales[ 0 ];
         }
      }

/* Convert the array of coefficients into PolyMap form. */
      result = astMalloc( 2*ncof*4*sizeof( double ) );

      *ncoeff = 0;
      pr = result;
      pc = coeffs;
      for( iout = 0; iout < 2 && astOK; iout++ ) {
         for( w12 = 0; w12 < order; w12++ ) {
            for( w2 = 0; w2 <= w12; w2++,pc++ ) {
               w1 = w12 - w2;
               if( *pc != 0.0 ) {
                  *(pr++) = *pc;
                  *(pr++) = iout + 1;
                  *(pr++) = w1;
                  *(pr++) = w2;
                  (*ncoeff)++;
               }
            }
         }
      }

/* Truncate the returned array. */
      result = astRealloc( result, (*ncoeff)*4*sizeof( double ) );
   }

/* Free resources. */
   coeffs = astFree( coeffs );
   data.xp1 = astFree( data.xp1 );
   data.xp2 = astFree( data.xp2 );
   work1 = astFree( work1 );
   work2 = astFree( work2 );
   work3 = astFree( work3 );
   work4 = astFree( work4 );

/* Return the coefficient array. */
   return result;

}

static void FitPoly2DInit( AstPolyMap *this, int forward, double **table,
                           AstMinPackData *data, double *scales, int *status ){
/*
*+
*  Name:
*     astFitPoly2DInit

*  Purpose:
*     Perform initialisation needed for FitPoly2D

*  Type:
*     Protected function.

*  Synopsis:
*     #include "polymap.h"
*     void astFitPoly2DInit( AstPolyMap *this, int forward, double **table,
*                            AstMinPackData *data, double *scales,
*                            int *status )

*  Class Membership:
*     PolyMap virtual function.

*  Description:
*     This function performs initialisation needed for FitPoly2D.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     forward
*        Non-zero if the forward transformation of "this" is being
*        replaced. Zero if the inverse transformation of "this" is being
*        replaced.
*     table
*        Pointer to an array of 4 pointers. Each of these pointers points
*        to an array of "nsamp" doubles, being the scaled and sampled values
*        for x1, x2, y1 or y2 in that order.
*     data
*        Pointer to a structure holding information to pass the the
*        service function invoked by the minimisation function.
*     scales
*        Array holding the scaling factors for the four columns of the table.
*        Multiplying the table values by the scale factor produces PolyMap
*        input or output axis values.
*-
*/

/* Local Variables; */
   double *px1;
   double *px2;
   double *pxp1;
   double *pxp2;
   double tv;
   double x1;
   double x2;
   int k;
   int w1;
   int w2;

/* Check the local error status. */
   if ( !astOK ) return;

/* Get pointers to the supplied x1 and x2 values. */
   px1 = table[ 0 ];
   px2 = table[ 1 ];

/* Get pointers to the location for the next power of x1 and x2. */
   pxp1 = data->xp1;
   pxp2 = data->xp2;

/* Loop round all samples. */
   for( k = 0; k < data->nsamp; k++ ) {

/* Get the current x1 and x2 values. */
      x1 = *(px1++);
      x2 = *(px2++);

/* Find all the required powers of x1 and store them in the "xp1"
   component of the data structure. */
      tv = 1.0;
      for( w1 = 0; w1 < data->order; w1++ ) {
         *(pxp1++) = tv;
         tv *= x1;
      }

/* Find all the required powers of x2 and store them in the "xp2"
   comonent of the data structure. */
      tv = 1.0;
      for( w2 = 0; w2 < data->order; w2++ ) {
         *(pxp2++) = tv;
         tv *= x2;
      }
   }
}

static void FreeArrays( AstPolyMap *this, int forward, int *status ) {
/*
*  Name:
*     FreeArrays

*  Purpose:
*     Free the dynamic arrays contained within a PolyMap

*  Type:
*     Private function.

*  Synopsis:
*     void FreeArrays( AstPolyMap *this, int forward, int *status )

*  Description:
*     This function frees all the dynamic arrays allocated as part of a
*     PolyMap.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     forward
*        If non-zero, the arrays for the forward transformation are freed.
*        Otherwise, the arrays for the inverse transformation are freed.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     void

*  Notes:
*     This function attempts to execute even if the global error status is
*     set.
*/

/* Local Variables: */
   int nin;                     /* Number of inputs */
   int nout;                    /* Number of outputs */
   int i;                       /* Loop count */
   int j;                       /* Loop count */

/* Get the number of inputs and outputs of the uninverted Mapping. */
   nin = ( (AstMapping *) this )->nin;
   nout = ( (AstMapping *) this )->nout;

/* Free the dynamic arrays for the forward transformation. */
   if( forward != astGetInvert( this ) ) {

      if( this->coeff_f ) {
         for( i = 0; i < nout; i++ ) {
            this->coeff_f[ i ] = astFree( this->coeff_f[ i ] );
         }
         this->coeff_f = astFree( this->coeff_f );
      }

      if( this->power_f ) {
         for( i = 0; i < nout; i++ ) {
            if( this->ncoeff_f && this->power_f[ i ] ) {
               for( j = 0; j < this->ncoeff_f[ i ]; j++ ) {
                  this->power_f[ i ][ j ] = astFree( this->power_f[ i ][ j ] );
               }
            }
            this->power_f[ i ] = astFree( this->power_f[ i ] );
         }
         this->power_f = astFree( this->power_f );
      }

      this->ncoeff_f = astFree( this->ncoeff_f );
      this->mxpow_f = astFree( this->mxpow_f );

/* Free the dynamic arrays for the inverse transformation. */
   } else {

      if( this->coeff_i ) {
         for( i = 0; i < nin; i++ ) {
            this->coeff_i[ i ] = astFree( this->coeff_i[ i ] );
         }
         this->coeff_i = astFree( this->coeff_i );
      }

      if(this->power_i ) {
         for( i = 0; i < nin; i++ ) {
            if( this->ncoeff_i && this->power_i[ i ] ) {
               for( j = 0; j < this->ncoeff_i[ i ]; j++ ) {
                  this->power_i[ i ][ j ] = astFree( this->power_i[ i ][ j ] );
               }
            }
            this->power_i[ i ] = astFree( this->power_i[ i ] );
         }
         this->power_i = astFree( this->power_i );
      }

      this->ncoeff_i = astFree( this->ncoeff_i );
      this->mxpow_i = astFree( this->mxpow_i );
   }
}

static void FreeJacobian( AstPolyMap *this, int *status ) {
/*
*  Name:
*     FreeJacobian

*  Purpose:
*     Free any memory used by the PolyMap Jacobian.

*  Type:
*     Private function.

*  Synopsis:
*     void FreeJacobian( AstPolyMap *this, int *status )

*  Description:
*     This function frees any memory used by the PolyMap Jacobian.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     void

*  Notes:
*     This function attempts to execute even if the global error status is
*     set.
*/

/* Check supplied pointer */
   if( !this ) return;

/* Free the resources used to store the Jacobian of the forward
   transformation. */
   if( this->jacobian ) this->jacobian = astAnnul( this->jacobian );
}

static const char *GetAttrib( AstObject *this_object, const char *attrib, int *status ) {
/*
*  Name:
*     GetAttrib

*  Purpose:
*     Get the value of a specified attribute for a PolyMap.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     const char *GetAttrib( AstObject *this, const char *attrib, int *status )

*  Class Membership:
*     PolyMap member function (over-rides the protected astGetAttrib
*     method inherited from the Mapping class).

*  Description:
*     This function returns a pointer to the value of a specified
*     attribute for a PolyMap, formatted as a character string.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     attrib
*        Pointer to a null-terminated string containing the name of
*        the attribute whose value is required. This name should be in
*        lower case, with all white space removed.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     - Pointer to a null-terminated string containing the attribute
*     value.

*  Notes:
*     - The returned string pointer may point at memory allocated
*     within the PolyMap, or at static memory. The contents of the
*     string may be over-written or the pointer may become invalid
*     following a further invocation of the same function or any
*     modification of the PolyMap. A copy of the string should
*     therefore be made if necessary.
*     - A NULL pointer will be returned if this function is invoked
*     with the global error status set, or if it should fail for any
*     reason.
*/

/* Local Variables: */
   astDECLARE_GLOBALS           /* Pointer to thread-specific global data */
   AstPolyMap *this;            /* Pointer to the PolyMap structure */
   const char *result;          /* Pointer value to return */
   double dval;                 /* Floating point attribute value */
   int ival;                    /* Integer attribute value */

/* Initialise. */
   result = NULL;

/* Check the global error status. */
   if ( !astOK ) return result;

/* Get a pointer to the thread specific global data structure. */
   astGET_GLOBALS(this_object);

/* Obtain a pointer to the PolyMap structure. */
   this = (AstPolyMap *) this_object;

/* Compare "attrib" with each recognised attribute name in turn,
   obtaining the value of the required attribute. If necessary, write
   the value into "getattrib_buff" as a null-terminated string in an appropriate
   format.  Set "result" to point at the result string. */

/* IterInverse. */
/* ------------ */
   if ( !strcmp( attrib, "iterinverse" ) ) {
      ival = astGetIterInverse( this );
      if ( astOK ) {
         (void) sprintf( getattrib_buff, "%d", ival );
         result = getattrib_buff;
      }

/* NiterInverse. */
/* ------------- */
   } else if ( !strcmp( attrib, "niterinverse" ) ) {
      ival = astGetNiterInverse( this );
      if ( astOK ) {
         (void) sprintf( getattrib_buff, "%d", ival );
         result = getattrib_buff;
      }

/* TolInverse. */
/* ----------- */
   } else if ( !strcmp( attrib, "tolinverse" ) ) {
      dval = astGetTolInverse( this );
      if ( astOK ) {
         (void) sprintf( getattrib_buff, "%.*g", AST__DBL_DIG, dval );
         result = getattrib_buff;
      }

/* If the attribute name was not recognised, pass it on to the parent
   method for further interpretation. */
   } else {
      result = (*parent_getattrib)( this_object, attrib, status );
   }

/* Return the result. */
   return result;

}

static AstPolyMap *GetJacobian( AstPolyMap *this, int *status ){
/*
*  Name:
*     GetJacobian

*  Purpose:
*     Get the original forward transformation of a PolyMap together with
*     its Jacobian.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     AstPolyMap *GetJacobian( AstPolyMap *this, int *status )

*  Class Membership:
*     PolyMap member function (implements the astGetJacobian protected
*     method).

*  Description:
*     This function returns a PolyMap that evaluates the original forward
*     transformation and all its derivatives together, so that the powers
*     of the inputs need be found only once. The Invert attribute is
*     ignored.
*
*     If the original numbers of inputs and outputs are "nin" and "nout",
*     the returned PolyMap has "nin" inputs and "nout*( 1 + nin )" outputs.
*     Counting from zero, output "i" is output "i" of the original forward
*     transformation, and output "nout + i*nin + j" is the rate of change
*     of output "i" with respect to input "j". So the outputs after the
*     first "nout" are the rows of the Jacobian matrix, one after another.
*
*     The returned PolyMap is constructed on the first call and cached in
*     the supplied object for subsequent calls. It has no inverse
*     transformation.

*  Parameters:
*     this
*        Pointer to the PolyMap whose Jacobian is required. Its original
*        forward transformation must be defined.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     Pointer to the PolyMap. It belongs to "this" and must not be modified
*     or annulled by the caller.

*  Notes:
*     - The returned pointer remains valid only while the cached
*     Jacobian is retained by "this". Coefficient replacement can
*     invalidate it.
*     - A NULL pointer is returned if the inherited status is already
*     set, or if an error occurs.
*/

/* Local Variables: */
   double *coeffs;
   double *pc;
   double c;
   int icof;
   int icol;
   int iin;
   int irow;
   int ncof;
   int nin;
   int nout;
   int power;

/* Check inherited status */
   if( !astOK ) return NULL;

/* Ensure there is a Jacobian stored in the PolyMap. */
   if( !this->jacobian ) {

/* Get the number of inputs and outputs of the original forward
   transformation. */
      nin = ( (AstMapping *) this )->nin;
      nout = ( (AstMapping *) this )->nout;

/* Find the total number of coefficients needed: those of the supplied
   PolyMap, and one for each input that each of them uses. */
      ncof = 0;
      for( irow = 0; irow < nout; irow++ ) {
         for( icof = 0; icof < this->ncoeff_f[ irow ]; icof++ ) {
            ncof++;
            for( icol = 0; icol < nin; icol++ ) {
               if( this->power_f[ irow ][ icof ][ icol ] > 0 ) ncof++;
            }
         }
      }
      coeffs = astCalloc( (size_t) astMAX( ncof, 1 )*(size_t) ( 2 + nin ),
                          sizeof( double ) );

/* Check pointers can be used safely. */
      if( astOK ) {

/* Store the terms of the supplied PolyMap, each being the coefficient, the
   one-based index of the output and the power of each input. */
         pc = coeffs;
         for( irow = 0; irow < nout; irow++ ) {
            for( icof = 0; icof < this->ncoeff_f[ irow ]; icof++ ) {
               *(pc++) = this->coeff_f[ irow ][ icof ];
               *(pc++) = irow + 1;
               for( iin = 0; iin < nin; iin++ ) {
                  *(pc++) = this->power_f[ irow ][ icof ][ iin ];
               }
            }
         }

/* Then store those of the derivative of each output with respect to each
   input. A term that does not use the input has none. An output left with
   no terms is zero, which is what its derivative is. */
         for( irow = 0; irow < nout; irow++ ) {
            for( icol = 0; icol < nin; icol++ ) {
               for( icof = 0; icof < this->ncoeff_f[ irow ]; icof++ ) {
                  power = this->power_f[ irow ][ icof ][ icol ];
                  if( power > 0 ) {
                     c = this->coeff_f[ irow ][ icof ];
                     *(pc++) = ( c == AST__BAD ) ? AST__BAD : c*power;
                     *(pc++) = nout + irow*nin + icol + 1;

/* The powers are the original ones, except that the power of the input with
   respect to which the output is differentiated is reduced by one. */
                     for( iin = 0; iin < nin; iin++ ) {
                        *(pc++) = this->power_f[ irow ][ icof ][ iin ] -
                                  ( iin == icol );
                     }
                  }
               }
            }
         }

/* A PolyMap read from a dump may have no terms at all. Its outputs are zero,
   which one zero term describes. */
         if( ncof == 0 ) {
            coeffs[ 1 ] = 1;
            ncof = 1;
         }

/* Create the PolyMap. */
         this->jacobian = astPolyMap( nin, nout*( 1 + nin ), ncof, coeffs, 0,
                                      NULL, "IterInverse=0", status );
      }

/* Free resources */
      coeffs = astFree( coeffs );
      if( !astOK ) FreeJacobian( this, status );
   }

/* Return the Jacobian. */
   return this->jacobian;
}

static size_t GetObjSize( AstObject *this_object, int *status ) {
/*
*  Name:
*     GetObjSize

*  Purpose:
*     Return the in-memory size of an Object.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     size_t GetObjSize( AstObject *this, int *status )

*  Class Membership:
*     PolyMap member function (over-rides the astGetObjSize protected
*     method inherited from the parent class).

*  Description:
*     This function returns the in-memory size of the supplied PolyMap,
*     in bytes.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     The Object size, in bytes.

*  Notes:
*     - A value of zero will be returned if this function is invoked
*     with the global status set, or if it should fail for any reason.
*/

/* Local Variables: */
   AstPolyMap *this;
   size_t result;

/* Initialise. */
   result = 0;

/* Check the global error status. */
   if ( !astOK ) return result;

/* Obtain a pointers to the PolyMap structure. */
   this = (AstPolyMap *) this_object;

/* Invoke the GetObjSize method inherited from the parent class, and then
   add on any components of the class structure defined by this class
   which are stored in dynamically allocated memory. */
   result = (*parent_getobjsize)( this_object, status );

   if( this->jacobian ) result += astGetObjSize( this->jacobian );
   if( this->lintrunc ) result += astGetObjSize( this->lintrunc );

/* If an error occurred, clear the result value. */
   if ( !astOK ) result = 0;

/* Return the result, */
   return result;
}

static int GetTranForward( AstMapping *this, int *status ) {
/*
*
*  Name:
*     GetTranForward

*  Purpose:
*     Determine if a PolyMap defines a forward coordinate transformation.

*  Type:
*     Private function.

*  Synopsis:
*     #include "mapping.h"
*     int GetTranForward( AstMapping *this, int *status )

*  Class Membership:
*     PolyMap member function (over-rides the astGetTranForward method
*     inherited from the Mapping class).

*  Description:
*     This function returns a value indicating if the PolyMap is able
*     to perform a forward coordinate transformation.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     Zero if the forward coordinate transformation is not defined, or 1 if it
*     is.

*  Notes:
*     -  A value of zero will be returned if this function is invoked with the
*     global error status set, or if it should fail for any reason.
*/

/* Local Variables: */
   AstPolyMap *map;            /* Pointer to PolyMap to be queried */
   int result;                 /* The returned value */

/* Check the global error status. */
   if ( !astOK ) return 0;

/* Obtain a pointer to the PolyMap. */
   map = (AstPolyMap *) this;

/* First deal with cases where the PolyMap has not been inverted. */
   if( !astGetInvert( this ) ) {

/* The PolyMap has a defined forward transformation if one or more
   coefficients values were supplied for the original forward
   transformation. It is not possible to replace the original forward
   transformation with an iterative algorithm. */
      result = map->ncoeff_f ? 1 : 0;

/* Now deal with cases where the PolyMap has been inverted. */
   } else {

/* The PolyMap has a defined forward transformation if one or more
   coefficients values were supplied for the original inverse
   transformation, or if the original inverse transformation is being
   approximated using an iterative algorithm. */
      result = ( map->ncoeff_i || astGetIterInverse( map ) ) ? 1 : 0;
   }

/* Return the result. */
   return result;
}

static int GetTranInverse( AstMapping *this, int *status ) {
/*
*
*  Name:
*     GetTranInverse

*  Purpose:
*     Determine if a PolyMap defines an inverse coordinate transformation.

*  Type:
*     Private function.

*  Synopsis:
*     #include "matrixmap.h"
*     int GetTranInverse( AstMapping *this, int *status )

*  Class Membership:
*     PolyMap member function (over-rides the astGetTranInverse method
*     inherited from the Mapping class).

*  Description:
*     This function returns a value indicating if the PolyMap is able
*     to perform an inverse coordinate transformation.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     Zero if the inverse coordinate transformation is not defined, or 1 if it
*     is.

*  Notes:
*     -  A value of zero will be returned if this function is invoked with the
*     global error status set, or if it should fail for any reason.
*/

/* Local Variables: */
   AstPolyMap *map;            /* Pointer to PolyMap to be queried */
   int result;                 /* The returned value */

/* Check the global error status. */
   if ( !astOK ) return 0;

/* Obtain a pointer to the PolyMap. */
   map = (AstPolyMap *) this;

/* First deal with cases where the PolyMap has not been inverted. */
   if( !astGetInvert( this ) ) {

/* The PolyMap has a defined inverse transformation if one or more
   coefficients values were supplied for the original inverse
   transformation, or if the original inverse transformation is being
   approximated using an iterative algorithm. */
      result = ( map->ncoeff_i || astGetIterInverse( map ) ) ? 1 : 0;

/* Now deal with cases where the PolyMap has been inverted. */
   } else {

/* The PolyMap has a defined inverse transformation if one or more
   coefficients values were supplied for the original forward
   transformation. It is not possible to replace the original forward
   transformation with an iterative algorithm. */
      result = map->ncoeff_f ? 1 : 0;
   }

/* Return the result. */
   return result;
}

void astInitPolyMapVtab_(  AstPolyMapVtab *vtab, const char *name, int *status ) {
/*
*+
*  Name:
*     astInitPolyMapVtab

*  Purpose:
*     Initialise a virtual function table for a PolyMap.

*  Type:
*     Protected function.

*  Synopsis:
*     #include "polymap.h"
*     void astInitPolyMapVtab( AstPolyMapVtab *vtab, const char *name )

*  Class Membership:
*     PolyMap vtab initialiser.

*  Description:
*     This function initialises the component of a virtual function
*     table which is used by the PolyMap class.

*  Parameters:
*     vtab
*        Pointer to the virtual function table. The components used by
*        all ancestral classes will be initialised if they have not already
*        been initialised.
*     name
*        Pointer to a constant null-terminated character string which contains
*        the name of the class to which the virtual function table belongs (it
*        is this pointer value that will subsequently be returned by the Object
*        astClass function).
*-
*/

/* Local Variables: */
   astDECLARE_GLOBALS            /* Pointer to thread-specific global data */
   AstObjectVtab *object;        /* Pointer to Object component of Vtab */
   AstMappingVtab *mapping;      /* Pointer to Mapping component of Vtab */

/* Check the local error status. */
   if ( !astOK ) return;


/* Get a pointer to the thread specific global data structure. */
   astGET_GLOBALS(NULL);

/* Initialize the component of the virtual function table used by the
   parent class. */
   astInitMappingVtab( (AstMappingVtab *) vtab, name );

/* Store a unique "magic" value in the virtual function table. This
   will be used (by astIsAPolyMap) to determine if an object belongs
   to this class.  We can conveniently use the address of the (static)
   class_check variable to generate this unique value. */
   vtab->id.check = &class_check;
   vtab->id.parent = &(((AstMappingVtab *) vtab)->id);

/* Initialise member function pointers. */
/* ------------------------------------ */
/* Store pointers to the member functions (implemented here) that provide
   virtual methods for this class. */
   vtab->PolyPowers = PolyPowers;
   vtab->PolyPowersBlock = PolyPowersBlock;
   vtab->FitPoly1DInit = FitPoly1DInit;
   vtab->FitPoly2DInit = FitPoly2DInit;
   vtab->PolyTran = PolyTran;
   vtab->PolyCoeffs = PolyCoeffs;
   vtab->MergeShift = MergeShift;
   vtab->GetJacobian = GetJacobian;
   vtab->LinearGuess = LinearGuess;
   vtab->IterInverse = IterInverse;

   vtab->ClearIterInverse = ClearIterInverse;
   vtab->GetIterInverse = GetIterInverse;
   vtab->SetIterInverse = SetIterInverse;
   vtab->TestIterInverse = TestIterInverse;

   vtab->ClearNiterInverse = ClearNiterInverse;
   vtab->GetNiterInverse = GetNiterInverse;
   vtab->SetNiterInverse = SetNiterInverse;
   vtab->TestNiterInverse = TestNiterInverse;

   vtab->ClearTolInverse = ClearTolInverse;
   vtab->GetTolInverse = GetTolInverse;
   vtab->SetTolInverse = SetTolInverse;
   vtab->TestTolInverse = TestTolInverse;

/* Save the inherited pointers to methods that will be extended, and
   replace them with pointers to the new member functions. */
   object = (AstObjectVtab *) vtab;
   mapping = (AstMappingVtab *) vtab;

   astSaveParent( parent_getobjsize, object->GetObjSize );
   object->GetObjSize = GetObjSize;

#if defined(THREAD_SAFE)
   astSaveParent( parent_managelock, object->ManageLock );
   object->ManageLock = ManageLock;
#endif

   astSaveParent( parent_clearattrib, object->ClearAttrib );
   object->ClearAttrib = ClearAttrib;
   astSaveParent( parent_getattrib, object->GetAttrib );
   object->GetAttrib = GetAttrib;
   astSaveParent( parent_setattrib, object->SetAttrib );
   object->SetAttrib = SetAttrib;
   astSaveParent( parent_testattrib, object->TestAttrib );
   object->TestAttrib = TestAttrib;

   astSaveParent( parent_transform, mapping->Transform );
   mapping->Transform = Transform;
   mapping->GetTranForward = GetTranForward;
   mapping->GetTranInverse = GetTranInverse;

/* Store replacement pointers for methods which will be over-ridden by
   new member functions implemented here. */
   object->Equal = Equal;
   mapping->MapMerge = MapMerge;

/* Declare the destructor and copy constructor. */
   astSetDelete( (AstObjectVtab *) vtab, Delete );
   astSetCopy( (AstObjectVtab *) vtab, Copy );

/* Declare the class dump function. */
   astSetDump( vtab, Dump, "PolyMap", "Polynomial transformation" );

/* If we have just initialised the vtab for the current class, indicate
   that the vtab is now initialised, and store a pointer to the class
   identifier in the base "object" level of the vtab. */
   if( vtab == &class_vtab ) {
      class_init = 1;
      astSetVtabClassIdentifier( vtab, &(vtab->id) );
   }
}

static void IterInverse( AstPolyMap *this, AstPointSet *out, AstPointSet *result,
                         double **space, int *status ){
/*
*  Name:
*     IterInverse

*  Purpose:
*     Evaluate the original inverse transformation of a PolyMap
*     iteratively.

*  Type:
*     Protected virtual function.

*  Synopsis:
*     #include "polymap.h"
*     void IterInverse( AstPolyMap *this, AstPointSet *out,
*                       AstPointSet *result, double **space, int *status )

*  Class Membership:
*     PolyMap method (implements the astIterInverse protected method).

*  Description:
*     This function transforms a set of original output positions into
*     original input positions using Newton-Raphson iteration. It
*     requires only the original forward transformation and ignores the
*     Invert attribute when choosing the direction to invert.
*
*     The Jacobian and initial-guess Mapping are obtained through the
*     astGetJacobian and astLinearGuess protected virtual methods.
*     NiterInverse limits the number of Newton updates. Convergence is
*     tested on the relative length of each correction, and the last
*     iterate is returned when the iterations are exhausted. A subclass
*     may over-ride this method to supply a different algorithm.

*  Parameters:
*     this
*        Pointer to the PolyMap. Its original forward transformation
*        must be defined and the numbers of inputs and outputs must be
*        equal.
*     out
*        PointSet holding the positions to be transformed. Each position
*        contains one coordinate per original output axis. The supplied
*        positions are not modified.
*     result
*        PointSet in which to store the transformed positions. It must
*        hold the same number of positions as "out", with one coordinate
*        per original input axis.
*     space
*        Address of a pointer to work space, to be passed on to astGrow and
*        used again by the next call. The pointer should be NULL before the
*        first call, and the caller should free it with astFree after the
*        last. The contents mean nothing between calls.
*     status
*        Pointer to the inherited status variable.

*  Notes:
*     - This function returns without action if the inherited status is
*     set.
*/

/* Local Variables: */
   AstMapping *lintrunc;
   AstPointSet *work;
   AstPolyMap *jacob;
   double *vec;
   double *pb;
   double *pw;
   double **ptr_work;
   double *mat;
   double **ptr_out;
   double **ptr_in;
   double *pa;
   double maxerr;
   double vlensq;
   double xlensq;
   double xx;
   int *flags;
   int icol;
   int icoord;
   int ipoint;
   int irow;
   int iter;
   int maxiter;
   int nconv;
   int ncoord;
   int npoint;
   int nvalue;
   int ok;

/* Initialise the pointers into the work space. */
   flags = NULL;

/* Check inherited status */
   if( !astOK ) return;

/* Check the PolyMap has equal numbers of inputs and outputs. */
   ncoord = astGetNin( this );
   if( ncoord != astGetNout( this ) ) {
      astError( AST__INTER, "astTransform(%s): Supplied %s has unequal numbers"
                " of inputs and outputs and therefore an iterative inverse "
                "cannot be used (internal AST Programming errpr).", status,
                astGetClass(this), astGetClass(this) );

/* Check it has the forward transformation that is to be inverted. */
   } else if( !this->ncoeff_f ) {
      astError( AST__INTER, "astTransform(%s): Supplied %s has no forward "
                "transformation and therefore an iterative inverse cannot "
                "be used (internal AST Programming error).", status,
                astGetClass(this), astGetClass(this) );
   }

/* Get information about the Jacobian matrix for the forward polynomial
   transformation. This matrix is a ncoord X ncoord matrix, in which
   element (row=I,col=J) is the rate of change of output coord I with
   respect to input coord J, of the supplied PolyMap's forward transformation.
   The numerical values of the matrix vary depending on where it is
   evaluated within the input space of the PolyMap. For this reason, the
   "jacob" variable holds a PolyMap, whose outputs are those of the supplied
   PolyMap's forward transformation and then the rows of the Jacobian
   matrix. */
   jacob = astGetJacobian( this );

/* Get the number of points to be transformed. */
   npoint = astGetNpoint( out );

/* Get work space for the outputs of "jacob", and for a flag for each position
   that says if it has converged. */
   nvalue = ncoord*( 1 + ncoord );
   *space = astGrow( *space, npoint, sizeof( double )*( nvalue + 1 ) );

/* Make a PointSet for the outputs of "jacob" that uses the work space. */
   work = astPointSet( npoint, nvalue, " ", status );
   ptr_work = astMalloc( sizeof( *ptr_work )*nvalue );
   if( astOK ) {
      pw = *space;
      for( icoord = 0; icoord < nvalue; icoord++, pw += npoint ) {
         ptr_work[ icoord ] = pw;
      }
      astSetPoints( work, ptr_work );

/* No position has converged yet. */
      flags = (int *) pw;
      memset( flags, 0, sizeof( int )*npoint );
   }

/* Get pointers to the data arrays for all PointSets. Note, here "in" and
   "out" refer to inputs and outputs of the PolyMap (i.e. the forward
   transformation). These are respectively *outputs* and *inputs* of the
   inverse transformation. */
   ptr_in = astGetPoints( result );  /* Returned input positions */
   ptr_out = astGetPoints( out );    /* Supplied output positions */

/* Allocate memory to hold the Jacobian matrix at a single point. */
   mat = astMalloc( sizeof( double )*ncoord*ncoord );

/* Allocate memory to hold the offset vector. */
   vec = astMalloc( sizeof( double )*ncoord );

/* Check pointers can be used safely. */
   if( astOK ) {

/* Store the initial guess at the required input positions. These are
   determined by transforming the supplied output positions using the
   inverse of a linear truncation of the PolyMap's forward
   transformation. */
      lintrunc = astLinearGuess( this );
      (void) astTransform( lintrunc, out, 0, result );
      lintrunc = astAnnul( lintrunc );

/* Get the maximum number of iterations to perform. */
      maxiter = astGetNiterInverse( this );

/* Get the target relative error for the returned input axis values, and
   square it. */
      maxerr = astGetTolInverse( this );
      maxerr *= maxerr;

/* Initialise the number of positions which have reached the required
   accuracy. */
      nconv = 0;

/* Loop round doing iterations of a Newton-Raphson algorithm, until
   all points have achieved the required relative error, or the
   maximum number of iterations have been performed. */
      for( iter = 0; iter < maxiter && nconv < npoint && astOK; iter++ ) {

/* Use the original forward transformation of the supplied PolyMap to
   transform the current guesses at the required input positions into
   the corresponding output positions, and find the elements of the Jacobian
   matrix there. Store the results in the "work" PointSet. */
         (void) astTransform( jacob, result, 1, work );

/* Modify the work PointSet so that it holds the offsets from the output
   positions produced by the current input position guesses, and the
   required output positions. */
         for( icoord = 0; icoord < ncoord; icoord++ ) {
            pa = ptr_out[ icoord ];
            pb = ptr_work[ icoord ];
            for( ipoint = 0; ipoint< npoint; ipoint++,pa++,pb++ ) {
               if( *pa != AST__BAD && *pb != AST__BAD ){
                  *pb = *pa - *pb;
               } else {
                  *pb = AST__BAD;
               }
            }
         }

/* For each position, we now invert the matrix equation

    Dy = Jacobian.Dx

   to find a guess at the vector (dx) holding the offsets from the
   current input positions guesses to their required values. Loop over all
   points. */
         for( ipoint = 0; ipoint < npoint; ipoint++ ) {

/* Do not change positions that have already converged. */
            if( !flags[ ipoint ] ) {

/* Do the usual cases of one and two axes here. This does what the code
   below does, with the formulae and tests of astMtrSolveVec, but without
   calling it or looping over axes. If the equations cannot be solved in
   this way, for any reason, go on to that code. */
               if( ncoord == 2 ) {
                  const double a = ptr_work[ 2 ][ ipoint ];
                  const double b = ptr_work[ 3 ][ ipoint ];
                  const double c = ptr_work[ 4 ][ ipoint ];
                  const double d = ptr_work[ 5 ][ ipoint ];
                  const double v0 = ptr_work[ 0 ][ ipoint ];
                  const double v1 = ptr_work[ 1 ][ ipoint ];
                  if( a != AST__BAD && b != AST__BAD && c != AST__BAD &&
                      d != AST__BAD && v0 != AST__BAD && v1 != AST__BAD ) {
                     const double p0 = a*d;
                     const double p1 = b*c;
                     const double sum = fabs( p0 ) + fabs( p1 );
                     const double det = p0 - p1;
                     if( sum > MTRSOLVE_MINSUM && sum < MTRSOLVE_MAXSUM &&
                         fabs( det ) > MTRSOLVE_DETTOL*sum ) {
                        const double dx0 = ( d*v0 - b*v1 )/det;
                        const double dx1 = ( a*v1 - c*v0 )/det;
                        const double x0 = ptr_in[ 0 ][ ipoint ] + dx0;
                        const double x1 = ptr_in[ 1 ][ ipoint ] + dx1;
                        ptr_in[ 0 ][ ipoint ] = x0;
                        ptr_in[ 1 ][ ipoint ] = x1;
                        if( dx0*dx0 + dx1*dx1 <= maxerr*( x0*x0 + x1*x1 ) ) {
                           flags[ ipoint ] = 1;
                           nconv++;
                        }
                        continue;
                     }
                  }
               } else if( ncoord == 1 ) {
                  const double a = ptr_work[ 1 ][ ipoint ];
                  const double v = ptr_work[ 0 ][ ipoint ];
                  if( a != AST__BAD && v != AST__BAD &&
                      fabs( a ) > MTRSOLVE_MINSUM &&
                      fabs( a ) < MTRSOLVE_MAXSUM ) {
                     const double dx = v/a;
                     const double x = ptr_in[ 0 ][ ipoint ] + dx;
                     ptr_in[ 0 ][ ipoint ] = x;
                     if( dx*dx <= maxerr*( x*x ) ) {
                        flags[ ipoint ] = 1;
                        nconv++;
                     }
                     continue;
                  }
               }

/* Get the numerical values for the elements of the Jacobian matrix at
   the current point. Note if any are bad. */
               ok = 1;
               pa = mat;
               for( irow = 0; irow < ncoord; irow++ ) {
                  for( icol = 0; icol < ncoord; icol++ ) {
                     *pa = ptr_work[ ncoord + irow*ncoord + icol ][ ipoint ];
                     if( *(pa++) == AST__BAD ) ok = 0;
                  }

/* Store the offset from the current output position to the required
   output position. */
                  vec[ irow ] = ptr_work[ irow ][ ipoint ];
                  if( vec[ irow ] == AST__BAD ) ok = 0;
               }

/* Find the corresponding offset from the current input position to the required
   input position. */
               if( ok ) ok = astMtrSolveVec( ncoord, mat, vec );

/* If the matrix was singular, or any value was bad, the input position
   cannot be evaluated so store a bad value for it and indicate it has
   converged. */
               if( !ok ) {
                  for( icoord = 0; icoord < ncoord; icoord++ ) {
                     ptr_in[ icoord ][ ipoint ] = AST__BAD;
                  }
                  flags[ ipoint ] = 1;
                  nconv++;

/* Otherwise, update the input position guess. */
               } else {
                  vlensq = 0.0;
                  xlensq = 0.0;
                  pa = vec;
                  for( icoord = 0; icoord < ncoord; icoord++,pa++ ) {
                     xx = ptr_in[ icoord ][ ipoint ] + (*pa);
                     ptr_in[ icoord ][ ipoint ] = xx;
                     xlensq += xx*xx;
                     vlensq += (*pa)*(*pa);
                  }

/* Check for convergence. */
                  if( vlensq <= maxerr*xlensq ) {
                     flags[ ipoint ] = 1;
                     nconv++;
                  }
               }
            }
         }
      }
   }

/* Free resources. */
   vec = astFree( vec );
   mat = astFree( mat );
   ptr_work = astFree( ptr_work );
   work = astAnnul( work );
}

static void InverseBatches( AstPolyMap *this, AstPointSet *out,
                            AstPointSet *result, int *status ){
/*
*  Name:
*     InverseBatches

*  Purpose:
*     Evaluate the original inverse transformation of a PolyMap
*     iteratively, for successive batches of points.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     void InverseBatches( AstPolyMap *this, AstPointSet *out,
*                          AstPointSet *result, int *status )

*  Class Membership:
*     PolyMap member function.

*  Description:
*     This function calls astIterInverse for successive batches of
*     POLYMAP_INVERSE_POINTS points, which all use the same work space.
*     Each iteration of a batch then works on arrays that stay in cache,
*     and the iteration of a batch stops when its own points have
*     converged. The position found for a point does not depend on the
*     other points in its batch, so the results are those of a single call.
*
*     astIterInverse stores its estimates in "result" while it still needs
*     the positions in "out". If the two share any memory, the positions
*     are copied first.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     out
*        PointSet holding the positions to be transformed.
*     result
*        PointSet in which to store the transformed positions. Its arrays
*        can be those of "out", or overlap them.
*     status
*        Pointer to the inherited status variable.
*/

/* Local Variables: */
   AstPointSet *batch_out;
   AstPointSet *batch_result;
   AstPointSet *copy;
   double **pout;
   double **presult;
   double **ptr_out;
   double **ptr_result;
   double *space;
   int icoord;
   int jcoord;
   int n;
   int ncoord_out;
   int ncoord_result;
   int npoint;
   int start;
   uintptr_t a;
   uintptr_t b;
   uintptr_t size;

/* Check inherited status */
   if( !astOK ) return;

   space = NULL;
   copy = NULL;
   npoint = astGetNpoint( out );
   ptr_out = astGetPoints( out );
   ptr_result = astGetPoints( result );
   ncoord_out = astGetNcoord( out );
   ncoord_result = astGetNcoord( result );

/* If any array of results overlaps an array of supplied positions, use a
   copy of the supplied positions. */
   if( astOK ) {
      size = (uintptr_t) npoint*sizeof( double );
      for( icoord = 0; icoord < ncoord_out && !copy && astOK; icoord++ ) {
         a = (uintptr_t) ptr_out[ icoord ];
         for( jcoord = 0; jcoord < ncoord_result; jcoord++ ) {
            b = (uintptr_t) ptr_result[ jcoord ];
            if( a < b + size && b < a + size ) {
               copy = astCopy( out );
               out = copy;
               ptr_out = astGetPoints( out );
               break;
            }
         }
      }
   }

/* There is nothing to divide if all the points fit in one batch. */
   if( npoint <= POLYMAP_INVERSE_POINTS ) {
      astIterInverse( this, out, result, &space );
      space = astFree( space );
      if( copy ) copy = astAnnul( copy );
      return;
   }

   pout = astMalloc( sizeof( *pout )*(size_t) ncoord_out );
   presult = astMalloc( sizeof( *presult )*(size_t) ncoord_result );

   for( start = 0; start < npoint && astOK; start += n ) {
      n = astMIN( POLYMAP_INVERSE_POINTS, npoint - start );

/* Make PointSets that share this batch's part of the supplied arrays. */
      for( icoord = 0; icoord < ncoord_out; icoord++ ) {
         pout[ icoord ] = ptr_out[ icoord ] + start;
      }
      for( icoord = 0; icoord < ncoord_result; icoord++ ) {
         presult[ icoord ] = ptr_result[ icoord ] + start;
      }
      batch_out = astPointSet( n, ncoord_out, " ", status );
      batch_result = astPointSet( n, ncoord_result, " ", status );
      astSetPoints( batch_out, pout );
      astSetPoints( batch_result, presult );

      astIterInverse( this, batch_out, batch_result, &space );

      batch_out = astAnnul( batch_out );
      batch_result = astAnnul( batch_result );
   }

   pout = astFree( pout );
   presult = astFree( presult );
   space = astFree( space );
   if( copy ) copy = astAnnul( copy );
}

static AstMapping *LinearGuess( AstPolyMap *this, int *status ){
/*
*  Name:
*     LinearGuess

*  Purpose:
*     Get a Mapping representing a linear approximation of a PolyMap.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     AstMapping *LinearGuess( AstPolyMap *this, int *status )

*  Class Membership:
*     PolyMap member function (implements the astLinearGuess protected
*     method).

*  Description:
*     This function returns a linear Mapping approximating the original
*     forward transformation. Its inverse supplies an initial input
*     position for inverse iteration. The original forward coefficients
*     are used if available; otherwise the original inverse coefficients
*     are used and the resulting approximation is inverted.
*
*     Constant and linear terms determine the affine approximation. An
*     output with no linear terms is given a unit diagonal element. If
*     the resulting matrix cannot be inverted, a UnitMap replaces its
*     linear part. The approximation is cached for subsequent calls.

*  Parameters:
*     this
*        Pointer to the PolyMap. At least one of its original
*        transformations must be defined.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     A new reference to the cached linear Mapping, or NULL if an error
*     occurs. The caller must annul the returned reference when it is no
*     longer required.

*  Notes:
*     - The forward direction of the returned Mapping approximates the
*     original forward direction of "this", irrespective of Invert.
*     - A NULL pointer is returned if the inherited status is set, or if
*     an error occurs.
*/

/* Local Variables: */
   AstMapping *result;           /* Pointer to returned Mapping */
   AstMapping *mm;               /* MatrixMap representing linear terms */
   AstMapping *sm;               /* ShiftMap representing offset terms */
   double **coeff;               /* Pointer to coefficient value arrays */
   double *matrix;               /* Linear scaling matrix */
   double *vector;               /* Offset vector */
   int ***power;                 /* Pointer to coefficient power arrays */
   int *ncoeff;                  /* Pointer to no. of coefficients */
   int flag;                     /* Indicates nature of current coeff */
   int ico;                      /* Coefficient index */
   int iin;                      /* Index of transformation input */
   int inverse;                  /* PolyMap inverse transformation selected? */
   int iout;                     /* Index of transformation output */
   int jin;                      /* Transformation input for current coeff */
   int nin;                      /* No. of i/ps for selected transformation */
   int nout;                     /* No. of o/ps for selected transformation */
   int ok;                       /* Current output is defined? */
   int pow;                      /* Power for current coeff and input */

/* Initialise returned value */
   result = NULL;

/* Check inherited status */
   if( !astOK ) return result;

/* If the required Mapping has already been determined, return a pointer
   to it. */
   if( this->lintrunc ) return astClone( this->lintrunc );

/* Get pointers to the arrays holding the required coefficient
   values and powers. Use the forward transformation of the original
   (uninverted) PolyMap if it is defined and the inverse transformation
   otherwise. */
   if ( this->ncoeff_f ){
      ncoeff = this->ncoeff_f;
      coeff = this->coeff_f;
      power = this->power_f;
      nin = astGetNin( this );
      nout = astGetNout( this );
      inverse = 0;

   } else {
      ncoeff = this->ncoeff_i;
      coeff = this->coeff_i;
      power = this->power_i;
      nout = astGetNin( this );
      nin = astGetNout( this );
      inverse = 1;
   }

/* Allocate memory to hold a matrix holding the linear terms of the
   PolyMap transformation selected above. Initialise it to hold zeros. */
   matrix = astCalloc( nin*nout, sizeof( *matrix ) );

/* Allocate memory to hold a vector holding the offset terms of the
   PolyMap transformation selected above. Initialise it to hold zeros. */
   vector = astCalloc( nout, sizeof( *vector ) );
   if( astOK ){

/* Loop round all the outputs of the transformation selected above. */

      for( iout = 0; iout < nout; iout++ ){

/* Loop round all the coefficients for the current transformation output. */
         for( ico = 0; ico < ncoeff[iout]; ico++ ){

/* Initialise a tristate flag that indicates if the current coefficient is
   constant (0), linear (1) or something else (2). */
            flag = 0;

/* Look for the first input axis for which the current coeff uses a
   non-zero power. If the power is not one, the current coeff is neither
   linear nor constant, and so we can pass on to the next coeff. If any
   subsequent non-zero power is found, the coeff is not linear. */
            jin = 0;
            for( iin = 0; iin < nin; iin++ ){
               pow = power[iout][ico][iin];
               if( pow ) {
                  if( pow != 1 ) {
                     flag = 2;
                     break;
                  } else if( flag == 1 ) {
                     flag = 2;
                     break;
                  } else {
                     flag = 1;
                     jin = iin;
                  }
               }
            }

/* If the coeff is a constant term, insert it into the offset vector. */
            if( flag == 0 ) {
               vector[ iout ] = coeff[ iout ][ ico ];

/* If the coeff is a linear term, insert it into the matrix. */
            } else if( flag == 1 ) {
               matrix[ jin + iout*nin ] = coeff[ iout ][ ico ];
            }
         }
      }

/* If any PolyMap output has no linear terms, the matrix will not be
   invertable. So insert a 1.0 value on the diagonal of such rows. */
      for( iout = 0; iout < nout; iout++ ){
         ok = 0;
         for( iin = 0; iin < nin; iin++ ) {
            if( matrix[ iin + iout*nin ] != 0.0 ) {
               ok = 1;
               break;
            }
         }
         if( ! ok ) matrix[ iout + iout*nin ] = 1.0;
      }

/* Create a MatrixMap to represent the matrix. */
      mm = (AstMapping *) astMatrixMap( nin, nout, 0, matrix, " ", status );

/* If the MatrixMap cannot be inverted, use a unit map instead. */
      if( !astGetTranInverse( mm ) ) {
         mm = astAnnul( mm );
         mm = (AstMapping *) astUnitMap( nin, " ", status );
      }

/* Create a ShiftMap to represent the offset. */
      sm = (AstMapping *) astShiftMap( nout, vector, " ", status );

/* Combine them in series into a single compound Mapping. */
      result = (AstMapping *) astCmpMap( mm, sm, 1, " ", status );

/* If this CmpMap represents the inverse transformation of the original
   (i.e. uninverted) PolyMap, invert it so that it represents the forward
   transformation. */
      if( inverse ) astInvert( result );

/* Free resources */
      mm = astAnnul( mm );
      sm = astAnnul( sm );

/* Store the Mapping in the PolyMap structure so we do not need to
   recalculate it every time it is needed. */
      if( astOK ) this->lintrunc = astClone( result );
   }

/* Free resources */
   matrix = astFree( matrix );
   vector = astFree( vector );

/* Return the required Mapping. */
   return result;

}

static void LMFunc1D( const double *p, double *hx, int m, int n, void *adata ){
/*
*  Name:
*     LMFunc1D

*  Purpose:
*     Evaluate a test 1D polynomal.

*  Type:
*     Private function.

*  Synopsis:
*     void LMFunc1D( const double *p, double *hx, int m, int n, void *adata )

*  Description:
*     This function finds the residuals implied by a supplied set of
*     candidate polynomial coefficients. Each residual is a candidate
*     polynomial evaluated at one of the sample points, minus the
*     supplied target value for the polynomial at that test point.
*
*     The minimisation process minimises the sum of the squared residuals.

*  Parameters:
*     p
*        An array of "m" coefficients for the candidate polynomial. The
*        coefficients are ordered C0, C1, C2, etc.
*     hx
*        An array in which to return the "n" residuals. The residual at
*        sample "k" is returned in element (k).
*     m
*        The length of the "p" array. This should be equal to order.
*     n
*        The length of the "hx" array. This should be equal to nsamp.
*     adata
*        Pointer to a structure holding the sample positions and values,
*        and other information.

*/

/* Local Variables: */
   AstMinPackData *data;
   double *px1;
   double *py;
   const double *vp;
   double *vr;
   double res;
   int k;
   int w1;

/* Get a pointer to the data structure. */
   data = (AstMinPackData *) adata;

/* Initialise a pointer to the current returned residual value. */
   vr = hx;

/* Initialise a pointer to the sampled Y values for the polynomial output. */
   py = data->y[ 0 ];

/* Initialise a pointer to the powers of the input X values at the curent
   (i.e. first) sample. */
   px1 = data->xp1;

/* Loop over the index of the sample to which this residual refers. */
   for( k = 0; k < data->nsamp; k++ ) {

/* Initialise a pointer to the first coefficient (the  constant term) for the
   polynomial output coordinate. */
      vp = p;

/* Initialise this residual to hold the sampled Y value. Increment the
   pointer to the next sampled value for the current polynomial output. */
      res = -( *(py++) );

/* Loop over the coefficients. */
      for( w1 = 0; w1 < data->order; w1++ ) {

/* Increment the residual by the value of the current term Cw1*(x1^w1).
   Increment the pointer to the next coefficient (C). Also increment the
   pointer to the next higher power of X1. */
         res += ( *(vp++) )*( *(px1++) );
      }

/* Store the complete residual in the returned array, and increment the
   pointer to the next residual. */
      *(vr++) = res;
   }
}

static void LMFunc2D( const double *p, double *hx, int m, int n, void *adata ){
/*
*  Name:
*     LMFunc2D

*  Purpose:
*     Evaluate a test 2D polynomal.

*  Type:
*     Private function.

*  Synopsis:
*     void LMFunc2D( const double *p, double *hx, int m, int n, void *adata )

*  Description:
*     This function finds the residuals implied by a supplied set of
*     candidate polynomial coefficients. Each residual is a candidate
*     polynomial (either P1 or P2) evaluated at one of the sample points
*     (x1,x2), minus the supplied target value for the polynomial at that
*     test point.
*
*     The minimisation process minimises the sum of the squared residuals.

*  Parameters:
*     p
*        An array of "m" coefficients for the candidate polynomial. All the
*        coefficients for polynomial P1 come first, followed by those for P2.
*        Within each each polynomial, the coefficients are order C00, C10,
*        C01, C20, C11, C02, C30, C21, C12, C03, etc. So the coefficient
*        of (x1^j*x2^k) (=Cjk) for polynomial Pi is stored in element
*        [k + (j + k)*(j + k + 1)/2 + i*order*(order+1)/2] of the "p" array.
*     hx
*        An array in which to return the "n" residuals. The residual at
*        sample "k" for polynomial "i" is returned in element (k + nsamp*i).
*     m
*        The length of the "p" array. This should be equal to order*(order+1).
*     n
*        The length of the "hx" array. This should be equal to 2*nsamp.
*     adata
*        Pointer to a structure holding the sample positions and values,
*        and other information.

*/

/* Local Variables: */
   AstMinPackData *data;
   const double *vp0;
   const double *vp;
   double *py;
   double *px1;
   double *px10;
   double *px20;
   double *vr;
   double res;
   double *px2;
   int iout;
   int k;
   int w12;
   int w2;

/* Get a pointer to the data structure. */
   data = (AstMinPackData *) adata;

/* Initialise a pointer to the current returned residual value. */
   vr = hx;

/* Initialise a pointer to the first coefficient (the  constant term) for the
   current (i.e. first) polynomial output  coordinate. */
   vp0 = p;

/* Loop over each polynomial output coordinate. */
   for( iout = 0; iout < 2; iout++ ) {

/* Initialise a pointer to the sampled Y values for the first polynomial
   output. */
      py = data->y[ iout ];

/* Initialise pointers to the powers of the input X values at the curent
   (i.e. first) sample. */
      px10 = data->xp1;
      px20 = data->xp2;

/* Loop over the index of the sample to which this residual refers. */
      for( k = 0; k < data->nsamp; k++ ) {

/* Reset the pointer to the first coefficient (the  constant term)
   for the current polynomial output  coordinate. */
         vp = vp0;

/* Initialise this residual to hold the sampled Y value. Increment the
   pointer to the next sampled value for the current polynomial output. */
         res = -( *(py++) );

/* The w12 value is the sum of the powers of X1 and X2. So w12=0
   corresponds to the constant term in the polynomial, and (e.g.) w12=6
   corresponds to all the terms for which the sum of the powerss (w1+w2)
   is 6. Loop over all possible w12 values. */
         for( w12 = 0; w12 < data->order; w12++ ) {

/* The next coeff refers to (x1^w12)*(x2^0). Get pointers to the values
   holding x1^w12 and x2^0. */
            px1 = px10++;
            px2 = px20;

/* Loop over powers of x2. The corresponding power of x1 is "w12-w2", but
   is not explicitly needed here. So x1 moves down from w12 to zero, as
   w2 moves up from zero to w12. */
            for( w2 = 0; w2 <= w12; w2++ ) {

/* Increment the residual by the value of the current term Cw1w2*(x1^w1)*(x2^w2).
   Increment the pointer tio the next coefficient (C). Also decrement the
   pointer to the next lower power of X1, and increment the pointer to the next
   higher power of X2. */
               res += ( *(vp++) )*( *(px1--) )*( *(px2++) );
            }
         }

/* Move on to the x2 powers for the next sample. Don't need to do this
   for x1 since px10 is incremented within the above loop. */
         px20 += data->order;

/* Store the complete residual in the returned array, and increment the
   pointer to the next residual. */
         *(vr++) = res;
      }

/* Get a pointer to the first coefficient (the  constant term) for the
   next polynomial output  coordinate. */
      vp0 += data->order*( 1 + data->order )/2;
   }
}

static void LMJacob1D( const double *p, double *jac, int m, int n, void *adata ){
/*
*  Name:
*     LMJacob1D

*  Purpose:
*     Evaluate the Jacobian matrix of a test 1D polynomal.

*  Type:
*     Private function.

*  Synopsis:
*     void LMJacob1D( const double *p, double *jac, int m, int n, void *adata )

*  Description:
*     This function finds the Jacobian matrix that describes the rate of
*     change of every residual with respect to every polynomial coefficient.
*     Each residual is a candidate polynomial evaluated at one of the sample
*     points minus the supplied target value for the polynomial at that test
*     point.
*
*     For a polynomial the Jacobian matrix is constant (i.e. does not
*     depend on the values of the polynomial coefficients). So we only
*     evaluate it on the first call.

*  Parameters:
*     p
*        An array of "m" coefficients for the candidate polynomial.
*     jac
*        An array in which to return the "m*n" elements of the Jacobian
*        matrix. The rate of change of residual "r" with respect to
*        coefficient "c" is returned in element "r + c*n". The residual
*        at sample "k" of polynomial Pi has an "r" index of (k + nsamp*i).
*        The coefficient of (x1^j) for polynomial Pi has a "c" index
*        of j.
*     m
*        The length of the "p" array. This should be equal to order.
*     n
*        The number of residuals. This should be equal to nsamp.
*     adata
*        Pointer to a structure holding the sample positions and values,
*        and other information.

*/

/* Local Variables: */
   AstMinPackData *data;
   int k;
   int w1;

/* Get a pointer to the data structure. */
   data = (AstMinPackData *) adata;

/* The Jacobian of the residuals with respect to the polynomial
   coefficients is constant (i.e. does not depend on the values of the
   polynomial coefficients). So we only need to calculate it once. If
   this is the first call, calculate the Jacobian and return it in "jac".
   otherwise, just return immediately retaining the supplied "jac" values
   (which will be the values returned by the previous call to this
   function). */
   if( data->init_jac ) {
      data->init_jac = 0;

/* Loop over all residuals. */
      for( k = 0; k < n; k++ ) {

/* Loop over all parameters (i.e. polynomial coefficients). */
         for( w1 = 0; w1 < m; w1++ ) {

/* Store the Jacobian. */
            jac[ k + w1*n ] = (data->xp1)[ w1 + k*data->order ];
         }
      }
   }
}

static void LMJacob2D( const double *p, double *jac, int m, int n, void *adata ){
/*
*  Name:
*     LMJacob2D

*  Purpose:
*     Evaluate the Jacobian matrix of a test 2D polynomal.

*  Type:
*     Private function.

*  Synopsis:
*     void LMJacob2D( const double *p, double *jac, int m, int n, void *adata )

*  Description:
*     This function finds the Jacobian matrix that describes the rate of
*     change of every residual with respect to every polynomial coefficient.
*     Each residual is a candidate polynomial (either P1 or P2) evaluated
*     at one of the sample points (x1,x2), minus the supplied target value
*     for the polynomial at that test point.
*
*     For a polynomial the Jacobian matrix is constant (i.e. does not
*     depend on the values of the polynomial coefficients). So we only
*     evaluate it on the first call.

*  Parameters:
*     p
*        An array of "m" coefficients for the candidate polynomial. All the
*        coefficients for polynomial P1 come first, followed by those for P2.
*        Within each each polynomial, the coefficients are order C00, C10,
*        C01, C20, C11, C02, C30, C21, C12, C03, etc. So the coefficient
*        of (x1^j*x2^k) (=Cjk) for polynomial Pi is stored in element
*        [k + (j + k)*(j + k + 1)/2 + i*order*(order+1)/2] of the "p" array.
*     jac
*        An array in which to return the "m*n" elements of the Jacobian
*        matrix. The rate of change of residual "r" with respect to
*        coefficient "c" is returned in element "r + c*n". The residual
*        at sample "k" of polynomial Pi has an "r" index of (k + nsamp*i).
*        The coefficient of (x1^j*x2^k) for polynomial Pi has a "c" index
*        of [k + (j + k)*(j + k + 1)/2 + i*order*(order+1)/2].
*     m
*        The length of the "p" array. This should be equal to order*(order+1).
*     n
*        The number of residuals. This should be equal to 2*nsamp.
*     adata
*        Pointer to a structure holdin gthe sample positions and values,
*        and other information.

*/

/* Local Variables: */
   AstMinPackData *data;
   int iout;
   int k;
   int ncof;
   int vp;
   int vr;
   int w1;
   int w12;
   int w2;

/* Get a pointer to the data structure. */
   data = (AstMinPackData *) adata;

/* The Jacobian of the residuals with respect to the polynomial
   coefficients is constant (i.e. does not depend on the values of the
   polynomial coefficients). So we only need to calculate it once. If
   this is the first call, calculate the Jacobian and return it in "jac".
   otherwise, just return immediately retaining the supplied "jac" values
   (which will be the values returned by the previous call to this
   function). */
   if( data->init_jac ) {
      data->init_jac = 0;

/* Store the number of coefficients in one polynomial. */
      ncof = data->order*( 1 + data->order )/2;

/* Loop over all residuals. */
      for( vr = 0; vr < n; vr++ ) {

/* Calculate the polynomial output index, and sample index, that creates
   the current residual. */
         iout = vr/data->nsamp;
         k = vr - iout*data->nsamp;

/* Loop over all parameters (i.e. polynomial coefficients). */
         for( vp = 0; vp < m; vp++ ) {

/* If this coefficient is not used in the creation of the current
   polynomial output value, then the Jacobian value is zero. */
            if( vp/ncof != iout ) {
               jac[ vr + vp*n ] = 0.0;

/* Otherwise, get the powers of the two polynomial inputs, to which
   the current coefficient relates. */
            } else {
               w12 = ( -1.0 + sqrt( 1.0 + 8.0*(vp - iout*ncof) ) )/2.0;
               w2 = vp - iout*ncof - w12*( w12 + 1 )/2;
               w1 = w12 - w2;

/* Store the Jacobian. */
               jac[ vr + vp*n ] = (data->xp1)[ w1 + k*data->order ]*
                                  (data->xp2)[ w2 + k*data->order ];
            }
         }
      }
   }
}

#if defined(THREAD_SAFE)
static int ManageLock( AstObject *this_object, int mode, int extra,
                       AstObject **fail, int *status ) {
/*
*  Name:
*     ManageLock

*  Purpose:
*     Manage the thread lock on an Object.

*  Type:
*     Private function.

*  Synopsis:
*     #include "object.h"
*     AstObject *ManageLock( AstObject *this, int mode, int extra,
*                            AstObject **fail, int *status )

*  Class Membership:
*     PolyMap member function (over-rides the astManageLock protected
*     method inherited from the parent class).

*  Description:
*     This function manages the thread lock on the supplied Object. The
*     lock can be locked, unlocked or checked by this function as
*     deteremined by parameter "mode". See astLock for details of the way
*     these locks are used.

*  Parameters:
*     this
*        Pointer to the Object.
*     mode
*        An integer flag indicating what the function should do:
*
*        AST__LOCK: Lock the Object for exclusive use by the calling
*        thread. The "extra" value indicates what should be done if the
*        Object is already locked (wait or report an error - see astLock).
*
*        AST__UNLOCK: Unlock the Object for use by other threads.
*
*        AST__CHECKLOCK: Check that the object is locked for use by the
*        calling thread (report an error if not).
*     extra
*        Extra mode-specific information.
*     fail
*        If a non-zero function value is returned, a pointer to the
*        Object that caused the failure is returned at "*fail". This may
*        be "this" or it may be an Object contained within "this". Note,
*        the Object's reference count is not incremented, and so the
*        returned pointer should not be annulled. A NULL pointer is
*        returned if this function returns a value of zero.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*    A local status value:
*        0 - Success
*        1 - Could not lock or unlock the object because it was already
*            locked by another thread.
*        2 - Failed to lock a POSIX mutex
*        3 - Failed to unlock a POSIX mutex
*        4 - Bad "mode" value supplied.

*  Notes:
*     - This function attempts to execute even if an error has already
*     occurred.
*/

/* Local Variables: */
   AstPolyMap *this;
   int result;

/* Initialise */
   result = 0;

/* Check the supplied pointer is not NULL. */
   if( !this_object ) return result;

/* Obtain a pointer to the PolyMap structure. */
   this = (AstPolyMap *) this_object;

/* Invoke the ManageLock method inherited from the parent class. */
   if( !result ) result = (*parent_managelock)( this_object, mode, extra,
                                                fail, status );

/* Invoke the astManageLock method on any Objects contained within
   the supplied Object. */
   if( this->jacobian && !result ) {
      result = astManageLock( this->jacobian, mode, extra, fail );
   }
   if( this->lintrunc && !result ) {
      result = astManageLock( this->lintrunc, mode, extra, fail );
   }

   return result;

}
#endif

static int MapMerge( AstMapping *this, int where, int series, int *nmap,
                     AstMapping ***map_list, int **invert_list, int *status ) {
/*
*  Name:
*     MapMerge

*  Purpose:
*     Simplify a sequence of Mappings containing a PolyMap.

*  Type:
*     Private function.

*  Synopsis:
*     #include "mapping.h"
*     int MapMerge( AstMapping *this, int where, int series, int *nmap,
*                   AstMapping ***map_list, int **invert_list, int *status )

*  Class Membership:
*     PolyMap method (over-rides the protected astMapMerge method
*     inherited from the Mapping class).

*  Description:
*     This function attempts to simplify a sequence of Mappings by
*     merging a nominated PolyMap in the sequence with its neighbours,
*     so as to shorten the sequence if possible.
*
*     In many cases, simplification will not be possible and the
*     function will return -1 to indicate this, without further
*     action.
*
*     In most cases of interest, however, this function will either
*     attempt to replace the nominated PolyMap with a Mapping which it
*     considers simpler, or to merge it with the Mappings which
*     immediately precede it or follow it in the sequence (both will
*     normally be considered). This is sufficient to ensure the
*     eventual simplification of most Mapping sequences by repeated
*     application of this function.
*
*     In some cases, the function may attempt more elaborate
*     simplification, involving any number of other Mappings in the
*     sequence. It is not restricted in the type or scope of
*     simplification it may perform, but will normally only attempt
*     elaborate simplification in cases where a more straightforward
*     approach is not adequate.

*  Parameters:
*     this
*        Pointer to the nominated PolyMap which is to be merged with
*        its neighbours. This should be a cloned copy of the PolyMap
*        pointer contained in the array element "(*map_list)[where]"
*        (see below). This pointer will not be annulled, and the
*        PolyMap it identifies will not be modified by this function.
*     where
*        Index in the "*map_list" array (below) at which the pointer
*        to the nominated PolyMap resides.
*     series
*        A non-zero value indicates that the sequence of Mappings to
*        be simplified will be applied in series (i.e. one after the
*        other), whereas a zero value indicates that they will be
*        applied in parallel (i.e. on successive sub-sets of the
*        input/output coordinates).
*     nmap
*        Address of an int which counts the number of Mappings in the
*        sequence. On entry this should be set to the initial number
*        of Mappings. On exit it will be updated to record the number
*        of Mappings remaining after simplification.
*     map_list
*        Address of a pointer to a dynamically allocated array of
*        Mapping pointers (produced, for example, by the astMapList
*        method) which identifies the sequence of Mappings. On entry,
*        the initial sequence of Mappings to be simplified should be
*        supplied.
*
*        On exit, the contents of this array will be modified to
*        reflect any simplification carried out. Any form of
*        simplification may be performed. This may involve any of: (a)
*        removing Mappings by annulling any of the pointers supplied,
*        (b) replacing them with pointers to new Mappings, (c)
*        inserting additional Mappings and (d) changing their order.
*
*        The intention is to reduce the number of Mappings in the
*        sequence, if possible, and any reduction will be reflected in
*        the value of "*nmap" returned. However, simplifications which
*        do not reduce the length of the sequence (but improve its
*        execution time, for example) may also be performed, and the
*        sequence might conceivably increase in length (but normally
*        only in order to split up a Mapping into pieces that can be
*        more easily merged with their neighbours on subsequent
*        invocations of this function).
*
*        If Mappings are removed from the sequence, any gaps that
*        remain will be closed up, by moving subsequent Mapping
*        pointers along in the array, so that vacated elements occur
*        at the end. If the sequence increases in length, the array
*        will be extended (and its pointer updated) if necessary to
*        accommodate any new elements.
*
*        Note that any (or all) of the Mapping pointers supplied in
*        this array may be annulled by this function, but the Mappings
*        to which they refer are not modified in any way (although
*        they may, of course, be deleted if the annulled pointer is
*        the final one).
*     invert_list
*        Address of a pointer to a dynamically allocated array which,
*        on entry, should contain values to be assigned to the Invert
*        attributes of the Mappings identified in the "*map_list"
*        array before they are applied (this array might have been
*        produced, for example, by the astMapList method). These
*        values will be used by this function instead of the actual
*        Invert attributes of the Mappings supplied, which are
*        ignored.
*
*        On exit, the contents of this array will be updated to
*        correspond with the possibly modified contents of the
*        "*map_list" array.  If the Mapping sequence increases in
*        length, the "*invert_list" array will be extended (and its
*        pointer updated) if necessary to accommodate any new
*        elements.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     If simplification was possible, the function returns the index
*     in the "map_list" array of the first element which was
*     modified. Otherwise, it returns -1 (and makes no changes to the
*     arrays supplied).

*  Notes:
*     - A value of -1 will be returned if this function is invoked
*     with the global error status set, or if it should fail for any
*     reason.
*/

/* Local Variables: */
   AstCmpMap *cm;        /* CmpMap implementing whole PolyMap */
   AstMapping *new;      /* Simplified Mapping */
   AstMatrixMap *mm;     /* MatrixMap implementing PolyMap linear terms */
   AstPolyMap *pmap0;    /* Nominated PolyMap */
   AstPolyMap *pmap1;    /* Neighbouring PolyMap */
   AstShiftMap *sm;      /* ShiftMap implementing PolyMap offsets */
   double **coeff;       /* Pointer to arrays holding all coeff values */
   double *matrix;       /* Pointer to array of linear terms */
   double *offsets;      /* Pointer to array of offset terms */
   double *norm_offset;  /* ChebyMap input offsets, or NULL */
   double *norm_scale;   /* ChebyMap input scales, or NULL */
   double *outcof;       /* Pointer to array of coeff values for current output */
   int ***power;         /* Pointer to arrays holding all input powers */
   int **outpow;         /* Pointer to array of input powers for current output */
   int *ncoeff;          /* Pointer to array of coefficients counts */
   int *pi;              /* Pointer to array of input powers */
   int *pj;              /* Pointer to array of input powers */
   int check_fwd;        /* Check the forward transformation? */
   int const_term;       /* Is the current term a constant? */
   int i;                /* Index of neighbour */
   int ic;               /* Index of current coefficient */
   int iin;              /* Index of current input */
   int iout;             /* Index of current output */
   int jc;               /* Index of remaining coefficient */
   int jin;              /* Index of remaining input */
   int linear_term;      /* Is the current term a linear term? */
   int mod;              /* Has any transformation been modified? */
   int n_in;             /* Number of input coordinates for current transformation */
   int n_out;            /* Number of output coordinates for current transformation */
   int nc;               /* Number of coefficients for current output */
   int nin;              /* Number of input coordinates for nominated PolyMap */
   int nonlinear;        /* Is the PolyMap non-linear? */
   int nout;             /* Number of output coordinates for nominated PolyMap */
   int ok;               /* Are PolyMaps equivalent? */
   int oldinv0;          /* Original Invert value in pmap0 */
   int oldinv1;          /* Original Invert value in pmap1 */
   int pow;              /* Power of current input in current term */
   int result;           /* Result value to return */
   int same;             /* Do terms use the same set of input powers? */

/* Initialise. */
   result = -1;

/* Check the global error status. */
   if ( !astOK ) return result;

/* Save a pointer to the nominated PolyMap. */
   pmap0 = (AstPolyMap *) ( *map_list )[ where ];

/* First of all, see if the PolyMap can be replaced by a simpler Mapping,
   without reference to the neighbouring Mappings in the list.           */
/* ======================================================================*/

/* Get the number of inputs and outputs of the original PolyMap (i.e. as
   it was constructed, before any change to its Invert attribute). */
   if( !astGetInvert( pmap0 ) ) {
      nin = astGetNin( pmap0 );
      nout = astGetNout( pmap0 );
   } else {
      nout = astGetNin( pmap0 );
      nin = astGetNout( pmap0 );
   }

/* Make a deep copy of the supplied PolyMap. We will modify this copy
   rather than the original. */
   new = astCopy( pmap0 );

/* Combine any coefficients that refer to the same combination of input
   powers. For instance, if the polynomial supplying a particular output
   has two or more constant terms, combine them into a single constant
   term. We check the forward transformation first, then the inverse
   transformation. */
   mod = 0;  /* initialise flag to indicate no transformation has yet been modified */
   for( check_fwd = 0; check_fwd < 2; check_fwd++ ){

/* Get pointers to the necessary data for the forward or inverse
   transformation, as required. Also note the number of inputs and
   outputs for the transformation (note the distinction between a
   uni-directional transformation and a bi-directional Mapping - for
   instance, the inverse transformation of an non-inverted Mapping has
   "nout" inputs and "nin" outputs). */
      if( check_fwd ){
         ncoeff = ((AstPolyMap *) new)->ncoeff_f;
         coeff = ((AstPolyMap *) new)->coeff_f;
         power = ((AstPolyMap *) new)->power_f;
         n_in = nin;
         n_out = nout;
      } else {
         ncoeff = ((AstPolyMap *) new)->ncoeff_i;
         coeff = ((AstPolyMap *) new)->coeff_i;
         power = ((AstPolyMap *) new)->power_i;
         n_in = nout;
         n_out = nin;
      }

/* Check the transformation is defined. */
      if( ncoeff ){

/* Loop round each transformation output. */
         for( iout = 0; iout < n_out; iout++ ) {

/* Get the number of coefficients and pointers to the arrays of coefficient
   values and input powers for this transformation output. */
            nc = ncoeff[ iout ];
            outcof = coeff[ iout ];
            outpow = power[ iout ];

/* Loop round each coefficient used within the polynomial that produces
   the current output (excluding the last one since we will be comparing
   the coefficient with the following coefficient - the last coefficient
   has no following coefficient). Skip zero-valued coefficients. */
            for( ic = 0; ic < nc - 1; ic++ ) {
               if( outcof[ ic ] != 0.0 ) {

/* Compare coefficient "ic" with each remaining coefficient. If they use
   the same input powers we will combine them together. Skip zero-valued
   coefficients. */
                  for( jc = ic + 1; jc < nc; jc++ ) {
                     if( outcof[ jc ] != 0.0 ) {

/* See if coefficients ic and jc use the same set of input powers. */
                        pi = outpow[ ic ];
                        pj = outpow[ jc ];
                        same = 1;
                        for( iin = 0; iin < n_in; iin++,pi++,pj++ ) {
                           if( *pi != *pj ) {
                              same = 0;
                              break;
                           }
                        }

/* If so, increment the value of coefficient ic by the value of
   coefficient jc, and then set the value of coefficient jc to zero to
   indicate that it should no longer be used. */
                        if( same ) {
                           outcof[ ic ] += outcof[ jc ];
                           outcof[ jc ] = 0.0;
                        }
                     }
                  }
               }
            }

/* Shuffle non-zero value coefficients to the starts of the arrays. */
            ic = 0;  /* Index of next coefficient to read */
            jc = 0;  /* Index of next coefficient to write */
            for( ic = 0; ic < nc; ic++ ) {
               if( outcof[ ic ] != 0.0 ){
                  if( ic > jc ) {
                     outcof[ jc ] = outcof[ ic ];
                     outcof[ ic ] = 0.0;
                     (void) astFree( outpow[ jc ] );
                     outpow[ jc ] = outpow[ ic ];
                     outpow[ ic ] = NULL;
                  }
                  jc++;

               } else {
                  outpow[ ic ] = astFree( outpow[ ic ] );
               }
            }

/* If any zero valued coefficients were found, change the number of
   coefficients in the transformation and truncate the arrays to remove the
   trailing zeros. Indicate a transformation has been modified. */
            if( jc < nc ){
               ncoeff[ iout ] = jc;
               coeff[ iout ] = astRealloc( outcof, jc*sizeof(*outcof) );
               power[ iout ] = astRealloc( outpow, jc*sizeof(*outpow) );
               mod = 1;
            }
         }
      }
   }

/* If any transformation was modified, store the new PolyMap in place of
   the original PolyMap. Otherwise annull the new PolyMap. */
   if( mod && astOK ){
      (void) astAnnul( ( *map_list )[ where ] );
      ( *map_list )[ where ] = new;
      result = where;
      pmap0 = (AstPolyMap *) new;
      new = NULL;
   } else {
      new = astAnnul( new );
   }




/* Now see if the nominated PolyMap is linear. If so, it can be
   simplified to a combination of ShiftMap and MatrixMap. We only check
   the original forward transformation since, if the simplificiation is
   possible, the inversde transformation will be defined automatically by
   the simpler Mappings (I suppose this could potentially throw away
   information if the forward and inverse transformations of the PolyMap
   are not a genuine inverse pair, but I can't immediately see why anyone
   would define an inverse transformation that was not a genuine inverse of
   the forward transformation). Also, we require the number of inputs equals
   the number of outputs.

   A ChebyMap stores its coefficients as a Chebyshev series in the normalised
   input z = scale*x + offset, which maps the ChebyMap's bounding box onto
   [-1,1]. The only Chebyshev polynomials of degree one or less are T0(z) = 1
   and T1(z) = z, so a term that passes the linearity test below is linear in
   z, and hence in x, but the scale and offset have to be folded into the
   matrix and offset arrays. For a PolyMap the coefficients apply to x itself
   and the normalisation is the identity. */
   if( pmap0->ncoeff_f && nout == nin ){

/* Get the normalisation applied to each input before the coefficients are
   used. */
      norm_scale = NULL;
      norm_offset = NULL;
      if( astIsAChebyMap( pmap0 ) ) {
         norm_scale = ((AstChebyMap *) pmap0)->scale_f;
         norm_offset = ((AstChebyMap *) pmap0)->offset_f;
      }

/* Allocate an array to store a vector representing the offset terms in
   the PolyMap. Use astCalloc so that the array is initialised to hold
   zeros. */
      offsets = astCalloc( nout, sizeof(*offsets) );

/* Allocate an array to store a matrix representing the coefficients of
   the linear terms in the PolyMap. Use astCalloc so that the array is initialised to hold
   zeros. */
      matrix = astCalloc( nout, nout*sizeof(*matrix) );

/* Initialise a flag indicating that the PolyMap contains no non-linear
   terms (i.e. terms that are a multiple of more than one input or have a
   power greater than one on any input). */
      nonlinear = 0;

/* Loop round each output of the original forward transformation. */
      for( iout = 0; iout < nout && !nonlinear; iout++ ){

/* Get pointers to the arrays of coefficient counts, coefficient values and
   input powers for this output of the original forward transformation. */
         nc = pmap0->ncoeff_f[ iout ];
         outcof = pmap0->coeff_f[ iout ];
         outpow = pmap0->power_f[ iout ];

/* Loop round all non-zero forward polynomial coefficients for the current
   output. */
         for ( ic = 0; ic < nc; ic++, outcof++, outpow++ ) {
            if( *outcof != 0.0 ){

/* Loop round all inputs, looking at the power of each input in the
   output term to which the current coefficient refers. We set flags
   indicating if the current term is a constant or linear term. Also,
   maintain the count of inputs which have a power of one within the
   current term. */
               const_term = 1;
               linear_term = 1;
               jin = -1;
               for( iin = 0; iin < nin; iin++ ){
                  pow = (*outpow)[ iin ];

/* The current coefficient is not assosicated with a constant term if any
   power is greater than zero. */
                  if( pow > 0 ) const_term = 0;

/* If the power of the current input used in the current term is greater
   than one, then the term is not linear. */
                  if( pow > 1 ) {
                     linear_term = 0;

/* Otherwise, if the term is still potentially linear, and if we have not yet
   found an input used in the term, record the current input index. If an
   input with power one has already been found (as indicated by jin not
   being -1), then the current term is not linear. */
                  } else if ( linear_term && pow == 1 ){
                     if( jin == -1 ){
                        jin = iin;
                     } else {
                        linear_term = 0;
                     }
                  }
               }

/* If this is a constant term, add it into the offset array. */
               if( const_term ) {
                  offsets[ iout ] += *outcof;

/* If this is a linear term, add it into the appropriate place in the matrix
   array. A ChebyMap term c*z, with z = scale*x + offset, contributes c*scale
   to the matrix and c*offset to the constant term, so the arrays are
   accumulated rather than assigned: an output can receive a constant
   contribution from every linear term as well as from its own constant
   term. */
               } else if( linear_term ) {
                  if( norm_scale && norm_offset ) {
                     matrix[ jin + iout*nin ] += (*outcof)*norm_scale[ jin ];
                     offsets[ iout ] += (*outcof)*norm_offset[ jin ];
                  } else {
                     matrix[ jin + iout*nin ] += *outcof;
                  }

/* If this term is neither an offset term nor a linear term, the PolyMap
   is non-linear and so we cannot simplify it. */
               } else {
                  nonlinear = 1;
                  break;
               }
            }
         }
      }

/* If the PolyMap is not nonlinear, create the ShiftMap and MatrixMap
   representing the offsets and linear terms in the PolyMap. Combine them
   in series and then simplify the CmpMap to get the simplest Mapping
   equivalent to the PolyMap. */
      if( !nonlinear && astOK ) {
         sm = astShiftMap( nout, offsets, " ", status );
         mm = astMatrixMap( nin, nout, 0, matrix, " ", status );
         cm = astCmpMap( mm, sm, 1, " ", status );
         new = astSimplify( cm );
         cm = astAnnul( cm );
         mm = astAnnul( mm );
         sm = astAnnul( sm );

/* Annul the PolyMap pointer in the supplied Mapping list and replace it
   with the simplified CmpMap pointer. The invert_list value for the new
   Mapping is left unchanged as the new Mapping represents the forward
   transformation of the original (i.e before any inversion) PolyMap. */
         (void) astAnnul( ( *map_list )[ where ] );
         ( *map_list )[ where ] = new;
         pmap0 = (AstPolyMap *) new;

/* Return the index of the first modified element. */
         result = where;
      }

/* Free memory. */
      offsets = astFree( offsets );
      matrix = astFree( matrix );
   }





/* Now see if the PolyMap can be merged with neighbouring Mappings in
   the list.           */
/* ======================================================================*/

/* The only simplification which can currently be performed here is to merge
   a PolyMap with its own inverse. This can only be done in series. Obviously,
   there are potentially other simplications which could be performed, but
   time does not currently allow these to be coded. */
   if( series ) {

/* Temporarily set the Invert flag of the nominated PolyMap to the
   required value, first saving the original value so that it can be
      re-instated later. */
      oldinv0 = astGetInvert( pmap0 );
      astSetInvert( pmap0, ( *invert_list )[ where ] );

/* Get the number of inputs and outputs to the nominated PolyMap. */
      nin = astGetNin( pmap0 );
      nout = astGetNout( pmap0 );

/* Check each neighbour. */
      for( i = where - 1; i <= where + 1; i += 2 ) {

/* Continue with the next pass if the neighbour does not exist. */
         if( i < 0 || i >= *nmap ) continue;

/* Continue with the next pass if this neighbour is not a PolyMap. */
         if( ! astIsAPolyMap( ( *map_list )[ i ] ) ) continue;

/* Get a pointer to it. */
         pmap1 = (AstPolyMap *) ( *map_list )[ i ];

/* Check it is used in the opposite direction to the nominated PolyMap. */
         if( ( *invert_list )[ i ] == ( *invert_list )[ where ] ) continue;

/* We use the astEqual method to check that the two PolyMaps are equal.
   But at the moment they may not be equal because they may have
   different Invert flags. Therefore, temporarily set the invert flag
   of the neighbour so that it is the same as the nominated PolyMap,
   first saving the original value so that it can be re-instated later.
   Note, we have already checked that the two PolyMaps are used in opposite
   directions within the CmpMap. */
         oldinv1 = astGetInvert( pmap1 );
         astSetInvert( pmap1, ( *invert_list )[ where ] );

/* Use astEqual to check that the coefficients etc are equal in the two
   PolyMaps. */
         ok = astEqual( pmap0, pmap1 );

/* Re-instate the original value of the Invert flag in the neighbour. */
         astSetInvert( pmap1, oldinv1 );

/* Pass on to the next neighbour if the current neighbour differs from
   the nominated PolyMap. */
         if( !ok ) continue;

/* If we get this far, then the nominated PolyMap and the current
   neighbour cancel each other out, so replace each by a UnitMap. First
   re-instate the original value of the Invert flag in the nominated
   PolyMap, since other pointers to it may exist. */
         astSetInvert( pmap0, oldinv0 );
         pmap0 = astAnnul( pmap0 );
         pmap1 = astAnnul( pmap1 );
         if( i < where ) {
            ( *map_list )[ where ] = (AstMapping *) astUnitMap( nout, "", status );
            ( *map_list )[ i ] = (AstMapping *) astUnitMap( nout, "", status );
            ( *invert_list )[ where ] = 0;
            ( *invert_list )[ i ] = 0;
            result = i;
         } else {
            ( *map_list )[ where ] = (AstMapping *) astUnitMap( nin, "", status );
            ( *map_list )[ i ] = (AstMapping *) astUnitMap( nin, "", status );
            ( *invert_list )[ where ] = 0;
            ( *invert_list )[ i ] = 0;
            result = where;
         }

/* Leave the loop. */
         break;
      }

/* If the nominated PolyMap was not replaced by a UnitMap, then
   re-instate its original value for the Invert flag. */
      if( pmap0 ) astSetInvert( pmap0, oldinv0 );
   }

/* Return the result. */
   return result;
}

static AstPolyMap *MergeShift( AstPolyMap *this, AstShiftMap *shift,
                               int before, int force, int *status ){
/*
*+
*  Name:
*     astMergeShift

*  Purpose:
*     Merge a ShiftMap into a PolyMap, returning a new PolyMap.

*  Type:
*     Private function.

*  Synopsis:
*     AstPolyMap *astMergeShift( AstPolyMap *this, AstShiftMap *shift,
*                                int before, int force )

*  Description:
*     This function returns a new PolyMap that is equivalent to the
*     supplied PolyMap and ShiftMap applied in series, in the order
*     specified by "before".

*  Parameters:
*     this
*        The PolyMap.
*     shift
*        The ShiftMap.
*     before
*        If non-zero, the ShiftMap is applied first, followed by the
*        PolyMap. If zero, the PolyMap is applied first, followed by the
*        ShiftMap.
*     force
*        If non-zero, any constant terms in the new PolyMap are removed
*        before it is returned.

*  Returned Value:
*     A pointer to the new PolyMap.

*  Notes:
*     - A NULL pointer will be returned if this function is invoked
*     with the global error status set, or if it should fail for any
*     reason.

*-
*/

/* Local Variables: */
   AstPolyMap *result;
   AstMapping *tmap;
   double *shifts;
   int iin;
   int inverted;
   int nin;
   int nout;
   int nshift;

/* Check the global status */
   result = NULL;
   if( !astOK ) return result;

/* Temporarily clear the Invert attribute, if set, in the supplied PolyMap
   so that we know its forward transformation is defined by a set of
   coefficients rather than an iterative solution. We then also need to
   invert the ShiftMap temporarily and toggle the "before" value. */
   if( astGetInvert( this ) ){
      astClearInvert( this );
      astInvert( shift );
      before = ( before == 0 );
      inverted = 1;
   } else {
      inverted = 0;
   }

/* Get the number of inputs and outputs. */
   nin = astGetNin( this );
   nout = astGetNout( this );

/* Check the ShiftMap has the required number of inputs and outputs. */
   nshift =  ( before ? nin : nout );
   if( astGetNin( shift ) != nshift ){
      astError( AST__INTER, "astMergeShift(%s): Supplied ShiftMap has "
                "incorrect number of inputs - %d are required (internal "
                "AST programming error).", status, astGetClass(this),
                nshift );
   }

/* Get the axis shifts implemented by the ShiftMap. */
   shifts = astGetShifts( shift );

/* Get a deep copy of the supplied PolyMap, which will be used as the
   returned PolyMap. Discard any record that the supplied PolyMap has been
   simplified, since the coefficients of the copy are replaced below and
   the copy is then simplified. */
   result = astCopy( this );
   astClearIsSimple( result );

/* Delete the linear truncation in the result because it is no longer reliable. */
   if( result->lintrunc ) result->lintrunc = astAnnul( result->lintrunc );

/* Delete the Jacobian of the forward transformation. */
   FreeJacobian( result, status );

/* First merge the forward transformation. We know this exists because we
   have ensured that the supplied PolyMap is not inverted and so is as it
   was when it was constructed. */
   MergeShifts( nin, nout, force, this->ncoeff_f, this->coeff_f, this->power_f,
                this->mxpow_f, shifts, before, &(result->ncoeff_f),
                &(result->coeff_f), &(result->power_f), &(result->mxpow_f),
                status );

/* If the inverse transformation of the supplied PolyMap is defined by a
   set of coefficients (rather than being an iterative inverse), we need to
   create an equivalent set of coefficients for the returned PolyMap. */
   if( this->ncoeff_i ) {

/* If the ShiftMap is applied before the PolyMap, the inverse transformation
   of the equivalent PolyMap is formed by first applying the inverse
   transformation of the supplied PolyMap followed by the inverse
   transformation of the ShiftMap. If the ShiftMap is applied after the
   PolyMap, the inverse transformation of the equivalent PolyMap is formed by
   first applying the inverse transformation of the ShiftMap followed by the
   inverse transformation of the supplied PolyMapShiftMap. So we need to
   toggle "before" in either case, and use the negated shifts. */
      before = ( before == 0 );
      for( iin = 0; iin < nshift; iin++ ) shifts[ iin ] = -shifts[ iin ];
      MergeShifts( nout, nin, force, this->ncoeff_i, this->coeff_i, this->power_i,
                   this->mxpow_i, shifts, before, &(result->ncoeff_i),
                   &(result->coeff_i), &(result->power_i), &(result->mxpow_i),
                   status );
   }

/* Simplifying the PolyMap will amalogomate any coefficients that refer to
   the same set of powers and remove zero coefficients. */
   tmap = astSimplify( result );
   (void) astAnnul( result );
   if( astIsAPolyMap( tmap ) ){
      result = (AstPolyMap *) tmap;
   } else if( tmap ){
      astError( AST__INTER, "astMergeShift(%s): Result is a %s - expected "
                "a PolyMap  (internal AST programming error).", status,
                astGetClass(this), astGetClass( tmap ) );
   } else if( astOK ){
      astError( AST__INTER, "astMergeShift(%s): Result is NULL (internal "
                "AST programming error).", status, astGetClass(this) );
   }

/* Reinstate the original value of the Invert attribute in the supplied
   PolyMap and ShiftMap. The returned PolyMap also need inverting in this
   case. */
   if( inverted ) {
      astSetInvert( this, 1 );
      astInvert( shift );
      astInvert( result );
   }

/* Free resources. */
   shifts = astFree( shifts );
   if( !astOK && result ) result = astAnnul( result );

/* Return the new PolyMap pointer. */
   return result;
}

static void MergeShifts( int nin, int nout, int force, int *ncoeff, double **coeff,
                         int ***power, int *mxpow, double *shifts, int before,
                         int **ncoeff_new, double ***coeff_new,
                         int ****power_new, int **mxpow_new, int *status ){
/*
*  Name:
*     MergeShifts

*  Purpose:
*     Apply shifts to the inputs of a polynomial transformation.

*  Type:
*     Private function.

*  Synopsis:
*     void MergeShifts( int nin, int nout, int force, int *ncoeff, double **coeff,
*                       int ***power, int *mxpow, double *shifts, int before,
*                       int **ncoeff_new, double ***coeff_new,
*                       int ****power_new, int **mxpow_new, int *status )

*  Description:
*     This function returns arrays that define a polynomial transformation
*     that is equivalent to the supplied polynomial transformation and the
*     supplied axis shifts applied in series, in the order specified by
*     "before".

*  Parameters:
*     nin
*        The number of inputs to the supplied polynomial transformation
*     nout
*        The number of outputs from the supplied polynomial transformation
*     force
*        If non-zero, coefficients for any constant terms in the returned
*        polynomial transformation are set to zero.
*     ncoeff
*        Pointer to an array holding the number of coefficients defining
*        each transformation output, as stored within a PolyMap (see function
*        StoreArrays).
*     coeff
*        Pointer to an array holding the coefficient values defining each
*        transformation output, as stored within a PolyMap (see function
*        StoreArrays).
*     power
*        Pointer to an array holding the power of each input used by each
*        coefficient of the supplied transformation, as stored within a PolyMap
*        (see function StoreArrays).
*     mxpow
*        Pointer to an array holding the maximum power used for each input
*        within the supplied transformation, as stored within a PolyMap
*        (see function StoreArrays).
*     shifts
*        An array of shifts to apply the axis values (either input or
*        output as defined by "before").
*     before
*        If non-zero, the shifts are added onto the input axis values
*        before applying the supplied polynomial transformation. In this
*        case, the "shifts" array should have "nin" elements. If zero, the
*        supplied polynomial transformation is applied first and then the
*        shifts are added onto the output axis values generated by the
*        supplied polynomial transformation. In this case, the "shifts" array
*        should have "nout" elements.
*     ncoeff_new
*        Address at which to return a pointer to a dynamically allocated array
*        holding the number of coefficients defining each output of the returned
*        transformation. If the supplied pointer is not NULL on entry, it
*        is first freed using astFree.
*     coeff_new
*        Address at which to return a pointer to a dynamically allocated array
*        holding the coefficient values defining each output of the returned
*        transformation. If the supplied pointer is not NULL on entry, it
*        is first freed using astFree.
*     power_new
*        Address at which to return a pointer to a dynamically allocated array
*        holding the power of each input used by each coefficient of the
*        returned transformation. If the supplied pointer is not NULL on entry, it
*        is first freed using astFree.
*     mxpow
*        Address at which to return a pointer to a dynamically allocated array
*        holding the maximum power used for each input within the returned
*        transformation. If the supplied pointer is not NULL on entry, it
*        is first freed using astFree.
*     status
*        Pointer to inherited status.

*/

/* Local Variables: */
   double **cofs;
   double **cofs_new;
   double *cof;
   double *cof_exp;
   int ***powso;
   int ***powso_new;
   int **pows;
   int **pows_exp;
   int **pows_new;
   int *nco;
   int *nco_new;
   int *pow;
   int *zero_pows;
   int ico;
   int ico_exp;
   int iin;
   int iout;
   int isconst;
   int nco_exp;
   int shift_added;

/* Abort if an error has already occurred. */
   if( !astOK ) return;

/* First deal with the easy case where the shifts are applied after the
   polynomial transformation. This is implemented simply by adding the shifts
   into the constant terms of the supplied transformation. */
   if( ! before ) {

/* Free any supplied output arrays, starting with those that hold the
   coefficients and powers for each output. */
      nco_new = *ncoeff_new;
      cofs_new = *coeff_new;
      powso_new = *power_new;
      if( nco_new && cofs_new && powso_new ) {
         for( iout = 0; iout < nout; iout++,nco_new++,cofs_new++,powso_new++ ) {
            pows_new = *powso_new;
            for( ico = 0; pows_new && ico < *nco_new; ico++,pows_new++ ){
               *pows_new = astFree( *pows_new );
            }
            *cofs_new = astFree( *cofs_new );
            *powso_new = astFree( *powso_new );
         }
      }

      *ncoeff_new = astFree( *ncoeff_new );
      *coeff_new = astFree( *coeff_new );
      *power_new = astFree( *power_new );
      *mxpow_new = astFree( *mxpow_new );

/* Copy the input arrays to the output arrays. */
      CopyArrays( nin, nout, ncoeff, coeff, power, mxpow, ncoeff_new, coeff_new,
                  power_new, mxpow_new, status );

/* Loop round each output of the returned transformation. */
      nco = *ncoeff_new;
      cofs =  *coeff_new;
      powso = *power_new;
      for( iout = 0; iout < nout; iout++,nco++,cofs++,powso++ ) {

/* Loop round each coefficient associated with the current output. */
         shift_added = 0;
         cof = *cofs;
         pows = *powso;
         for( ico = 0; ico < *nco; ico++,cof++,pows++ ){

/* See if this is coefficient is a constant (i.e. its power on every input
   axis is zero). */
            isconst = 1;
            pow = *pows;
            for( iin = 0; iin < nin; iin++,pow++ ){
               if( *pow != 0 ){
                  isconst = 0;
                  break;
               }
            }

/* If it is a constant coefficient, modify it by adding on the shift. Then break
   out of the coefficient loop, so that this is only done for the first constant
   coefficient found for each axis (there may be more than one). */
            if( isconst ) {
               *cof += shifts[ iout ];
               shift_added = 1;
               break;
            }
         }

/* If no constant term was found for the current output, we need to add
   one. */
         if( !shift_added ){

/* Allocate the set of "nin" powers using astCalloc (so that they are
   initialised to zero). */
            zero_pows = astCalloc( nin, sizeof(*zero_pows) );

/* Append them with the requied coefficient (i.e. the shift) to the array
   of returned coefficients. */
            AddCoeff( nin, iout, shifts[ iout ], zero_pows, *ncoeff_new,
                      *coeff_new, *power_new, *mxpow_new, status );

/* Free the array of zeros. */
            zero_pows = astFree( zero_pows );

         }
      }

/* Now do the complicated case where the shift is applied before the
   polynomial transformation. */
   } else {

/* Empty the returned transformation of all coefficients. */
      nco_new = *ncoeff_new;
      cofs_new = *coeff_new;
      powso_new = *power_new;
      for( iout = 0; iout < nout; iout++,nco_new++,cofs_new++,powso_new++ ) {

         pows_new = *powso_new;
         for( ico = 0; ico < *nco_new; ico++,pows_new++ ){
            *pows_new = astFree( *(pows_new) );
         }

         *cofs_new = astFree( *(cofs_new) );
         *powso_new = astFree( *(powso_new) );

         *nco_new = 0;
      }

/* Loop round each output of the supplied transformation. */
      nco_new = *ncoeff_new;
      cofs_new = *coeff_new;
      powso_new = *power_new;

      nco = ncoeff;
      cofs = coeff;
      powso = power;
      for( iout = 0; iout < nout; iout++,nco++,cofs++,powso++,
                                  nco_new++,cofs_new++,powso_new++ ) {

/* Loop round each coefficient associated with the current output of the
   supplied transformation. */
         cof = *cofs;
         pows = *powso;
         for( ico = 0; ico < *nco; ico++,cof++,pows++ ){

/* Each coefficient multiplies a product of all input axes, each raised
   to a specific power. These inputs axes are to be shifted by some
   required amount. Raising a shifted axis value to a power greater than
   1 generates lots of cross terms. So the single term associated with the
   current coefficient of the supplied PolyMap will in general expand into
   a whole polynomial containing lots of terms to be stored in the new
   PolyMap. Find these coefficients. */
            ExpandTerm( nin, *cof, *pows, shifts, &nco_exp, &cof_exp,
                        &pows_exp, status );

/* Append these new coefficients to those already found for the current
   output of the returned PolyMap. */
            for( ico_exp = 0; ico_exp < nco_exp; ico_exp++ ){
               AddCoeff( nin, iout, cof_exp[ ico_exp ], pows_exp[ ico_exp ],
                         *ncoeff_new, *coeff_new, *power_new, *mxpow_new,
                         status );
            }

/* Free the arrays returned by ExpandTerm. */
            cof_exp = astFree( cof_exp );
            if( pows_exp ){
               for( ico_exp = 0; ico_exp < nco_exp; ico_exp++ ){
                  pows_exp[ ico_exp ] = astFree( pows_exp[ ico_exp ] );
               }
            }
            pows_exp = astFree( pows_exp );
         }
      }
   }

/* If required, force constant terms to zero. */
   if( force ){
      nco_new = *ncoeff_new;
      cofs_new = *coeff_new;
      powso_new = *power_new;
      for( iout = 0; iout < nout; iout++,nco_new++,cofs_new++,powso_new++ ) {
         cof = *cofs_new;
         pows = *powso_new;
         for( ico = 0; ico < *nco_new; ico++,cof++,pows++ ){

            isconst = 1;
            pow = *pows;
            for( iin = 0; iin < nin; iin++,pow++ ){
               if( *pow != 0 ){
                  isconst = 0;
                  break;
               }
            }

            if( isconst ) *cof = 0.0;
         }
      }
   }
}

static int MPFunc1D( void *p, int m, int n, const double *x, double *fvec,
                     double *fjac, int ldfjac, int iflag ) {
/*
*  Name:
*     MPFunc1D

*  Purpose:
*     Evaluate a test 1D polynomal or its Jacobian.

*  Type:
*     Private function.

*  Synopsis:
*     int MPFunc1D( void *p, int m, int n, const double *x, double *fvec,
*                   double *fjac, int ldfjac, int iflag )

*  Description:
*     This function finds the residuals or Jacobian implied by a supplied
*     set of candidate polynomial coefficients. Each residual is a candidate
*     polynomial evaluated at one of the sample points, minus the
*     supplied target value for the polynomial at that test point.
*
*     The minimisation process minimises the sum of the squared residuals.

*  Parameters:
*     p
*        A pointer to data needed to evaluate the required residuals or
*        Jacobians.
*     m
*        The number of residuals.
*     n
*        The number of coefficients.
*     x
*        An array of "n" coefficients for the candidate polynomial.
*     fvec
*        An array in which to return the "m" residuals.
*     fjac
*        An array in which to return the "mxn" Jacobian values.
*     ldflac
*        Unused (should always be equal to "m").
*     iflag
*        If 1 calculate the residuals, otherwise calculate the Jacobians.

*/

/* If required, calculate the function values at X, and return this
   vector in fvec. Do not alter fjac. */
   if( iflag == 1 ) {
      LMFunc1D( x, fvec, n, m, p );

/* Otherwise, calculate the Jacobian values at X, and return this
   matrix in fjac. Do not alter fvec. */
   } else {
      LMJacob1D( x, fjac, n, m, p );
   }

   return 0;
}

static int MPFunc2D( void *p, int m, int n, const double *x, double *fvec,
                     double *fjac, int ldfjac, int iflag ) {
/*
*  Name:
*     MPFunc1D

*  Purpose:
*     Evaluate a test 2D polynomal or its Jacobian.

*  Type:
*     Private function.

*  Synopsis:
*     int MPFunc2D( void *p, int m, int n, const double *x, double *fvec,
*                   double *fjac, int ldfjac, int iflag )

*  Description:
*     This function finds the residuals or Jacobian implied by a supplied
*     set of candidate polynomial coefficients. Each residual is a candidate
*     polynomial evaluated at one of the sample points, minus the
*     supplied target value for the polynomial at that test point.
*
*     The minimisation process minimises the sum of the squared residuals.

*  Parameters:
*     p
*        A pointer to data needed to evaluate the required residuals or
*        Jacobians.
*     m
*        The number of residuals.
*     n
*        The number of coefficients.
*     x
*        An array of "n" coefficients for the candidate polynomial.
*     fvec
*        An array in which to return the "m" residuals.
*     fjac
*        An array in which to return the "mxn" Jacobian values.
*     ldflac
*        Unused (should always be equal to "m").
*     iflag
*        If 1 calculate the residuals, otherwise calculate the Jacobians.

*/

/* If required, calculate the function values at X, and return this
   vector in fvec. Do not alter fjac. */
   if( iflag == 1 ) {
      LMFunc2D( x, fvec, n, m, p );

/* Otherwise, calculate the Jacobian values at X, and return this
   matrix in fjac. Do not alter fvec. */
   } else {
      LMJacob2D( x, fjac, n, m, p );

   }

   return 0;
}

static void PolyCoeffs( AstPolyMap *this, int forward, int nel, double *coeffs,
                        int *ncoeff, int *status ){
/*
*++
*  Name:
c     astPolyCoeffs
f     AST_POLYCOEFFS

*  Purpose:
*     Retrieve the coefficient values used by a PolyMap.

*  Type:
*     Public function.

*  Synopsis:
c     #include "polymap.h"
c     void astPolyCoeffs( AstPolyMap *this, int forward, int nel, double *coeffs,
c                         int *ncoeff )
f     CALL AST_POLYCOEFFS( THIS, FORWARD, NEL, COEFFS, NCOEFF, STATUS )

*  Class Membership:
*     PolyMap method.

*  Description:
*     This function returns the coefficient values used by either the
*     forward or inverse transformation of a PolyMap, in the same form
*     that they are supplied to the PolyMap constructor.
*
*     Usually, you should call this method first with
c     "nel"
f     NEL
*     set to zero to determine the number of coefficients used by the
*     PolyMap. This allows you to allocate an array of the correct size to
*     hold all coefficient data. You should then call this method a
*     second time to get the coefficient data.

*  Parameters:
c     this
f     THIS = INTEGER (Given)
*        Pointer to the original Mapping.
c     forward
f     FORWARD = LOGICAL (Given)
c        If non-zero,
f        If .TRUE.,
*        the coefficients of the forward PolyMap transformation are
*        returned. Otherwise the inverse transformation coefficients are
*        returned.
c     nel
f     NEL = INTEGER (Given)
*        The length of the supplied
c        "coeffs"
f        COEFFS
*        array. It should be at least "ncoeff*( nin + 2 )" if
c        "foward" is non-zero,
f        FORWARD is .TRUE.,
*        and "ncoeff*( nout + 2 )" otherwise, where "ncoeff" is the
*        number of coefficients to be returned. If a value of zero
*        is supplied, no coefficient values are returned, but the
*        number of coefficients used by the transformation is still
*        returned in
c        "ncoeff".
f        NCOEFF.
c     coeffs
f     COEFFS( NEL ) = DOUBLE PRECISION (Returned)
*        An array in which to return the coefficients used by the
*        requested transformation of the PolyMap. Ignored if
c        "nel" is zero.
f        NEL is zero.
*        The coefficient data is returned in the form in which it is
*        supplied to the PolyMap constructor. That is, each group of
*        "2 + nin" or "2 + nout" adjacent elements describe a single
*        coefficient of the forward or inverse transformation. See the
*        PolyMap constructor documentation for further details.
*
*        If the supplied array is too short to hold all the coefficients,
*        trailing coefficients are excluded. If the supplied array is
*        longer than needed to hold all the coefficients, trailing
*        elements are filled with zeros.
c     ncoeff
f     NCOEFF = INTEGER (Returned)
*        The number of coefficients used by the requested transformation.
*        A value of zero is returned if the transformation does not
*        have any defining polynomials. A value is returned for this argument
*        even if
c        "nel" is zero.
f        NEL is zero.
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*--
*/

/* Local Variables: */
   double **coeff;
   int ***power;
   int *nco;
   int *pp;
   int iax;
   int icoeff;
   int iel;
   int ipoly;
   int nax;
   int nin;
   int nout;
   int npoly;

/* Initialise */
   *ncoeff = 0;

/* Check the inherited status. */
   if ( !astOK ) return;

/* Fill any supplied array with zeros. */
   if( nel ) memset( coeffs, 0, nel*sizeof( *coeffs ) );

/* Get the numbers of inputs and outputs of the uninverted PolyMap, which
   are the numbers the stored coefficient arrays describe. */
   if( astGetInvert( this ) ) {
      nin = astGetNout( this );
      nout = astGetNin( this );
   } else {
      nin = astGetNin( this );
      nout = astGetNout( this );
   }

/* Get the values to use, taking account of whether the PolyMap has been
   inverted or not. */
   if( forward != astGetInvert( this ) ){
      nco = this->ncoeff_f;
      power = this->power_f;
      coeff = this->coeff_f;
      npoly = nout;
      nax = nin;
   } else {
      nco = this->ncoeff_i;
      power = this->power_i;
      coeff = this->coeff_i;
      npoly = nin;
      nax = nout;
   }

/* Notheg to do if there are no coeffs. */
   if( nco && power && coeff ) {

/* Initialise index of next value to store in returned array. */
      iel = 0;

/* Loop round each 1D polynomial. */
      for( ipoly = 0; ipoly < npoly; ipoly++ ){

/* Loop round coefficients. */
         for( icoeff = 0; icoeff < nco[ ipoly ]; icoeff++ ) {

/* Store the coefficient value in the next element of the returned array,
   if the array is not already full. Increment the pointer to the next
   element. */
            if( iel < nel ) coeffs[ iel++ ] = coeff[ipoly][icoeff];

/* Next store the integer index of the PolyMap input or output which uses
   the coefficient within its defining polynomial (the first axis has
   index 1). */
            if( iel < nel ) coeffs[ iel++ ] = ipoly + 1;

/* The remaining elements of the group give the integer powers to use
   with each input or output coordinate value. */
            pp = power[ipoly][icoeff];
            for( iax = 0; iax < nax; iax++,pp++ ) {
               if( iel < nel ) coeffs[ iel++ ] = *pp;
            }
         }

/* Increment the total number of coefficients used by the transformation. */
         *ncoeff += nco[ ipoly ];
      }
   }
}

static void PolyPowers( AstPolyMap *this, double **work, int ncoord,
                        const int *mxpow, double **ptr, int point,
                        int fwd, int *status ){
/*
*+
*  Name:
*     astPolyPowers

*  Purpose:
*     Find the required powers of the input axis values.

*  Type:
*     Protected function.

*  Synopsis:
*     #include "polymap.h"
*     void astPolyPowers( AstPolyMap *this, double **work, int ncoord,
*                         const int *mxpow, double **ptr, int point,
*                         int fwd )

*  Class Membership:
*     PolyMap virtual function.

*  Description:
*     This function is used by astTransform to calculate the powers of
*     the axis values for a single input position. In the case of
*     sub-classes, the powers may not be simply powers of the supplied
*     axis values but may be more complex quantities such as a Chebyshev
*     polynomial of the required degree evaluated at the input axis values.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     work
*        An array of "ncoord" pointers, each pointing to an array of
*        length "max(2,mxpow)". The required values are placed in this
*        array on exit.
*     ncoord
*        The number of axes.
*     mxpow
*        Pointer to an array holding the maximum power required of each
*        axis value. Should have "ncoord" elements.
*     ptr
*        An array of "ncoord" pointers, each pointing to an array holding
*        the axis values. Each of these arrays of axis values must have
*        at least "point+1" elements.
*     point
*        The zero based index of the point within "ptr" that holds the
*        axis values to be exponentiated.
*     fwd
*        Do the supplied coefficients define the foward transformation of
*        the PolyMap?
*-
*/

/* Local Variables; */
   double *pwork;
   double x;
   int coord;
   int ip;

/* Check the local error status. */
   if ( !astOK ) return;

/* For the base PolyMap class, this method simply raises each input axis
   value to the required power. Loop over all input axes. */
   for( coord = 0; coord < ncoord; coord++ ) {

/* Get a pointer to the array in which the powers of the current axis
   value are to be returned. */
      pwork = work[ coord ];

/* Anything to the power zero is 1.0. */
      pwork[ 0 ] = 1.0;

/* Get the input axis value. If it is bad, store bad values for all
   remaining powers. */
      x = ptr[ coord ][ point ];
      if( x == AST__BAD ) {
         for( ip = 1; ip <= mxpow[ coord ]; ip++ ) pwork[ ip ] = AST__BAD;

/* Otherwise, form and store the required powers of the input axis value. */
      } else {
         pwork[ 1 ] = x;
         astVpolyPowers1( mxpow[ coord ], pwork );
      }
   }
}

static int PolyPowersBlock( AstPolyMap *this, double **work, int stride,
                            int ncoord, const int *mxpow, double **ptr,
                            int start, int npoint, int fwd, int *redo,
                            int *status ){
/*
*+
*  Name:
*     astPolyPowersBlock

*  Purpose:
*     Find the required powers of the input axis values for a block of points.

*  Type:
*     Protected virtual function.

*  Synopsis:
*     #include "polymap.h"
*     int astPolyPowersBlock( AstPolyMap *this, double **work, int stride,
*                             int ncoord, const int *mxpow, double **ptr,
*                             int start, int npoint, int fwd, int *redo )

*  Class Membership:
*     PolyMap virtual function.

*  Description:
*     This function is used by the blocked transformation loop to form the
*     powers of the input axis values at every point of a block of points
*     at once. For each input it fills the rows of powers from the first
*     power up to the highest power used of that input, each row holding
*     one power at every point of the block, and it flags the points that
*     the blocked loop must evaluate again one at a time because the rows
*     formed for them cannot be used.
*
*     In the base PolyMap class the rows are plain powers of the input
*     values, formed with the arithmetic astPolyPowers uses for a single
*     point, and a point is flagged if any of its input values is bad.
*     This method and astPolyPowers are a pair that must form the same
*     quantities, so a class that over-rides either of them must over-ride
*     both: a class whose "powers" are other quantities, such as Chebyshev
*     polynomials evaluated at the input values, over-rides the two
*     together. astTransform falls back to the per-point loop only for a
*     class that over-rides astPolyPowers while inheriting this method from
*     the base PolyMap class itself; a class that inherits it from an
*     intermediate class such as ChebyMap gets that class's blocks, which
*     is why the pair must be over-ridden together.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     work
*        An array of "ncoord" pointers, each pointing to the zero-power
*        row of one input. Row "p" of input "i" starts at
*        "work[i] + p*stride", and each input has at least
*        "max(2,mxpow[i]+1)" rows. The zero-power row holds 1.0 at every
*        point on entry and is not written by this function. On exit rows
*        1 to "mxpow[i]" hold the required values for the first "npoint"
*        points of the block.
*     stride
*        The number of doubles between the starts of consecutive rows. At
*        least "npoint".
*     ncoord
*        The number of axes.
*     mxpow
*        Pointer to an array holding the maximum power required of each
*        axis value. Should have "ncoord" elements.
*     ptr
*        An array of "ncoord" pointers, each pointing to an array holding
*        the axis values. Each of these arrays of axis values must have
*        at least "start+npoint" elements.
*     start
*        The zero based index within "ptr" of the first point of the block.
*     npoint
*        The number of points in the block.
*     fwd
*        Do the supplied coefficients define the forward transformation of
*        the PolyMap?
*     redo
*        Pointer to an array of "npoint" ints. On exit, if the returned
*        value is non-zero, each is 1 if the corresponding point of the
*        block must be evaluated again one at a time using astPolyPowers,
*        and 0 otherwise, and every element has been written. If the
*        returned value is zero the array need not have been written. The
*        values stored in "work" for a flagged point are not used, but
*        arithmetic is done on them, so they must be finite and small
*        enough not to overflow.

*  Returned Value:
*     The number of points flagged in "redo". When it is zero, no point of
*     the block needs evaluating again and "redo" is not read.

*  Notes:
*     - For each point that is not flagged, the values this function stores
*     must be those astPolyPowers would store for the same point, so that
*     the blocked and per-point loops give identical results.
*-
*/

/* Local Variables; */
   const double *xvec;
   double *w1;
   int bad;
   int coord;
   int nbad;
   int nredo;
   int point;

/* Check the local error status. */
   if ( !astOK ) return 0;

/* The base class forms the same powers whichever transformation the
   coefficients define, and needs nothing from the PolyMap itself; those
   parameters are for sub-classes. */
   (void) this;
   (void) fwd;

/* Loop over all input axes, counting the bad input values. */
   nbad = 0;
   for( coord = 0; coord < ncoord; coord++ ) {
      xvec = ptr[ coord ] + start;

/* The first power is the input value. Store zero in place of a bad value,
   since arithmetic on the AST__BAD flag value could overflow and so raise
   a floating-point exception. */
      w1 = work[ coord ] + stride;
      for( point = 0; point < npoint; point++ ) {
         bad = ( xvec[ point ] == AST__BAD );
         w1[ point ] = bad ? 0.0 : xvec[ point ];
         nbad += bad;
      }

/* Form each higher power at every point of the block, each being the
   previous power times the input value, as astPolyPowers forms it for a
   single point. */
      astVpolyPowers( npoint, mxpow[ coord ], stride, work[ coord ] );
   }

/* If any input value is bad, flag each point that has one for evaluation
   one at a time, where the rules for bad values apply, and count the
   flagged points. The usual block has none, and then costs no flags. */
   nredo = 0;
   if( nbad ) {
      for( point = 0; point < npoint; point++ ) redo[ point ] = 0;
      for( coord = 0; coord < ncoord; coord++ ) {
         xvec = ptr[ coord ] + start;
         for( point = 0; point < npoint; point++ ) {
            if( xvec[ point ] == AST__BAD ) redo[ point ] = 1;
         }
      }
      for( point = 0; point < npoint; point++ ) nredo += redo[ point ];
   }

   return nredo;
}

static AstPolyMap *PolyTran( AstPolyMap *this, int forward, double acc,
                             double maxacc, int maxorder, const double *lbnd,
                             const double *ubnd, int *status ){
/*
*++
*  Name:
c     astPolyTran
f     AST_POLYTRAN

*  Purpose:
*     Fit a PolyMap inverse or forward transformation.

*  Type:
*     Public function.

*  Synopsis:
c     #include "polymap.h"
c     AstPolyMap *astPolyTran( AstPolyMap *this, int forward, double acc,
c                              double maxacc, int maxorder, const double *lbnd,
c                              const double *ubnd )
f     RESULT = AST_POLYTRAN( THIS, FORWARD, ACC, MAXACC, MAXORDER, LBND,
f                            UBND, STATUS )

*  Class Membership:
*     PolyMap method.

*  Description:
*     This function creates a new PolyMap which is a copy of the supplied
*     PolyMap, in which a specified transformation (forward or inverse)
*     has been replaced by a new polynomial transformation. The
*     coefficients of the new transformation are estimated by sampling
*     the other transformation and performing a least squares polynomial
*     fit in the opposite direction to the sampled positions and values.
*
*     This method can only be used on (1-input,1-output) or (2-input,2-output)
*     PolyMaps.
*
*     The transformation to create is specified by the
c     "forward" parameter.
f     FORWARD parameter.
*     In what follows "X" refers to the inputs of the PolyMap, and "Y" to
*     the outputs of the PolyMap. The forward transformation transforms
*     input values (X) into output values (Y), and the inverse transformation
*     transforms output values (Y) into input values (X). Within a PolyMap,
*     each transformation is represented by an independent set of
*     polynomials, P_f or P_i: Y=P_f(X) for the forward transformation and
*     X=P_i(Y) for the inverse transformation.
*
c     The "forward"
f     The FORWARD
*     parameter specifies the transformation to be replaced. If it is
c     non-zero,
f     is .TRUE.,
*     a new forward transformation is created
*     by first finding the input values (X) using the inverse transformation
*     (which must be available) at a regular grid of points (Y) covering a
*     rectangular region of the PolyMap's output space. The coefficients of
*     the required forward polynomial, Y=P_f(X), are chosen in order to
*     minimise the sum of the squared residuals between the sampled values
*     of Y and P_f(X).
*
c     If "forward" is zero (probably the most likely case),
f     If FORWARD is .FALSE. (probably the most likely case),
*     a new inverse transformation is created by
*     first finding the output values (Y) using the forward transformation
*     (which must be available) at a regular grid of points (X) covering a
*     rectangular region of the PolyMap's input space. The coefficients of
*     the required inverse polynomial, X=P_i(Y), are chosen in order to
*     minimise the sum of the squared residuals between the sampled values
*     of X and P_i(Y).
*
*     This fitting process is performed repeatedly with increasing
*     polynomial orders (starting with linear) until the target
*     accuracy is achieved, or a specified maximum order is reached. If
*     the target accuracy cannot be achieved even with this maximum-order
*     polynomial, the best fitting maximum-order polynomial is returned so
*     long as its accuracy is better than
c     "maxacc".
f     MAXACC.
*     If it is not, a NULL pointer is returned but no error is reported.

*  Parameters:
c     this
f     THIS = INTEGER (Given)
*        Pointer to the original Mapping.
c     forward
f     FORWARD = LOGICAL (Given)
c        If non-zero,
f        If .TRUE.,
*        the forward PolyMap transformation is replaced. Otherwise the
*        inverse transformation is replaced.
c     acc
f     ACC = DOUBLE (Given)
*        The target accuracy, expressed as a geodesic distance within
*        the PolyMap's input space (if
c        "forward" is zero)  or output space (if "forward" is non-zero).
f        FORWARD is .FALSE.) or output space (if FORWARD is .TRUE.).
c     maxacc
f     MAXACC = DOUBLE (Given)
*        The maximum allowed accuracy for an acceptable polynomial,
*        expressed as a geodesic distance within the PolyMap's input
*        space (if
c        "forward" is zero)  or output space (if "forward" is non-zero).
f        FORWARD is .FALSE.) or output space (if FORWARD is .TRUE.).
c     maxorder
f     MAXORDER = INTEGER (Given)
*        The maximum allowed polynomial order. This is one more than the
*        maximum power of either input axis. So for instance, a value of
*        3 refers to a quadratic polynomial. Note, cross terms with total
*        powers greater than or equal to
c        maxorder
f        MAXORDER
*        are not inlcuded in the fit. So the maximum number of terms in
*        each of the fitted polynomials is
c        maxorder*(maxorder+1)/2.
f        MAXORDER*(MAXORDER+1)/2.
c     lbnd
f     LBND( * ) = DOUBLE PRECISION (Given)
c        Pointer to an
f        An
*        array holding the lower bounds of a rectangular region within
*        the PolyMap's input space (if
c        "forward" is zero)  or output space (if "forward" is non-zero).
f        FORWARD is .FALSE.) or output space (if FORWARD is .TRUE.).
*        The new polynomial will be evaluated over this rectangle. The
*        length of this array should equal the value of the PolyMap's Nin
*        or Nout attribute, depending on
c        "forward".
f        FORWARD.
c     ubnd
f     UBND( * ) = DOUBLE PRECISION (Given)
c        Pointer to an
f        An
*        array holding the upper bounds of a rectangular region within
*        the PolyMap's input space (if
c        "forward" is zero)  or output space (if "forward" is non-zero).
f        FORWARD is .FALSE.) or output space (if FORWARD is .TRUE.).
*        The new polynomial will be evaluated over this rectangle.  The
*        length of this array should equal the value of the PolyMap's Nin
*        or Nout attribute, depending on
c        "forward".
f        FORWARD.
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*  Returned Value:
c     astPolyTran()
f     AST_POLYTRAN = INTEGER
*        A pointer to the new PolyMap.
c        A NULL pointer
f        AST__NULL
*        will be returned if the fit fails to achieve the accuracy
*        specified by
c        "maxacc",
f        MAXACC,
*        but no error will be reported.

*  Applicability:
*     PolyMap
*        All PolyMaps have this method.
*     ChebyMap
c        The ChebyMap implementation of this method allows
c        NULL pointers to be supplied for "lbnd" and/or "ubnd",
c        in which case the corresponding bounds supplied when the ChebyMap
c        was created are used.
*        The returned PolyMap will be a ChebyMap, and the new transformation
*        will be defined as a weighted sum of Chebyshev functions of the
*        first kind.

*  Notes:
*     - The IterInverse attribute is always cleared in the returned PolyMap.
*     This means that the returned PolyMap will always use the new fit by
*     default, rather than the iterative inverse, regardless of the setting
*     of IterInverse in the supplied PolyMap.
*     - This function can only be used on 1D or 2D PolyMaps which have
*     the same number of inputs and outputs.
*     - A null Object pointer (AST__NULL) will be returned if this
c     function is invoked with the AST error status set, or if it
f     function is invoked with STATUS set to an error value, or if it
*     should fail for any reason.
*--
*/

/* Local Variables: */
   AstPolyMap *result;
   int ok;

/* Initialise. */
   result = NULL;

/* Check the inherited status. */
   if ( !astOK ) return result;

/* Take a copy of the supplied PolyMap. The copy inherits any record that
   the supplied PolyMap has been simplified, which no longer applies once
   one of its transformations has been replaced below. */
   result = astCopy( this );
   astClearIsSimple( result );

/* Replace the required transformation. */
   ok = ReplaceTransformation( result, this, forward, acc, maxacc, maxorder,
                               lbnd, ubnd, status );

/* If an error occurred, or the fit was not good enough, annul the returned
   PolyMap. */
   if ( !ok || !astOK ) {
      result = astAnnul( result );

/* Otherwise, ensure the new fit is used in preference to the iterative
   inverse by clearing the IterInverse attribute. */
   } else {
      astClearIterInverse( result );
   }

/* Return the result. */
   return result;
}

static int ReplaceTransformation( AstPolyMap *this, AstPolyMap *source,
                                  int forward, double acc,
                                  double maxacc, int maxorder, const double *lbnd,
                                  const double *ubnd, int *status ){
/*
*  Name:
*     ReplaceTransformation

*  Purpose:
*     Create a new inverse or forward transformation for a PolyMap.

*  Type:
*     Private function.

*  Synopsis:
*     int ReplaceTransformation( AstPolyMap *this, AstPolyMap *source,
*                                int forward, double acc,
*                                double maxacc, int maxorder, const double *lbnd,
*                                const double *ubnd, int *status )

*  Description:
*     This function creates a new forward or inverse transformation for
*     the supplied PolyMap (replacing any existing transformation), by
*     sampling the other transformation and performing a least squares
*     polynomial fit to the sample positions and values.
*
*     The transformation to create is specified by the "forward" parameter.
*     In what follows "X" refers to the inputs of the PolyMap, and "Y" to
*     the outputs of the PolyMap. The forward transformation transforms
*     input values (X) into output values (Y), and the inverse transformation
*     transforms output values (Y) into input values (X). Within a PolyMap,
*     each transformation is represented by an independent set of
*     polynomials: Y=P_f(X) for the forward transformation and X=P_i(Y)
*     for the inverse transformation.
*
*     If "forward" is zero then a new inverse transformation is created by
*     first finding the output values (Y) using the forward transformation
*     (which must be available) at a regular grid of points (X) covering a
*     rectangular region of the PolyMap's input space. The coefficients of
*     the required inverse polynomial, X=P_i(Y), are chosen in order to
*     minimise the sum of the squared residuals between the sampled values
*     of X and P_i(Y).
*
*     If "forward" is non-zero then a new forward transformation is created
*     by first finding the input values (X) using the inverse transformation
*     (which must be available) at a regular grid of points (Y) covering a
*     rectangular region of the PolyMap's output space. The coefficients of
*     the required forward polynomial, Y=P_f(X), are chosen in order to
*     minimise the sum of the squared residuals between the sampled values
*     of Y and P_f(X).
*
*     This fitting process is performed repeatedly with increasing
*     polynomial orders (starting with linear) until the target
*     accuracy is achieved, or a specified maximum order is reached. If
*     the target accuracy cannot be achieved even with this maximum-order
*     polynomial, the best fitting maximum-order polynomial is returned so
*     long as its accuracy is better than "maxacc".

*  Parameters:
*     this
*        The PolyMap whose transformation is to be replaced.
*     source
*        The PolyMap to sample when generating the table of values to
*        fit. This is the caller's original PolyMap, supplied unmodified
*        so that every fitting order samples the same transformation
*        (see the Notes below).
*     forward
*        If non-zero, then the forward PolyMap transformation is
*        replaced. Otherwise the inverse transformation is replaced.
*     acc
*        The target accuracy, expressed as a geodesic distance within
*        the PolyMap's input space (if "forward" is zero) or output
*        space (if "forward" is non-zero).
*     maxacc
*        The maximum allowed accuracy for an acceptable polynomial,
*        expressed as a geodesic distance within the PolyMap's input
*        space (if "forward" is zero) or output space (if "forward" is
*        non-zero).
*     maxorder
*        The maximum allowed polynomial order. This is one more than the
*        maximum power of either input axis. So for instance, a value of
*        3 refers to a quadratic polynomial. Note, cross terms with total
*        powers greater than or equal to maxorder are not inlcuded in the
*        fit. So the maximum number of terms in each of the fitted polynomials
*        is maxorder*(maxorder+1)/2.
*     lbnd
*        An array holding the lower bounds of a rectangular region within
*        the PolyMap's input space (if "forward" is zero) or output
*        space (if "forward" is non-zero). The new polynomial will be
*        evaluated over this rectangle.
*     ubnd
*        An array holding the upper bounds of a rectangular region within
*        the PolyMap's input space (if "forward" is zero) or output
*        space (if "forward" is non-zero). The new polynomial will be
*        evaluated over this rectangle.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     - Non-zero if a fit was performed succesfully, to at least the
*     maximum allowed accuracy. Zero if the fit failed, or an error
*     occurred.

*  Notes:
*     - No error is reported if the fit fails to achieve the required
*     maximum accuracy.
*     - An error is reported if the transformation that is not being
*     replaced is not defined.
*     - An error is reported if the PolyMap does not have equal numbers
*     of inputs and outputs.
*     - An error is reported if the PolyMap has more than 2 inputs or outputs.

*/

/* Local Variables: */
   double **table;
   double *cofs;
   double racc;
   double scales[ 4 ];
   int ndim;
   int ncof;
   int nsamp;
   int order;
   int result;

/* Check inherited status */
   if( !astOK ) return 0;

/* Check the PolyMap can be used. */
   ndim = astGetNin( this );
   if( astGetNout( this ) != ndim && astOK ) {
      astError( AST__BADNI, "astPolyTran(%s): Supplied %s has "
                "different number of inputs (%d) and outputs (%d).",
                status, astGetClass( this ), astGetClass( this ), ndim,
                astGetNout( this ) );

   } else if( ndim > 2 && astOK ) {
      astError( AST__BADNI, "astPolyTran(%s): Supplied %s has "
                "too many inputs and outputs (%d) - must be 1 or 2.",
                status, astGetClass( this ), astGetClass( this ), ndim );
   }

   if( forward != astGetInvert( this ) ){
      if( ! this->ncoeff_i && astOK ) {
         astError( AST__NODEF, "astPolyTran(%s): Supplied %s has "
                   "no inverse transformation.", status, astGetClass( this ),
                   astGetClass( this ) );
      }
   } else {
      if( ! this->ncoeff_f && astOK ) {
         astError( AST__NODEF, "astPolyTran(%s): Supplied %s has "
                   "no forward transformation.", status, astGetClass( this ),
                   astGetClass( this ) );
      }
   }

/* Check the bounds can be used. */
   if( !lbnd || !ubnd ) {
      astError( AST__NODEF, "astPolyTran(%s): No upper and/or lower bounds "
                "supplied.", status, astGetClass( this ) );
   } else if( lbnd[ 0 ] >= ubnd[ 0 ] && astOK ) {
      astError( AST__NODEF, "astPolyTran(%s): Supplied upper "
                "bound for the first axis (%g) is less than or equal to the "
                "supplied lower bound (%g).", status, astGetClass( this ),
                lbnd[ 0 ], ubnd[ 0 ] );
   } else if( ndim == 2 && lbnd[ 1 ] >= ubnd[ 1 ] && astOK ) {
      astError( AST__NODEF, "astPolyTran(%s): Supplied upper "
                "bound for the second axis (%g) is less than or equal to the "
                "supplied lower bound (%g).", status, astGetClass( this ),
                lbnd[ 1 ], ubnd[ 1 ] );
   }

/* Initialise pointer to work space. */
   table = NULL;

/* Sample the caller's original PolyMap rather than "this". The
   initialisation performed for each polynomial order (see
   astFitPoly1DInit) may store the normalisation belonging to the
   coefficients that the order is fitting, before those coefficients are
   known. In a ChebyMap that changes the meaning of the transformation
   being replaced, and the transformation that is sampled can depend on
   it - an iterative inverse evaluates the forward transformation. The
   caller's PolyMap ("source") is never initialised by this fitting
   process, so every order samples the transformation as supplied. */

/* Loop over increasing polynomial orders until the required accuracy is
   achieved, up to the specified maximum order. The "order" value is one more
   than the maximum power in the polynomial (so a quadratic has "order" 3). */
   if( maxorder < 2 ) maxorder = 2;
   for( order = 2; order <= maxorder; order++ ) {

/* First do 2D PolyMaps. */
      if( ndim == 2 ) {

/* Sample the requested polynomial transformation at a grid of points. This
   grid covers the user-supplied region, using 2*order points on each
   axis. */
         table = SamplePoly2D( source, !forward, table, lbnd, ubnd, 2*order,
                               &nsamp, scales, status );

/* Fit the polynomial. Always fit a linear polynomial ("order" 2) to any
   dummy second axis. If successfull, replace the PolyMap transformation
   and break out of the order loop. */
         cofs = FitPoly2D( this, forward,  nsamp, acc, order, table, scales,
                           &ncof, &racc, status );

/* Now do 1D PolyMaps. */
      } else {
         table = SamplePoly1D( source, !forward, table, lbnd[ 0 ], ubnd[ 0 ],
                               2*order, &nsamp, scales, status );
         cofs = FitPoly1D( this, forward, nsamp, acc, order, table, scales,
                           &ncof, &racc, status );
      }

/* If the fit was succesful, replace the PolyMap transformation and break
   out of the order loop. */
      if( cofs && ( racc < acc || ( racc < maxacc && order == maxorder ) ) ) {
         StoreArrays( this, forward, ncof, cofs, status );
         break;
      } else {
        cofs = astFree( cofs );
      }
   }

/* If no fit was produced, return zero. */
   result = cofs ? 1 : 0;

/* Free resources. */
   cofs = astFree( cofs );
   table = astFreeDouble( table );

/* Return the result. */
   return result;
}

static double **SamplePoly1D( AstPolyMap *this, int forward, double **table,
                              double lbnd, double ubnd, int npoint, int *nsamp,
                              double scales[2], int *status ){
/*
*  Name:
*     SamplePoly1D

*  Purpose:
*     Create a table of input and output positions for a 1D PolyMap.

*  Type:
*     Private function.

*  Synopsis:
*     double **SamplePoly1D( AstPolyMap *this, int forward, double **table,
*                            double lbnd, double ubnd, int npoint, int *nsamp,
*                            double scales[2], int *status )

*  Description:
*     This function creates a table containing samples of the requested
*     polynomial transformation at a grid of input points. This grid covers
*     the user-supplied region, using "npoint" points.

*  Parameters:
*     this
*        The PolyMap.
*     forward
*        If non-zero, then the forward PolyMap transformation is sampled.
*        Otherwise the inverse transformation is sampled.
*     table
*        Pointer to a previous table created by this function, which is
*        to be re-used, or NULL.
*     lbnd
*        The lower bounds of the region within the PolyMap's 1D input space
*        (if "forward" is non-zero) or output space (if "forward" is zero).
*        The new polynomial will be evaluated over this region.
*     ubnd
*        The upper bounds of the region within the PolyMap's 1D input space
*        (if "forward" is non-zero) or output space (if "forward" is zero).
*        The new polynomial will be evaluated over this region.
*     npoint
*        The number of points to use.
*     nsamp
*        Address of an int in which to return the total number of samples
*        in the returned table.
*     scales
*        Array in which to return the scaling factors for the two columns
*        of the returned table. Multiplying the returned table values by
*        the scale factor produces PolyMap input or output axis values.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*        Pointer to an array of 2 pointers. Each of these pointers points
*        to an array of "nsamp" doubles, being the sampled values for y1
*        and x1 in that order. Here x1 is the input value for the sampled
*        transformation (these are spaced on the regular grid specified
*        by lbnd, ubnd and npoint), and y1 is the output position produced
*        by the sampled transformation. The returned values are scaled so
*        that each column has an RMS value of 1.0. The scaling factors that
*        convert scaled values into original values are returned in "scales".
*        The returned pointer should be freed using astFreeDouble when no
*        longer needed.

*/

/* Local Variables: */
   AstPointSet *ps1;
   AstPointSet *ps2;
   double **result;
   double *p0;
   double *p1;
   double *ptr1[ 1 ];
   double *ptr2[ 1 ];
   double delta0;
   double rms;
   double sum;
   double val0;
   int i;
   int icol;

/* Initialise returned value */
   result = table;
   *nsamp = 0;

/* Check inherited status */
   if( !astOK ) return result;

/* Ensure we have a table of the correct size. */
   *nsamp = npoint;
   if( !result ) result = astCalloc( 2, sizeof( double * ) );
   if( result ) {
      for( i = 0; i < 2; i++ ) {
         result[ i ] = astRealloc( result[ i ] , (*nsamp)*sizeof( double ) );
      }
   }

/* Work out the step sizes for the grid. */
   delta0 = ( ubnd - lbnd )/( npoint - 1 );

/* Create a PointSet to hold the grid of input positions. Use column 1
   of the table to hold the PointSet values. */
   ps1 = astPointSet( *nsamp, 1, " ", status );
   ptr1[ 0 ] = result[ 1 ];
   astSetPoints( ps1, ptr1 );

/* Create a PointSet to hold the grid of output positions. Use column 0
   of the table to hold the PointSet values. */
   ps2 = astPointSet( *nsamp, 1, " ", status );
   ptr2[ 0 ] = result[ 0 ];
   astSetPoints( ps2, ptr2 );
   if( astOK ) {

/* Calculate the grid of input positions and store in the PointSet and
   therefore also in the returned table. Rounding error may cause the
   final point to be just over the upper bound, so we leave the final
   point out of the loop and set it explicitly to the upper bound
   afterwards. */
      val0 = lbnd;
      p0 = ptr1[ 0 ];
      for( i = 0; i < npoint-1; i++ ) {
         *(p0++) = val0;
         val0 += delta0;
      }
      *p0 = ubnd;

/* Transform the input grid to get the output grid. */
      (void) astTransform( this, ps1, forward, ps2 );

/* Scale each column in turn. */
      for( icol = 0; icol < 2; icol++ ) {

/* Find the RMS of the values in the column. */
         sum = 0.0;
         p0 = result[ icol ];
         p1 = p0 + (*nsamp);
         for( ; p0 < p1; p0++ ) sum += ( *p0 )*( *p0 );
         rms = sqrt( sum/(*nsamp) );

/* Divide the table values by the RMS. */
         p0 = result[ icol ];
         p1 = p0 + (*nsamp);
         for( ; p0 < p1; p0++ ) *p0 /= rms;

/* Return the RMS as the scale factor. */
         scales[ icol ] = rms;
      }
   }

/* Free resources */
   ps1 = astAnnul( ps1 );
   ps2 = astAnnul( ps2 );

/* If an error occurred, free the returned array. */
   if( !astOK ) result = astFreeDouble( result );

/* Return a pointer to the table. */
   return result;
}

static double **SamplePoly2D( AstPolyMap *this, int forward, double **table,
                              const double *lbnd, const double *ubnd, int npoint,
                              int *nsamp, double scales[4], int *status ){
/*
*  Name:
*     SamplePoly2D

*  Purpose:
*     Create a table of input and output positions for a 2D PolyMap.

*  Type:
*     Private function.

*  Synopsis:
*     double **SamplePoly2D( AstPolyMap *this, int forward, double **table,
*                            const double *lbnd, const double *ubnd, int npoint,
*                            int *nsamp, double scales[4], int *status )

*  Description:
*     This function creates a table containing samples of the requested
*     polynomial transformation at a grid of input points. This grid covers
*     the user-supplied region, using "npoint" points on each axis.

*  Parameters:
*     this
*        The PolyMap.
*     forward
*        If non-zero, then the forward PolyMap transformation is sampled.
*        Otherwise the inverse transformation is sampled.
*     table
*        Pointer to a previous table created by this function, which is
*        to be re-used, or NULL.
*     lbnd
*        An array holding the lower bounds of a rectangular region within
*        the PolyMap's input space (if "forward" is non-zero) or output
*        space (if "forward" is zero). The new polynomial will be
*        evaluated over this rectangle.
*     ubnd
*        An array holding the upper bounds of a rectangular region within
*        the PolyMap's input space (if "forward" is non-zero) or output
*        space (if "forward" is zero). The new polynomial will be
*        evaluated over this rectangle.
*     npoint
*        The number of points along each edge of the grid.
*     nsamp
*        Address of an int in which to return the total number of samples
*        in the returned table.
*     scales
*        Array in which to return the scaling factors for the four
*        columns of the returned table. Multiplying the returned table
*        values by the scale factor produces PolyMap input or output axis
*        values.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*        Pointer to an array of 4 pointers. Each of these pointers points
*        to an array of "nsamp" doubles, being the sampled values for y1,
*        y2, x1 or x2 in that order. Here (x1,x2) are the input values
*        for the sampled transformation (these are spaced on the regular
*        grid specified by lbnd, ubnd and npoint), and (y1,y2) are the
*        output positions produced by the sampled transformation. The
*        returned values are scaled so that each column has an RMS value
*        of 1.0. The scaling factors that convert scaled values into
*        original values are returned in "scales". The returned pointer
*        should be freed using astFreeDouble when no longer needed.

*/

/* Local Variables: */
   AstPointSet *ps1;
   AstPointSet *ps2;
   double **result;
   double *p0;
   double *p1;
   double *ptr1[ 2 ];
   double *ptr2[ 2 ];
   double delta1;
   double delta0;
   double rms;
   double sum;
   double val0;
   double val1;
   int i;
   int icol;
   int j;

/* Initialise returned value */
   result = table;
   *nsamp = 0;

/* Check inherited status */
   if( !astOK ) return result;

/* Ensure we have a table of the correct size. */
   *nsamp = npoint*npoint;
   if( !result ) result = astCalloc( 4, sizeof( double * ) );
   if( result ) {
      for( i = 0; i < 4; i++ ) {
         result[ i ] = astRealloc( result[ i ] , (*nsamp)*sizeof( double ) );
      }
   }

/* Work out the step sizes for the grid. */
   delta0 = ( ubnd[ 0 ] - lbnd[ 0 ] )/( npoint - 1 );
   delta1 = ( ubnd[ 1 ] - lbnd[ 1 ] )/( npoint - 1 );

/* Create a PointSet to hold the grid of input positions. Use columns 2
   and 3 of the table to hold the PointSet values. */
   ps1 = astPointSet( *nsamp, 2, " ", status );
   ptr1[ 0 ] = result[ 2 ];
   ptr1[ 1 ] = result[ 3 ];
   astSetPoints( ps1, ptr1 );

/* Create a PointSet to hold the grid of output positions. Use columns 0
   and 1 of the table to hold the PointSet values. */
   ps2 = astPointSet( *nsamp, 2, " ", status );
   ptr2[ 0 ] = result[ 0 ];
   ptr2[ 1 ] = result[ 1 ];
   astSetPoints( ps2, ptr2 );
   if( astOK ) {

/* Calculate the grid of input positions and store in the PointSet and
   therefore also in the returned table. Rounding error may cause the
   final point on each axis to be just over the upper bound, so we leave
   the final point out of the loop and set it explicitly to the upper bound
   afterwards. */
      val0 = lbnd[ 0 ];
      p0 = ptr1[ 0 ];
      p1 = ptr1[ 1 ];
      for( i = 0; i < npoint - 1; i++ ) {
         val1 = lbnd[ 1 ];
         for( j = 0; j < npoint-1; j++ ) {
             *(p0++) = val0;
             *(p1++) = val1;
             val1 += delta1;
         }
         *(p0++) = val0;
         *(p1++) = ubnd[ 1 ];
         val0 += delta0;
      }


      val1 = lbnd[ 1 ];
      for( j = 0; j < npoint-1; j++ ) {
          *(p0++) = ubnd[ 0 ];
          *(p1++) = val1;
          val1 += delta1;
      }
      *(p0++) = ubnd[ 0 ];
      *(p1++) = ubnd[ 1 ];


/* Transform the input grid to get the output grid. */
      (void) astTransform( this, ps1, forward, ps2 );

/* Scale each pair of columns in turn. Use the same scale factor for
   each axis in order to ensure an isotropic metric. */
      for( icol = 0; icol < 4; icol += 2 ) {

/* Find the RMS of the values in the two columns. */
         sum = 0.0;
         p0 = result[ icol ];
         p1 = p0 + (*nsamp);
         for( ; p0 < p1; p0++ ) sum += ( *p0 )*( *p0 );

         p0 = result[ icol + 1 ];
         p1 = p0 + (*nsamp);
         for( ; p0 < p1; p0++ ) sum += ( *p0 )*( *p0 );

         rms = sqrt( sum/(2*(*nsamp)) );

/* Divide the table values by the RMS. */
         p0 = result[ icol ];
         p1 = p0 + (*nsamp);
         for( ; p0 < p1; p0++ ) *p0 /= rms;

         p0 = result[ icol + 1 ];
         p1 = p0 + (*nsamp);
         for( ; p0 < p1; p0++ ) *p0 /= rms;

/* Return the RMS as the scale factor. */
         scales[ icol ] = rms;
         scales[ icol + 1 ] = rms;
      }
   }

/* Free resources */
   ps1 = astAnnul( ps1 );
   ps2 = astAnnul( ps2 );

/* If an error occurred, free the returned array. */
   if( !astOK ) result = astFreeDouble( result );

/* Return a pointer to the table. */
   return result;
}

static void SetAttrib( AstObject *this_object, const char *setting, int *status ) {
/*
*  Name:
*     SetAttrib

*  Purpose:
*     Set an attribute value for a PolyMap.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     void SetAttrib( AstObject *this, const char *setting )

*  Class Membership:
*     PolyMap member function (over-rides the astSetAttrib protected
*     method inherited from the Mapping class).

*  Description:
*     This function assigns an attribute value for a PolyMap, the
*     attribute and its value being specified by means of a string of
*     the form:
*
*        "attribute= value "
*
*     Here, "attribute" specifies the attribute name and should be in
*     lower case with no white space present. The value to the right
*     of the "=" should be a suitable textual representation of the
*     value to be assigned and this will be interpreted according to
*     the attribute's data type.  White space surrounding the value is
*     only significant for string attributes.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     setting
*        Pointer to a null-terminated string specifying the new attribute
*        value.
*/

/* Local Variables: */
   AstPolyMap *this;             /* Pointer to the PolyMap structure */
   double dval;                  /* Floating point attribute value */
   int ival;                     /* Integer attribute value */
   int len;                      /* Length of setting string */
   int nc;                       /* Number of characters read by astSscanf */

/* Check the global error status. */
   if ( !astOK ) return;

/* Obtain a pointer to the PolyMap structure. */
   this = (AstPolyMap *) this_object;

/* Obtain the length of the setting string. */
   len = (int) strlen( setting );

/* Test for each recognised attribute in turn, using "astSscanf" to parse
   the setting string and extract the attribute value (or an offset to
   it in the case of string values). In each case, use the value set
   in "nc" to check that the entire string was matched. Once a value
   has been obtained, use the appropriate method to set it. */

/* IterInverse. */
/* ------------ */
   if ( nc = 0,
        ( 1 == astSscanf( setting, "iterinverse= %d %n", &ival, &nc ) )
        && ( nc >= len ) ) {
      astSetIterInverse( this, ival );

/* NiterInverse. */
/* ------------- */
   } else if ( nc = 0,
        ( 1 == astSscanf( setting, "niterinverse= %d %n", &ival, &nc ) )
        && ( nc >= len ) ) {
      astSetNiterInverse( this, ival );

/* TolInverse. */
/* ----------- */
   } else if ( nc = 0,
        ( 1 == astSscanf( setting, "tolinverse= %lg %n", &dval, &nc ) )
        && ( nc >= len ) ) {
      astSetTolInverse( this, dval );

/* If the attribute is still not recognised, pass it on to the parent
   method for further interpretation. */
   } else {
      (*parent_setattrib)( this_object, setting, status );
   }
}

void astShowPoly_( AstPolyMap *this, int *status ){
/*
*  Name:
*     astShowPoly

*  Purpose:
*     Display a human readable representation of a PolyMap on standard
*     output.

*  Type:
*     Private function.

*  Synopsis:
*     void astShowPoly( AstPolyMap *this );

*  Description:
*     This function displays a human readable representation of the
*     original forward transformation of a PolyMap on standard output.

*  Parameters:
*     this
*        The PolyMap.

*/

/* Local Variables: */
   int nin;
   int nout;
   int inverted;
   int nco;
   int ico;
   int iout;
   int iin;
   double c;
   int p;

/* Check inherited status */
   if( !astOK ) return;

/* Temporarily clear the Invert attribute, if set, in the supplied PolyMap
   so that we know its forward transformation is defined by a set of
   coefficients rather than an iterative solution. We then also need to
   invert the ShiftMap temporarily and toggle the "before" value. */
   if( astGetInvert( this ) ){
      astClearInvert( this );
      inverted = 1;
   } else {
      inverted = 0;
   }

/* Get the number of inputs and outputs. */
   nin = astGetNin( this );
   nout = astGetNin( this );

/* Loop round each output. */
   for( iout = 0; iout < nout; iout++ ){
      printf("y%d = ", iout );

/* Loop round all the coefficients for the current output. */
      nco = this->ncoeff_f[ iout ];
      for( ico = 0; ico < nco; ico++ ){
         c = this->coeff_f[ iout ][ ico ];
         if( ico == 0 ){
            printf("%g", c );
         } else if( c > 0.0 ){
            printf("     + %g", c );
         } else {
            printf("     - %g", -c );
         }

         for( iin = 0; iin < nin; iin++ ){
            p = this->power_f[ iout ][ ico ][ iin ];
            if( p == 1 ){
               printf(".x%d", iin );
            } else if( p != 0 ){
               printf(".x%d^%d", iin, p );
            }
         }
         printf("\n");
      }
   }

/* Reinstate the original value of the Invert attribute in the supplied
   PolyMap. */
   if( inverted ) astInvert( this );
}

static void StoreArrays( AstPolyMap *this, int forward, int ncoeff,
                         const double *coeff, int *status ){
/*
*  Name:
*     StoreArrays

*  Purpose:
*     Store the dynamic arrays for a single transformation within a PolyMap

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     void StoreArrays( AstPolyMap *this, int forward, int ncoeff,
*                       const double *coeff, int *status )

*  Class Membership:
*     PolyMap initialiser.

*  Description:
*     This function sets up the arrays within a PolyMap structure that
*     describes either the forward or inverse transformation.

*  Parameters:
*     this
*        The PolyMap.
*     forward
*        If non-zero, replace the forward transformation. Otherwise,
*        replace the inverse transformation.
*     ncoeff
*        The number of non-zero coefficients necessary to define the
*        specified transformation of the PolyMap. If zero is supplied, the
*        transformation will be undefined.
*     coeff
*        An array containing "ncof*( 2 + nin )" elements. Each group
*	 of "2 + nin" adjacent elements describe a single coefficient of
*	 the transformation. Within each such group, the first
*	 element is the coefficient value; the next element is the
*	 integer index of the PolyMap output which uses the coefficient
*	 within its defining polynomial (the first output has index 1);
*	 the remaining elements of the group give the integer powers to
*	 use with each input coordinate value (powers must not be
*	 negative).
*     status
*        Pointer to inherited status.
*/

/* Local Variables: */
   const double *group;          /* Pointer to start of next coeff. description */
   int *pows;                    /* Pointer to powers for current coeff. */
   int gsize;                    /* Length of each coeff. description */
   int i;                        /* Loop count */
   int iin;                      /* Input index extracted from coeff. description */
   int iout;                     /* Output index extracted from coeff. description */
   int j;                        /* Loop count */
   int nin;                      /* Number of orignal inputs */
   int nout;                     /* Number of original outputs */

/* Check the global status. */
   if ( !astOK ) return;

/* Coefficient replacement invalidates both inverse caches. The affine
   guess can depend on either direction when no forward terms exist. */
   FreeJacobian( this, status );
   if( this->lintrunc ) this->lintrunc = astAnnul( this->lintrunc );

/* First Free any existing arrays. */
   FreeArrays( this, forward, status );

/* Get the number of inputs and outputs of the original uninverted PolyMap.
   Swap the transformation to be set if the PolyMap has been inverted. */
   if( astGetInvert( this ) ) {
      nout = astGetNin( this );
      nin = astGetNout( this );
      forward = !forward;
   } else {
      nin = astGetNin( this );
      nout = astGetNout( this );
   }

/* Now initialise the original forward transformation, if required. */
   if( forward && ncoeff > 0 ) {

/* Array for integer powers */
      pows = astMalloc( sizeof( int )*(size_t) nin );

/* Create the arrays decribing the forward transformation, initialising
   them to hold zeros. */
      this->ncoeff_f = astCalloc( sizeof( int ), (size_t) nout );
      this->mxpow_f = astCalloc( sizeof( int ), (size_t) nin );
      this->power_f = astCalloc( sizeof( int ** ), (size_t) nout );
      this->coeff_f = astCalloc( sizeof( double * ), (size_t) nout );
      if( astOK ) {

/* Loop over each group of input values that define a single coefficient. */
         group = coeff;
         gsize = 2 + nin;
         for( i = 0; i < ncoeff && astOK; i++, group += gsize ) {

/* Get the one-based index of the transformation output to which it
   refers. Check it is legal. */
            iout = floor( group[ 1 ] + 0.5 );
            if( iout < 1 || iout > nout ) {
               astError( AST__BADCI, "astInitPolyMap(%s): Forward "
                         "coefficient %d referred to an illegal output "
                         "coordinate %d.", status, astGetClass( this ), i + 1,
                         iout );
               astError( AST__BADCI, "This number should be in the "
                         "range 1 to %d.", status, nout );
               break;
            }

/* Get the power of each input axis used in this term. Check they are
   legal. */
            for( j = 0; j < nin; j++ ) {
               pows[ j ] = floor( group[ 2 + j ] + 0.5 );
               if( pows[ j ] < 0 ) {
                  astError( AST__BADPW, "astInitPolyMap(%s): Forward "
                            "coefficient %d has a negative power (%d) "
                            "for input coordinate %d.", status,
                            astGetClass( this ), i + 1, pows[ j ], j + 1 );
                  astError( AST__BADPW, "All powers should be zero or "
                            "positive." , status);
                  break;
               }
            }

/* Append the new coefficient to the arrays. */
            AddCoeff( nin, iout - 1, group[ 0 ], pows, this->ncoeff_f,
                      this->coeff_f, this->power_f, this->mxpow_f, status );
         }
      }

/* Free resources. */
      pows = astFree( pows );

   }

/* Now initialise the original inverse transformation, if required. */
   if( !forward && ncoeff > 0 ) {

/* Array for integer powers */
      pows = astMalloc( sizeof( int )*(size_t) nout );

/* Create the arrays decribing the inverse transformation, initialising
   them to hold zeros. */
      this->ncoeff_i = astCalloc( sizeof( int ), (size_t) nin );
      this->mxpow_i = astCalloc( sizeof( int ), (size_t) nout );
      this->power_i = astCalloc( sizeof( int ** ), (size_t) nin );
      this->coeff_i = astCalloc( sizeof( double * ), (size_t) nin );
      if( astOK ) {

/* Loop over each group of input values that define a single coefficient. */
         group = coeff;
         gsize = 2 + nout;
         for( i = 0; i < ncoeff && astOK; i++, group += gsize ) {

/* Get the one-based index of the transformation output (i.e. Mapping
   input) to which it refers. Check it is legal. */
            iin = floor( group[ 1 ] + 0.5 );
            if( iin < 1 || iin > nin ) {
               astError( AST__BADCI, "astInitPolyMap(%s): Inverse "
                         "coefficient %d referred to an illegal input "
                         "coordinate %d.", status, astGetClass( this ),
                         i + 1, iin );
               astError( AST__BADCI, "This number should be in the "
                         "range 1 to %d.", status, nin );
               break;
            }

/* Get the power of each output axis used in this term. Check they are
   legal. */
            for( j = 0; j < nout; j++ ) {
               pows[ j ] = floor( group[ 2 + j ] + 0.5 );
               if( pows[ j ] < 0 ) {
                  astError( AST__BADPW, "astInitPolyMap(%s): Inverse "
                            "coefficient %d has a negative power (%d) "
                            "for output coordinate %d.", status,
                            astGetClass( this ), i + 1, pows[ j ], j + 1 );
                  astError( AST__BADPW, "All powers should be zero or "
                            "positive." , status);
                  break;
               }
            }

/* Append the new coefficient to the arrays. */
            AddCoeff( nout, iin - 1, group[ 0 ], pows, this->ncoeff_i,
                      this->coeff_i, this->power_i, this->mxpow_i, status );
         }
      }

/* Free resources. */
      pows = astFree( pows );
   }
}

static int TestAttrib( AstObject *this_object, const char *attrib, int *status ) {
/*
*  Name:
*     TestAttrib

*  Purpose:
*     Test if a specified attribute value is set for a PolyMap.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     int TestAttrib( AstObject *this, const char *attrib, int *status )

*  Class Membership:
*     PolyMap member function (over-rides the astTestAttrib protected
*     method inherited from the Mapping class).

*  Description:
*     This function returns a boolean result (0 or 1) to indicate whether
*     a value has been set for one of a PolyMap's attributes.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     attrib
*        Pointer to a null-terminated string specifying the attribute
*        name.  This should be in lower case with no surrounding white
*        space.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     One if a value has been set, otherwise zero.

*  Notes:
*     - A value of zero will be returned if this function is invoked
*     with the global status set, or if it should fail for any reason.
*/

/* Local Variables: */
   AstPolyMap *this;             /* Pointer to the PolyMap structure */
   int result;                   /* Result value to return */

/* Initialise. */
   result = 0;

/* Check the global error status. */
   if ( !astOK ) return result;

/* Obtain a pointer to the PolyMap structure. */
   this = (AstPolyMap *) this_object;

/* Check the attribute name and test the appropriate attribute. */

/* IterInverse. */
/* ------------ */
   if ( !strcmp( attrib, "iterinverse" ) ) {
      result = astTestIterInverse( this );

/* NiterInverse. */
/* ------------- */
   } else if ( !strcmp( attrib, "niterinverse" ) ) {
      result = astTestNiterInverse( this );

/* TolInverse. */
/* ----------- */
   } else if ( !strcmp( attrib, "tolinverse" ) ) {
      result = astTestTolInverse( this );

/* If the attribute is still not recognised, pass it on to the parent
   method for further interpretation. */
   } else {
      result = (*parent_testattrib)( this_object, attrib, status );
   }

/* Return the result, */
   return result;
}

static void TransformLoopScalar( AstPolyMap *this, int forward, int start,
                                 int npoint, int ncoord_in, int ncoord_out,
                                 double **work, double **ptr_in,
                                 double **ptr_out, int *status ) {
/*
*  Name:
*     TransformLoopScalar

*  Purpose:
*     Evaluate the polynomials of a PolyMap one point at a time.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     void TransformLoopScalar( AstPolyMap *this, int forward, int start,
*                               int npoint, int ncoord_in, int ncoord_out,
*                               double **work, double **ptr_in,
*                               double **ptr_out, int *status )

*  Class Membership:
*     PolyMap member function.

*  Description:
*     This function evaluates one of the original transformations of a
*     PolyMap at each of a range of points in turn, forming the powers of
*     the inputs of a point and then every term of every output before
*     moving on to the next point. An output is AST__BAD if any of its
*     coefficients is bad, or if any of its terms uses a non-zero power of
*     a bad input value. A term that uses the zero power of an input does
*     not depend on that input, so an output whose terms all use the zero
*     power of a bad input stays good.
*
*     It is used for small numbers of points, for classes that over-ride
*     astPolyPowers while inheriting astPolyPowersBlock from the base
*     PolyMap class, when an output array is also an input array, and by
*     TransformLoopBlocked for the points it cannot handle.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     forward
*        Non-zero to evaluate the original forward transformation, zero to
*        evaluate the original inverse transformation. The Invert attribute
*        of the PolyMap is ignored.
*     start
*        The zero-based index within the "ptr_in" and "ptr_out" arrays of
*        the first point to transform.
*     npoint
*        The number of points to transform.
*     ncoord_in
*        The number of inputs of the transformation being evaluated.
*     ncoord_out
*        The number of outputs of the transformation being evaluated.
*     work
*        An array of "ncoord_in" pointers, each pointing to an array of at
*        least "max(2,mxpow+1)" doubles, where "mxpow" is the highest power
*        used of the corresponding input, to be used as workspace for the
*        powers of the input values. If NULL, the workspace is allocated
*        and freed within this function.
*     ptr_in
*        An array of "ncoord_in" pointers, each pointing to an array of
*        at least "start+npoint" input values.
*     ptr_out
*        An array of "ncoord_out" pointers, each pointing to an array of
*        at least "start+npoint" elements to receive the output values.
*     status
*        Pointer to the inherited status variable.
*/

/* Local Variables: */
   double **coeff;               /* Pointer to coefficient value arrays */
   double *outcof;               /* Pointer to next coefficient value */
   int ***power;                 /* Pointer to coefficient power arrays */
   int **outpow;                 /* Pointer to next set of axis powers */
   int *mxpow;                   /* Pointer to max used power for each input */
   int *ncoeff;                  /* Pointer to no. of coefficients */
   int ico;                      /* Coefficient index */
   int in_coord;                 /* Index of input coordinate */
   int allgood;                  /* Are the powers of every input good? */
   int coeffgood;                /* Is every coefficient good? */
   int good;                     /* Is the output value good? */
   int nc;                       /* No. of coefficients in polynomial */
   int out_coord;                /* Index of output coordinate */
   int own_work;                 /* Was the workspace allocated here? */
   int point;                    /* Loop counter for points */
   int pow;                      /* Next axis power */

/* Check the global error status. */
   if ( !astOK ) return;

/* Get pointers to the arrays holding the required coefficient values and
   powers, according to the direction of mapping required. */
   if ( forward ) {
      ncoeff = this->ncoeff_f;
      coeff = this->coeff_f;
      power = this->power_f;
      mxpow = this->mxpow_f;
   } else {
      ncoeff = this->ncoeff_i;
      coeff = this->coeff_i;
      power = this->power_i;
      mxpow = this->mxpow_i;
   }

/* If no workspace was supplied, allocate memory to hold the required
   powers of the input axis values. */
   own_work = ( work == NULL );
   if( own_work ) {
      work = astMalloc( sizeof( double * )*(size_t) ncoord_in );
      if( work ) {
         for( in_coord = 0; in_coord < ncoord_in; in_coord++ ) {
            work[ in_coord ] = astMalloc( sizeof( double )*
                              (size_t) ( astMAX( 2, mxpow[ in_coord ] + 1 ) ) );
         }
      }
   }

/* Perform coordinate arithmetic. */
/* ------------------------------ */
   if ( astOK ) {

/* Bad coefficients are rare, so find out now whether there are any, to save
   looking for them at every point. */
      coeffgood = 1;
      for( out_coord = 0; out_coord < ncoord_out; out_coord++ ) {
         for( ico = 0; ico < ncoeff[ out_coord ]; ico++ ) {
            if( coeff[ out_coord ][ ico ] == AST__BAD ) coeffgood = 0;
         }
      }

/* Loop to apply the polynomial to each point in turn.*/
      for ( point = start; point < start + npoint; point++ ) {

/* Find the required powers of the input axis values and store them
   in the work array. Note, using a virtual method here slows the PolyMap
   Transform function down by about 5%, compared to doing the equivalent
   calculations in-line. But we need some way to allow the ChebyMap class
   to over-ride the calculation of the powers, so we must do something
   like this. If the 5% slow-down is too much, it can be reduced down to
   about 2% by replacing the invocation of the astPolyPowers_ interface
   function with a direct call to the implementation function itself.
   This involves replacing the astPolyPowers call below with this:

   (**astMEMBER(this,PolyMap,PolyPowers))( this, work, ncoord_in,
                                           mxpow, ptr_in, point, forward,
                                           status );

   The above could be wrapped up in an alternative implementation of the
   astPolyPowers macro, so that it looks the same as the existing code.
   In fact, this scheme could be more widely used to speed up invocation
   of virtual functions within AST. The disadvantage is that the interface
   functions for some virtual methods includes some extra processing,
   over and above simply invoking the implementation function.

   Of course the other way to get rid of the 5% slow down, is to
   revert to using in-line code below, and then replicate this entire
   function in the ChebyMap class, making suitable changes to use
   Chebyshev functions in place of simple powers. But that is bad
   structuring... */
         astPolyPowers( this, work, ncoord_in, mxpow, ptr_in, point,
                        forward );

/* Are the powers of every input good? astPolyPowers stores a bad value
   for every power, from the first up, of an input that is bad, or that a
   ChebyMap finds outside its box, so the first power tells. An input of
   which no term uses a power has no first power to test, and does not
   matter. */
         allgood = 1;
         for( in_coord = 0; in_coord < ncoord_in; in_coord++ ) {
            if( mxpow[ in_coord ] > 0 && work[ in_coord ][ 1 ] == AST__BAD ) {
               allgood = 0;
               break;
            }
         }

/* Loop round each output. It is bad if any of its coefficients is bad, or if
   any of its terms uses a non-zero power of a bad input. */
         for( out_coord = 0; out_coord < ncoord_out; out_coord++ ) {
            nc = ncoeff[ out_coord ];
            good = 1;
            if( !allgood || !coeffgood ) {
               outcof = coeff[ out_coord ];
               outpow = power[ out_coord ];
               for( ico = 0; ico < nc && good; ico++, outcof++, outpow++ ) {
                  if( *outcof == AST__BAD ) good = 0;
                  for( in_coord = 0; in_coord < ncoord_in; in_coord++ ) {
                     pow = (*outpow)[ in_coord ];
                     if( pow > 0 && work[ in_coord ][ pow ] == AST__BAD ) {
                        good = 0;
                     }
                  }
               }
            }

/* If it is good, add up its terms. */
            ptr_out[ out_coord ][ point ] = !good ? AST__BAD :
                        astVpolySum1( ncoord_in, nc, coeff[ out_coord ],
                                      power[ out_coord ], work );
         }
      }
   }

/* Free any workspace allocated here. */
   if( own_work && work ) {
      for( in_coord = 0; in_coord < ncoord_in; in_coord++ ) {
         work[ in_coord ] = astFree( work[ in_coord ] );
      }
      work = astFree( work );
   }
}

static void TransformLoopBlocked( AstPolyMap *this, int forward, int npoint,
                                  int ncoord_in, int ncoord_out,
                                  double **ptr_in, double **ptr_out,
                                  int *status ) {
/*
*  Name:
*     TransformLoopBlocked

*  Purpose:
*     Evaluate the polynomials of a PolyMap over blocks of points.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     void TransformLoopBlocked( AstPolyMap *this, int forward, int npoint,
*                                int ncoord_in, int ncoord_out,
*                                double **ptr_in, double **ptr_out,
*                                int *status )

*  Class Membership:
*     PolyMap member function.

*  Description:
*     This function evaluates one of the original transformations of a
*     PolyMap at a set of points, taking the points in blocks of
*     POLYMAP_BLOCK_POINTS with the loop over points innermost. For each
*     block it first forms each power of each input at every point of the
*     block, then for each output adds each term across the block (see
*     vpoly.c). The arithmetic at each point is the same as that of
*     TransformLoopScalar in the same order, so the results are identical,
*     but the innermost loops are loops over independent points that the
*     compiler can vectorise, and the block's rows of powers stay in cache
*     while the terms are accumulated.
*
*     The rows of powers are formed by the astPolyPowersBlock method, which
*     also flags the points whose rows cannot be used: in the base PolyMap
*     class a point with a bad input value, whose rows hold zero in place of
*     the powers of that input. After each block every flagged point is
*     evaluated again by TransformLoopScalar, which applies the rules for
*     bad values and whatever rules a sub-class applies to a point it cannot
*     evaluate in a block. If every point of a block is flagged, its terms
*     are not added up at all, and one call of TransformLoopScalar evaluates
*     the whole block. The re-evaluation of a point reads its inputs after
*     the block's outputs have been written, so this function must not be
*     used when an output array is also an input array.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     forward
*        Non-zero to evaluate the original forward transformation, zero to
*        evaluate the original inverse transformation. The Invert attribute
*        of the PolyMap is ignored.
*     npoint
*        The number of points to transform.
*     ncoord_in
*        The number of inputs of the transformation being evaluated.
*     ncoord_out
*        The number of outputs of the transformation being evaluated.
*     ptr_in
*        An array of "ncoord_in" pointers, each pointing to an array of
*        "npoint" input values.
*     ptr_out
*        An array of "ncoord_out" pointers, each pointing to an array of
*        "npoint" elements to receive the output values.
*     status
*        Pointer to the inherited status variable.
*/

/* Local Variables: */
   double **coeff;               /* Pointer to coefficient value arrays */
   double **rows;                /* Zero-power row of each input */
   double **work;                /* Per-point workspace for flagged points */
   double *buf;                  /* Memory for the rows of powers */
   double *first;                /* Aligned start of the first row */
   double *pout;                 /* Output values for the current block */
   double *wp;                   /* Zero-power row of the current input */
   int ***power;                 /* Pointer to coefficient power arrays */
   int *mxpow;                   /* Pointer to max used power for each input */
   int *ncoeff;                  /* Pointer to no. of coefficients */
   int *redo;                    /* Points to evaluate again one at a time */
   int nredo;                    /* Number of such points in the block */
   int *row0;                    /* Index of the zero-power row of each input */
   int blen;                     /* Number of points in a full block */
   int ico;                      /* Coefficient index */
   int in_coord;                 /* Index of input coordinate */
   int n;                        /* Number of points in the current block */
   int nc;                       /* No. of coefficients in polynomial */
   int nrows;                    /* Total number of rows of powers */
   int out_coord;                /* Index of output coordinate */
   int point;                    /* Index of point within the block */
   int start;                    /* Index of the first point in the block */

/* Check the global error status. */
   if ( !astOK ) return;

/* Get pointers to the arrays holding the required coefficient values and
   powers, according to the direction of mapping required. */
   if ( forward ) {
      ncoeff = this->ncoeff_f;
      coeff = this->coeff_f;
      power = this->power_f;
      mxpow = this->mxpow_f;
   } else {
      ncoeff = this->ncoeff_i;
      coeff = this->coeff_i;
      power = this->power_i;
      mxpow = this->mxpow_i;
   }

/* Each input needs a row for each power from zero up to the highest power
   used of it, and at least two rows, since astPolyPowersBlock may form the
   first power of an input that no term uses. Record where the rows of each
   input start. */
   nrows = 0;
   row0 = astMalloc( sizeof( int )*(size_t) ncoord_in );
   if( astOK ) {
      for( in_coord = 0; in_coord < ncoord_in; in_coord++ ) {
         row0[ in_coord ] = nrows;
         nrows += astMAX( 2, mxpow[ in_coord ] + 1 );
      }
   }

/* Allocate the rows of powers as one block of memory, with a pointer to the
   zero-power row of each input and a flag for each point of a block. There
   is room to start the first row at a multiple of POLYMAP_ALIGN bytes. The
   per-point workspace is only needed if a point must be evaluated again, so
   it is allocated when the first such point is found. */
   blen = astMIN( POLYMAP_BLOCK_POINTS, npoint );
   buf = astMalloc( sizeof( double )*(size_t) nrows*(size_t) blen +
                    POLYMAP_ALIGN );
   rows = astMalloc( sizeof( double * )*(size_t) ncoord_in );
   redo = astMalloc( sizeof( int )*(size_t) blen );
   work = NULL;

   if( astOK ) {
      first = buf + ( ( POLYMAP_ALIGN - (uintptr_t) buf % POLYMAP_ALIGN ) %
                      POLYMAP_ALIGN )/sizeof( double );

/* The zero-power row of every input is 1.0 at every point, and is the same
   for every block. Fill the rows once. */
      for( in_coord = 0; in_coord < ncoord_in; in_coord++ ) {
         rows[ in_coord ] = first + (size_t) row0[ in_coord ]*(size_t) blen;
         wp = rows[ in_coord ];
         for( point = 0; point < blen; point++ ) wp[ point ] = 1.0;
      }

/* Process the points in blocks. */
      for( start = 0; start < npoint; start += blen ) {
         n = astMIN( blen, npoint - start );

/* Form each power of each input at every point of the block, and flag the
   points that must be evaluated again one at a time. */
         nredo = astPolyPowersBlock( this, rows, blen, ncoord_in, mxpow,
                                     ptr_in, start, n, forward, redo );

/* Allocate the per-point workspace if this is the first block with such a
   point. */
         if( nredo && !work ) {
            work = astCalloc( (size_t) ncoord_in, sizeof( double * ) );
            for( in_coord = 0; astOK && in_coord < ncoord_in; in_coord++ ) {
               work[ in_coord ] = astMalloc( sizeof( double )*
                               (size_t) ( astMAX( 2, mxpow[ in_coord ] + 1 ) ) );
            }
            if( !astOK ) break;
         }

/* If every point is flagged, as happens over a large area of bad positions,
   none of the sums formed below would be used. Evaluate the whole block
   point by point instead. */
         if( nredo == n ) {
            TransformLoopScalar( this, forward, start, n, ncoord_in,
                                 ncoord_out, work, ptr_in, ptr_out, status );
            continue;
         }

/* For each output, add up the terms of its polynomial across the block. A
   bad coefficient makes the output bad at every point, as in
   TransformLoopScalar. */
         for( out_coord = 0; out_coord < ncoord_out; out_coord++ ) {
            pout = ptr_out[ out_coord ] + start;
            nc = ncoeff[ out_coord ];
            for( ico = 0; ico < nc; ico++ ) {
               if( coeff[ out_coord ][ ico ] == AST__BAD ) break;
            }
            if( ico < nc ) {
               for( point = 0; point < n; point++ ) pout[ point ] = AST__BAD;
            } else {
               astVpolySum( n, ncoord_in, nc, coeff[ out_coord ],
                            power[ out_coord ], rows, blen, pout );
            }
         }

/* The outputs stored above for a point that astPolyPowersBlock flagged are
   meaningless: its rows hold zero in place of the powers of a bad input
   value, or a sub-class could not form them in a block. Evaluate each such
   point again, point by point, which applies the rules for bad inputs and
   coefficients. The usual block has no flagged point and is not scanned. */
         for( point = 0; nredo && point < n; point++ ) {
            if( redo[ point ] ) {
               TransformLoopScalar( this, forward, start + point, 1,
                                    ncoord_in, ncoord_out, work, ptr_in,
                                    ptr_out, status );
            }
         }
      }
   }

/* Free resources. */
   if( work ) {
      for( in_coord = 0; in_coord < ncoord_in; in_coord++ ) {
         work[ in_coord ] = astFree( work[ in_coord ] );
      }
      work = astFree( work );
   }
   buf = astFree( buf );
   rows = astFree( rows );
   redo = astFree( redo );
   row0 = astFree( row0 );
}

static AstPointSet *Transform( AstMapping *this, AstPointSet *in,
                               int forward, AstPointSet *out, int *status ) {
/*
*  Name:
*     Transform

*  Purpose:
*     Apply a PolyMap to transform a set of points.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     AstPointSet *Transform( AstMapping *this, AstPointSet *in,
*                             int forward, AstPointSet *out, int *status )

*  Class Membership:
*     PolyMap member function (over-rides the astTransform protected
*     method inherited from the Mapping class).

*  Description:
*     This function takes a PolyMap and a set of points encapsulated in a
*     PointSet and transforms the points. It validates the arguments,
*     creates the output PointSet if necessary and handles the iterative
*     inverse, then evaluates the polynomials with TransformLoopBlocked
*     or, for small numbers of points, for a subclass whose powers are not
*     plain powers of the inputs, or when an output array is also an input
*     array, with TransformLoopScalar.

*  Parameters:
*     this
*        Pointer to the PolyMap.
*     in
*        Pointer to the PointSet holding the input coordinate data.
*     forward
*        A non-zero value indicates that the forward coordinate transformation
*        should be applied, while a zero value requests the inverse
*        transformation.
*     out
*        Pointer to a PointSet which will hold the transformed (output)
*        coordinate values. A NULL value may also be given, in which case a
*        new PointSet will be created by this function.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     Pointer to the output (possibly new) PointSet.

*  Notes:
*     -  A null pointer will be returned if this function is invoked with the
*     global error status set, or if it should fail for any reason.
*     -  The number of coordinate values per point in the input PointSet must
*     match the number of columns in the PolyMap being applied.
*     -  The number of coordinate values per point in the output PointSet will
*     equal the number of rows in the PolyMap being applied.
*     -  If an output PointSet is supplied, it must have space for sufficient
*     number of points and coordinate values per point to accommodate the
*     result. Any excess space will be ignored.
*/

/* Local Variables: */
   AstPointSet *result;          /* Pointer to output PointSet */
   AstPolyMap *map;              /* Pointer to PolyMap to be applied */
   AstPolyMapVtab *vtab;         /* Pointer to the virtual function table */
   double **ptr_in;              /* Pointer to input coordinate data */
   double **ptr_out;             /* Pointer to output coordinate data */
   int blocked;                  /* Use the blocked loop? */
   int in_coord;                 /* Index of input coordinate */
   int ncoord_in;                /* Number of coordinates per input point */
   int ncoord_out;               /* Number of coordinates per output point */
   int npoint;                   /* Number of points */
   int out_coord;                /* Index of output coordinate */

/* Check the global error status. */
   if ( !astOK ) return NULL;

/* Obtain a pointer to the PolyMap. */
   map = (AstPolyMap *) this;

/* Apply the parent mapping using the stored pointer to the Transform member
   function inherited from the parent Mapping class. This function validates
   all arguments and generates an output PointSet if necessary, but does not
   actually transform any coordinate values. */
   result = (*parent_transform)( this, in, forward, out, status );

/* Determine whether to apply the original forward or inverse mapping,
   according to the direction specified and whether the mapping has been
   inverted. */
   if ( astGetInvert( map ) ) forward = !forward;

/* We will now extend the parent astTransform method by performing the
   calculations needed to generate the output coordinate values. */

/* If we are using the original inverse transformatiom, and the IterInverse
   attribute is non-zero, use an iterative inverse algorithm rather than any
   inverse transformation defined within the PolyMap. */
   if( !forward && astGetIterInverse(map) ) {
      InverseBatches( map, in, result, status );

/* Otherwise, determine the numbers of points and coordinates per point from
   the input and output PointSets and obtain pointers for accessing the input
   and output coordinate values. */
   } else {
      ncoord_in = astGetNcoord( in );
      ncoord_out = astGetNcoord( result );
      npoint = astGetNpoint( in );
      ptr_in = astGetPoints( in );
      ptr_out = astGetPoints( result );

/* Use the blocked loop if there are enough points for it to be faster, if
   the powers can be formed for a block (only a class that over-rides
   astPolyPowers while inheriting astPolyPowersBlock from the base PolyMap
   class itself is sent to the per-point loop; a class that over-rides
   either method must over-ride both, so the two loops agree), and if no
   output array is also an input array (the blocked loop reads the inputs
   of a block after writing its outputs). */
      if( astOK ) {
         vtab = (AstPolyMapVtab *) astVTAB( this );
         blocked = ( npoint >= POLYMAP_BLOCK_MIN ) &&
                   ( vtab->PolyPowers == PolyPowers ||
                     vtab->PolyPowersBlock != PolyPowersBlock );
         for( in_coord = 0; blocked && in_coord < ncoord_in; in_coord++ ) {
            for( out_coord = 0; out_coord < ncoord_out; out_coord++ ) {
               if( ptr_in[ in_coord ] == ptr_out[ out_coord ] ) blocked = 0;
            }
         }

/* Perform coordinate arithmetic. */
         if( blocked ) {
            TransformLoopBlocked( map, forward, npoint, ncoord_in, ncoord_out,
                                  ptr_in, ptr_out, status );
         } else {
            TransformLoopScalar( map, forward, 0, npoint, ncoord_in,
                                 ncoord_out, NULL, ptr_in, ptr_out, status );
         }
      }
   }

/* Return a pointer to the output PointSet. */
   return result;
}

/* Functions which access class attributes. */
/* ---------------------------------------- */
/* Implement member functions to access the attributes associated with
   this class using the macros defined for this purpose in the
   "object.h" file. For a description of each attribute, see the class
   interface (in the associated .h file). */

/*
*att++
*  Name:
*     IterInverse

*  Purpose:
*     Provide an iterative inverse transformation?

*  Type:
*     Public attribute.

*  Synopsis:
*     Integer (boolean).

*  Description:
*     This attribute indicates whether the original inverse transformation
*     of the PolyMap should be implemented via an iterative Newton-Raphson
*     approximation that uses the forward transformation to transform
*     candidate input positions until an output position is found which
*     is close to the required output position. By default, an iterative
*     inverse is provided if, and only if, a forward polynomial but no
*     inverse polynomial was supplied when the PolyMap was constructed and
*     the PolyMap has equal numbers of inputs and outputs (an iterative
*     inverse cannot be used otherwise).
*
*     Note, the term "inverse transformation" here refers to the inverse
*     transformation of the original PolyMap, ignoring any subsequent
*     inversions. Also, "input" and "output" refer to the inputs and
*     outputs of the original PolyMap.

*     The NiterInverse and TolInverse attributes provide parameters that
*     control the behaviour of the inverse approximation method.
*
*     The iterative inverse returns AST__BAD axis values at positions
*     for which the inverse transformation is undefined. For instance,
*     if the forward transformation is y = x*x, the iterative inverse
*     will return x = AST__BAD at y = -1. If the inverse transformation
*     is multiply defined, the position returned by the iterative inverse
*     will be the position of the solution that is closest to the
*     supplied position. For instance, using the above example, y = x*x,
*     the iterative inverse will return x = +2 at y = 4, because x = +2
*     is the closest solution to 4 (the other solution is x = -2).

*  Applicability:
*     PolyMap
*        All PolyMaps have this attribute.
*     ChebyMap
*        For a Chebyshev forward series, the algorithm starts from an
*        affine approximation at the domain midpoint and backtracks steps
*        within the forward bounding box. Both the residual and the
*        estimated input correction must satisfy TolInverse. Invalid or
*        unsolved positions, including those that exhaust NiterInverse,
*        are returned as AST__BAD. This does not set the AST error status
*        or prevent other positions in the same batch from being solved.
*        An exact solution can be returned even at a singular point.
*
*        If several solutions exist, the returned solution depends on the
*        initial guess; there is no guarantee of finding the closest one
*        or of finding every possible solution. In particular, a forward
*        series with no odd terms is symmetric about the centre of its
*        box, so every output it reaches has a pair of mirror-image
*        solutions; the one above the centre is returned. TranInverse indicates
*        availability of the algorithm, not convergence at every position.
*        A legacy ChebyMap whose forward coefficients describe an ordinary
*        polynomial uses the unbounded PolyMap algorithm instead.

*  Notes:
*     - The transformation replaced by the iterative algorithm is the
*     transformation from the original PolyMap output space to the
*     original PolyMap input space (i.e. the input and output spaces as
*     defined by the arguments of the PolyMap constructor). This is still
*     the case even if the PolyMap has subsequently been inverted. In
*     other words if a PolyMap is created and then inverted, setting
*     the IterInverse to a non-zero value will replace the forward
*     transformation of the inverted PolyMap (i.e. the inverse
*     transformation of the original PolyMap). It is not possible to
*     replace the other transformation (i.e. from the original PolyMap
*     input space to the original PolyMap output space) with an iterative
*     algorithm.
*     - If a PolyMap that has an iterative inverse transformation is
*     subsequently inverted, the inverted PolyMap will have an iterative
*     forward transformation.
*     - An iterative inverse can only be used if the PolyMap has equal
*     numbers of inputs and outputs, as given by the Nin and Nout
*     attributes, and a forward polynomial was supplied when it was
*     constructed. An error will be reported if IterInverse is set non-zero
*     for a PolyMap that does not meet these requirements.

*att--
*/
astMAKE_CLEAR1(PolyMap,IterInverse,iterinverse,(astClearIsSimple(this),-INT_MAX))
astMAKE_GET(PolyMap,IterInverse,int,0,( ( this->iterinverse == -INT_MAX ) ?
                                          ( this->ncoeff_i == 0 &&
                                            this->ncoeff_f != 0 &&
                                            astGetNin( this ) == astGetNout( this ) ) :
                                          this->iterinverse ))
astMAKE_SET1(PolyMap,IterInverse,int,iterinverse,
  ((((astGetNin(this)==astGetNout(this))&&this->ncoeff_f)||!value)?
  (( (value?1:0) != this->iterinverse ) ? astClearIsSimple(this) : (void)0,(value?1:0)):
  (astError(AST__ATTIN,"astSetIterInverse(%s): "
  "Cannot use an iterative inverse because the %s %s.", status,
  astGetClass(this),astGetClass(this),
  this->ncoeff_f?"has unequal numbers of inputs and outputs":
                 "was created without a forward transformation"),
  this->iterinverse)))
astMAKE_TEST(PolyMap,IterInverse,( this->iterinverse != -INT_MAX ))

/* NiterInverse. */
/* --------- */
/*
*att++
*  Name:
*     NiterInverse

*  Purpose:
*     Maximum number of iterations for the iterative inverse transformation.

*  Type:
*     Public attribute.

*  Synopsis:
*     Integer.

*  Description:
*     This attribute controls the iterative inverse transformation
*     used if the IterInverse attribute is non-zero.
*
*     Its value gives the maximum number of iterations of the
*     Newton-Raphson algorithm to be used for each transformed position.
*     The default value is 4. See also attribute TolInverse. An error
*     is reported if a negative value is supplied.

*  Applicability:
*     PolyMap
*        All PolyMaps have this attribute.

*     ChebyMap
*        For a Chebyshev forward series, this is the maximum number of
*        Newton updates. Each update may backtrack to reduce the residual.
*        The final candidate is checked after the last update. A value of
*        zero checks only the initial guess. The default is ten. Stronger
*        distortions may require more iterations. An unsolved position is
*        returned as AST__BAD.

*att--
*/
astMAKE_CLEAR1(PolyMap,NiterInverse,niterinverse,(astClearIsSimple(this),-INT_MAX))
astMAKE_GET(PolyMap,NiterInverse,int,0,( this->niterinverse == -INT_MAX ? 4 : this->niterinverse))
astMAKE_SET1(PolyMap,NiterInverse,int,niterinverse,(
            ( value < 0 ) ?
            ( astError( AST__ATTIN, "astSetNiterInverse(%s): Invalid value %d "
                        "supplied for NiterInverse (must be zero or positive).",
                        status, astGetClass(this), value ), this->niterinverse ) :
            ( ( value != this->niterinverse ) ? astClearIsSimple(this) : (void)0,
              value ) ))
astMAKE_TEST(PolyMap,NiterInverse,( this->niterinverse != -INT_MAX ))

/* TolInverse. */
/* ----------- */
/*
*att++
*  Name:
*     TolInverse

*  Purpose:
*     Target relative error for the iterative inverse transformation.

*  Type:
*     Public attribute.

*  Synopsis:
*     Floating point.

*  Description:
*     This attribute controls the iterative inverse transformation
*     used if the IterInverse attribute is non-zero.
*
*     Its value gives the target relative error in the axis values of
*     each transformed position. Further iterations will be performed
*     until the target relative error is reached, or the maximum number
*     of iterations given by attribute NiterInverse is reached.

*     The default value is 1.0E-6. An error is reported if the value is
*     not positive and finite.

*  Applicability:
*     PolyMap
*        All PolyMaps have this attribute.
*     ChebyMap
*        For a Chebyshev forward series, the tolerance is a positive
*        fraction of each original input domain's half-width, rather than
*        a fraction of the coordinate value. This avoids dependence on
*        the location of the coordinate origin. Each Newton correction
*        divided by its axis half-width must be no larger than this value.
*        The forward residual is also checked, scaling each output by
*        the sum of the absolute Jacobian elements multiplied by their
*        respective input half-widths. An exact zero residual is accepted
*        even if the Jacobian is singular. This is a local convergence
*        criterion, not a guarantee of a global inverse or an error bound
*        for an ill-conditioned transformation.
*att--
*/
astMAKE_CLEAR1(PolyMap,TolInverse,tolinverse,(astClearIsSimple(this),AST__BAD))
astMAKE_GET(PolyMap,TolInverse,double,0.0,( this->tolinverse == AST__BAD ? 1.0E-6 : this->tolinverse))
astMAKE_SET1(PolyMap,TolInverse,double,tolinverse,(
            ( !isfinite( value ) || value <= 0.0 ) ?
            ( astError( AST__ATTIN, "astSetTolInverse(%s): Invalid value %g "
                        "supplied for TolInverse (must be positive and finite).",
                        status, astGetClass(this), value ), this->tolinverse ) :
            ( ( value != this->tolinverse ) ? astClearIsSimple(this) : (void)0,
              value ) ))
astMAKE_TEST(PolyMap,TolInverse,( this->tolinverse != AST__BAD ))

/* Copy constructor. */
/* ----------------- */
static void Copy( const AstObject *objin, AstObject *objout, int *status ) {
/*
*  Name:
*     Copy

*  Purpose:
*     Copy constructor for PolyMap objects.

*  Type:
*     Private function.

*  Synopsis:
*     void Copy( const AstObject *objin, AstObject *objout, int *status )

*  Description:
*     This function implements the copy constructor for PolyMap objects.

*  Parameters:
*     objin
*        Pointer to the object to be copied.
*     objout
*        Pointer to the object being constructed.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     void

*  Notes:
*     -  This constructor makes a deep copy, including a copy of the
*     coefficients associated with the input PolyMap.
*/


/* Local Variables: */
   AstPolyMap *in;               /* Pointer to input PolyMap */
   AstPolyMap *out;              /* Pointer to output PolyMap */
   int nin;                      /* No. of input coordinates */
   int nout;                     /* No. of output coordinates */

/* Check the global error status. */
   if ( !astOK ) return;

/* Obtain pointers to the input and output PolyMaps. */
   in = (AstPolyMap *) objin;
   out = (AstPolyMap *) objout;

/* Nullify the pointers stored in the output object since these will
   currently be pointing at the input data (since the output is a simple
   byte-for-byte copy of the input). Otherwise, the input data could be
   freed by accidient if the output object is deleted due to an error
   occuring in this function. */
   out->ncoeff_f = NULL;
   out->power_f = NULL;
   out->coeff_f = NULL;
   out->mxpow_f = NULL;

   out->ncoeff_i = NULL;
   out->power_i = NULL;
   out->coeff_i = NULL;
   out->mxpow_i = NULL;

   out->jacobian = NULL;
   out->lintrunc = NULL;

/* Get the number of inputs and outputs of the uninverted Mapping. */
   nin = ( (AstMapping *) in )->nin;
   nout = ( (AstMapping *) in )->nout;

/* Copy the arrays of the forward transformation of the uninverted Mapping. */
   if( in->ncoeff_f ) {
      CopyArrays( nin, nout, in->ncoeff_f, in->coeff_f, in->power_f, in->mxpow_f,
                  &(out->ncoeff_f), &(out->coeff_f), &(out->power_f), &(out->mxpow_f),
                  status );
   }

/* Do the same for the inverse transformation. */
   if( in->ncoeff_i ) {
      CopyArrays( nout, nin, in->ncoeff_i, in->coeff_i, in->power_i, in->mxpow_i,
                  &(out->ncoeff_i), &(out->coeff_i), &(out->power_i), &(out->mxpow_i),
                  status );
   }

/* Copy the linear truncation of the PolyMap - if it has been found. */
   if( in->lintrunc ) out->lintrunc = astCopy( in->lintrunc );

/* If an error has occurred, free all the resources allocated above. */
   if( !astOK ) {
      FreeArrays( out, 1, status );
      FreeArrays( out, 0, status );
   }

   return;

}

/* Destructor. */
/* ----------- */
static void Delete( AstObject *obj, int *status ) {
/*
*  Name:
*     Delete

*  Purpose:
*     Destructor for PolyMap objects.

*  Type:
*     Private function.

*  Synopsis:
*     void Delete( AstObject *obj, int *status )

*  Description:
*     This function implements the destructor for PolyMap objects.

*  Parameters:
*     obj
*        Pointer to the object to be deleted.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     void

*  Notes:
*     This function attempts to execute even if the global error status is
*     set.
*/

/* Local Variables: */
   AstPolyMap *this;

/* Obtain a pointer to the PolyMap structure. */
   this = (AstPolyMap *) obj;

/* Free the arrays. */
   FreeArrays( this, 1, status );
   FreeArrays( this, 0, status );

/* Free the resources used to store the Jacobian of the forward
   transformation. */
   FreeJacobian( this, status );

/* Free the linear truncation. */
   if( this->lintrunc ) this->lintrunc = astAnnul( this->lintrunc );
}

/* Dump function. */
/* -------------- */
static void Dump( AstObject *this_object, AstChannel *channel, int *status ) {
/*
*  Name:
*     Dump

*  Purpose:
*     Dump function for PolyMap objects.

*  Type:
*     Private function.

*  Synopsis:
*     void Dump( AstObject *this, AstChannel *channel, int *status )

*  Description:
*     This function implements the Dump function which writes out data
*     for the PolyMap class to an output Channel.

*  Parameters:
*     this
*        Pointer to the PolyMap whose data are being written.
*     channel
*        Pointer to the Channel to which the data are being written.
*     status
*        Pointer to the inherited status variable.
*/

#define KEY_LEN 50               /* Maximum length of a keyword */

/* Local Variables: */
   AstPolyMap *this;             /* Pointer to the PolyMap structure */
   char buff[ KEY_LEN + 1 ];     /* Buffer for keyword string */
   char comm[ 100 ];             /* Buffer for comment string */
   double dval;                  /* Floating point attribute value */
   int i;                        /* Loop index */
   int iv;                       /* Vectorised keyword index */
   int ival;                     /* Integer value */
   int j;                        /* Loop index */
   int k;                        /* Loop index */
   int nin;                      /* No. of input coords */
   int nout;                     /* No. of output coords */
   int set;                      /* Attribute value set? */

/* Check the global error status. */
   if ( !astOK ) return;

/* Obtain a pointer to the PolyMap structure. */
   this = (AstPolyMap *) this_object;

/* Find the number of inputs and outputs of the uninverted Mapping. */
   nin = ( (AstMapping *) this )->nin;
   nout = ( (AstMapping *) this )->nout;

/* Write out values representing the instance variables for the
   PolyMap class.  */

/* First do the forward transformation arrays. Check they are used. */
   if( this->ncoeff_f ) {

/* Store the maximum power of each input axis value used by the forward
   transformation. */
      for( i = 0; i < nin; i++ ){
         (void) sprintf( buff, "MPF%d", i + 1 );
         (void) sprintf( comm, "Max. power of input %d in any forward polynomial", i + 1 );
          astWriteInt( channel, buff, 1, 1, (this->mxpow_f)[ i ], comm );
      }

/* Store the number of coefficients associated with each output of the forward
   transformation. */
      for( i = 0; i < nout; i++ ){
         (void) sprintf( buff, "NCF%d", i + 1 );
         (void) sprintf( comm, "No. of coeff.s for forward polynomial %d", i + 1 );
         astWriteInt( channel, buff, 1, 1, (this->ncoeff_f)[ i ], comm );
      }

/* Store the coefficient values used by the forward transformation. */
      iv = 1;
      for( i = 0; i < nout; i++ ){
         for( j = 0; j < this->ncoeff_f[ i ]; j++, iv++ ){
            if( (this->coeff_f)[ i ][ j ] != AST__BAD ) {
               (void) sprintf( buff, "CF%d", iv );
               (void) sprintf( comm, "Coeff %d of forward polynomial %d", j + 1, i + 1 );
               astWriteDouble( channel, buff, 1, 1, (this->coeff_f)[ i ][ j ], comm );
            }
         }
      }

/* Store the input axis powers associated with each coefficient of the forward
   transformation. */
      iv = 1;
      for( i = 0; i < nout; i++ ){
         for( j = 0; j < this->ncoeff_f[ i ]; j++ ){
            for( k = 0; k < nin; k++, iv++ ){
               if( (this->power_f)[ i ][ j ][ k ] > 0 ) {
                  (void) sprintf( buff, "PF%d", iv );
                  (void) sprintf( comm, "Power of i/p %d for coeff %d of fwd poly %d", k + 1, j + 1, i + 1 );
                  astWriteDouble( channel, buff, 1, 1, (this->power_f)[ i ][ j ][ k ], comm );
               }
            }
         }
      }
   }

/* Now do the inverse transformation arrays. Check they are used. */
   if( this->ncoeff_i ) {

/* Store the maximum power of each output axis value used by the inverse
   transformation. */
      for( i = 0; i < nout; i++ ){
         (void) sprintf( buff, "MPI%d", i + 1 );
         (void) sprintf( comm, "Max. power of output %d in any inverse polynomial", i + 1 );
          astWriteInt( channel, buff, 1, 1, (this->mxpow_i)[ i ], comm );
      }

/* Store the number of coefficients associated with each input of the inverse
   transformation. */
      for( i = 0; i < nin; i++ ){
         (void) sprintf( buff, "NCI%d", i + 1 );
         (void) sprintf( comm, "No. of coeff.s for inverse polynomial %d", i + 1 );
         astWriteInt( channel, buff, 1, 1, (this->ncoeff_i)[ i ], comm );
      }

/* Store the coefficient values used by the inverse transformation. */
      iv = 1;
      for( i = 0; i < nin; i++ ){
         for( j = 0; j < this->ncoeff_i[ i ]; j++, iv++ ){
            if( (this->coeff_i)[ i ][ j ] != AST__BAD ) {
               (void) sprintf( buff, "CI%d", iv );
               (void) sprintf( comm, "Coeff %d of inverse polynomial %d", j + 1, i + 1 );
               astWriteDouble( channel, buff, 1, 1, (this->coeff_i)[ i ][ j ], comm );
            }
         }
      }

/* Store the output axis powers associated with each coefficient of the inverse
   transformation. */
      iv = 1;
      for( i = 0; i < nin; i++ ){
         for( j = 0; j < this->ncoeff_i[ i ]; j++ ){
            for( k = 0; k < nout; k++, iv++ ){
               if( (this->power_i)[ i ][ j ][ k ] > 0 ) {
                  (void) sprintf( buff, "PI%d", iv );
                  (void) sprintf( comm, "Power of o/p %d for coeff %d of inv poly %d", k + 1, j + 1, i + 1 );
                  astWriteDouble( channel, buff, 1, 1, (this->power_i)[ i ][ j ][ k ], comm );
               }
            }
         }
      }
   }

/* Use an iterative inverse? */
   set = TestIterInverse( this, status );
   ival = set ? GetIterInverse( this, status ) : astGetIterInverse( this );
   astWriteInt( channel, "IterInv", set, 0, ival, ival ? "Use an iterative inverse" : "Do not use an iterative inverse" );

/* Max number of iterations for iterative inverse. */
   set = TestNiterInverse( this, status );
   ival = set ? GetNiterInverse( this, status ) : astGetNiterInverse( this );
   astWriteInt( channel, "NiterInv", set, 0, ival, "Max number of iterations for iterative inverse" );

/* Target relative error for iterative inverse. */
   set = TestTolInverse( this, status );
   dval = set ? GetTolInverse( this, status ) : astGetTolInverse( this );
   astWriteDouble( channel, "TolInv", set, 0, dval, "Target relative error for iterative inverse" );

/* Undefine macros local to this function. */
#undef KEY_LEN
}

/* Standard class functions. */
/* ========================= */
/* Implement the astIsAPolyMap and astCheckPolyMap functions using the macros
   defined for this purpose in the "object.h" header file. */
astMAKE_ISA(PolyMap,Mapping)
astMAKE_CHECK(PolyMap)

AstPolyMap *astPolyMap_( int nin, int nout, int ncoeff_f, const double coeff_f[],
                         int ncoeff_i, const double coeff_i[], const char *options, int *status, ...){
/*
*++
*  Name:
c     astPolyMap
f     AST_POLYMAP

*  Purpose:
*     Create a PolyMap.

*  Type:
*     Public function.

*  Synopsis:
c     #include "polymap.h"
c     AstPolyMap *astPolyMap( int nin, int nout, int ncoeff_f, const double coeff_f[],
c                             int ncoeff_i, const double coeff_i[],
c                             const char *options, ... )
f     RESULT = AST_POLYMAP( NIN, NOUT, NCOEFF_F, COEFF_F, NCOEFF_I, COEFF_I,
f                           OPTIONS, STATUS )

*  Class Membership:
*     PolyMap constructor.

*  Description:
*     This function creates a new PolyMap and optionally initialises
*     its attributes.
*
*     A PolyMap is a form of Mapping which performs a general polynomial
*     transformation.  Each output coordinate is a polynomial function of
*     all the input coordinates. The coefficients are specified separately
*     for each output coordinate. The forward and inverse transformations
*     are defined independantly by separate sets of coefficients. If no
*     inverse transformation is supplied, the default behaviour is to use
*     an iterative method to evaluate the inverse based only on the forward
*     transformation (see attribute IterInverse).

*  Parameters:
c     nin
f     NIN = INTEGER (Given)
*        The number of input coordinates.
c     nout
f     NOUT = INTEGER (Given)
*        The number of output coordinates.
c     ncoeff_f
f     NCOEFF_F = INTEGER (Given)
*        The number of non-zero coefficients necessary to define the
*        forward transformation of the PolyMap. If zero is supplied, the
*        forward transformation will be undefined.
c     coeff_f
f     COEFF_F( * ) = DOUBLE PRECISION (Given)
*        An array containing
c        "ncoeff_f*( 2 + nin )" elements. Each group of "2 + nin"
f        "NCOEFF_F*( 2 + NIN )" elements. Each group of "2 + NIN"
*        adjacent elements describe a single coefficient of the forward
*        transformation. Within each such group, the first element is the
*        coefficient value; the next element is the integer index of the
*        PolyMap output which uses the coefficient within its defining
*        polynomial (the first output has index 1); the remaining elements
*        of the group give the integer powers to use with each input
*        coordinate value (powers must not be negative, and floating
*        point values are rounded to the nearest integer).
c        If "ncoeff_f" is zero, a NULL pointer may be supplied for "coeff_f".
*
*        For instance, if the PolyMap has 3 inputs and 2 outputs, each group
*        consisting of 5 elements, A groups such as "(1.2, 2.0, 1.0, 3.0, 0.0)"
*        describes a coefficient with value 1.2 which is used within the
*        definition of output 2. The output value is incremented by the
*        product of the coefficient value, the value of input coordinate
*        1 raised to the power 1, and the value of input coordinate 2 raised
*        to the power 3. Input coordinate 3 is not used since its power is
*        specified as zero. As another example, the group "(-1.0, 1.0,
*        0.0, 0.0, 0.0 )" describes adds a constant value -1.0 onto
*        output 1 (it is a constant value since the power for every input
*        axis is given as zero).
*
c        Each final output coordinate value is the sum of the "ncoeff_f" terms
c        described by the "ncoeff_f" groups within the supplied array.
f        Each final output coordinate value is the sum of the "NCOEFF_F" terms
f        described by the "NCOEFF_F" groups within the supplied array.
c     ncoeff_i
f     NCOEFF_I = INTEGER (Given)
*        The number of non-zero coefficients necessary to define the
*        inverse transformation of the PolyMap. If zero is supplied, the
*        default behaviour is to use an iterative method to evaluate the
*        inverse based only on the forward transformation (see attribute
*        IterInverse).
c     coeff_i
f     COEFF_I( * ) = DOUBLE PRECISION (Given)
*        An array containing
c        "ncoeff_i*( 2 + nout )" elements. Each group of "2 + nout"
f        "NCOEFF_I*( 2 + NOUT )" elements. Each group of "2 + NOUT"
*        adjacent elements describe a single coefficient of the inverse
c        transformation, using the same schame as "coeff_f",
f        transformation, using the same schame as "COEFF_F",
*        except that "inputs" and "outputs" are transposed.
c        If "ncoeff_i" is zero, a NULL pointer may be supplied for "coeff_i".
c     options
f     OPTIONS = CHARACTER * ( * ) (Given)
c        Pointer to a null-terminated string containing an optional
c        comma-separated list of attribute assignments to be used for
c        initialising the new PolyMap. The syntax used is identical to
c        that for the astSet function and may include "printf" format
c        specifiers identified by "%" symbols in the normal way.
f        A character string containing an optional comma-separated
f        list of attribute assignments to be used for initialising the
f        new PolyMap. The syntax used is identical to that for the
f        AST_SET routine.
c     ...
c        If the "options" string contains "%" format specifiers, then
c        an optional list of additional arguments may follow it in
c        order to supply values to be substituted for these
c        specifiers. The rules for supplying these are identical to
c        those for the astSet function (and for the C "printf"
c        function).
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*  Returned Value:
c     astPolyMap()
f     AST_POLYMAP = INTEGER
*        A pointer to the new PolyMap.

*  Notes:
*     - A null Object pointer (AST__NULL) will be returned if this
c     function is invoked with the AST error status set, or if it
f     function is invoked with STATUS set to an error value, or if it
*     should fail for any reason.
*--
*/

/* Local Variables: */
   astDECLARE_GLOBALS          /* Pointer to thread-specific global data */
   AstPolyMap *new;            /* Pointer to new PolyMap */
   va_list args;               /* Variable argument list */

/* Check the global status. */
   if ( !astOK ) return NULL;

/* Get a pointer to the thread specific global data structure. */
   astGET_GLOBALS(NULL);

/* Initialise the PolyMap, allocating memory and initialising the
   virtual function table as well if necessary. */
   new = astInitPolyMap( NULL, sizeof( AstPolyMap ), !class_init,
                         &class_vtab, "PolyMap", nin, nout,
                         ncoeff_f, coeff_f, ncoeff_i, coeff_i );

/* If successful, note that the virtual function table has been
   initialised. */
   if ( astOK ) {
      class_init = 1;

/* Obtain the variable argument list and pass it along with the options string
   to the astVSet method to initialise the new PolyMap's attributes. */
      va_start( args, status );
      astVSet( new, options, NULL, args );
      va_end( args );

/* If an error occurred, clean up by deleting the new object. */
      if ( !astOK ) new = astDelete( new );
   }

/* Return a pointer to the new PolyMap. */
   return new;
}

AstPolyMap *astPolyMapId_( int nin, int nout, int ncoeff_f, const double coeff_f[],
                           int ncoeff_i, const double coeff_i[], const char *options, ... ){
/*
*  Name:
*     astPolyMapId_

*  Purpose:
*     Create a PolyMap.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     AstPolyMap *astPolyMap( int nin, int nout, int ncoeff_f, const double coeff_f[],
*                             int ncoeff_i, const double coeff_i[],
*                             const char *options, ... )

*  Class Membership:
*     PolyMap constructor.

*  Description:
*     This function implements the external (public) interface to the
*     astPolyMap constructor function. It returns an ID value (instead
*     of a true C pointer) to external users, and must be provided
*     because astPolyMap_ has a variable argument list which cannot be
*     encapsulated in a macro (where this conversion would otherwise
*     occur).
*
*     The variable argument list also prevents this function from
*     invoking astPolyMap_ directly, so it must be a re-implementation
*     of it in all respects, except for the final conversion of the
*     result to an ID value.

*  Parameters:
*     As for astPolyMap_.

*  Returned Value:
*     The ID value associated with the new PolyMap.
*/

/* Local Variables: */
   astDECLARE_GLOBALS            /* Pointer to thread-specific global data */
   AstPolyMap *new;              /* Pointer to new PolyMap */
   va_list args;                 /* Variable argument list */
   int *status;                  /* Pointer to inherited status value */

/* Get a pointer to the inherited status value. */
   status = astGetStatusPtr;

/* Get a pointer to the thread specific global data structure. */
   astGET_GLOBALS(NULL);

/* Check the global status. */
   if ( !astOK ) return NULL;

/* Initialise the PolyMap, allocating memory and initialising the
   virtual function table as well if necessary. */
   new = astInitPolyMap( NULL, sizeof( AstPolyMap ), !class_init,
                         &class_vtab, "PolyMap", nin, nout,
                         ncoeff_f, coeff_f, ncoeff_i, coeff_i );

/* If successful, note that the virtual function table has been
   initialised. */
   if ( astOK ) {
      class_init = 1;

/* Obtain the variable argument list and pass it along with the options string
   to the astVSet method to initialise the new PolyMap's attributes. */
      va_start( args, options );
      astVSet( new, options, NULL, args );
      va_end( args );

/* If an error occurred, clean up by deleting the new object. */
      if ( !astOK ) new = astDelete( new );
   }

/* Return an ID value for the new PolyMap. */
   return astMakeId( new );
}

AstPolyMap *astInitPolyMap_( void *mem, size_t size, int init,
                             AstPolyMapVtab *vtab, const char *name,
                             int nin, int nout, int ncoeff_f, const double coeff_f[],
                             int ncoeff_i, const double coeff_i[], int *status ){
/*
*+
*  Name:
*     astInitPolyMap

*  Purpose:
*     Initialise a PolyMap.

*  Type:
*     Protected function.

*  Synopsis:
*     #include "polymap.h"
*     AstPolyMap *astInitPolyMap( void *mem, size_t size, int init,
*                                 AstPolyMapVtab *vtab, const char *name,
*                                 int nin, int nout, int ncoeff_f,
*                                 const double coeff_f[], int ncoeff_i,
*                                 const double coeff_i[] )

*  Class Membership:
*     PolyMap initialiser.

*  Description:
*     This function is provided for use by class implementations to initialise
*     a new PolyMap object. It allocates memory (if necessary) to accommodate
*     the PolyMap plus any additional data associated with the derived class.
*     It then initialises a PolyMap structure at the start of this memory. If
*     the "init" flag is set, it also initialises the contents of a virtual
*     function table for a PolyMap at the start of the memory passed via the
*     "vtab" parameter.

*  Parameters:
*     mem
*        A pointer to the memory in which the PolyMap is to be initialised.
*        This must be of sufficient size to accommodate the PolyMap data
*        (sizeof(PolyMap)) plus any data used by the derived class. If a value
*        of NULL is given, this function will allocate the memory itself using
*        the "size" parameter to determine its size.
*     size
*        The amount of memory used by the PolyMap (plus derived class data).
*        This will be used to allocate memory if a value of NULL is given for
*        the "mem" parameter. This value is also stored in the PolyMap
*        structure, so a valid value must be supplied even if not required for
*        allocating memory.
*     init
*        A logical flag indicating if the PolyMap's virtual function table is
*        to be initialised. If this value is non-zero, the virtual function
*        table will be initialised by this function.
*     vtab
*        Pointer to the start of the virtual function table to be associated
*        with the new PolyMap.
*     name
*        Pointer to a constant null-terminated character string which contains
*        the name of the class to which the new object belongs (it is this
*        pointer value that will subsequently be returned by the astGetClass
*        method).
*     nin
*        The number of input coordinate values per point. This is the
*        same as the number of columns in the matrix.
*     nout
*        The number of output coordinate values per point. This is the
*        same as the number of rows in the matrix.
*     ncoeff_f
*        The number of non-zero coefficients necessary to define the
*        forward transformation of the PolyMap. If zero is supplied, the
*        forward transformation will be undefined.
*     coeff_f
*        An array containing "ncoeff_f*( 2 + nin )" elements. Each group
*	 of "2 + nin" adjacent elements describe a single coefficient of
*	 the forward transformation. Within each such group, the first
*	 element is the coefficient value; the next element is the
*	 integer index of the PolyMap output which uses the coefficient
*	 within its defining polynomial (the first output has index 1);
*	 the remaining elements of the group give the integer powers to
*	 use with each input coordinate value (powers must not be
*	 negative)
*
*        For instance, if the PolyMap has 3 inputs and 2 outputs, each group
*        consisting of 5 elements, A groups such as "(1.2, 2.0, 1.0, 3.0, 0.0)"
*        describes a coefficient with value 1.2 which is used within the
*        definition of output 2. The output value is incremented by the
*        product of the coefficient value, the value of input coordinate
*        1 raised to the power 1, and the value of input coordinate 2 raised
*        to the power 3. Input coordinate 3 is not used since its power is
*        specified as zero. As another example, the group "(-1.0, 1.0,
*        0.0, 0.0, 0.0 )" describes adds a constant value -1.0 onto
*        output 1 (it is a constant value since the power for every input
*        axis is given as zero).
*
*        Each final output coordinate value is the sum of the "ncoeff_f" terms
*        described by the "ncoeff_f" groups within the supplied array.
*     ncoeff_i
*        The number of non-zero coefficients necessary to define the
*        inverse transformation of the PolyMap. If zero is supplied, the
*        inverse transformation will be undefined.
*     coeff_i
*        An array containing
*        "ncoeff_i*( 2 + nout )" elements. Each group of "2 + nout"
*        adjacent elements describe a single coefficient of the inverse
*        transformation, using the same schame as "coeff_f", except that
*        "inputs" and "outputs" are transposed.

*  Returned Value:
*     A pointer to the new PolyMap.

*  Notes:
*     -  A null pointer will be returned if this function is invoked with the
*     global error status set, or if it should fail for any reason.
*-
*/

/* Local Variables: */
   AstPolyMap *new;              /* Pointer to new PolyMap */

/* Check the global status. */
   if ( !astOK ) return NULL;

/* If necessary, initialise the virtual function table. */
   if ( init ) astInitPolyMapVtab( vtab, name );

/* Initialise a Mapping structure (the parent class) as the first component
   within the PolyMap structure, allocating memory if necessary. Specify that
   the Mapping should be defined in both the forward and inverse directions. */
   new = (AstPolyMap *) astInitMapping( mem, size, 0,
                                        (AstMappingVtab *) vtab, name,
                                        nin, nout, 1, 1 );
   if ( astOK ) {

/* Initialise the PolyMap data. */
/* ---------------------------- */

/* First initialise the pointers in case of errors. */
      new->ncoeff_f = NULL;
      new->power_f = NULL;
      new->coeff_f = NULL;
      new->mxpow_f = NULL;

      new->ncoeff_i = NULL;
      new->power_i = NULL;
      new->coeff_i = NULL;
      new->mxpow_i = NULL;

      new->jacobian = NULL;
      new->lintrunc = NULL;

/* Store the forward transformation. */
      StoreArrays( new, 1, ncoeff_f, coeff_f, status );

/* Store the inverse transformation. */
      StoreArrays( new, 0, ncoeff_i, coeff_i, status );

/* Other class attributes. */
      new->iterinverse = -INT_MAX;
      new->niterinverse = -INT_MAX;
      new->tolinverse = AST__BAD;

/* If an error occurred, clean up by deleting the new PolyMap. */
      if ( !astOK ) new = astDelete( new );
   }

/* Return a pointer to the new PolyMap. */
   return new;
}

static void CheckLoadedCounts( const char *name, const char *dir, int npoly,
                               int nax, const int *ncoeff, const int *mxpow,
                               int *status ){
/*
*  Name:
*     CheckLoadedCounts

*  Purpose:
*     Validate the array sizes read for one transformation from a dump.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     void CheckLoadedCounts( const char *name, const char *dir, int npoly,
*                             int nax, const int *ncoeff, const int *mxpow,
*                             int *status )

*  Class Membership:
*     PolyMap member function.

*  Description:
*     The loader uses the number of coefficients read for each 1D
*     polynomial to size the coefficient and power arrays, and the
*     astTransform method uses the maximum power read for each axis to
*     size its work arrays. The constructor never stores a negative value
*     for either, but the loader reads both directly from the dump. This
*     function reports an error if any of the loaded values is negative,
*     and should be called before the values are used to allocate memory.

*  Parameters:
*     name
*        The class name to use in error messages.
*     dir
*        The direction of the transformation ("forward" or "inverse"),
*        for use in error messages.
*     npoly
*        The number of 1D polynomials (one per output for the forward
*        transformation, or per input for the inverse transformation).
*     nax
*        The number of axes for which a maximum power is stored.
*     ncoeff
*        Pointer to an array holding the number of coefficients for each
*        1D polynomial.
*     mxpow
*        Pointer to an array holding the maximum power for each axis.
*     status
*        Pointer to the inherited status variable.
*/

/* Local Variables: */
   int iax;                      /* Axis index */
   int ipoly;                    /* Polynomial index */

/* Check the global error status and the supplied arrays. */
   if( !astOK || !ncoeff || !mxpow ) return;

/* Check the maximum power of each axis. */
   for( iax = 0; iax < nax; iax++ ){
      if( mxpow[ iax ] < 0 ){
         astError( AST__LDERR, "astLoadPolyMap(%s): Illegal maximum power "
                   "(%d) read for axis %d of the %s transformation - it "
                   "should not be negative.", status, name, mxpow[ iax ],
                   iax + 1, dir );
         return;
      }
   }

/* Check the number of coefficients in each 1D polynomial. */
   for( ipoly = 0; ipoly < npoly; ipoly++ ){
      if( ncoeff[ ipoly ] < 0 ){
         astError( AST__LDERR, "astLoadPolyMap(%s): Illegal number of "
                   "coefficients (%d) read for polynomial %d of the %s "
                   "transformation - it should not be negative.", status,
                   name, ncoeff[ ipoly ], ipoly + 1, dir );
         return;
      }
   }
}

static void CheckLoadedPowers( const char *name, int npoly, int nax,
                               const int *ncoeff, int ***power,
                               const int *mxpow, int *status ){
/*
*  Name:
*     CheckLoadedPowers

*  Purpose:
*     Validate the axis powers read for one transformation from a dump.

*  Type:
*     Private function.

*  Synopsis:
*     #include "polymap.h"
*     void CheckLoadedPowers( const char *name, int npoly, int nax,
*                             const int *ncoeff, int ***power,
*                             const int *mxpow, int *status )

*  Class Membership:
*     PolyMap member function.

*  Description:
*     The astTransform method precomputes the required powers of each axis
*     value in a work array that is sized using the corresponding "mxpow"
*     value, and then indexes that array using the "power" values. The
*     constructor guarantees that each power lies in the range zero to the
*     stated maximum power, but the loader reads both the powers and the
*     maximum powers directly from the dump. This function checks that the
*     loaded powers honour that invariant, so that a corrupt dump cannot
*     cause the transformation to read beyond the end of the work array.

*  Parameters:
*     name
*        The class name to use in error messages.
*     npoly
*        The number of 1D polynomials (one per output for the forward
*        transformation, or per input for the inverse transformation).
*     nax
*        The number of axis powers describing each coefficient.
*     ncoeff
*        Pointer to an array holding the number of coefficients for each
*        1D polynomial.
*     power
*        The array of axis powers to check.
*     mxpow
*        Pointer to an array holding the maximum power allowed for each
*        axis.
*     status
*        Pointer to the inherited status variable.
*/

/* Local Variables: */
   int icoeff;                   /* Coefficient index */
   int iax;                      /* Axis index */
   int ipoly;                    /* Polynomial index */
   int pow;                      /* Power value read from the dump */

/* Check the global error status and the supplied arrays. */
   if( !astOK || !ncoeff || !power || !mxpow ) return;

/* Check the power of each axis used by each coefficient of each 1D
   polynomial. */
   for( ipoly = 0; ipoly < npoly; ipoly++ ){
      if( !power[ ipoly ] ) continue;
      for( icoeff = 0; icoeff < ncoeff[ ipoly ]; icoeff++ ){
         if( !power[ ipoly ][ icoeff ] ) continue;
         for( iax = 0; iax < nax; iax++ ){
            pow = power[ ipoly ][ icoeff ][ iax ];
            if( pow < 0 || pow > mxpow[ iax ] ){
               astError( AST__BADPW, "astLoadPolyMap(%s): Illegal power (%d) "
                         "read for axis %d of coefficient %d - it should be "
                         "in the range 0 to %d.", status, name, pow, iax + 1,
                         icoeff + 1, mxpow[ iax ] );
               return;
            }
         }
      }
   }
}

AstPolyMap *astLoadPolyMap_( void *mem, size_t size,
                             AstPolyMapVtab *vtab, const char *name,
                             AstChannel *channel, int *status ) {
/*
*+
*  Name:
*     astLoadPolyMap

*  Purpose:
*     Load a PolyMap.

*  Type:
*     Protected function.

*  Synopsis:
*     #include "polymap.h"
*     AstPolyMap *astLoadPolyMap( void *mem, size_t size,
*                                 AstPolyMapVtab *vtab, const char *name,
*                                 AstChannel *channel )

*  Class Membership:
*     PolyMap loader.

*  Description:
*     This function is provided to load a new PolyMap using data read
*     from a Channel. It first loads the data used by the parent class
*     (which allocates memory if necessary) and then initialises a
*     PolyMap structure in this memory, using data read from the input
*     Channel.
*
*     If the "init" flag is set, it also initialises the contents of a
*     virtual function table for a PolyMap at the start of the memory
*     passed via the "vtab" parameter.


*  Parameters:
*     mem
*        A pointer to the memory into which the PolyMap is to be
*        loaded.  This must be of sufficient size to accommodate the
*        PolyMap data (sizeof(PolyMap)) plus any data used by derived
*        classes. If a value of NULL is given, this function will
*        allocate the memory itself using the "size" parameter to
*        determine its size.
*     size
*        The amount of memory used by the PolyMap (plus derived class
*        data).  This will be used to allocate memory if a value of
*        NULL is given for the "mem" parameter. This value is also
*        stored in the PolyMap structure, so a valid value must be
*        supplied even if not required for allocating memory.
*
*        If the "vtab" parameter is NULL, the "size" value is ignored
*        and sizeof(AstPolyMap) is used instead.
*     vtab
*        Pointer to the start of the virtual function table to be
*        associated with the new PolyMap. If this is NULL, a pointer
*        to the (static) virtual function table for the PolyMap class
*        is used instead.
*     name
*        Pointer to a constant null-terminated character string which
*        contains the name of the class to which the new object
*        belongs (it is this pointer value that will subsequently be
*        returned by the astGetClass method).
*
*        If the "vtab" parameter is NULL, the "name" value is ignored
*        and a pointer to the string "PolyMap" is used instead.

*  Returned Value:
*     A pointer to the new PolyMap.

*  Notes:
*     - A null pointer will be returned if this function is invoked
*     with the global error status set, or if it should fail for any
*     reason.
*-
*/

#define KEY_LEN 50               /* Maximum length of a keyword */

   astDECLARE_GLOBALS            /* Pointer to thread-specific global data */
/* Local Variables: */
   AstPolyMap *new;              /* Pointer to the new PolyMap */
   char buff[ KEY_LEN + 1 ];     /* Buffer for keyword string */
   int i;                        /* Loop index */
   int iv;                       /* Vectorised keyword index */
   int j;                        /* Loop index */
   int k;                        /* Loop index */
   int nin;                      /* No. of input coords */
   int nout;                     /* No. of output coords */
   int undef;                    /* Is the transformation undefined? */

/* Get a pointer to the thread specific global data structure. */
   astGET_GLOBALS(channel);

/* Initialise. */
   new = NULL;

/* Check the global error status. */
   if ( !astOK ) return new;

/* If a NULL virtual function table has been supplied, then this is
   the first loader to be invoked for this PolyMap. In this case the
   PolyMap belongs to this class, so supply appropriate values to be
   passed to the parent class loader (and its parent, etc.). */
   if ( !vtab ) {
      size = sizeof( AstPolyMap );
      vtab = &class_vtab;
      name = "PolyMap";

/* If required, initialise the virtual function table for this class. */
      if ( !class_init ) {
         astInitPolyMapVtab( vtab, name );
         class_init = 1;
      }
   }

/* Invoke the parent class loader to load data for all the ancestral
   classes of the current one, returning a pointer to the resulting
   partly-built PolyMap. */
   new = astLoadMapping( mem, size, (AstMappingVtab *) vtab, name,
                         channel );

   if ( astOK ) {

/* Get the number of inputs and outputs for the uninverted Mapping. */
   nin = ( (AstMapping *) new )->nin;
   nout = ( (AstMapping *) new )->nout;

/* Read input data. */
/* ================ */
/* Request the input Channel to read all the input data appropriate to
   this class into the internal "values list". */
      astReadClassData( channel, "PolyMap" );

/* Allocate memory to hold the forward arrays. */
      new->ncoeff_f = astMalloc( sizeof( int )*(size_t) nout );
      new->mxpow_f = astMalloc( sizeof( int )*(size_t) nin );
      new->power_f = astMalloc( sizeof( int ** )*(size_t) nout );
      new->coeff_f = astMalloc( sizeof( double * )*(size_t) nout );
      if( astOK ) {

/* Assume the forward transformation is defined. */
         undef = 0;

/* Get the maximum power of each input axis value used by the forward
   transformation. Set a flag "undef" if no values relating to the
   forward transformation are found (this indicates that the forward
   transformation is not defined). */
         for( i = 0; i < nin && !undef; i++ ){
            (void) sprintf( buff, "mpf%d", i + 1 );
            (new->mxpow_f)[ i ] = astReadInt( channel, buff, INT_MAX );
            if( (new->mxpow_f)[ i ] == INT_MAX ) undef = 1;
         }

/* Get the number of coefficients associated with each output of the forward
   transformation. */
         for( i = 0; i < nout && !undef; i++ ){
            (void) sprintf( buff, "ncf%d", i + 1 );
            (new->ncoeff_f)[ i ] = astReadInt( channel, buff, INT_MAX );
            if( (new->ncoeff_f)[ i ] == INT_MAX ) undef = 1;
         }

/* Reject negative maximum powers and coefficient counts before they are
   used to size the arrays allocated below and in the forward
   transformation. */
         if( !undef ) CheckLoadedCounts( name, "forward", nout, nin,
                                         new->ncoeff_f, new->mxpow_f, status );

/* Get the coefficient values used by the forward transformation. This
   uses new style vectorised key names if available. Otherwise it uses
   old style indexed names (which were superceded by vectorised names
   because they are shorter and so work better with FitsChans). */
         iv = 0;
         for( i = 0; i < nout && !undef; i++ ){

            (new->coeff_f)[ i ] = astMalloc( sizeof( double )*
                                           (size_t) new->ncoeff_f[ i ] );
            if( astOK ) {
               for( j = 0; j < new->ncoeff_f[ i ]; j++ ){
                  (void) sprintf( buff, "cf%d", ++iv );
                  (new->coeff_f)[ i ][ j ] = astReadDouble( channel, buff, AST__BAD );
                  if( (new->coeff_f)[ i ][ j ] == AST__BAD ) {
                     (void) sprintf( buff, "cf%d_%d", i + 1, j + 1 );
                     (new->coeff_f)[ i ][ j ] = astReadDouble( channel, buff, AST__BAD );
                  }
               }
            }
         }

/* Get the input axis powers associated with each coefficient of the forward
   transformation. */
         iv = 0;
         for( i = 0; i < nout && !undef; i++ ){
            (new->power_f)[ i ] = astMalloc( sizeof( int * )*
                                             (size_t) new->ncoeff_f[ i ] );
            if( astOK ) {
               for( j = 0; j < new->ncoeff_f[ i ]; j++ ){
                  (new->power_f)[ i ][ j ] = astMalloc( sizeof( int )* (size_t) nin );
                  if( astOK ) {
                     for( k = 0; k < nin; k++ ){
                        (void) sprintf( buff, "pf%d", ++iv );
                        (new->power_f)[ i ][ j ][ k ] = astReadInt( channel, buff, 0 );
                        if( (new->power_f)[ i ][ j ][ k ] == 0 ) {
                           (void) sprintf( buff, "pf%d_%d_%d", i + 1, j + 1, k + 1 );
                           (new->power_f)[ i ][ j ][ k ] = astReadInt( channel, buff, 0 );
                        }
                     }
                  }
               }
            }
         }

/* Validate the loaded forward powers against the maximum powers, rejecting
   a corrupt dump before it can cause an out-of-bounds access within the
   forward transformation. */
         if( !undef ) CheckLoadedPowers( name, nout, nin, new->ncoeff_f,
                                         new->power_f, new->mxpow_f, status );

/* Free the arrays if the forward transformation is undefined. */
         if( undef ) {
            new->ncoeff_f = astFree( new->ncoeff_f );
            new->mxpow_f = astFree( new->mxpow_f );
            new->power_f = astFree( new->power_f );
            new->coeff_f = astFree( new->coeff_f );
         }
      }

/* Allocate memory to hold the inverse arrays. */
      new->ncoeff_i = astMalloc( sizeof( int )*(size_t) nin );
      new->mxpow_i = astMalloc( sizeof( int )*(size_t) nout );
      new->power_i = astMalloc( sizeof( int ** )*(size_t) nin );
      new->coeff_i = astMalloc( sizeof( double * )*(size_t) nin );
      if( astOK ) {

/* Assume the inverse transformation is defined. */
         undef = 0;

/* Get the maximum power of each output axis value used by the inverse
   transformation. Set a flag "undef" if no values relating to the
   inverse transformation are found (this indicates that the inverse
   transformation is not defined). */
         for( i = 0; i < nout && !undef; i++ ){
            (void) sprintf( buff, "mpi%d", i + 1 );
            (new->mxpow_i)[ i ] = astReadInt( channel, buff, INT_MAX );
            if( (new->mxpow_i)[ i ] == INT_MAX ) undef = 1;
         }

/* Get the number of coefficients associated with each input of the inverse
   transformation. */
         for( i = 0; i < nin && !undef; i++ ){
            (void) sprintf( buff, "nci%d", i + 1 );
            (new->ncoeff_i)[ i ] = astReadInt( channel, buff, INT_MAX );
            if( (new->ncoeff_i)[ i ] == INT_MAX ) undef = 1;
         }

/* Reject negative maximum powers and coefficient counts before they are
   used to size the arrays allocated below and in the inverse
   transformation. */
         if( !undef ) CheckLoadedCounts( name, "inverse", nin, nout,
                                         new->ncoeff_i, new->mxpow_i, status );

/* Get the coefficient values used by the inverse transformation. */
         iv = 0;
         for( i = 0; i < nin && !undef; i++ ){

            (new->coeff_i)[ i ] = astMalloc( sizeof( double )*
                                           (size_t) new->ncoeff_i[ i ] );
            if( astOK ) {
               for( j = 0; j < new->ncoeff_i[ i ]; j++ ){
                  (void) sprintf( buff, "ci%d", ++iv );
                  (new->coeff_i)[ i ][ j ] = astReadDouble( channel, buff, AST__BAD );
                  if( (new->coeff_i)[ i ][ j ] == AST__BAD ) {
                     (void) sprintf( buff, "ci%d_%d", i + 1, j + 1 );
                     (new->coeff_i)[ i ][ j ] = astReadDouble( channel, buff, AST__BAD );
                  }
               }
            }
         }

/* Get the output axis powers associated with each coefficient of the inverse
   transformation. */
         iv = 0;
         for( i = 0; i < nin && !undef; i++ ){
            (new->power_i)[ i ] = astMalloc( sizeof( int * )*
                                             (size_t) new->ncoeff_i[ i ] );
            if( astOK ) {
               for( j = 0; j < new->ncoeff_i[ i ]; j++ ){
                  (new->power_i)[ i ][ j ] = astMalloc( sizeof( int )* (size_t) nout );
                  if( astOK ) {
                     for( k = 0; k < nout; k++ ){
                        (void) sprintf( buff, "pi%d", ++iv );
                        (new->power_i)[ i ][ j ][ k ] = astReadInt( channel, buff, 0 );
                        if( (new->power_i)[ i ][ j ][ k ] == 0 ) {
                           (void) sprintf( buff, "pi%d_%d_%d", i + 1, j + 1, k + 1 );
                           (new->power_i)[ i ][ j ][ k ] = astReadInt( channel, buff, 0 );
                        }
                     }
                  }
               }
            }
         }

/* Validate the loaded inverse powers against the maximum powers, rejecting
   a corrupt dump before it can cause an out-of-bounds access within the
   inverse transformation. */
         if( !undef ) CheckLoadedPowers( name, nin, nout, new->ncoeff_i,
                                         new->power_i, new->mxpow_i, status );

/* Free the arrays if the inverse transformation is undefined. */
         if( undef ) {
            new->ncoeff_i = astFree( new->ncoeff_i );
            new->mxpow_i = astFree( new->mxpow_i );
            new->power_i = astFree( new->power_i );
            new->coeff_i = astFree( new->coeff_i );
         }
      }

/* Whether to use an iterative inverse transformation. A recorded non-zero
   value that cannot be honoured (no forward coefficients) is treated as
   unset rather than rejected, so that dumps written by earlier versions
   still load. */
      new->iterinverse = astReadInt( channel, "iterinv", -INT_MAX );
      if( new->iterinverse != -INT_MAX && new->iterinverse && !new->ncoeff_f ) {
         new->iterinverse = -INT_MAX;
      }
      if ( TestIterInverse( new, status ) ) SetIterInverse( new, new->iterinverse, status );

/* Max number of iterations for iterative inverse transformation. Earlier
   versions accepted a negative value, which the setter now refuses, so a
   recorded one is treated as unset rather than rejected. */
      new->niterinverse = astReadInt( channel, "niterinv", -INT_MAX );
      if( new->niterinverse != -INT_MAX && new->niterinverse < 0 ) {
         new->niterinverse = -INT_MAX;
      }
      if ( TestNiterInverse( new, status ) ) SetNiterInverse( new, new->niterinverse, status );

/* Target relative error for iterative inverse transformation. Likewise a
   recorded value that is not positive and finite is treated as unset. */
      new->tolinverse = astReadDouble( channel, "tolinv", AST__BAD );
      if( new->tolinverse != AST__BAD &&
          ( !isfinite( new->tolinverse ) || new->tolinverse <= 0.0 ) ) {
         new->tolinverse = AST__BAD;
      }
      if ( TestTolInverse( new, status ) ) SetTolInverse( new, new->tolinverse, status );

/* The Jacobian of the PolyMap's forward transformation has not yet been
   found. */
      new->jacobian = NULL;

/* The linear truncation of the PolyMap has not yet been found. */
      new->lintrunc = NULL;

/* If an error occurred, clean up by deleting the new PolyMap. */
      if ( !astOK ) new = astDelete( new );
   }

/* Return the new PolyMap pointer. */
   return new;

/* Undefine macros local to this function. */
#undef KEY_LEN
}

/* Virtual function interfaces. */
/* ============================ */
/* These provide the external interface to the virtual functions defined by
   this class. Each simply checks the global error status and then locates and
   executes the appropriate member function, using the function pointer stored
   in the object's virtual function table (this pointer is located using the
   astMEMBER macro defined in "object.h").

   Note that the member function may not be the one defined here, as it may
   have been over-ridden by a derived class. However, it should still have the
   same interface. */

AstPolyMap *astGetJacobian_( AstPolyMap *this, int *status ){
   if( !astOK ) return NULL;
   return (**astMEMBER(this,PolyMap,GetJacobian))( this, status );
}

AstMapping *astLinearGuess_( AstPolyMap *this, int *status ){
   if( !astOK ) return NULL;
   return (**astMEMBER(this,PolyMap,LinearGuess))( this, status );
}

void astIterInverse_( AstPolyMap *this, AstPointSet *out, AstPointSet *result,
                      double **space, int *status ){
   if( !astOK ) return;
   (**astMEMBER(this,PolyMap,IterInverse))( this, out, result, space, status );
}

void astPolyPowers_( AstPolyMap *this, double **work, int ncoord,
                     const int *mxpow, double **ptr, int point, int fwd,
                     int *status ){
   if ( !astOK ) return;
   (**astMEMBER(this,PolyMap,PolyPowers))( this, work, ncoord, mxpow, ptr,
                                           point, fwd, status );
}

int astPolyPowersBlock_( AstPolyMap *this, double **work, int stride,
                         int ncoord, const int *mxpow, double **ptr,
                         int start, int npoint, int fwd, int *redo,
                         int *status ){
   if ( !astOK ) return 0;
   return (**astMEMBER(this,PolyMap,PolyPowersBlock))( this, work, stride,
                                                       ncoord, mxpow, ptr,
                                                       start, npoint, fwd,
                                                       redo, status );
}

AstPolyMap *astPolyTran_( AstPolyMap *this, int forward, double acc,
                          double maxacc, int maxorder, const double *lbnd,
                          const double *ubnd, int *status ){
   if ( !astOK ) return NULL;
   return (**astMEMBER(this,PolyMap,PolyTran))( this, forward, acc,
                                                maxacc, maxorder, lbnd,
                                                ubnd, status );
}

void astPolyCoeffs_( AstPolyMap *this, int forward, int nel, double *array,
                     int *ncoeff, int *status ){
   if ( !astOK ) return;
   (**astMEMBER(this,PolyMap,PolyCoeffs))( this, forward, nel,
                                           array, ncoeff, status );
}

void astFitPoly1DInit_( AstPolyMap *this, int forward, double **table,
                        AstMinPackData *data, double *scales,
                        int *status ){
   if ( !astOK ) return;
   (**astMEMBER(this,PolyMap,FitPoly1DInit))( this, forward, table, data, scales,
                                              status );
}


void astFitPoly2DInit_( AstPolyMap *this, int forward, double **table,
                        AstMinPackData *data, double *scales,
                        int *status ){
   if ( !astOK ) return;
   (**astMEMBER(this,PolyMap,FitPoly2DInit))( this, forward, table, data, scales,
                                              status );
}

AstPolyMap *astMergeShift_( AstPolyMap *this, AstShiftMap *shift,
                            int before, int force, int *status ){
   if( !astOK ) return NULL;
   return (**astMEMBER(this,PolyMap,MergeShift))( this, shift, before,
                                                  force, status );
}
