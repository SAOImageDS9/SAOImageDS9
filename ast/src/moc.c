/*
*class++
*  Name:
*     Moc

*  Purpose:
*     An arbitrary region of the sky expressed as a collection of HEALPix
*     cells.

*  Constructor Function:
c     astMoc
f     AST_MOC

*  Description:
*     The Moc class uses the IVOA MOC (Multi-Order Coverage) recommendation
*     to describe a region on the sky. The region is made up of an
*     arbitrary collection of cells from the HEALPix sky tessellation,
*     and thus may represent any area on the sky, subject to the
*     constraint that the edges of the area correspond to edges of the
*     HEALPix cells. See the MOC recommendation for further information
*     (http://www.ivoa.net/documents/MOC/).
*
*     The Moc class describes an arbitrary collection of cells on the sky,
*     whereas other subclasses of Region describe exact geometric shapes
*     in any arbitrary domain. This results in some differences between
*     Mocs and other types of Region, the main one being that Mocs have
*     no associated uncertainty.
*
*     The MOC recommendation requires that a MOC always describes a sky
*     area using the ICRS coordinate system. However, the Moc class, like
*     other subclasses of Region, allows its attributes to be changed so
*     that it represents the equivalent area in any celestial coordinate
*     system that can be mapped to ICRS. See attribute Adaptive.
*
*     In practice, to use this class an empty Moc object (i.e. a Moc
*     describing a null area of the sky) should first be created using the
c     astMoc
f     AST_MOC
*     constructor. Areas of the sky should then be added into the empty
*     Moc using one or more of the class methods.
*
*     If it is required to write a Moc out to a FITS binary table, the
*     data value and headers to put in the table can be obtained using
*     methods
c     astGetMocData and astGetMocHeader
f     AST_GETMOCDATA and AST_GETMOCHEADER.
*     The MOC described by an existing FITS binary table can be added
*     into a Moc object using the
c     astAddMocData method.
f     AST_ADDMOCDATA method.
*
*     Note, this class is limited to MOCs for which the number of cells
*     in the normalised MOC can be represented in a four byte signed integer.

*  Inheritance:
*     The Moc class inherits from the Region class.

*  Attributes:
*     In addition to those attributes common to all Regions, every
*     Moc also has the following attributes:
*     - MaxOrder: the highest HEALPix order used in the MOC
*     - MaxRes: the best resolution of the MOC, in arc-seconds
*     - MinOrder: the HEALPix order at which to search when converting to MOC
*     - MinRes: the resolution at which to search, in arc-seconds
*     - MocArea: the area of the MOC
*     - MocLength: the table length used to describe a MOC in FITS
*     - MocType: the data type used to describe a MOC in FITS

*  Functions:
c     In addition to those functions applicable to all Regions, the
c     following functions may also be applied to all Mocs:
f     In addition to those routines applicable to all Regions, the
f     following routines may also be applied to all Mocs:
*
c     - astAddCell: Adds a single HEALPix cell into an existing Moc
f     - AST_ADDCELL: Adds a single HEALPix cell into an existing Moc
c     - astAddMocData: Adds a FITS binary table into an existing Moc
f     - ADT_ADDMOCDATA: Adds a FITS binary table into an existing Moc
c     - astAddMocString: Adds a JSON or string-encoded MOC into an existing Moc
f     - ADT_ADDMOCSTRING: Adds a JSON or string-encoded MOC into an existing Moc
c     - astAddPixelMask<X>: Adds a pixel mask to an existing Moc
f     - AST_ADDPIXELMASK<X>: Adds a pixel mask to an existing Moc
c     - astAddRegion: Adds a Region to an existing Moc
f     - AST_ADDREGION: Adds a Region to an existing Moc
c     - astGetCell: Identify the next cell included in a Moc
f     - AST_GETCELL: Identify the next cell included in a Moc
c     - astGetMocData: Get the FITS binary table data describing a Moc
f     - AST_GETMOCDATA: Get the FITS binary table data describing a Moc
c     - astGetMocHeader: Get the FITS binary table headers describing a Moc
f     - AST_GETMOCHEADER: Get the FITS binary table headers describing a Moc
c     - astGetMocString: Get the JSON or string-encoded form of a Moc
f     - AST_GETMOCSTRING: Get the JSON or string-encoded form of a Moc
c     - astTestCell: Test if a single HEALPix cell is included in a Moc
f     - AST_TESTCELL: Test if a single HEALPix cell is included in a Moc

*  Copyright:
*     Copyright (C) 2018 East Asian Observatory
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
*     DSB: David S. Berry (Starlink)
*     OS: Ole Streicher (Debian)

*  History:
*     10-OCT-2018 (DSB):
*        Original version.
*     6-MAY-2019 (DSB):
*        Added methods astAddMocString and astGetMocString.
*     7-MAY-2019 (DSB):
*        Modify astAddMocString and astGetMocString so that they can
*        handle JSON encoding as well as string encodiing.
*     12-SEP-2019 (DSB):
*        - Fix bugs in RegBaseMesh that could cause complex outlines to
*        fail.
*        - Check for illegal order values possibly caused by inappropriate
*        removal of white space within the source function when reading
*        string encoded MOCs.
*     17-SEP-2019 (DSB):
*        Modify the meshdist attribute of the Moc structure so that each
*        disjoint region ends with a copy of the first point in the region.
*        This causes the boundary drawn around each region to be closed.
*     1-OCT-2019 (DSB):
*        Speed up MOC generation by changing PutCell so that it:
*        1: puts many cells (rather than just one cell) into the MOC in a
*           single call, and
*        2: only traces the edge recursively through subcells that have at
*           least one corner in and one corner out of the region of interest.
*        Also changed to use astCalloc rather than astMalloc since astCalloc
*        seems to be much faster.
*     2-OCT-2019  (DSB):
*        - Shorten the labels used by Dump/astLoadMoc so that larger MOCs
*        can be dumped withotu hitting the limit on label size imposed by
*        the Channel class.
*        - Fix two memory leaks.
*     4-MAR-2020 (DSB):
*        Changes to remove bugs that occur only when running on 32-bit
*        systems.
*     11-JUL-2024 (GSB)
*        Update RegBaseMesh to track separately two possible "dist" values
*        per corner, avoid tracing the same corner multiple times per path
*        and backtrack if a dead end is found.
*     19-JUL-2024 (GSB)
*        Added option for MakeCorners to attempt to label isolated corners
*        and cells so that RegBaseMesh can handle these separately.
*     3-DEC-2024 (GSB)
*        Transform points to current frame in RegTrace from the base frame
*        coordinates returned by astRegBaseMesh (if necessary).
*     13-JUN-2025 (DSB):
*        - Fix memory leak in RegBaseMesh.
*        - Remove unused variable from RegBaseMesh.
*     8-APR-2026 (TIMJ):
*        Guard against null pointer in error message formatting.
*     24-APR-2026 (TIMJ):
*        Use round() instead of (int)(x+0.5) for HEALPix pixel coordinate
*        rounding to avoid platform-dependent results.
*     8-AUG-2026 (TIMJ):
*        Use round() rather than (int)(x+0.5) for rounding, so that the
*        library uses a single rounding idiom that is correct for
*        negative values.
*     4-SEP-2026 (TIMJ):
*        astAddMocText: test the character count before dereferencing the
*        pointer, so that text which is not null terminated is not read
*        past its end.
*     9-OCT-2026 (TIMJ):
*        RegBaseBox: an empty Moc or one of the whole sky, whose mesh
*        is a single bad point, gets the box of an empty Region or of
*        the whole sky. Normalising the bad RA looped forever.
*        RegPins: flag each point in the mask at its own index. The
*        points are taken in order of Dec, and the mask was filled in
*        that order, so its flags were against the wrong points.
*        Comp_corner: in an exact sort, order corners with the same RA
*        and Decs within the tolerance by Dec, so that the merged corners,
*        and so the mesh, do not depend on the platform's qsort.
*        Transform: an empty Moc, which may have no MaxOrder, needs no
*        HPX12 Mapping; asking for one at order -1 indexed the cache of
*        Mappings out of bounds.
*        AddRegion: report an error if MaxOrder is zero, as
*        AddPixelMask<X> does, rather than index the Mappings for each
*        order at -1.
*        IncorporateCells: negate the ranges at the Moc's MaxOrder, not at
*        the order of the finest cells, which is higher when MinOrder
*        exceeds MaxOrder. Negating at the higher order covered the
*        whole sky four times or more.
*        astAddMocText: reset the current order after the loop that
*        initialises the list for each order, which left it at 28, so
*        that a string MOC with no order is reported rather than read
*        past the end of the lists. Report a range at the end of a string
*        MOC that ends before it starts, as one elsewhere is reported,
*        rather than ask for a huge allocation. Accept "{}", an empty
*        JSON MOC.
*        astGetMocText: write an empty JSON MOC with no MaxOrder as "{}"
*        rather than "}".
*        AddMocData: report a NUNIQ value below 4, which encodes no
*        cell, before using any value, rather than shift by 32 or 64
*        bits and add a cell that is not there.
*        astAddMocText: check a string MOC order before narrowing it to
*        an int, report a value too large for an int64_t, report an NPIX
*        value beyond the cells at its order, and add no ranges once an
*        error has been reported. Each range was counted before room was
*        made for it, so a MOC that failed to parse left the Moc counting
*        a range it did not hold.
*        astGetMocText: report a buffer length of zero as too small,
*        rather than search for a space or comma from the byte before
*        the start of a null buffer, which crashed.
*     11-NOV-2026 (TIMJ):
*        astLoadMoc: require a valid MaxOrder when a dump contains any
*        ranges, and only form "max_nest" when MaxOrder is valid. An unset
*        or out-of-range MaxOrder (which SetMaxOrder does not catch when the
*        value is absent) made the shift used to form "max_nest" undefined,
*        which in turn defeated the check that keeps the nested indices in
*        range. Also reject a negative number of ranges and a negative
*        lower bound, and extend the array of ranges as each range is read
*        so that its size does not depend on an unchecked count.
*     12-NOV-2026 (TIMJ):
*        Transform: find the cell that holds a position that is on the edge
*        of the sky in the HPX12 projection, as a pole is, and every
*        position on a meridian that divides two polar facets. The cell with
*        the nearest centre can then be one that is off the sky, and the
*        position was reported as outside the Moc. The cell on the other
*        side of the edge is now used (new function PosToNested).
*        XyToNested: reject a negative cell index, which the division that
*        gives the facet index rounded into the first facet.
*     12-NOV-2026 (TIMJ):
*        AddRegion, AddPixelMask<X>: accept a MaxOrder of zero, starting at
*        order zero since there is no lower order to start at, rather than
*        report an error.
*     26-NOV-2026 (TIMJ):
*        AddRegion, AddPixelMask<X>: start at a lower order than the default
*        MinOrder when MinOrder has not been set and the bounding box of
*        the Region or pixel array would hold more than MAXBOX cells, and
*        test the cells of the initial grid in chunks (new function PutBox),
*        which cuts the memory used for a cell of the grid from about 500
*        bytes to the 16 that hold a cell found to be inside. The time and
*        memory used grew fourfold per order of MaxOrder for a large Region:
*        an 80 degree Circle at order 14 took 1.5 GB, and order 18 would
*        have taken hundreds of GB, where the Moc of the same Circle from a
*        coarser initial grid is the same but for a few cells on the
*        boundary.
*        MinOrder: document the default as MaxOrder-5, which is what the
*        code has always used, rather than MaxOrder-4.
*     12-NOV-2026 (TIMJ):
*        AddRegion: check that the Region does not extend beyond the box
*        that bounds its boundary (new function RegionBeyondBox), and if it
*        does find the cells of its complement, which the box does bound,
*        and negate them. A Region that covers about half the sky or more
*        can be the area outside its boundary in the projection used, and
*        its cells outside the box were left out of the Moc.
*     12-NOV-2026 (TIMJ):
*        astGetMocText: separate the cells of a string MOC with spaces, as
*        the MOC recommendation requires, rather than commas.
*     12-NOV-2026 (TIMJ):
*        astAddMocText: hold a range in a string MOC as a range rather than
*        as each of its values, of which there can be very many.
*     13-NOV-2026 (TIMJ):
*        Where a longitude is brought into range by removing one turn at
*        a time, remove whole turns with fmod first if it is far out of
*        range. The loops never ended for a very large value.
*     13-NOV-2026 (TIMJ):
*        Transform: if an error occurs, do not annul an output PointSet that
*        was supplied by the caller, who goes on to use it.
*     5-DEC-2026 (TIMJ):
*        astAddRegion: a MinOrder at or above MaxOrder tests every cell of
*        the bounding box at its centre. It used to test nine points in
*        each cell one order below and accept or drop the cells at MaxOrder
*        from their corners without testing their centres.
*        - astAddRegion descends only through the cells that the Region's
*        boundary passes through, found from a mesh of points along the
*        boundary, and decides every other cell from its centre. The
*        nine-point test of each cell could miss an island or a hole
*        smaller than a cell of the initial grid, and is now used only
*        for pixel masks and for Regions with no usable boundary mesh.
*        - The size of that mesh is chosen from the longest component
*        boundary of a compound Region, so a component of which only a
*        small piece is kept is still sampled at one point per cell, and
*        a Moc component's own cell size sets the margin of the search.
*        - The astAddRegion and MinOrder documentation describe the new
*        search.
*        - astAddRegion finds the bounding box of the Region from a mesh of
*        at least the default MeshSize, whatever MeshSize the caller set.
*     6-DEC-2026 (TIMJ):
*        astAddRegion and astAddPixelMask<X> report an AST__NOCNV error
*        when no Mapping can be found from the supplied celestial
*        coordinates to ICRS, as for a SkyFrame whose System is Unknown.
*        astAddRegion used to dereference the NULL FrameSet returned by
*        astConvert, and astAddPixelMask<X> used to align the grid Frames
*        of the array and the HEALPix projection instead and add the
*        wrong cells.
*     8-DEC-2026 (TIMJ):
*        astAddRegion: when the cells outside the Region are to be found
*        and negated (because the Region is negated or extends beyond the
*        box round its boundary), test the cells against the Region as
*        supplied and collect those it does not contain, rather than
*        collecting the cells inside the negated Region. The Closed
*        attribute applies to the negated Region too, so a cell whose
*        centre was on the boundary of a closed Region was left out of the
*        Moc, and one on the boundary of an open Region was included.
*     10-DEC-2026 (TIMJ):
*        AddPixelMask<X>: leave the Moc unchanged after an invalid operation
*        code, rather than reading an unset flag that could empty it.
*        Initialise variables in AddCell, AddMocData, CombineRanges,
*        MakeCorners, PutCell and RegBaseMesh that the compilers cannot prove
*        assigned. astGetCell_: call the member function as a statement
*        rather than returning its void result (-Wpedantic). Use an unsigned
*        range counter where it is compared with the number of ranges.
*     22-DEC-2026 (OS):
*        - Hold cell indices and the number of cells at an order in 64-bit
*        integers. The number of cells overflowed at the higher orders where
*        a size_t or a long has 32 bits.
*        - Dump and astLoadMoc: put the low word of each range bound in items
*        I and K and the high word in J and L on every host. The words were
*        in the order used by the host, so a dump could not be exchanged
*        between big-endian and little-endian systems.
*     28-DEC-2026 (TIMJ):
*        Use astSaveParent to save the pointers to inherited methods, so that
*        threads that initialise the class at the same time do not write to
*        the same variables.
*class--
*/

/* Module Macros. */
/* ============== */
/* Set the name of the class we are implementing. This indicates to
   the header files that define class interfaces that they should make
   "protected" symbols available. */
#define astCLASS Moc

/* Date type identification codes */
#define LONG_DOUBLE 0
#define DOUBLE 1
#define LONG_INT 2
#define UNSIGNED_LONG_INT 3
#define INT 4
#define UNSIGNED_INT 5
#define SHORT_INT 6
#define UNSIGNED_SHORT_INT 7
#define SIGNED_CHAR 8
#define UNSIGNED_CHAR 9
#define FLOAT 10

/* The declination (rads) at the transition between the polar and equatorial
   regions of the HEALPix projection - arcsin(2/3). */
#define THETAX 0.729727656226966

/* A value that is slightly less than to 0.5. Used as increments to be
   added to the grid coords at a cell centre, in order to get the grid
   coords at the cell edges. Using exactly 0.5 causes problems for cells
   that are adjacent to a discontinuity. */
#define HALF 0.49999

/* The maximum "npix" value for a given order. */
#define MaxNpix(order) (12*(INT64_C(1)<<(2*(order)))-1)

/* The largest number of cells that the initial grid placed over a Region
   or pixel mask by astAddRegion and astAddPixelMask may hold when the
   MinOrder attribute has not been set. The grid starts at a lower order
   than the default MinOrder if it would otherwise hold more. */
#define MAXBOX 262144

/* The largest number of points in the boundary mesh used to find the cells
   that the boundary of a Region passes through. It bounds the memory used
   by the mesh and by the keys of its cells; a longer boundary is sampled
   more coarsely and the search widens its margin to match. */
#define MESHMAX 2097152

/* Added to each grid index when a cell is packed into a 64 bit key, so that
   indices made negative by the safety margins round the bounding box pack
   as non-negative values. */
#define KEYBIAS ( (int64_t) 1 << 30 )

/* How PutCell treats a cell on the boundary path: decide it from its
   centre, subdivide it without testing it, or drop it without testing it. */
#define BSTATE_CENTRE 0
#define BSTATE_SPLIT 1
#define BSTATE_OUT 2

/* The number of cells of the initial grid that astAddRegion and
   astAddPixelMask test at one time, which bounds the memory used for
   the test points whatever the size of the grid. */
#define BOXCHUNK 65536

/* A 64 bit literal integer value of 1 */
#define ONE INT64_C(1)

/* The largest value that can have another decimal digit appended without
   overflowing an int64_t. */
#define MXVALUE ( ( INT64_MAX - 9 )/10 )

/* Absolute value (e.g. for path distance). */
#define ABS(x) ( ((x) < 0) ? - (x) : (x) )

/* Include files. */
/* ============== */

/* Configuration results */
/* --------------------- */

#if HAVE_CONFIG_H
#include <config.h>
#endif

/* Interface definitions. */
/* ---------------------- */

#include "channel.h"             /* I/O channels */
#include "cmpmap.h"              /* Compound mappings */
#include "cmpregion.h"           /* AST__AND/OR/XOR */
#include "error.h"               /* Error reporting facilities */
#include "fitschan.h"            /* Converts FITS headers to FrameSets */
#include "frame.h"               /* Coordinate system description */
#include "frameset.h"            /* Collections of inter-related Frames */
#include "globals.h"             /* Thread-safe global data access */
#include "mapping.h"             /* Position mappings */
#include "matrixmap.h"           /* Matrix Mappings */
#include "memory.h"              /* Memory allocation facilities */
#include "moc.h"                 /* Interface definition for this class */
#include "object.h"              /* Base Object class */
#include "permmap.h"             /* Axis permutations */
#include "polygon.h"             /* AST__LE/GT etc */
#include "region.h"              /* Frame regions (parent class) */
#include "pointlist.h"           /* Regions holding a set of points */
#include "shiftmap.h"            /* Shift of origin Mappings */
#include "skyframe.h"            /* Celestial coordinate systems */
#include "unitmap.h"             /* Unit Mappings */
#include "wcsmap.h"              /* AST__DR2D */
#include "winmap.h"              /* Mappings between windows */
#include "xphmap.h"              /* Mappings between HPX projection types */
#include "circle.h"              /* Circles */

/* Error code definitions. */
/* ----------------------- */
#include "ast_err.h"             /* AST error codes */

/* C header files. */
/* --------------- */
#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdarg.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <inttypes.h>

/* Type definitions. */
/* ================= */
typedef struct PixelMask {
   const void *data;
   void *value;
   void *bad;
   int type;
   AstDim nx;
   AstDim ny;
   int oper;
} PixelMask;

typedef struct CellList {
   int maxorder;
   AstXphMap *maps[ AST__MXORDHPX + 1 ];
   double *(ix[ AST__MXORDHPX + 1 ]);
   double *(iy[ AST__MXORDHPX + 1 ]);
   int len[ AST__MXORDHPX + 1 ];
   int64_t *(bkey[ AST__MXORDHPX + 1 ]); /* Sorted keys of the cells the boundary passes through */
   size_t nbkey[ AST__MXORDHPX + 1 ];    /* Number of keys at each order */
   int brad[ AST__MXORDHPX + 1 ];        /* Cells either side of a boundary cell to treat as boundary */
   int boundary;                         /* Are the boundary cells known? */
   int outside;                          /* Collect the cells outside the Region? */
} CellList;


struct Cell;
struct Corner;

typedef struct Cell {
   struct Corner *bl;
   struct Corner *tl;
   struct Corner *tr;
   struct Corner *br;
   int ix;
   int iy;
   char interior;
   char isolated;
   struct Cell *prev;
} Cell;

typedef struct Corner {
   double ra;
   double dec;
   double cosdec;
   struct Cell *cells[4];
   int ncell;
   char interior;
   char isolated;
   int icorner;
   int dist;
   int dist2;
   int prev_dist_backtrack;
   struct Corner *path_start;
   struct Corner *path_backtrack;
   struct Corner *path_wrong[4];
   struct Corner *prev;
} Corner;

typedef struct SinkData {
   char *string;
   size_t mxsize;
} SinkData;

typedef struct SourceData {
   const char *string;
   size_t mxsize;
} SourceData;

/* The cells read from a text MOC at one order. Each element is a range
   of NPIX values, held as a pair of values in "values": the first and
   the last NPIX value in the range. */
typedef struct List {
   int64_t nval;            /* Number of ranges */
   int64_t *values;          /* Two values for each range */
} List;

typedef struct EndPoint {
   int64_t value;
   int start;
} EndPoint;



/* Module Variables. */
/* ================= */

/* Table used by log2_64 function. */
static const int Tab64[64] = {
    63,  0, 58,  1, 59, 47, 53,  2,
    60, 39, 48, 27, 54, 33, 42,  3,
    61, 51, 37, 40, 49, 18, 28, 20,
    55, 30, 34, 11, 43, 14, 22,  4,
    62, 57, 46, 52, 38, 26, 32, 41,
    50, 36, 17, 19, 29, 10, 13, 21,
    56, 45, 25, 31, 35, 16,  9, 12,
    44, 24, 15,  8, 23,  7,  6,  5};

/* Table used by log2_32 function. */
static const int Tab32[32] = {
     0,  9,  1, 10, 13, 21,  2, 29,
    11, 14, 16, 18, 22, 25,  3, 30,
     8, 12, 20, 28, 15, 17, 24,  7,
    19, 27, 23,  6, 26,  5,  4, 31};

/* Address of this static variable is used as a unique identifier for
   member of this class. */
static int class_check;

/* Pointers to parent class methods which are extended by this class. */
static AstPointSet *(* parent_transform)( AstMapping *, AstPointSet *, int, AstPointSet *, int * );
static const char *(* parent_getattrib)( AstObject *, const char *, int * );
static int (* parent_testattrib)( AstObject *, const char *, int * );
static void (* parent_clearattrib)( AstObject *, const char *, int * );
static void (* parent_setattrib)( AstObject *, const char *, int * );
static int (* parent_equal)( AstObject *, AstObject *, int * );


#ifdef THREAD_SAFE
/* Create the function that initialises global data for this module. */
astMAKE_INITGLOBALS(Moc) {
   globals->Comp_Corner_tol = 0.0;
   globals->Comp_Corner_exact = 0;
   globals->Comp_Corner_loop = 0;
   globals->Comp_Decra_ptr1 = NULL;
   globals->Comp_Decra_ptr2 = NULL;
   globals->Class_Init = 0;
   globals->GetAttrib_Buff[ 0 ] = 0;
}

/* Define macros for accessing each item of thread specific global data. */
#define class_init astGLOBAL(Moc,Class_Init)
#define Comp_Corner_Tol astGLOBAL(Moc,Comp_Corner_tol)
#define Comp_Corner_Exact astGLOBAL(Moc,Comp_Corner_exact)
#define Comp_Corner_Loop astGLOBAL(Moc,Comp_Corner_loop)
#define class_vtab astGLOBAL(Moc,Class_Vtab)
#define getattrib_buff astGLOBAL(Moc,GetAttrib_Buff)
#define Comp_Decra_Ptr1 astGLOBAL(Moc,Comp_Decra_ptr1)
#define Comp_Decra_Ptr2 astGLOBAL(Moc,Comp_Decra_ptr2)


#include <pthread.h>


#else

static char getattrib_buff[ 51 ];

/* Define the class virtual function table and its initialisation flag
   as static variables. */
static AstMocVtab class_vtab;    /* Virtual function table */
static int class_init = 0;       /* Virtual function table initialised? */

/* Used to pass data to qsort comparison functions */
static double Comp_Corner_Tol = 0.0;
static int Comp_Corner_Exact = 0;
static int Comp_Corner_Loop = 0;
static double *Comp_Decra_Ptr1 = NULL;
static double *Comp_Decra_Ptr2 = NULL;

#endif

/* External Interface Function Prototypes. */
/* ======================================= */
/* The following functions have public prototypes only (i.e. no
   protected prototypes), so we must provide local prototypes for use
   within this module. */
AstMoc *astMocId_( const char *, ... );

/* Prototypes for Private Member Functions. */
/* ======================================== */
static AstFitsChan *GetMocHeader( AstMoc *, int * );
static AstFrame *FindSkyAxes( AstFrame *, const char *, int * );
static AstFrameSet *GetHPX12FrameSet( AstMoc *, int, int * );
static AstMapping *GetCachedMapping( AstMoc *, int, const char *, int * );
static AstPointSet *BoundaryMesh( AstRegion *, int, double *, int * );
static AstPointSet *RegBaseMesh( AstRegion *, int * );
static AstPointSet *Transform( AstMapping *, AstPointSet *, int, AstPointSet *, int * );
static AstRegion *GetDefUnc( AstRegion *, int * );
static AstDim ParentIndex( AstDim );
static Cell *MakeCell( int, int, int, Cell **, int * );
static double GetMocArea( AstMoc *, int * );
static double MeshLength( AstPointSet *, int * );
static double GetPixelArea( AstFrameSet *, const AstDim *, int * );
static double OrderToRes( int order );
static int BoundaryKeys( CellList *, AstPointSet *, int, double, int * );
static int Comp_corner( const void *, const void * );
static int Comp_decra( const void *, const void * );
static int Comp_endpoint( const void *, const void * );
static int Comp_range( const void *, const void * );
static int Comp_int64( const void *, const void * );
static int Equal( AstObject *, AstObject *, int * );
static int InBoundary( const CellList *, int, AstDim, AstDim );
static int MeshScale( AstRegion *, AstMapping *, int, double *, double *, int * );
static int RegPins( AstRegion *, AstPointSet *, AstRegion *, int **, int * );
static int RegTrace( AstRegion *, int, double *, double **, int * );
static int ResToOrder( double );
static int log2_32( int );
static int log2_64( int64_t );
static int TestCell( AstMoc *, int, int64_t, int, int * );
static int RegionBeyondBox( AstRegion *, AstMapping *, const AstDim[ 2 ], const AstDim[ 2 ], int * );
static int64_t CellKey( AstDim, AstDim );
static int64_t PosToNested( int, double, double );
static int64_t XyToNested( int, int, int );
static void AddCell( AstMoc *, int, int, int64_t, int * );
static void AddMocData( AstMoc *, int, int, int, int, int, const void *, int * );
static void AddMocString( AstMoc *, int, int, int, size_t, const char *, int *, int * );
static void AddRegion( AstMoc *, int, AstRegion *, int * );
static void AppendChildren( AstMoc *, Cell *, int, Cell **, int *);
static void ClearCache( AstMoc *, int * );
static void CombineRanges( AstMoc *, int, const char *, int * );
static void Copy( const AstObject *, AstObject *, int * );
static void Delete( AstObject *, int * );
static void Dump( AstObject *, AstChannel *, int * );
static void GetCell( AstMoc *, int, int *, int64_t *, int * );
static void GetMocData( AstMoc *, size_t, void *, int * );
static void GetMocString( AstMoc *, int, size_t, char *, size_t *, int * );
static void GetNorm( AstMoc *, const char *, int * );
static void IncorporateCells( AstMoc *, CellList *, int, int, int, const char *, int * );
static void MakeCorners( AstMoc *, int, Cell *, Corner **, int, int, int * );
static void MergeRanges( AstMoc *, int, int * );
static void NegateRanges( AstMoc *, int, int, int * );
static void NestedToXy( int64_t, int, int *, int * );
static void PutBox( AstMoc *, AstMapping **, const AstDim[ 2 ], const AstDim[ 2 ], int, CellList *, int, void *, int, const char *, int * );
static void PutCell( AstMoc *, AstMapping **, AstDim, AstDim *, AstDim *, int, CellList *, int, void *, int, int *, const char *, int * );
static void RegBaseBox( AstRegion *, double *, double *, int * );
static void Sink1( void *, size_t, const char *, int * );
static void Sink2( void *, size_t, const char *, int * );
static const char *Source1( void *, size_t *, int * );
static void TestPixels( PixelMask *, AstDim, AstPointSet *, int *, int *);
static void UsedChildren( CellList *, int, AstDim, const AstDim *, const AstDim *, int *, int * );

/* For debugging of astRegBaseMesh and astRegTrace. If the macro
   MESH_DEBUG is defined, output ascii tables will be created when the
   boundary of a MOC is plotted. The moctohtml script in the ast_tester
   subdirectory of AST will convert these ascii tables into an HTML file
   that allows the boundary-walking algorithm to be explored in a web
   browser. See moctohtml for more details. */
#ifdef MESH_DEBUG
static void dump_cell( AstMoc *, Cell *, int );
static void dump_corner( Corner *this, int );
static void dump_moc( AstMoc *, const char *, int *);
#endif

static const char *GetAttrib( AstObject *, const char *, int * );
static void ClearAttrib( AstObject *, const char *, int * );
static void SetAttrib( AstObject *, const char *, int * );
static int TestAttrib( AstObject *, const char *, int * );

static int GetMaxOrder( AstMoc *, int * );
static int TestMaxOrder( AstMoc *, int * );
static void ClearMaxOrder( AstMoc *, int * );
static void SetMaxOrder( AstMoc *, int, int * );

static int GetMinOrder( AstMoc *, int * );
static int TestMinOrder( AstMoc *, int * );
static void ClearMinOrder( AstMoc *, int * );
static void SetMinOrder( AstMoc *, int, int * );

static int GetMocType( AstMoc *, int * );
static int GetMocLength( AstMoc *, int * );



/* Define a macro that expands to a single prototype for function
   AddPixelMask for a given data type. Then use it to define all
   AddPixelMask prototypes for all data types. */
#define ADDPIXELMASK_PROTO(X,Xtype) \
static void AddPixelMask##X( AstMoc *, int, AstFrameSet *, Xtype, int, \
                             int, Xtype, const Xtype[], const AstDim[2], int * );

#if HAVE_LONG_DOUBLE     /* Not normally implemented */
ADDPIXELMASK_PROTO(LD,long double)
#endif
ADDPIXELMASK_PROTO(D,double)
ADDPIXELMASK_PROTO(L,long int)
ADDPIXELMASK_PROTO(UL,unsigned long int)
ADDPIXELMASK_PROTO(I,int)
ADDPIXELMASK_PROTO(UI,unsigned int)
ADDPIXELMASK_PROTO(S,short int)
ADDPIXELMASK_PROTO(US,unsigned short int)
ADDPIXELMASK_PROTO(B,signed char)
ADDPIXELMASK_PROTO(UB,unsigned char)
ADDPIXELMASK_PROTO(F,float)

/* Define a macro that expands to a single prototype for function
   GetSelectionBounds for a given data type and operation. */
#define GETSELECTIONBOUNDS_PROTO0(X,Xtype,Oper) \
static int GetSelectionBounds##Oper##X( Xtype, const Xtype[], const AstDim[ 2 ], AstDim *, AstDim *, AstDim *, AstDim *, int * );

/* Define a macro that expands to a set of prototypes for all operations
   for function GetSelectionBounds for a given data type. */
#define GETSELECTIONBOUNDS_PROTO(X,Xtype) \
GETSELECTIONBOUNDS_PROTO0(X,Xtype,LT) \
GETSELECTIONBOUNDS_PROTO0(X,Xtype,LE) \
GETSELECTIONBOUNDS_PROTO0(X,Xtype,EQ) \
GETSELECTIONBOUNDS_PROTO0(X,Xtype,GE) \
GETSELECTIONBOUNDS_PROTO0(X,Xtype,GT) \
GETSELECTIONBOUNDS_PROTO0(X,Xtype,NE)

/* Use the above macros to define all GetSelectionBounds prototypes for all
   data types and operations. */
#if HAVE_LONG_DOUBLE     /* Not normally implemented */
GETSELECTIONBOUNDS_PROTO(LD,long double)
#endif
GETSELECTIONBOUNDS_PROTO(D,double)
GETSELECTIONBOUNDS_PROTO(L,long int)
GETSELECTIONBOUNDS_PROTO(UL,unsigned long int)
GETSELECTIONBOUNDS_PROTO(I,int)
GETSELECTIONBOUNDS_PROTO(UI,unsigned int)
GETSELECTIONBOUNDS_PROTO(S,short int)
GETSELECTIONBOUNDS_PROTO(US,unsigned short int)
GETSELECTIONBOUNDS_PROTO(B,signed char)
GETSELECTIONBOUNDS_PROTO(UB,unsigned char)
GETSELECTIONBOUNDS_PROTO(F,float)



/* Member functions. */
/* ================= */
static void AddCell( AstMoc *this, int cmode, int order, int64_t npix,
                     int *status ) {
/*
*++
*  Name:
c     astAddCell
f     AST_ADDCELL

*  Purpose:
*     Adds a single HEALPix cell into an existing Moc.

*  Type:
*     Public virtual function.

*  Synopsis:
c     #include "moc.h"
c     void astAddCell( AstMoc *this, int cmode, int order, int64_t npix )
f     CALL AST_ADDCELL( THIS, CMODE, ORDER, NPIX, STATUS )

*  Class Membership:
*     Moc method.

*  Description:
*     This function modifies a Moc by combining it with a single
*     specified HEALPix cell. The way in which they are combined is
*     determined by the
c     "cmode" parameter.
f     CMODE parameter.

*  Parameters:
c     this
f     THIS = INTEGER (Given)
*        Pointer to the Moc to be modified.
c     cmode
f     CMODE = INTEGER (Given)
*        Indicates how the Moc and specified cell are to be combined. Any
*        of the following values may be supplied:
*        - AST__AND: If the specified cell is included in the Moc, it is
*        removed. Otherwise the Moc is left unchanged.
*        - AST__OR: If the specified cell is not included in the Moc, it is
*        added. Otherwise the Moc is left unchanged.
*        - AST__XOR: The specified cell is toggled - it is removed from
*        the Moc if originally present, and it is added to the Moc if not
*        originally present.
c     order
f     ORDER = INTEGER (Given)
*        The HEALPix order of the cell. An error is reported if this is
*        higher than the maximum order allowed in the Moc (as given by its
*        MaxOrder attribute). If no value has been set for the MaxOrder
*        attribute, calling this method causes it to be set to the supplied
*        order value. So the highest order cells should usually be added
*        first.
c     npix
f     NPIX = INTEGER*8 (Given)
*        The "npix" value identifying the required cell (see the MOC
*        recommendation for more details).
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*--
*/

/* Local Variables: */
   int irange;
   int maxorder = -1;
   int shift;
   int64_t *pr;
   int64_t ihigh;
   int64_t ilow;

/* Check the global error status. */
   if ( !astOK ) return;

/* Validate */
   if( order < 0 || order > AST__MXORDHPX ) {
      astError( AST__INVAR, "astAddCell(%s): Invalid value (%d) "
                "supplied for parameter 'order' - must be no greater "
                "than %d.", status, astGetClass( this ), order,
                AST__MXORDHPX );

   } else if( npix < 0 || npix > MaxNpix( order ) ) {
      astError( AST__INVAR, "astAddCell(%s): Invalid value (%" PRId64 ") "
                "supplied for parameter 'npix' - must be greater "
                "than 0 and less than %" PRId64 ".", status, astGetClass( this ),
                npix, MaxNpix( order ) + 1 );

/* Get MaxOrder, if set, and check "order" is no greater than MaxOrder. */
   } else if( astTestMaxOrder( this ) ) {
      maxorder = astGetMaxOrder( this );
      if( maxorder < order && astOK ) {
         astError( AST__INVAR, "astAddCell(%s): Invalid value (%d) "
                   "supplied for parameter 'order' - must be no "
                   "greater than the Moc's MaxOrder attribute (%d).",
                   status, astGetClass( this ), order, maxorder );
      }

/* If MaxOrder is not set, set it to "order". */
   } else {
      maxorder = order;
      astSetMaxOrder( this, order );
   }

/* Get the upper and lower bounds of the range of cells at MaxOrder
   that corresponds to the specified cell. */
   if( astOK ) {
      shift = 2*( maxorder - order );
      ilow = ( npix << shift );
      ihigh = ( (npix + 1 ) << shift ) - 1;

/*  Add this range to the array of ranges in the Moc. */
      irange = this->nrange++;
      this->range = astGrow( this->range, this->nrange, 2*sizeof(*(this->range)) );
      if( astOK ) {
         pr = this->range + 2*irange;
         pr[ 0 ] = ilow;
         pr[ 1 ] = ihigh;
      }

/* Normalise the Moc. */
      astMocNorm( this, cmode == AST__AND, cmode, irange, maxorder,
                  "astAddCell" );
   }
}

static void AddMocData( AstMoc *this, int cmode, int negate, int maxorder,
                        int len, int nbyte, const void *data, int *status ) {
/*
*++
*  Name:
c     astAddMocData
f     AST_ADDMOCDATA

*  Purpose:
*     Adds a FITS binary table into an existing Moc.

*  Type:
*     Public virtual function.

*  Synopsis:
c     #include "moc.h"
c     void astAddMocData( AstMoc *this, int cmode, int negate, int maxorder,
c                         int len, int nbyte, const void *data );
f     CALL AST_ADDMOCDATA( THIS, CMODE, NEGATE, MAXORDER, LEN, NBYTE, DATA,
f                          STATUS )

*  Class Membership:
*     Moc method.

*  Description:
*     This function modifies a Moc by combining it with a binary data array
*     describing a MOC read from a FITS binary table. The way in which they
*     are combined is determined by the
c     "cmode" parameter.
f     CMODE parameter.

*  Parameters:
c     this
f     THIS = INTEGER (Given)
*        Pointer to the Moc to be modified.
c     cmode
f     CMODE = INTEGER (Given)
*        Indicates how the Moc and data are to be combined. Any of the
*        following values may be supplied:
*        - AST__AND: The modified Moc is the intersection of the original
*        Moc and the data.
*        - AST__OR: The modified Moc is the union of the original Moc and
*        the data.
*        - AST__XOR: The modified Moc is the exclusive disjunction of the
*        original Moc and the data.
c     negate
f     NEGATE = LOGICAL (Given)
*        If
c        non-zero,
f        .FALSE.,
*        the cells added to the Moc will be those included in the
*        supplied data array.
*        If
c        zero,
f        .TRUE.,
*        the cells added to the Moc will be those not included in the
*        supplied data array.
c     maxorder
f     MAXORDER = INTEGER (Given)
*        The maximum HEALPix order to use. If a negative value is supplied,
*        the maximum order will be determined by searching the data array
*        (this will take extra time). In either case, if a value has already
*        been set for the MaxOrder attribute in the Moc, then the attribute
*        value is used in preference to the value supplied for this parameter.
*        Any HEALPix cells in the data array that refer to an order greater
*        than
c        "maxorder"
f        MAXORDER
*        are degraded to that resolution.
c     len
f     LEN = INTEGER (Given)
*        The length of the supplied array (i.e. the number of 4 or 8 byte
*        integer values it contains). Note, this class only supports binary
*        MOCs with lengths that can be represented in a 4 byte signed
*        integer.
c     nbyte
f     NBYTE = INTEGER (Given)
*        The number of bytes in each integer value stored in the supplied
*        array. Must be 4 or 8.
c     data
f     DATA( * ) = BYTE (Given)
c        Pointer to the
f        The
*        data array holding a description of a MOC in the form used by
*        FITS binary tables. See the IVOA MOC recommendation for details.
*        The values in this array are signed integers, each with the
*        number of bytes specified by parameter
c        "nbyte".
f        NBYTE.
*        The number of bytes in this array should be at least
c        "len*nbyte".
f        LEN*NBYTE.
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*  Notes:
*     - If no value has yet been set for attribute MaxOrder, then this
*     function will automatically set it to the value supplied for
c     "Maxorder",
f     MAXORDER,
*     or to the largest order present in the supplied binary MOC if
c     "Maxorder" is negative.
f     MAXORDER  is negative.
*--
*/

/* Local Variables: */
   const int *pni = NULL;
   const int64_t *pnk = NULL;
   int icell;
   int irange;
   int nold;
   int order;
   int shift;
   int64_t *pr;
   int64_t ihigh;
   int64_t ilow;
   int64_t npix;
   int64_t nuniq;

/* Check the global error status. */
   if ( !astOK ) return;

/* Validate */
   if( nbyte != 4 && nbyte != 8 ) {
      astError( AST__INVAR, "astAddMocData(%s): Invalid value (%d) "
                "supplied for parameter 'nbyte' - must be 4 or 8",
                status, astGetClass( this ), nbyte );

   } else if( maxorder > AST__MXORDHPX ) {
      astError( AST__INVAR, "astAddMocData(%s): Invalid value (%d) "
                "supplied for parameter 'maxorder' - must be no greater "
                "than %d.", status, astGetClass( this ), maxorder,
                AST__MXORDHPX );

   } else if( len < 0 ) {
      astError( AST__INVAR, "astAddMocData(%s): Invalid value (%d) "
                "supplied for parameter 'len' - must be greater "
                "than 0.", status, astGetClass( this ), len );

/* If the supplied MOC is empty (i.e. len==0) then the resulting Moc
   will be unchanged unless "cmode" is AST__AND, in which case the
   resulting Moc will be empty. */
   } else if( len == 0 ) {
      if( cmode == AST__AND ) {
         this->nrange = 0;
         this->range = astFree( this->range );
         ClearCache( this, status );
      }

/* Otherwise, read a MOC from the data array and combine it with the
   supplied Moc. */
   } else {

/* Check every value before any is used. A NUNIQ value below 4 encodes no
   cell (4 is cell 0 at order 0). */
      nuniq = 4;
      if( nbyte == 4 ) {
         pni = data;
         for( icell = 0; icell < len; icell++ ) {
            nuniq = *(pni++);
            if( nuniq < 4 ) break;
         }
      } else {
         pnk = data;
         for( icell = 0; icell < len; icell++ ) {
            nuniq = *(pnk++);
            if( nuniq < 4 ) break;
         }
      }
      if( nuniq < 4 ) {
         astError( AST__INMOC, "astAddMocData(%s): Invalid NUNIQ value (%"
                   PRId64 ") at element %d of the supplied data - must be "
                   "at least 4.", status, astGetClass( this ), nuniq, icell );
         return;
      }

/* If the MaxOrder attribute is set in the Moc, use it in preference to
   the value supplied for parameter "maxorder". */
      if( astTestMaxOrder( this ) ) {
         maxorder = astGetMaxOrder( this );

/* Otherwise, we use the supplied "maxorder" value. If "maxorder" was
   not supplied (i.e. is negative), make an initial pass through the array
   to determine the maximum order. */
      } else {
         if( maxorder < 0 ) {
            if( nbyte == 4 ) {
               pni = data;
               for( icell = 0; icell < len; icell++ ) {
                  order = log2_32( *(pni++) / 4 ) / 2;
                  if( order > maxorder ) maxorder = order;
               }
            } else {
               pnk = data;
               for( icell = 0; icell < len; icell++ ) {
                  order = log2_64( *(pnk++) / 4 ) / 2;
                  if( order > maxorder ) maxorder = order;
               }
            }
         }

/* Use this value as the Moc's MaxOrder attribute value from now on. */
         astSetMaxOrder( this, maxorder );
      }

/* Check no error has occurred (e.g. maxorder not given but
   value in array greater than AST__MXORDHPX). */
      if( astOK ) {

/* Record the orginal number of ranges in the Moc. */
         nold = this->nrange;

/* Convert the supplied MOC data to a list of ranges of cells at
  "maxorder" and append to the end of the ranges currently in the Moc. */
         if( nbyte == 4 ) {
            pni = data;
         } else {
            pnk = data;
         }
         for( icell = 0; icell < len; icell++ ) {

/* Decode the data value (a "nuniq" value) to get the order and npix, using
   a fast log2 function. */
            if( nbyte == 4 ) {
               order = log2_32( *pni / 4 ) / 2;
               npix = *(pni++) - ( 1 << (2 + 2*order) );
            } else {
               order = log2_64( *pnk / 4 ) / 2;
               npix = *(pnk++) - ( ONE << (2 + 2*order) );
            }

/* Get the upper and lower bounds of the cells at maxorder contained
   within this cell at order. */
            shift = 2*( maxorder - order );
            if( shift > 0 ) {
               ilow = ( npix << shift );
               ihigh = ( (npix + 1 ) << shift ) - 1;
            } else {
               ilow = ( npix >> -shift );
               ihigh = ( npix >> -shift );
            }

/* Append this as a new range to the Moc. */
            irange = this->nrange++;
            this->range = astGrow( this->range, this->nrange, 2*sizeof(*(this->range)) );
            if( astOK ) {
               pr = this->range + 2*irange;
               pr[ 0 ] = ilow;
               pr[ 1 ] = ihigh;
            } else {
               break;
            }
         }

/* Normalise the Moc. */
         astMocNorm( this, negate, cmode, nold, maxorder, "astAddMocData" );
      }
   }
}

static void AddMocString( AstMoc *this, int cmode, int negate, int maxorder,
                          size_t len, const char *string, int *json,
                          int *status ) {
/*
*++
*  Name:
c     astAddMocString
f     AST_ADDMOCSTRING

*  Purpose:
*     Adds a JSON or string-encoded MOC into an existing Moc.

*  Type:
*     Public virtual function.

*  Synopsis:
c     #include "moc.h"
c     void astAddMocString( AstMoc *this, int cmode, int negate, int maxorder,
c                           size_t len, const char*string, int *json );
f     CALL AST_ADDMOCSTRING( THIS, CMODE, NEGATE, MAXORDER, LEN, STRING,
f                            JSON, STATUS )

*  Class Membership:
*     Moc method.

*  Description:
*     This function modifies a Moc by combining it with the MOC described
*     by the supplied string - assumed to be encoded using either the string
*     or JSON serialisation described in the MOC recommendation. The way in
*     which they are combined is determined by the
c     "cmode" parameter.
f     CMODE parameter.

*  Parameters:
c     this
f     THIS = INTEGER (Given)
*        Pointer to the Moc to be modified.
c     cmode
f     CMODE = INTEGER (Given)
*        Indicates how the supplied MOC is to be combined with the
*        existing Moc. Any of the following values may be supplied:
*        - AST__AND: The modified Moc is the intersection of the original
*        Moc and the sipplied MOC.
*        - AST__OR: The modified Moc is the union of the original Moc and
*        the supplied MOC.
*        - AST__XOR: The modified Moc is the exclusive disjunction of the
*        original Moc and the supplied MOC.
c     negate
f     NEGATE = LOGICAL (Given)
*        If
c        non-zero,
f        .FALSE.,
*        the cells added to the existing Moc will be those included in the
*        supplied MOC.
*        If
c        zero,
f        .TRUE.,
*        the cells added to the existing Moc will be those not included in the
*        supplied MOC.
c     maxorder
f     MAXORDER = INTEGER (Given)
*        The maximum HEALPix order to use. If a negative value is supplied,
*        the maximum order will be determined by searching the supplied MOC
*        (this will take extra time). In either case, if a value has already
*        been set for the MaxOrder attribute in the Moc, then the attribute
*        value is used in preference to the value supplied for this parameter.
*        Any HEALPix cells in the supplied MOC that refer to an order greater
*        than
c        "maxorder"
f        MAXORDER
*        are ignored.
c     len
f     LEN = INTEGER (Given)
*        The number of characters to read from the supplied string. If
*        this is greater than the length of the string, it is ignored and the
*        whole string is read.
c     string
f     STRING = CHARACTER * ( * ) (Given)
c        Pointer to the
f        The
*        array of characters holding the supplied MOC. It should be
*        encoded using either the string or JSON serialisation described
*        in the MOC recommendation. The used serialisation is determined
*        from the first non-blank character, which should be either a
*        curly brace ('{'- JSON serialisation) or a digit (string
*        serialisation).
c     json
f     JSON = LOGICAL (Returned)
c        Pointer to an int in which to return a
f        A
*        boolean flag indicating if the supplied string was interpreted
c        using the JSON (non-zero) or string (zero) serialisation.
f        using the JSON (.TRUE.) or string (.FALSE.) serialisation.
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*  Notes:
*     - If no value has yet been set for attribute MaxOrder, then this
*     function will automatically set it to the value supplied for
c     "Maxorder",
f     MAXORDER,
*     or to the largest order present in the supplied string MOC if
c     "Maxorder" is negative.
f     MAXORDER  is negative.
*--
*/

/* Local Variables: */
   int nold;
   SourceData data;

/* Check the global error status. */
   if ( !astOK ) return;

/* Validate */
   if( maxorder > AST__MXORDHPX ) {
      astError( AST__INVAR, "astAddMocString(%s): Invalid value (%d) "
                "supplied for parameter 'maxorder' - must be no greater "
                "than %d.", status, astGetClass( this ), maxorder,
                AST__MXORDHPX );

/* If the supplied MOC is empty (i.e. len==0) then the resulting Moc
   will be unchanged unless "cmode" is AST__AND, in which case the
   resulting Moc will be empty. */
   } else if( len == 0 ) {
      if( cmode == AST__AND ) {
         this->nrange = 0;
         this->range = astFree( this->range );
         ClearCache( this, status );
      }

/* Otherwise, read a MOC from the string and combine it with the supplied
   Moc. */
   } else {
      nold = this->nrange;
      data.string = string;
      data.mxsize = len;
      astAddMocText( this, maxorder, Source1, &data, "astAddMocString", json );
      astMocNorm( this, negate, cmode, nold, astGetMaxOrder( this ),
                  "astAddMocString" );
   }
}

void astAddMocText_( AstMoc *this, int maxorder,
                     const char *(*source)( void *, size_t *nc, int * ),
                     void *data, const char *method, int *json, int *status ){
/*
*+
*  Name:
*     astAddMocText

*  Purpose:
*     Adds a JSON or string-encoded MOC into an existing Moc but does not
*     normalise.

*  Type:
*     Protected function.

*  Synopsis:
*     #include "moc.h"
*     void astAddMocText_( AstMoc *this, int maxorder,
*                          const char *(*source)( void *, size_t *, int * ),
*                          void *data, const char *method, int *json )

*  Class Membership:
*     Moc method.

*  Description:
*     This function identifies the ranges of cells at "maxorder" that are
*     included in the supplied JSON or string-encoded MOC, and appends them
*     to the cell ranges stored in the supplied Moc. It does not normalise
*     the Moc (astMocNorm should be called to do this one all ranges have
*     been added to the Moc).

*  Parameters:
*     this
*        Pointer to the Moc to be modified.
*     maxorder
*        The maximum HEALPix order to use. If a negative value is supplied,
*        the maximum order will be determined by searching the supplied MOC.
*        In either case, if a value has already been set for the MaxOrder
*        attribute in the Moc, then the attribute value is used in preference
*        to the value supplied for this parameter. Any HEALPix cells in the
*        supplied MOC that refer to an order greater than "maxorder" are
*        degraded to that resolution.
*     source
*        A function that will be called to read in each section of the MOC's
*        string representation. It should have the following synopsis:
*
*        const char *source( void *data, size_t *nc, int *status )
*
*        The source function should return a pointer to a string holding the
*        next set of characters within the JSON or string encoded MOC. It
*        should also return the maximum number of characters (nc) to be
*        used from the string. If a null character is found in the string
*        before 'nc' characters have been read, parsing of the string
*        ends at that point. The "data" pointer can be used for any purpose.
*        A NULL pointer should be returned if there are no more characters
*        to return.
*     data
*        A pointer to an arbitrary structure to be passed to the source
*        function. Can be NULL.
*     method
*        Method name to include in error messages.
*     json
*        Pointer to an int in which to return a boolean flag indicating if
*        the supplied string was interpreted using the JSON (non-zero) or
*        string (zero) serialisation.

*  Notes:
*     - If no value has yet been set for attribute MaxOrder, then this
*     function will automatically set it to the value supplied for "Maxorder",
*     or to the largest order present in the supplied MOC if "Maxorder"
*     is negative.
*-
*/

/* Local Variables: */
   List orders[ 1 + AST__MXORDHPX ];
   const char *text;
   const char *pt;
   const char *pend;
   int first;
   int irange;
   int isrange;
   int mxord;
   int order;
   int shift;
   int state;
   int64_t *pr;
   int64_t ihigh;
   int64_t ilow;
   int64_t ipix;
   int64_t npix0;
   int64_t npix;
   int64_t nval;
   int64_t *values;
   size_t nc;

/* Initialise */
   *json = 0;

/* Check the global error status. */
   if ( !astOK ) return;

/* Validate */
   if( maxorder > AST__MXORDHPX ) {
      astError( AST__INVAR, "%s(%s): Invalid value (%d) supplied for parameter"
                " 'maxorder' - must be no greater than %d.", status, method,
                astGetClass( this ), maxorder, AST__MXORDHPX );

/* Otherwise, read in and process the text. */
   } else {

/* Initialise the maximum order found in the text. */
      mxord = -1;

/* Initialise the current order and npix value. */
      order = -1;
      npix = 0;

/* Indicate we are not in a string-format range. */
      isrange = 0;
      npix0 = 0;

/* Indicate we are currently looking for the first non-space character,
   from which we determine the format of the supplied string. */
      state = 0;

/* Use the source function to get a pointer to a null-terminated string
   holding the first characters to read. */
      text = (*source)( data, &nc, status );

/* Initialise the list of NPIX values at each order. Then reset the
   current order, which the loop uses, so that a string MOC that gives no
   order is detected. */
      for( order = 0; order <= AST__MXORDHPX; order++ ) {
         orders[ order ].nval = 0;
         orders[ order ].values = NULL;
      }
      order = -1;

/* Loop to parse all available text. This loop populates the above array
   of "Order" structures, which hold the orders used, and the NPIX values
   at each order. It also determines the maximum order. But it does not
   modifiy the supplied Moc structure. */
      while( text && astOK ) {

/* Process each character in the current text string, Stop when 'nc'
   characters have been read or a null character is encountered, which ever
   happens first.  */
         pend = text + nc;
         pt = text;
         while( pt < pend && *pt ){

/* If we are currently looking for the first non-space character... */
            if( state == 0 ) {

/* If the first non-space character is an opening curly brace, assume the
   text uses JSON-serialisation, and indicate we are now looking for an
   order value. */
               if( *pt == '{' ) {
                  *json = 1;
                  state = 1;

/* If the first non-space character is a digit, assume the text uses
   string-serialisation, and indicate we are now looking for an order
   value. Backup by one character so that the digit is re-read on the
   next pass. */
               } else if( isdigit( *pt ) ) {
                  *json = 0;
                  state = 1;
                  pt--;

/* If the first non-space character is anything else, report an error. */
               } else if( !isspace( *pt ) ) {
                  astError( AST__INMOC, "%s(%s): Invalid textual MOC supplied: '%.30s...'",
                            status, method, astGetClass( this ), pt );
                  astError( AST__INMOC, "Cannot determine the serialisation from "
                            "the first character.", status );
                  break;
               }

/* First deal with JSON-serialisation. */
            } else if( *json ) {

/* If we are looking for the double quote starting an order value, skip
   spaces until we find a double quote... */
               if( state == 1 ) {
                  if( *pt == '"' ) {
                     order = 0;
                     state = 2;
/* A closing curly brace before any order is an empty MOC. */
                  } else if( *pt == '}' && order < 0 ) {
                     state = 9;
                  } else if( !isspace( *pt ) ) {
                     astError( AST__INMOC, "%s(%s): Invalid JSON MOC supplied: '%.30s...'",
                               status, method, astGetClass( this ), text );
                     astError( AST__INMOC, "Expected double quote at '%.15s'.",
                               status, pt );
                     break;
                  }

/* If we are looking for the digits in an order value, record digits until
   we find a double quote... */
               } else if( state == 2 ) {
                  if( isdigit( *pt ) ) {
                     order = ( *pt - '0' ) + 10*order;
                     if( order > AST__MXORDHPX ){
                        astError( AST__INMOC, "%s(%s): Error reading JSON MOC: '%.30s...'",
                                  status, method, astGetClass( this ), text );
                        astError( AST__INMOC, "Invalid MOC order %d encountrered.",
                                  status, order );
                        break;
                     }
                  } else if( *pt == '"' ) {
                     state = 3;
                  } else {
                     astError( AST__INMOC, "%s(%s): Invalid JSON MOC supplied: '%.30s...'",
                               status, method, astGetClass( this ), text );
                     astError( AST__INMOC, "Expected double quote or digit "
                               "at '%.15s'.", status, pt );
                     break;
                  }

/* If we are looking for the colon following an order value, skip spaces
   until we find a colon. */
               } else if( state == 3 ) {
                  if( *pt == ':' ) {
                     state = 4;
                  } else if( !isspace( *pt ) ) {
                     astError( AST__INMOC, "%s(%s): Invalid JSON MOC supplied: '%.30s...'",
                               status, method, astGetClass( this ), text );
                     astError( AST__INMOC, "Expected colon at '%.15s'.",
                               status, pt );
                     break;
                  }

/* If we are looking for the opening square bracket that marks the start
   of a list of NPIX values, skip spaces until we find an opening square
   bracket. */
               } else if( state == 4 ) {
                  if( *pt == '[' ) {
                     first = 1;
                     state = 5;
                  } else if( !isspace( *pt ) ) {
                     astError( AST__INMOC, "%s(%s): Invalid JSON MOC supplied: '%.30s...'",
                               status, method, astGetClass( this ), text );
                     astError( AST__INMOC, "Expected opening square bracket "
                               "at '%.15s'.", status, pt );
                     break;
                  }

/* If we are looking for the first digit in an NPIX value, skip spaces until
   we find a digit. Record the digit. Note an empty list of NPIX values is
   acceptable so also check for a closing square bacrket so long as we
   have not yet found any NPIX values in this list. */
               } else if( state == 5 ) {
                  if( isdigit( *pt ) ){
                     state = 6;
                     npix = *pt - '0';

                  } else if( first && *pt == ']' ){
                     if( order > mxord ) mxord = order;
                     state = 8;

                  } else if( !isspace( *pt ) ) {
                     astError( AST__INMOC, "%s(%s): Invalid JSON MOC supplied: '%.30s...'",
                               status, method, astGetClass( this ), text );
                     astError( AST__INMOC, "Expected digit at '%.15s'.",
                               status, pt );
                     break;
                  }

/* If we are looking for the terminator marking the end of an NPIX value,
   skip digits until we find a space, comma or closing square bracket.
   Update the NPIX value with any digits. */
               } else if( state == 6 ) {
                  first = 0;

                  if( isdigit( *pt ) ){
                     if( npix > MXVALUE ) {
                        astError( AST__INMOC, "%s(%s): Invalid JSON MOC supplied: '%.30s...'",
                                  status, method, astGetClass( this ), text );
                        astError( AST__INMOC, "Value too large at '%.15s'.",
                                  status, pt );
                        break;
                     }
                     npix = ( *pt - '0' ) + 10*npix;
                  } else if( isspace( *pt ) ) {
                     state = 7;
                  } else if( *pt == ',' ) {
                     state = 5;
                  } else if( *pt == ']' ) {
                     state = 8;
                  } else {
                     astError( AST__INMOC, "%s(%s): Invalid JSON MOC supplied: '%.30s...'",
                               status, method, astGetClass( this ), text );
                     astError( AST__INMOC, "Expected digit, comma or "
                               "closing square bracket at '%.15s'.", status, pt );
                     break;
                  }

/* When the NPIX value is complete append it to the current list of NPIX
   values for the current order. */
                  if( state != 6 ) {
                     nval = orders[ order ].nval;
                     if( nval == 0 && order > mxord ) mxord = order;
                     values = astGrow( orders[ order ].values, nval + 1,
                                       2*sizeof( *values ) );
                     if( astOK ) {
                        values[ 2*nval ] = npix;
                        values[ 2*nval + 1 ] = npix;
                        orders[ order ].values = values;
                        orders[ order ].nval = nval + 1;
                     }
                  }

/* If we are looking for a comma or closing square bracket marking the
   end of an NPIX value, skip spaces until we find one. */
               } else if( state == 7 ) {
                  if( *pt == ',' ){
                     state = 5;
                  } else if( *pt == ']' ) {
                     state = 8;
                  } else if( !isspace( *pt ) ) {
                     astError( AST__INMOC, "%s(%s): Invalid JSON MOC supplied: '%.30s...'",
                               status, method, astGetClass( this ), text );
                     astError( AST__INMOC, "Expected comma or closing "
                               "square bracket at '%.15s'.", status, pt );
                     break;
                  }

/* If we are looking for a comma or closing curly brace following a list
   of NPIX values, skip spaces until we find one. */
               } else if( state == 8 ) {
                  if( *pt == ',' ){
                     state = 1;
                  } else if( *pt == '}' ) {
                     state = 9;
                  } else if( !isspace( *pt ) ) {
                     astError( AST__INMOC, "%s(%s): Invalid JSON MOC supplied: '%.30s...'",
                               status, method, astGetClass( this ), text );
                     astError( AST__INMOC, "Expected comma or closing "
                               "curly brace at '%.15s'.", status, pt );
                     break;
                  }

/* If we are looking for any non-space characters following the closing
   curly brace, report an error if any are found. */
               } else if( state == 9 ) {
                  if( !isspace( *pt ) ) {
                     astError( AST__INMOC, "%s(%s): Invalid JSON MOC supplied: '%.30s...'",
                               status, method, astGetClass( this ), text );
                     astError( AST__INMOC, "Illegal non-blank characters "
                               "following final closing curly brace at '%.15s'.",
                               status, pt );
                     break;
                  }

/* No other state value should be encountered. */
               } else {
                  astError( AST__INMOC, "%s(%s): Invalid JSON 'state' value "
                            "(%d) (internal AST programming error).", status,
                            method, astGetClass( this ), state );
                  break;
               }

/* Now deal with string-serialisation. */
            } else {

/* If we are looking for the first digit of an order or npix value, skip
   spaces until we find a digit. We do not know yet whether it is an order
   or npix value, but we use "npix" to record the value anyway. */
               if( state == 1 ) {
                  if( isdigit( *pt ) ) {
                     npix = *pt - '0';
                     state = 2;
                  } else if( !isspace( *pt ) ) {
                     astError( AST__INMOC, "%s(%s): Invalid string MOC supplied: '%.30s...'",
                               status, method, astGetClass( this ), text );
                     astError( AST__INMOC, "Expected digit at '%.15s'.",
                               status, pt );
                     break;
                  }

/* If we are looking for the second and subsequent digits in an order or
   npix value, record digits until we find a space, comma, slash or dash... */
               } else if( state == 2 ) {

/* digit - update the order or npix value recorded in "npix". */
                  if( isdigit( *pt ) ) {
                     if( npix > MXVALUE ) {
                        astError( AST__INMOC, "%s(%s): Invalid string MOC supplied: '%.30s...'",
                                  status, method, astGetClass( this ), text );
                        astError( AST__INMOC, "Value too large at '%.15s'.",
                                  status, pt );
                        break;
                     }
                     npix = ( *pt - '0' ) + 10*npix;

/* space or comma - the value previously recorded is an npix value,
   either a single npix value or the end of a range of npix values.
   Record the npix values and then look for the start of the next
   numerical value. Report an error if the order has not yet been
   specified. */
                  } else if( isspace( *pt ) || *pt == ',') {
                     if( order < 0 ) {
                        astError( AST__INMOC, "%s(%s): Invalid string MOC supplied: '%.30s...'",
                                  status, method, astGetClass( this ), text );
                        astError( AST__INMOC, "No order value found at start "
                                  "of string.", status );
                        break;
                     }

                     if( !isrange ) {
                        npix0 = npix;
                     } else if( npix >= npix0 ){
                        isrange = 0;
                     } else {
                        astError( AST__INMOC, "%s(%s): Invalid string MOC supplied: '%.30s...'",
                                  status, method, astGetClass( this ), text );
                        astError( AST__INMOC, "Range start (%" PRId64 ") is after range "
                                  "end (%" PRId64 ").", status, npix0, npix );
                        break;
                     }

/* Record the range, which is a single value if no range was given. A
   range is not expanded into its values, of which there can be very
   many. */
                     nval = orders[ order ].nval;
                     values = astGrow( orders[ order ].values, nval + 1,
                                       2*sizeof( *values ) );
                     if( astOK ) {
                        values[ 2*nval ] = npix0;
                        values[ 2*nval + 1 ] = npix;
                        orders[ order ].values = values;
                        orders[ order ].nval = nval + 1;
                     }

                     state = 1;

/* slash - the value previously recorded is an order value. Update the
   maximum order and then look for the start of the next numerical value. */
                  } else if( *pt == '/' ) {
                     if( npix > AST__MXORDHPX ){
                        astError( AST__INMOC, "%s(%s): Error reading string MOC: '%.30s...'",
                                  status, method, astGetClass( this ), text );
                        astError( AST__INMOC, "Invalid MOC order %" PRId64
                                  " encountrered.", status, npix );
                        break;
                     }
                     order = npix;
                     if( order > mxord ) mxord = order;
                     state = 1;

/* dash - the value previously recorded is an npix value marking the
   start of a range. Remember the range start then look for the start
   of the next numerical value. */
                  } else if( *pt == '-' ) {
                     isrange = 1;
                     npix0 = npix;
                     state = 1;

                  } else {
                     astError( AST__INMOC, "%s(%s): Invalid string MOC supplied: '%.30s...'",
                               status, method, astGetClass( this ), text );
                     astError( AST__INMOC, "Illegal character at '%.15s'.",
                               status, pt );
                     break;
                  }

/* No other state value should be encountered. */
               } else {
                  astError( AST__INMOC, "%s(%s): Invalid string 'state' value "
                            "(%d) (internal AST programming error).", status,
                            method, astGetClass( this ), state );
                  break;
               }
            }

/* Advance to look at the next character in the text string. */
            pt++;
         }

/* Use the source function to get a pointer to a null-terminated string
   holding the next set of characters to read. NULL is returned if there
   are no more characters to read. */
         text = (*source)( data, &nc, status );
      }

/* Check no error has occurred. */
      if( astOK ) {

/* Report an error if no text was obtained. */
         if( state == 0 ) {
            astError( AST__INMOC, "%s(%s): Blank MOC text supplied.",
                      status, method, astGetClass( this ) );

/* Check JSON mocs are terminated properly. */
         } else if( *json ) {
            if( state != 9 && astOK ) {
               astError( AST__INMOC, "%s(%s): Invalid JSON MOC supplied: '%.30s...'",
                         status, method, astGetClass( this ), text ? text : "" );
               astError( AST__INMOC, "No closing curly brace found.", status );
            }

/* Incorporate any final numerical value in a string moc. The end of
   string is like a terminator (space or comma) in "state 2" for
   string mocs above. */
         } else if( state == 2 ) {
            if( order < 0 ) {
               astError( AST__INMOC, "%s(%s): Invalid string MOC supplied: '%.30s...'",
                         status, method, astGetClass( this ), text ? text : "" );
               astError( AST__INMOC, "No order value found at start of string.",
                         status );

/* A range must not end before it starts, as checked above for a range
   that is not at the end of the string. */
            } else if( isrange && npix < npix0 ) {
               astError( AST__INMOC, "%s(%s): Invalid string MOC supplied: '%.30s...'",
                         status, method, astGetClass( this ), text ? text : "" );
               astError( AST__INMOC, "Range start (%" PRId64 ") is after range "
                         "end (%" PRId64 ").", status, npix0, npix );

            } else {
               if( !isrange ) {
                  npix0 = npix;
               } else {
                  isrange = 0;
               }

               nval = orders[ order ].nval;
               values = astGrow( orders[ order ].values, nval + 1,
                                 2*sizeof( *values ) );
               if( astOK ) {
                  values[ 2*nval ] = npix0;
                  values[ 2*nval + 1 ] = npix;
                  orders[ order ].values = values;
                  orders[ order ].nval = nval + 1;
               }
            }
         }

/* Check every NPIX value is a cell at its order, of which there are
   12*4^order, before the Moc is changed. A range does not end before it
   starts, so only its last value needs to be checked. */
         for( order = 0; order <= AST__MXORDHPX && astOK; order++ ) {
            for( ipix = 0; ipix < orders[ order ].nval; ipix++ ) {
               if( orders[ order ].values[ 2*ipix + 1 ] >=
                   ( 12*( ONE << ( 2*order ) ) ) ) {
                  astError( AST__INMOC, "%s(%s): Invalid NPIX value (%" PRId64 ") "
                            "for order %d in the supplied MOC - there are "
                            "%" PRId64 " cells at that order.", status,
                            method, astGetClass( this ),
                            orders[ order ].values[ 2*ipix + 1 ], order,
                            12*( ONE << ( 2*order ) ) );
                  break;
               }
            }
         }

/* If the MaxOrder attribute is set in the Moc, use it in preference to
   the value supplied for parameter "maxorder". */
         if( astTestMaxOrder( this ) ) {
            maxorder = astGetMaxOrder( this );

/* Otherwise, we use the supplied "maxorder" value unless "maxorder" was
   not supplied (i.e. is negative), in which case we use the value
   determind above from the supplied text. */
         } else {
            if( maxorder < 0 ) {
               if( mxord < 0 && astOK ) {
                  astError( AST__INMOC, "%s(%s): Failed to read string MOC.",
                         status, method, astGetClass( this ) );
                  astError( AST__INMOC, "No order value found.", status );
               } else {
                  maxorder = mxord;
               }
            }
            astSetMaxOrder( this, maxorder );
         }

/* For each order and range of NPIX values found during the parsing of
   the text (except for any that have an order greater than 'maxorder',
   which are ignored), get the upper and lower bounds of the cells at
   maxorder contained within the range, and append this as a new range to
   the Moc. */
         for( order = 0; order <= astMAX( maxorder, mxord ); order++ ) {
            nval = orders[ order ].nval;
            values = orders[ order ].values;
            shift = 2*( maxorder - order );

            for( ipix = 0; ipix < nval; ipix++,values += 2 ){

               if( shift > 0 ) {
                  ilow = ( values[ 0 ] << shift );
                  ihigh = ( ( values[ 1 ] + 1 ) << shift ) - 1;
               } else {
                  ilow = ( values[ 0 ] >> -shift );
                  ihigh = ( values[ 1 ] >> -shift );
               }

/* Count the new range only once there is room for it, and add none if
   the text could not be read, so that the Moc is left as it was. */
               if( !astOK ) break;
               irange = this->nrange;
               this->range = astGrow( this->range, irange + 1, 2*sizeof(*(this->range)) );
               if( astOK ) {
                  this->nrange++;
                  pr = this->range + 2*irange;
                  pr[ 0 ] = ilow;
                  pr[ 1 ] = ihigh;
               } else {
                  break;
               }
            }

/* Free the list of NPIX values at each order. */
            orders[ order ].values = astFree( orders[ order ].values );
         }

/* Free the list of NPIX values at any unused orders. */
         for( ; order <= AST__MXORDHPX; order++ ) {
            orders[ order ].values = astFree( orders[ order ].values );
         }
      }
   }
}

/*
*++
*  Name:
c     astAddPixelMask<X>
f     AST_ADDPIXELMASK<X>

*  Purpose:
*     Add a set of pixels to a Moc

*  Type:
*     Public function.

*  Synopsis:
c     #include "moc.h"
c     void astAddPixelMask<X>( AstMoc *this, int cmode, AstFrameSet *wcs,
c                              <Xtype> value, int oper, int flags,
c                              <Xtype> badval, const <Xtype> array[],
c                              const int dims[2] )
f     CALL AST_ADDPIXELMASK<X>( THIS, CMODE, WCS, VALUE, OPER, FLAGS,
f                               BADVAL, ARRAY, DIMS, STATUS )

*  Class Membership:
*     Moc method.

*  Description:
*     This is a set of functions that modifies a Moc by combining it
*     with a subset of the pixel positions contained within a supplied
*     2-dimensional array. A FrameSet must be supplied describing the World
*     Coordinate Systems associated with the array. The current Frame of
*     this FrameSet must be a SkyFrame or a CmpFrame containing a SkyFrame.
*
*     The subset of pixels to be combined with the Moc are selected using
c     the "value" and "oper"
f     the VALUE and OPER
*     parameters. The way in which the existing Moc and the selected pixels
*     are combined together is determined by the
c     "cmode" parameter.
f     CMODE parameter.
*
*     An adaptive alogorithm is used to find the HEALPix cells that are
*     inside the selected area in the pixel array. An initial grid,
*     corresponding to the HEALPix cells at the order given by the Moc's
*     "MinOrder" attribute, is placed over the pixel array. Each of these
*     cells is tested at 9 positions (corners, edge-centres and cell-centre).
*     If all 9 positions are inside the selected area of pixels, then the
*     whole cell is assumed to be inside. If no positions are inside the
*     selected area, then the whole cell is assumed to be outside. If there
*     is a mix of inside and outside positions, the cell is divided into
*     four sub-cells at HEALPix order "MinOrder+1", and the same test is
*     applied to each sub-cell in turn. When the HEALPix order reaches the
*     value of the Moc's "MaxOrder" attribute, each cell is tested only at
*     the cell centre, and is assumed to be inside the selected area if the
*     cell centre is inside the selected area.
*
*     This process means that contiguous "islands" or "holes" in the
*     supplied pixel mask may be missed if they are smaller than the cell
*     size associated with HEALPix order "MinOrder".
*
*     If no value has been set for the MinOrder attribute, the initial
*     grid is started at a lower order than the default MinOrder if the
*     bounding box of the pixel array would otherwise hold more than about
*     260000 cells, since the time and memory needed grow with the number
*     of cells in the initial grid. Set MinOrder explicitly to prevent
*     this.
*
*     If no value has yet been set for the MaxOrder attribute, then this
*     function will automatically set it to the smallest value that results
*     in the cells in the Moc being no larger than half the size of the pixels
*     in the centre of the array. Note, if the value set for attribute
*     MinOrder is greater than or equal to MaxOrder, then the search will
*     be performed at this order and smaller cells converted to the
*     enclosing cells at MaxOrder.
*
*     You should use a function which matches the numerical type of the
*     data you are processing by replacing <X> in the generic function
*     name
c     astAddPixelMask<X>
f     AST_ADDPIXELMASK<X>
c     by an appropriate 1- or 2-character type code. For example, if you
*     are procesing data with type
c     "float", you should use the function astAddPixelMaskF
f     REAL, you should use the function AST_ADDPIXELMASKR
*     (see the "Data Type Codes" section below for the codes appropriate to
*     other numerical types).

*  Parameters:
c     this
f     THIS = INTEGER (Given)
*        Pointer to the Moc to be modified.
c     cmode
f     CMODE = INTEGER (Given)
*        Indicates how the Moc and select pixels are to be combined. Any of the
*        following values may be supplied:
*        - AST__AND: The modified Moc is the intersection of the original
*        Moc and the selected pixels.
*        - AST__OR: The modified Moc is the union of the original Moc and
*        the selected pixels.
*        - AST__XOR: The modified Moc is the exclusive disjunction of the
*        original Moc and the selected pixels.
c     wcs
f     WCS = AstFrameSet * (Given)
*        Pointer to a FrameSet defining the World Coordinate Systems
*        associated with the image. The current Frame should be a SkyFrame
*        or a CmpFrame containing a SkyFrame. The base Frame should have
*        the same number of axes as the current Frame and should represent
*        "grid" coordinates within a pixel array (i.e. the first pixel is
*        centred at (1.0,1.0,...) and the distance between pixel centres
*        is 1.0 on both axes).  The array supplied for parameter
c        "array"
f        ARRAY
*        is assumed to be a 2-dimensional slice from this array, spanned
*        by the grid axes corresponding to the SkyFrame axes.
c     value
f     VALUE = <Xtype> (Given)
*        A data value that specifies the selected pixels. See parameter
c        "oper".
f        OPER.
c     oper
f     OPER = INTEGER (Given)
*        Indicates how the
c        "value"
f        VALUE
*        parameter is used to select the required pixels. It can
*        have any of the following values:
c        - AST__LT: select pixels with value less than "value".
c        - AST__LE: select pixels with value less than or equal to "value".
c        - AST__EQ: select pixels with value equal to "value".
c        - AST__NE: select pixels with value not equal to "value".
c        - AST__GE: select pixels with value greater than or equal to "value".
c        - AST__GT: select pixels with value greater than "value".
f        - AST__LT: select pixels with value less than VALUE.
f        - AST__LE: select pixels with value less than or equal to VALUE.
f        - AST__EQ: select pixels with value equal to VALUE.
f        - AST__NE: select pixels with value not equal to VALUE.
f        - AST__GE: select pixels with value greater than or equal to VALUE.
f        - AST__GT: select pixels with value greater than VALUE.
c     flags
f     FLAGS = INTEGER (Given)
c        The bitwise OR of a set of flag values which may be used to
f        The sum of a set of flag values which may be used to
*        provide additional control over the operation. See
*        the "Control Flags" section below for a description of the
*        options available.  If no flag values are to be set, a value
*        of zero should be given.
c     badval
f     BADVAL = <Xtype> (Given)
*        This parameter should have the same type as the elements of
*        the data array. It specifies the value used to flag missing
*        data (bad pixels). Such pixels are never included in the Moc.
*
c        If the AST__USEBAD flag is set via the "flags" parameter,
f        If the AST__USEBAD flag is set via the FLAGS parameter,
*        then this value is used to test for bad pixels in the
*        supplied data array.
c     array
f     ARRAY( * ) = <Xtype> (Given)
c        Pointer to the
f        The
*        2-dimensional data array. The numerical type of this array should
*        match the 1- or 2-character type code appended to the function name
*        (e.g. if you are using
c        astAddPixelMaskF, the type of each array element should be "float").
f        AST_ADDPIXELMASKR, the type of each array element should be REAL).
*
*        The storage order of data within this array should be such that the
*        index of the first grid dimension varies most rapidly (i.e.
c        Fortran array indexing is used).
f        normal Fortran array storage order).
c     dims
f     DIMS( 2 ) = INTEGER (Given)
c        Pointer to an array
f        An array
*        containing the length of each pixel axis, in pixels.
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*  Control Flags:
c     The following flags are defined in the "ast.h" header file and
f     The following flags are defined in the AST_PAR include file and
*     may be used to provide additional control over the process.
*     Having selected a set of flags, you should supply the
c     bitwise OR of their values via the "flags" parameter:
f     sum of their values via the FLAGS parameter:
*
*     - AST__USEBAD: Indicates that there may be bad pixels in the
*     input array which must be recognised by comparing with the
c     value given for "badval".
f     value given for BADVAL.
*     If this flag is not set, all input values are treated literally.

*  Data Type Codes:
*     To select the appropriate masking function, you should
c     replace <X> in the generic function name astAddPixelMask<X> with a
f     replace <X> in the generic function name AST_ADDPIXELMASK<X> with a
*     1- or 2-character data type code, so as to match the numerical
*     type <Xtype> of the data you are processing, as follows:
c     - D: double
c     - F: float
c     - L: long int
c     - UL: unsigned long int
c     - I: int
c     - UI: unsigned int
c     - S: short int
c     - US: unsigned short int
c     - B: byte (signed char)
c     - UB: unsigned byte (unsigned char)
f     - D: DOUBLE PRECISION
f     - R: REAL
f     - I: INTEGER
f     - UI: INTEGER (treated as unsigned)
f     - S: INTEGER*2 (short integer)
f     - US: INTEGER*2 (short integer, treated as unsigned)
f     - B: BYTE (treated as signed)
f     - UB: BYTE (treated as unsigned)
*
c     For example, astAddPixelMaskD would be used to process "double"
c     data, while astAddPixelMaskS would be used to process "short int"
c     data, etc.
f     For example, AST_ADDPIXELMASKD would be used to process DOUBLE
f     PRECISION data, while AST_ADDPIXELMASKS would be used to process
f     short integer data (stored in an INTEGER*2 array), etc.
f
f     For compatibility with other Starlink facilities, the codes W
f     and UW are provided as synonyms for S and US respectively (but
f     only in the Fortran interface to AST).

*  Handling of Huge Pixel Arrays:
*     If the input grid is so large that an integer pixel index,
*     (or a count of pixels) could exceed the largest value that can be
*     represented by a 4-byte integer, then the alternative "8-byte"
*     interface for this function should be used. This alternative interface
*     uses 8 byte integer arguments (instead of 4-byte) to hold pixel
*     indices and pixel counts. Specifically, the argument
c     "dims" is  changed from type "int" to type "int64_t" (defined in header file
c     stdint.h).
f     DIMS is changed from type INTEGER to type INTEGER*8.
*     The function name is changed by inserting the digit "8" before the
*     trailing data type code. Thus,
c     astAddPixelMask<X> becomes astAddPixelMask8<X>.
f     AST_ADDPIXELMASK<X> becomes AST_ADDPIXELMASK8<X>.

*--
*/

/* Define a macro to implement the function for a specific data type. */
#define MAKE_ADDPIXELMASK(X,Xtype,XtypeId) \
static void AddPixelMask##X( AstMoc *this, int cmode, AstFrameSet *wcs, \
                             Xtype value, int oper, int flags, \
                             Xtype badval, const Xtype array[], \
                             const AstDim dims[2], int *status ) { \
\
/* Local Variables: */ \
   AstCmpMap *array2proj;   /* Mapping for HEALPix grid coordinates */ \
   AstCmpMap *array2proj_min;/* Mapping for best HEALPix grid coordinates */ \
   AstCmpMap *tempmap;      /* Temporary Mapping pointer */ \
   AstDim glbnd_min[2];     /* Best lower bounds of region in grid coords */ \
   AstDim gubnd_min[2];     /* Best upper bounds of region in grid coords */ \
   AstDim hx;               /* Upper bound on 1st grid axis of selection box */ \
   AstDim hy;               /* Upper bound on 2ns grid axis of selection box */ \
   AstDim i;                /* Loop count */ \
   AstDim lx;               /* Lower bound on 1st grid axis of selection box */ \
   AstDim ly;               /* Lower bound on 2nd grid axis of selection box */ \
   AstDim npix;             /* Number of pixels in bounding box */ \
   AstDim npix_min;         /* Number of pixels in smallest bounding box */ \
   AstFrame *skyfrm;        /* Sky Frame of the picked axes */ \
   AstFrameSet *fs;         /* Connects grid and sky using HPX projection */ \
   AstFrameSet *fsconv;     /* Conversion FrameSet */ \
   AstFrameSet *picked;     /* WCS FrameSet with 2-dimensional current Frame */ \
   AstMapping *array2hpx12; /* Array grid coords -> HPX12 grid coords */ \
   AstMapping *grid2sky;    /* Array grid coords -> sky coords */ \
   AstMapping *maps[ AST__MXORDHPX + 1 ]; /* hpx->grid mappings for all orders */ \
   AstMapping *sky2hpx12;   /* Sky coords -> HPX12 grid coords */ \
   AstMapping *tempmap2;    /* Temporary Mapping */ \
   AstMapping *tmap;        /* Grid coords -> HPX12 grid coords, unsimplified */ \
   AstWinMap *incmap;       /* Mapping from grid coords at order N+1 to order N */ \
   AstXphMap *xphmap;       /* "iproj" grid coords -> HPX12 grid coords */ \
   CellList clist;          /* Staging area for list of cells in the Moc */ \
   PixelMask pixelmask;     /* Strucure defining the pixel mask */ \
   double delta;            /* Width of safety margin */ \
   double glbnd[2];         /* Lower bounds of region in grid coords */ \
   double gubnd[2];         /* Upper bounds of region in grid coords */ \
   double ina[2];           /* Bottom left corner of input box */ \
   double inb[2];           /* Top right corner of input box */ \
   double lbnd_in[ 2 ];     /* Grid coord bounds of selected array pixels */ \
   double outa[2];          /* Bottom left corner of output box */ \
   double outb[2];          /* Top right corner of output box */ \
   double pixarea;          /* Area of array pixel in square arc-sec */ \
   double res;              /* Mean pixel resolution in arc-sec */ \
   double ubnd_in[ 2 ];     /* Grid coord bounds of selected array pixels */ \
   int iax;                 /* Axis index */ \
   int iproj;               /* Identifier for type of HEALPix projection */ \
   int iproj_min;           /* Identifier for best type of HEALPix projection */ \
   int maxorder;            /* MOC order for final grid */ \
   int minorder;            /* MOC order for initial grid */ \
   int oversample;          /* Orders by which minorder exceeds maxorder */ \
   int ok = 0;              /* At least one selected pixel? */ \
\
/* Check the global error status. */ \
   if ( !astOK ) return; \
\
/* Validate. */ \
   if( !astIsAFrameSet( wcs ) ) { \
      astError( AST__BDCLS, "astAddPixelMask"#X"(%s): A %s was supplied for " \
                "parameter 'wcs' but a FrameSet is required.", status,  \
                astGetClass(this), astGetClass(wcs) ); \
   } \
\
   if( dims[ 0 ] < 1 || dims[ 1 ] < 1 ) { \
      astError( AST__INVAR, "astAddPixelMask"#X"(%s): Invalid values (%" \
                AST__DIMFMT ",%" AST__DIMFMT ") supplied for parameter \
                'dims'.", status,  astGetClass(this), dims[ 0 ], dims[ 1 ] ); \
   } \
\
/* The current Frame of the supplied FrameSet must contain a SkyFrame  \
   (possibly plus other Frames).  Identify the sky axes in the FrameSet, \
   and create a FrameSet by picking the associated pixel axes from the  \
   base Frame axes. */ \
   picked = (AstFrameSet *) FindSkyAxes( (AstFrame *) wcs, "astAddPixelMask"#X, \
                                         status ); \
\
/* We proceed only if a SkyFrame was found. */ \
   if( picked ) { \
\
/* Initialise the pointers that are freed or annulled at the end of this \
   block, so that the clean-up is safe if an error occurs before the code \
   that sets them is reached. */ \
      memset( &clist, 0, sizeof(clist) ); \
      pixelmask.value = NULL; \
      pixelmask.bad = NULL; \
      for( i = 0; i <= AST__MXORDHPX; i++ ) maps[ i ] = NULL; \
\
/* If the MaxOrder attribute has not been set, set it now to the smallest \
   value that gives cells that are no larger than half the pixel size at  \
   centre of the array (i.e 0.25 of the pixel area). */ \
      if( !astTestMaxOrder( this ) ) { \
         pixarea = GetPixelArea( picked, dims, status ); \
         res = sqrt( 0.25*pixarea ); \
         maxorder = ResToOrder( res ); \
         res = OrderToRes( maxorder ); \
         if( res*res > 0.25*pixarea ) maxorder++; \
         astSetMaxOrder( this, maxorder ); \
      } else { \
         maxorder = astGetMaxOrder( this ); \
      } \
\
/* Get the minimum order that defines the spacing of the initial grid. \
   Bounded holes within selected areas that are smaller than a cell of \
   this grid may be missed (i.e. "filled in"). */ \
   minorder = astGetMinOrder( this ); \
\
/* Ensure we do not start at a higher order than we can handle. */ \
   oversample = 0; \
   if( minorder >= maxorder ) { \
      oversample = minorder - maxorder; \
      maxorder = minorder; \
      minorder = maxorder - 1; \
   } \
\
/* A maximum order of zero leaves no lower order at which to start, so \
   start at order zero. Each of the twelve cells is then tested only at \
   its centre. */ \
   if( minorder < 0 ) minorder = 0; \
\
/* Invert the WCS FrameSet for the picked (i.e. sky) axes, so that the \
   current Frame represents grid coords in the array and the base Frame \
   represents sky coords. */ \
      astInvert( picked ); \
\
/* Get the integer grid coordinate bounds of the region within the array \
   that contains the selected pixels. */ \
      if( oper == AST__LT ) { \
         ok = GetSelectionBoundsLT##X( value, array, dims, &lx, &hx, \
                                       &ly, &hy, status ); \
      } else if( oper == AST__LE ) { \
         ok = GetSelectionBoundsLE##X( value, array, dims, &lx, &hx, \
                                       &ly, &hy, status ); \
      } else if( oper == AST__EQ ) { \
         ok = GetSelectionBoundsEQ##X( value, array, dims, &lx, &hx, \
                                       &ly, &hy, status ); \
      } else if( oper == AST__NE ) { \
         ok = GetSelectionBoundsNE##X( value, array, dims, &lx, &hx, \
                                       &ly, &hy, status ); \
      } else if( oper == AST__GE ) { \
         ok = GetSelectionBoundsGE##X( value, array, dims, &lx, &hx, \
                                       &ly, &hy, status ); \
      } else if( oper == AST__GT ) { \
         ok = GetSelectionBoundsGT##X( value, array, dims, &lx, &hx, \
                                       &ly, &hy, status ); \
      } else if( astOK ){ \
         astError( AST__OPRIN, "astAddPixelMask"#X"(%s): Invalid operation " \
                   "code (%d) supplied (programming error).", status, \
                   astGetClass( this ), oper ); \
      } \
\
/* If no pixels are selected, the resulting Moc will be unchanged unless \
   "cmode" is AST__AND, in which case the resulting Moc will be empty. \
   If an error has occurred (an invalid "oper" value, for instance), "ok" \
   is zero and the Moc is left unchanged. */ \
      if( !ok ) { \
         if( cmode == AST__AND && astOK ) { \
            this->nrange = 0; \
            this->range = astFree( this->range ); \
            ClearCache( this, status ); \
         } \
\
/* Otherwise, get a FrameSet describing a map of the whole sky using an \
   HPX12 projection, with the maximum MOC order. Invert it so that the base \
   frame represents ICRS and the current Frame represents HEALPix grid \
   coordinates. Each pixel in the grid corresponds to a HEALPix cell on \
   the sky. */ \
      } else { \
         fs = GetHPX12FrameSet( this, maxorder, status ); \
         astInvert( fs ); \
\
/* Get the Mapping from the array's grid coords to HPX12 grid coords at \
   maxorder, as the Mapping from grid coords to the sky Frame of the \
   picked axes followed by the conversion from that sky Frame to the \
   HPX12 grid. The conversion is sought from the sky Frame alone rather \
   than from the "picked" FrameSet: astConvert tries every pair of Frames \
   in two FrameSets, and when the sky Frame cannot be converted to ICRS \
   (a SkyFrame whose System is Unknown, for instance) it would align the \
   two GRID Frames instead and give a Moc of the wrong cells. From a Frame \
   with no conversion it returns NULL without reporting an error. */ \
         skyfrm = astGetFrame( picked, AST__BASE ); \
         fsconv = astConvert( skyfrm, fs, "" ); \
         if( fsconv ) { \
            sky2hpx12 = astGetMapping( fsconv, AST__BASE, AST__CURRENT ); \
            grid2sky = astGetMapping( picked, AST__CURRENT, AST__BASE ); \
            tmap = (AstMapping *) astCmpMap( grid2sky, sky2hpx12, 1, " ", \
                                             status ); \
            array2hpx12 = astSimplify( tmap ); \
            tmap = astAnnul( tmap ); \
            grid2sky = astAnnul( grid2sky ); \
            sky2hpx12 = astAnnul( sky2hpx12 ); \
            fsconv = astAnnul( fsconv ); \
         } else { \
            array2hpx12 = NULL; \
            if( astOK ) { \
               astError( AST__NOCNV, "astAddPixelMask"#X"(%s): Cannot find a " \
                         "Mapping from the celestial coordinate system of " \
                         "the supplied FrameSet (System=%s) to ICRS.", \
                         status, astGetClass( this ), \
                         astGetC( skyfrm, "System" ) ); \
            } \
         } \
         skyfrm = astAnnul( skyfrm ); \
         fs = astAnnul( fs ); \
\
/* We need to map the array into a HEALPix projection, of which there \
   are four: HPX centred on RA=0 (HPX0), HPX centred on RA=12h (HPX12), \
   XPH centred on the north pole (XPHN), XPH centred on the south pole \
   (XPHS). Problems arise if the array spans any of discontinuities in \
   the projection, so loop round all four projections and find the one \
   that maps the array onto the smallest box in HEALPix grid coords. */ \
         npix_min = 0; \
         iproj_min = -1; \
         array2proj_min = NULL; \
         for( iproj = 0; astOK && iproj <= AST__MXPRJHPX; iproj++ ) { \
\
/* Extend the array2hpx12 Mapping to get a Mapping from the array's grid \
   coords to grid coords in the current variant HPX projection. The \
   "xphmap" Mapping goes from grid coords in the projection given by \
   "iproj" into grid coords within an HPX12 projection. */ \
            xphmap = astXphMap( maxorder, iproj, " ", status ); \
            astInvert( xphmap ); \
            array2proj = astCmpMap( array2hpx12, xphmap, 1, "", status ); \
            xphmap = astAnnul( xphmap ); \
\
/* Use this Mapping to determine the bounding box of the selected pixels \
   within HEALPix grid coords in the projection given by "iproj" at \
   "maxorder. */ \
            lbnd_in[ 0 ] = lx - HALF; \
            ubnd_in[ 0 ] = hx + HALF; \
            lbnd_in[ 1 ] = ly - HALF; \
            ubnd_in[ 1 ] = hy + HALF; \
\
            for( iax = 0; iax < 2; iax++ ){ \
               astMapBox( array2proj, lbnd_in, ubnd_in, 1, iax, glbnd + iax, \
                          gubnd + iax, NULL, NULL ); \
            } \
\
/* Get the number of HEALPix cells in the bounding box. */ \
            npix = (AstDim)( ( gubnd[ 0 ] - glbnd[ 0 ] + 1 )* \
                             ( gubnd[ 1 ] - glbnd[ 1 ] + 1 ) ); \
\
/* If this is the smallest bounding box found so far, record its details, \
   increasing its size by 5% at each edge for safety. */ \
            if( iproj == 0 || npix < npix_min ) { \
               delta =  0.05*( gubnd[0] - glbnd[0] + 1 ); \
               glbnd_min[ 0 ] = (AstDim) ( glbnd[ 0 ] - delta ); \
               gubnd_min[ 0 ] = (AstDim) ( gubnd[ 0 ] + delta ); \
               delta =  0.05*( gubnd[1] - glbnd[1] + 1 ); \
               glbnd_min[ 1 ] = (AstDim) ( glbnd[ 1 ] - delta ); \
               gubnd_min[ 1 ] = (AstDim) ( gubnd[ 1 ] + delta ); \
               npix_min = npix; \
               iproj_min = iproj; \
               if( array2proj_min ) array2proj_min = astAnnul( array2proj_min ); \
               array2proj_min = astClone( array2proj ); \
            } \
\
/* Free resources. */ \
            array2proj = astAnnul( array2proj ); \
         } \
\
/* Report an error if the pixel mask could not be mapped into a \
   defined region using any of the available HPX-like projections. */ \
         if( !array2proj_min && astOK ) { \
            astError( AST__NODEF, "astAddPixelMask"#X"(%s): The supplied " \
                      "pixel array cannot be mapped to HEALPix coordinates.", \
                      status, astGetClass( this ) ); \
         } \
\
/* If MinOrder has not been set, the initial grid is not allowed to hold \
   more than MAXBOX cells, since the time and memory used are in \
   proportion to the number of cells in it. The bounding box has a \
   quarter as many cells at each lower order. */ \
         if( !astTestMinOrder( this ) ) { \
            while( minorder > 0 && \
                   npix_min > ( ( (AstDim) MAXBOX ) << \
                                ( 2*( maxorder - minorder ) ) ) ) minorder--; \
         } \
\
/* Store information defining the pixel mask in a structure so that it \
   can be passed easily to other functions. */ \
         pixelmask.data = array; \
         pixelmask.value = astStore( NULL, &value, sizeof(value) ); \
         if( flags & AST__USEBAD ) { \
            pixelmask.bad = astStore( NULL, &badval, sizeof(badval) ); \
         } else { \
            pixelmask.bad = NULL; \
         } \
         pixelmask.type = XtypeId; \
         pixelmask.nx = dims[ 0 ]; \
         pixelmask.ny = dims[ 1 ]; \
         pixelmask.oper = oper; \
\
         if( astOK ) { \
\
/* Generate Mappings for all required orders. Each of these Mappings goes \
   from grid coords in the HPX like projection at order N to grid coords \
   in the pixel array. The Mapping for order (N-1) is derived from the \
   Mapping for order N by dividing each grid cell at order (N-1) into four. \
   This is done by prepending a suitable WinMap to the start of the Mapping \
   for order N. The winmap maps the bottom left 2x2 box of pixels at order \
   N (0.5:2.5,0.5:2.5) onto the bottom left pixel at order (N-1) \
   (0.5:1.5,0.5:1.5). */ \
            ina[ 0 ] = 0.5; \
            ina[ 1 ] = 0.5; \
            inb[ 0 ] = 1.5; \
            inb[ 1 ] = 1.5; \
            outa[ 0 ] = 0.5; \
            outa[ 1 ] = 0.5; \
            outb[ 0 ] = 2.5; \
            outb[ 1 ] = 2.5; \
            incmap = astWinMap( 2, ina, inb, outa, outb, "", status ); \
            astInvert( array2proj_min ); \
            for( i = maxorder; i >= 0; i-- ) { \
               if( i < minorder ) { \
                  maps[ i ] = NULL; \
               } else { \
                  maps[ i ] = astSimplify( array2proj_min ); \
                  tempmap = astCmpMap( incmap, array2proj_min, \
                                               1, "", status ); \
                  (void) astAnnul( array2proj_min ); \
                  array2proj_min = tempmap; \
               } \
            } \
            incmap = astAnnul( incmap ); \
\
/* Get the Mapping from hpx-like grid coords at order maxorder to \
   hpx-like grid coords at order minorder. */ \
            astInvert( maps[minorder] ); \
            tempmap = astCmpMap( maps[maxorder], maps[minorder], 1, \
                                 " ", status ); \
            astInvert( maps[minorder] ); \
            tempmap2 = astSimplify( tempmap ); \
            tempmap = astAnnul( tempmap ); \
\
/* Use this Mapping to transform the bounding box from maxorder to \
   minorder. Add a one pixel safety margin. */ \
            ina[ 0 ] = glbnd_min[ 0 ]; \
            inb[ 0 ] = glbnd_min[ 1 ]; \
            ina[ 1 ] = gubnd_min[ 0 ]; \
            inb[ 1 ] = gubnd_min[ 1 ]; \
            astTran2( tempmap2, 2, ina, inb, 1, outa, outb ); \
            glbnd_min[ 0 ] = (AstDim)round( outa[ 0 ] ) - 1; \
            glbnd_min[ 1 ] = (AstDim)round( outb[ 0 ] ) - 1; \
            gubnd_min[ 0 ] = (AstDim)round( outa[ 1 ] ) + 1; \
            gubnd_min[ 1 ] = (AstDim)round( outb[ 1 ] ) + 1; \
            tempmap2 = astAnnul( tempmap2 ); \
\
/* Set up the CellList structure holding the grid coords of the cells \
   to add into the Moc at each order. This also holds Mappings from \
   projection "iproj_min" to HPX12 at each order. */ \
            clist.maxorder = maxorder; \
            for( i = minorder; i <= maxorder; i++ ) { \
               clist.maps[ i ] = astXphMap( i, iproj_min, " ", status ); \
            } \
\
/* Add to the Moc any parts of the cells in the best bounding box that \
   are within the selected areas. */ \
            PutBox( this, maps, glbnd_min, gubnd_min, minorder, &clist, 1, \
                    &pixelmask, cmode, "astAddPixelMask"#X, status ); \
         } \
\
/* Convert all the grid coords stored in "clist" into nested indices at \
   order "maxorder" and incorporate them into the current contents of the \
   Moc. */ \
         IncorporateCells( this, &clist, oversample, 0, cmode, "astAddPixelMask"#X, \
                           status ); \
\
/* Free resources. */ \
         for( i = minorder; i <= maxorder; i++ ) { \
            maps[ i ] = astAnnul( maps[ i ] ) ; \
            clist.ix[ i ] = astFree( clist.ix[ i ] ); \
            clist.iy[ i ] = astFree( clist.iy[ i ] ); \
            clist.maps[ i ] = astAnnul( clist.maps[ i ] ); \
         } \
         for( i = 0; i <= maxorder; i++ ) { \
            if( maps[ i ] ) maps[ i ] = astAnnul( maps[ i ] ) ; \
         } \
         pixelmask.value = astFree( pixelmask.value ); \
         pixelmask.bad = astFree( pixelmask.bad ); \
         array2hpx12 = astAnnul( array2hpx12 ); \
         array2proj_min = astAnnul( array2proj_min ); \
      } \
\
      picked = astAnnul( picked ); \
   } \
}

/* Expand the above macro to generate a function for each required
   data type. */
#if HAVE_LONG_DOUBLE     /* Not normally implemented */
MAKE_ADDPIXELMASK(LD,long double,LONG_DOUBLE)
#endif
MAKE_ADDPIXELMASK(D,double,DOUBLE)
MAKE_ADDPIXELMASK(L,long int,LONG_INT)
MAKE_ADDPIXELMASK(UL,unsigned long int,UNSIGNED_LONG_INT)
MAKE_ADDPIXELMASK(I,int,INT)
MAKE_ADDPIXELMASK(UI,unsigned int,UNSIGNED_INT)
MAKE_ADDPIXELMASK(S,short int,SHORT_INT)
MAKE_ADDPIXELMASK(US,unsigned short int,UNSIGNED_SHORT_INT)
MAKE_ADDPIXELMASK(B,signed char,SIGNED_CHAR)
MAKE_ADDPIXELMASK(UB,unsigned char,UNSIGNED_CHAR)
MAKE_ADDPIXELMASK(F,float,FLOAT)

/* Undefine the macro. */
#undef MAKE_ADDPIXELMASK



static void AddRegion( AstMoc *this, int cmode, AstRegion *region, int *status ){
/*
*++
*  Name:
c     astAddRegion
f     AST_ADDREGION

*  Purpose:
*     Add a Region into a Moc.

*  Type:
*     Public virtual function.


*  Synopsis:
c     #include "moc.h"
c     void astAddRegion( AstMoc *this, int cmode, AstRegion *region )
f     CALL AST_ADDREGION( THIS, CMODE, REGION, STATUS )

*  Class Membership:
*     Moc method.

*  Description:
*     This function modifies a Moc by combining it with a supplied Region.
*     The Region must be defined within a SkyFrame, or within a CmpFrame that
*     contains a SkyFrame. The Region will be converted to ICRS before being
*     combined with the Moc. The way in which they are combined is determined
*     by the
c     "cmode" parameter.
f     CMODE parameter.
*
*     Note, since Moc is a subclass of Region this method can be used to add
*     a Moc into another Moc. In such cases, the data is transferred from
*     one Moc to another directly. For other classes of Region an adaptive
*     algorithm is used to find the HEALPix cells that are inside the Region.
*     An initial grid, corresponding to the HEALPix cells at the order given
*     by the Moc's "MinOrder" attribute, is placed over the bounding box of
*     the supplied Region. The boundary of the Region is sampled by a mesh
*     of points about one cell apart at the order given by the Moc's
*     "MaxOrder" attribute, and each cell of the grid that the boundary
*     passes through is divided into four sub-cells at the next order, and
*     so on until the order reaches "MaxOrder". Every other cell lies
*     wholly inside or wholly outside the Region, and is included or
*     omitted according to whether its centre is inside the Region. At
*     "MaxOrder", each cell is included if its centre is inside the Region.
*
*     The Moc therefore holds the cells at "MaxOrder" whose centres are
*     inside the Region, whatever the value of "MinOrder": no "island" or
*     "hole" in the Region is missed, however small. "MinOrder" affects
*     only the time taken. A value at or above "MaxOrder" tests every cell
*     of the bounding box at its centre, which is slow and is not needed
*     for completeness.
*
*     A Region with no usable boundary mesh (a NullRegion, or an Interval
*     that is unbounded on an axis) is searched instead by testing nine
*     points in each cell of the grid, as a pixel mask is (see
c     astAddPixelMask<X>),
f     AST_ADDPIXELMASK<X>),
*     and may then miss an island or hole smaller than a cell at
*     "MinOrder".
*
*     If no value has been set for the MinOrder attribute, the initial
*     grid is started at a lower order than the default MinOrder if the
*     bounding box of the Region would otherwise hold more than about
*     260000 cells, since the time and memory needed grow with the number
*     of cells in the initial grid. Set MinOrder explicitly to prevent
*     this.

*  Parameters:
c     this
f     THIS = INTEGER (Given)
*        Pointer to the Moc to be modified.
c     cmode
f     CMODE = INTEGER (Given)
*        Indicates how the Moc and Region are to be combined. Any of the
*        following values may be supplied:
*        - AST__AND: The modified Moc is the intersection of the original
*        Moc and the Region.
*        - AST__OR: The modified Moc is the union of the original Moc and
*        the Region.
*        - AST__XOR: The modified Moc is the exclusive disjunction of the
*        original Moc and the Region.
c     region
f     REGION = INTEGER (Given)
*        Pointer to the Region to be combined with the Moc.
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*  Notes:
*     - When combining the Region with the Moc, it is assumed that the Moc
*     has not been inverted (i.e. the current value of the Moc's 'Negated'
*     attribute is ignored).
*     - If no value has yet been set for attribute MaxOrder, then this
*     function will automatically set it to a value that depends on the
*     class of Region being added. If the Region being added is another
*     Moc, the MaxOrder attribute of the Moc is used. For other classes
*     of Region, the value used corresponds to the resolution closest to
*     0.1% of the linear size of the Region being added (determined using
*     method astGetRegionDisc).
*--
*/

/* Local Variables: */
   AstCmpMap *reg2proj;     /* Region coords -> "iproj" grid coords */
   AstCmpMap *tempmap;      /* Temporary Mapping pointer */
   AstDim glbnd_min[2];     /* Best lower bounds of region in grid coords */
   AstDim gubnd_min[2];     /* Best upper bounds of region in grid coords */
   AstDim i;                /* Loop counter */
   AstFrame *gridframe;     /* Pointer to a Frame describing grid coords */
   AstFrame *picked_frame;  /* Frame in which picked Region is defined */
   AstFrameSet *fs;         /* Connects grid and sky using HPX projection */
   AstFrameSet *fsconv;     /* Conversion FrameSet */
   AstMapping *hpx2region;  /* HEALPix grid coordinates -> mapped region */
   AstMapping *maps[ AST__MXORDHPX + 1 ]; /* hpx->grid mappings for all orders */
   AstMapping *reg2hpx12;   /* Region coords -> HPX12 grid coords */
   AstMapping *tempmap2;    /* Temporary Mapping pointer */
   AstMoc *that;            /* The Moc being added to "this" */
   AstPointSet *mesh;       /* Mesh of points along the boundary of the Region */
   AstRegion *mapped;       /* Region Mapped into HEALPix grid coordinates */
   AstRegion *mapped_min;   /* Region Mapped into best HEALPix grid coordinates */
   AstRegion *picked;       /* Region spanning just sky axes */
   AstWinMap *incmap;       /* Mapping from grid coords at order N+1 to order N */
   AstXphMap *xphmap;       /* "iproj" grid coords -> HPX12 grid coords */
   CellList clist;          /* Staging area for list of cells in the Moc */
   double centre[2];        /* Centre of bounding disc */
   double delta;            /* Width of safety margin */
   double glbnd[2];         /* Lower bounds of region in grid coords */
   double gubnd[2];         /* Upper bounds of region in grid coords */
   double ina[2];           /* Bottom left corner of input box */
   double inb[2];           /* Top right corner of input box */
   double outa[2];          /* Bottom left corner of output box */
   double outb[2];          /* Top right corner of output box */
   double radius;           /* Radius of bounding disc */
   double spacing;          /* Largest spacing of the mesh points, in grid units */
   int iproj;               /* Identifier for type of HEALPix projection */
   int iproj_min;           /* Identifier for best type of HEALPix projection */
   int irange;              /* Index of range in "that" */
   int maxorder;            /* Maximum HEALPix order */
   int minorder;            /* Minimum HEALPix order */
   int negated;             /* Is the Region negated? */
   int nold;                /* Number of ranges originally in "this" */
   int oversample;          /* Orders by which minorder exceeds maxorder */
   int shift;               /* No. of bits to shift from that_order to maxorder */
   int that_order;          /* Order of Moc being added to "this" */
   int64_t *pr2;            /* Point to next range in "this" */
   int64_t *pr;             /* Point to next range in "that" */
   int64_t ihigh;           /* High bound of range at maxorder */
   int64_t ilow;            /* Low bound of range at maxorder */
   int complement;          /* Find the cells outside the Region and negate them? */
   AstDim npix;             /* Number of pixels in bounding box */
   AstDim npix_min;         /* Number of pixels in smallest bounding box */
   double dnpix;            /* Number of pixels in bounding box */

/* Check inherited status */
   if( !astOK ) return;

/* First handle cases where a Moc is being added. */
   if( astIsAMoc( region ) ) {

/* Get a pointer to the Moc being added. */
      that = (AstMoc *) region;

/* If the Moc being added ("that") is empty then the resulting Moc will be
   unchanged unless "cmode" is AST__AND, in which case the resulting Moc
   will be empty. */
      if( that->nrange == 0 ) {
         if( cmode == AST__AND ) {
            this->nrange = 0;
            this->range = astFree( this->range );
            ClearCache( this, status );
         }

/* If "that" is not empty, append its cell ranges to "this". */
      } else {

/* Get the order of the Moc being added. */
         that_order = astGetMaxOrder( that );

/* Get the HEALPix order of the Moc being modified. Set it to the MaxOrder
   value of the Moc being added if it has not already been set. */
         if( astTestMaxOrder( this ) ){
            maxorder = astGetMaxOrder( this );
         } else {
            maxorder = that_order;
            astSetMaxOrder( this, that_order );
         }

/* Record the original number of ranges in "this". */
         nold = this->nrange;

/* Append each cell range in "that" to the end of the array of cell
   ranges in "this", converting them to MaxOrder first. */
         shift = 2*( maxorder - that_order );
         pr = that->range;
         for( irange = 0; irange < that->nrange; irange++, pr += 2 ) {

/* Convert the bounds of the curent range from "that_order" to
   "maxorder". */
            if( shift > 0 ) {
               ilow = ( pr[ 0 ] << shift );
               ihigh = ( ( pr[ 1 ] + 1 ) << shift ) - 1;
            } else {
               ilow = ( pr[ 0 ] >> -shift );
               ihigh = ( pr[ 1 ] >> -shift );
            }

/* Append it to the end of the array of ranges in "this". */
            this->range = astGrow( this->range, this->nrange + 1, 2*sizeof(*(this->range)) );
            if( astOK ) {
               pr2 = this->range +2*(this->nrange++);
               pr2[ 0 ] = ilow;
               pr2[ 1 ] = ihigh;
            } else {
               break;
            }
         }

/* Normalise the Moc. */
         astMocNorm( this, astGetNegated( that ), cmode, nold, maxorder,
                     "astAddRegion" );
      }

/* Mow handle cases where the Region being added is not a Moc. */
   } else {

/* The supplied Region must contain a SkyFrame (possibly plus other
   Frames).  Identify the sky axes in the Region and attempt to create
   a new Region containing just the sky axes. */
      picked = (AstRegion *) FindSkyAxes( (AstFrame *) region, "astAddRegion",
                                          status );

/* We proceed only if a SkyFrame was found. */
      if( picked ) {

/* Record the Negated flag for the Region then set it false, so that
   RegionBeyondBox and the boundary mesh below see the un-negated Region.
   The flag is reinstated on the mapped Region before its cells are
   found. */
         negated = astGetNegated( picked );
         astClearNegated( picked );

/* The bounding box of the Region in each projection is found from its
   mesh (see astGetRegionBounds), so a coarse mesh set by the caller would
   give a box that misses part of the Region. Use at least the default
   density. The mesh of our private copy is reset again below, so the
   caller's MeshSize is not affected. */
         if( astGetMeshSize( picked ) < 200 ) astClearMeshSize( picked );

/* Get the maximum HEALPix order. This defines the finest resolution of
   the resulting MOC. Set it to 0.1 % of the diameter of the Region if it
   has not already been set. */
         if( astTestMaxOrder( this ) ){
            maxorder = astGetMaxOrder( this );
         } else {
            astGetRegionDisc( picked, centre, &radius );
            maxorder = ResToOrder( 0.001*radius*AST__DR2D*3600.0 );
            astSetMaxOrder( this, maxorder );
         }

/* Get the minimum order that defines the spacing of the initial grid.
   Bounded holes within selected areas that are smaller than a cell of
   this grid may be missed (i.e. "filled in"). */
         minorder = astGetMinOrder( this );

/* A starting order at or above MaxOrder means that every cell of the
   bounding box is tested at its centre, at order "minorder". The search
   then runs at that order and IncorporateCells coarsens the result back
   to the Moc's own MaxOrder by "oversample" orders. */
         oversample = 0;
         if( minorder >= maxorder ) {
            oversample = minorder - maxorder;
            maxorder = minorder;
         }

/* Get a pointer to the Frame in which the Region is defined. We use this
   with astConvert below, rather than the original Region, so that the
   FrameSet returned by astConvert will not include the masking effects of
   the Region. */
         picked_frame = astRegFrame( picked );

/* Get a FrameSet describing a map of the whole sky in ICRS using an
   HPX12 projection, with the maximum MOC order. Invert it so that the
   base frame represents ICRS and the current Frame represents HPX12 grid
   coordinates. Each pixel in the grid corresponds to a HEALPix cell on
   the sky (order "maxorder"). We use an HPX12 projection rather than
   HPX0 because the grid indices in an HPX12 projection are more easily
   converted to a HEALPix nested index (one less shift on each axis). */
         fs = GetHPX12FrameSet( this, maxorder, status );
         gridframe = astGetFrame( fs, AST__BASE );
         astInvert( fs );

/* Get the Mapping from the Region's coords to HPX12 grid coords at
   "maxorder". There is none if the Region's celestial axes cannot be
   converted to ICRS (a SkyFrame whose System is Unknown, for instance),
   in which case astConvert returns NULL without reporting an error. */
         fsconv = astConvert( picked_frame, fs, "" );
         if( fsconv ) {
            reg2hpx12 = astGetMapping( fsconv, AST__BASE, AST__CURRENT );
            fsconv = astAnnul( fsconv );
         } else {
            reg2hpx12 = NULL;
            if( astOK ) {
               astError( AST__NOCNV, "astAddRegion(%s): Cannot find a "
                         "Mapping from the coordinate system of the "
                         "supplied %s (System=%s) to ICRS.", status,
                         astGetClass( this ), astGetClass( region ),
                         astGetC( picked_frame, "System" ) );
            }
         }
         fs = astAnnul( fs );

/* We need to map the region into a HEALPix projection, of which there
   are four variants: HPX centred on RA=0, HPX centred on RA=12h, XPH
   centred on the north pole, XPH centred on the south pole. Problems
   arise if the region spans any of discontinuities in the projection, so
   loop round all four projections and find the one that maps the region
   onto the smallest box in grid coords. */
         npix_min = 0;
         iproj_min = -1;
         mapped_min = NULL;
         for( iproj = 0; iproj <= AST__MXPRJHPX; iproj++ ) {

/* Extend the reg2hpx12 Mapping to get a Mapping from the region's
   coords to grid coords in the current variant HPX projection. The
   "xphmap" Mapping goes from grid coords in the projection given by
   "iproj" into grid coords within an HPX12 projection so invert it
   before using it. */
            xphmap = astXphMap( maxorder, iproj, " ", status );
            astInvert( xphmap );
            reg2proj = astCmpMap( reg2hpx12, xphmap, 1, "", status );
            xphmap = astAnnul( xphmap );

/* Use this FrameSet to map the picked region into grid coords within the
   projection specified by "iproj". If the Region is undefined in the
   current projection, annull the error so that we can skip to the
   next projection. */
            if( astOK ) {
               int rep = astReporting( 0 );
               mapped = astMapRegion( picked, reg2proj, gridframe );
               if( astStatus == AST__NODEF ) astClearStatus;
               astReporting( rep );
            } else {
               mapped = 0;
            }

/* Find the bounds of the Region in grid coords. Get the number of pixels
   in the bounding box. */
            if( mapped ) {
               astGetRegionBounds( mapped, glbnd, gubnd );
               dnpix = ( gubnd[0] - glbnd[0] + 1 )*( gubnd[1] - glbnd[1] + 1 );
               npix = ( dnpix < 1.0E18 ) ? (AstDim) dnpix : (AstDim) 1.0E18;

/* If this is the smallest bounding box found so far, record its details,
   increasing its size by 5% at each edge for safety. */
               if( iproj == 0 || npix < npix_min ) {
                  delta =  0.05*( gubnd[0] - glbnd[0] + 1 );
                  glbnd_min[ 0 ] = (AstDim) ( glbnd[ 0 ] + HALF - delta );
                  gubnd_min[ 0 ] = (AstDim) ( gubnd[ 0 ] + HALF + delta );
                  delta =  0.05*( gubnd[1] - glbnd[1] + 1 );
                  glbnd_min[ 1 ] = (AstDim) ( glbnd[ 1 ] + HALF - delta );
                  gubnd_min[ 1 ] = (AstDim) ( gubnd[ 1 ] + HALF + delta );
                  npix_min = npix;
                  iproj_min = iproj;
                  if( mapped_min ) mapped_min = astAnnul( mapped_min );
                  mapped_min = astClone( mapped );
               }

/* Free resources. */
               mapped = astAnnul( mapped );
            }
            reg2proj = astAnnul( reg2proj );
         }

/* Report an error if the supplied Region could not be mapped into a
   defined region using any of the available HPX-like projections. */
         if( !mapped_min && astOK ) {
            astError( AST__NODEF, "astAddRegion(%s): The supplied %s cannot "
                      "be mapped to HEALPix coordinates.", status,
                      astGetClass( this ), astGetClass( region ) );
         }

/* If MinOrder has not been set, the initial grid is not allowed to hold
   more than MAXBOX cells, since the time and memory used are in
   proportion to the number of cells in it. The bounding box has a
   quarter as many cells at each lower order. */
         if( !astTestMinOrder( this ) ) {
            while( minorder > 0 &&
                   npix_min > ( ( (AstDim) MAXBOX ) <<
                                ( 2*( maxorder - minorder ) ) ) ) minorder--;
         }

/* Generate Mappings for all required orders. Each of these Mappings goes
   from grid coords in the HPX like projection at order N to grid coords
   in the pixel array. The Mapping for order (N-1) is derived from the
   Mapping for order N by dividing each grid cell at order (N-1) into four.
   This is done by prepending a suitable WinMap to the start of the Mapping
   for order N. The winmap maps the bottom left 2x2 box of pixels at order
   N (0.5:2.5,0.5:2.5) onto the bottom left pixel at order (N-1)
   (0.5:1.5,0.5:1.5). */
         ina[ 0 ] = 0.5;
         ina[ 1 ] = 0.5;
         inb[ 0 ] = 1.5;
         inb[ 1 ] = 1.5;
         outa[ 0 ] = 0.5;
         outa[ 1 ] = 0.5;
         outb[ 0 ] = 2.5;
         outb[ 1 ] = 2.5;
         incmap = astWinMap( 2, ina, inb, outa, outb, "", status );
         hpx2region = (AstMapping *) astUnitMap( 2, "", status );
         for( i = maxorder; i >= 0; i-- ) {
            if( i < minorder ) {
               maps[ i ] = NULL;
            } else {
               maps[ i ] = astSimplify( hpx2region );
               tempmap = astCmpMap( incmap, hpx2region, 1, "", status );
               (void) astAnnul( hpx2region );
               hpx2region = (AstMapping *) tempmap;
            }
         }
         incmap = astAnnul( incmap );
         hpx2region = astAnnul( hpx2region );

/* If the search starts below maxorder, get the Mapping from hpx-like
   grid coords at order maxorder to hpx-like grid coords at order
   minorder, and use it to transform the bounding box from maxorder to
   minorder. Otherwise the box is already at the starting order. Either
   way, add a one pixel safety margin. */
         if( minorder < maxorder ) {
            astInvert( maps[minorder] );
            tempmap = astCmpMap( maps[maxorder], maps[minorder], 1, " ", status );
            astInvert( maps[minorder] );
            tempmap2 = astSimplify( tempmap );
            tempmap = astAnnul( tempmap );

            ina[ 0 ] = glbnd_min[ 0 ];
            inb[ 0 ] = glbnd_min[ 1 ];
            ina[ 1 ] = gubnd_min[ 0 ];
            inb[ 1 ] = gubnd_min[ 1 ];
            astTran2( tempmap2, 2, ina, inb, 1, outa, outb );
            glbnd_min[ 0 ] = (AstDim)round( outa[ 0 ] );
            glbnd_min[ 1 ] = (AstDim)round( outb[ 0 ] );
            gubnd_min[ 0 ] = (AstDim)round( outa[ 1 ] );
            gubnd_min[ 1 ] = (AstDim)round( outb[ 1 ] );
            tempmap2 = astAnnul( tempmap2 );
         }
         glbnd_min[ 0 ] -= 1;
         glbnd_min[ 1 ] -= 1;
         gubnd_min[ 0 ] += 1;
         gubnd_min[ 1 ] += 1;

/* The box found above bounds the boundary of the Region, and so bounds
   the un-negated Region only if that is the area inside its boundary. A
   Region that covers more than about half the sky can instead be the
   area outside its boundary in the chosen projection, and then extends
   beyond the box. The Region as supplied is bounded by the box if it is
   not negated and does not extend beyond the box, or if it is negated
   and the un-negated Region does extend beyond the box. Otherwise the
   area that the Region does not contain is bounded by the box, so look
   instead for the cells of that area and negate the result. Searching
   the whole grid of the projection instead would take time and memory
   in proportion to the number of cells at order "minorder", which can be
   billions. */
         complement = negated;
         if( RegionBeyondBox( mapped_min, maps[ minorder ], glbnd_min,
                              gubnd_min, status ) ) complement = !complement;

/* Initialise a CellList structure holding the grid coords of the cells
   to add into the Moc at each order. This also holds Mappings from
   projection "iproj_min" to HPX12 at each order. */
         memset( &clist, 0, sizeof(clist) );
         clist.maxorder = maxorder;
         for( i = minorder; i <= maxorder; i++ ) {
            clist.maps[ i ] = astXphMap( i, iproj_min, " ", status );
         }

/* If the search starts below maxorder, find the cells at each order
   that the boundary of the Region passes through, from a mesh of points
   along the boundary. PutCell then subdivides those cells without
   testing them and decides every other used cell within one gore of the
   projection from its centre, so no feature smaller than a cell of the
   initial grid is missed. A Region with no usable mesh leaves the sets
   empty and PutCell tests nine points in each cell instead. */
         if( minorder < maxorder ) {
            mesh = BoundaryMesh( mapped_min, maxorder, &spacing, status );
            if( mesh ) {
               (void) BoundaryKeys( &clist, mesh, minorder, spacing, status );
               mesh = astAnnul( mesh );
            }
         }

/* Reinstate the Negated flag on the mapped Region, so that the cells are
   tested against the Region as supplied. To find the cells of the area
   that the Region does not contain, PutCell collects the cells whose
   test points the Region does not contain. Testing against the negation
   of the Region instead would give a different result for points on the
   boundary, since the Closed attribute applies to a negated Region too:
   a point on the boundary of a closed Region is inside both the Region
   and its negation. */
         astSetNegated( mapped_min, negated );
         clist.outside = complement;

/* Add to the Moc any parts of the cells in the best bounding box that
   are within the Region, or outside it if "complement" is set. */
         PutBox( this, maps, glbnd_min, gubnd_min, minorder, &clist, 0,
                 mapped_min, cmode, "astAddRegion", status );

/* Convert all the grid coords stored in "clist" into nested indices at
   order "maxorder" and incorporate them into the current contents of the
   Moc, negating them first if they are the cells outside the Region. */
         IncorporateCells( this, &clist, oversample, complement, cmode, "astAddRegion", status );

/* Reinstate the original value of the Negated flag for the Region. */
         astSetNegated( picked, negated );

/* Free resources. */
         for( i = minorder; i <= maxorder; i++ ) {
            maps[ i ] = astAnnul( maps[ i ] ) ;
            clist.ix[ i ] = astFree( clist.ix[ i ] );
            clist.iy[ i ] = astFree( clist.iy[ i ] );
            clist.bkey[ i ] = astFree( clist.bkey[ i ] );
            clist.maps[ i ] = astAnnul( clist.maps[ i ] );
         }
         picked = astAnnul( picked );
         mapped_min = astAnnul( mapped_min );
         picked_frame = astAnnul( picked_frame );
         reg2hpx12 = astAnnul( reg2hpx12 );
         gridframe = astAnnul( gridframe );
      }
   }
}

static void AppendChildren( AstMoc *this, Cell *cell, int order,
                            Cell **cell_foot, int *status ){
/*
*  Name:
*     AppendChildren

*  Purpose:
*     Create Cells for the direct children of a specified Cell.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void AppendChildren( AstMoc *this, Cell *cell, int order,
*                          Cell **cell_foot, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function creates Cell structures to describe the four direct
*     children of the supplied cell, and appends them to the chain of
*     linked Cells for order (order+1). If the parent cell is flagged as
*     an interior cell, then all the children are also flagged as interior.

*  Parameters:
*     this
*        The Moc.
*     cell
*        The Cell structure describing the cell to be subdivided.
*     order
*        The order of the cell to be subdivided.
*     cell_foot
*        Pointer to an array with (AST__MXORDHPX+1) elements, one for
*        each order. Ech element is a pointer to the last Cell structure
*        in a chain of linked structures holding information about the cells
*        at the corresponding order.
*     status
*        Pointer to inherited status.

*/

/* Local Variables: */
   Cell *new_cell;
   int gx0;
   int gy0;
   int ix;
   int iy;

/* Check inherited status */
   if( !astOK ) return;

/* Increment the order to get the order for the new child cells. */
   order++;

/* Get the grid coords in an HPX12 projection at the centre of the bottom
   left child cell at the new order. */
   gx0 = 2*cell->ix - 1;
   gy0 = 2*cell->iy - 1;

/* Loop over the four direct children of the supplied cell. */
   for( iy = 0; iy < 2; iy++ ) {
      for( ix = 0; ix < 2; ix++ ) {

/* Create the new Cell, appending it to the chain of Cells for the new
   order. */
         new_cell = MakeCell( gx0 + ix, gy0 + iy, order, cell_foot, status );

/* If the parent Cell is interior, the child cells are also interior. */
         new_cell->interior = cell->interior;
      }
   }
}

static void ClearAttrib( AstObject *this_object, const char *attrib, int *status ) {
/*
*  Name:
*     ClearAttrib

*  Purpose:
*     Clear an attribute value for a Moc.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void ClearAttrib( AstObject *this, const char *attrib, int *status )

*  Class Membership:
*     Moc member function (over-rides the astClearAttrib protected
*     method inherited from the Region class).

*  Description:
*     This function clears the value of a specified attribute for a
*     Moc, so that the default value will subsequently be used.

*  Parameters:
*     this
*        Pointer to the Moc.
*     attrib
*        Pointer to a null terminated string specifying the attribute
*        name.  This should be in lower case with no surrounding white
*        space.
*     status
*        Pointer to the inherited status variable.
*/

/* Local Variables: */
   AstMoc *this;             /* Pointer to the Moc structure */

/* Check the global error status. */
   if ( !astOK ) return;

/* Obtain a pointer to the Moc structure. */
   this = (AstMoc *) this_object;

/* Check the attribute name and clear the appropriate attribute. */

/* MaxOrder and MaxRes. */
/* -------------------- */
   if ( !strcmp( attrib, "maxorder" ) || !strcmp( attrib, "maxres" ) ) {
      if( astTestMaxOrder( this ) ) {
         astError( AST__NOWRT, "astClear: Invalid attempt to clear the \"%s\" "
                   "value for a %s.", status, attrib, astGetClass( this ) );
         astError( AST__NOWRT, "The previously set value cannot be changed." ,
                   status);
      } else {
         astClearMaxOrder( this );
      }

/* MinOrder. */
/* --------- */
   } else if ( !strcmp( attrib, "minorder" ) ) {
      astClearMinOrder( this );

/* MinRes. */
/* ------- */
   } else if ( !strcmp( attrib, "minres" ) ) {
      astClearMinOrder( this );

/* If the name was not recognised, test if it matches any of the
   read-only attributes of this class. If it does, then report an
   error. */
   } else if ( !strcmp( attrib, "moctype" ) ||
               !strcmp( attrib, "moclength" ) ||
               !strcmp( attrib, "mocarea" ) ){
      astError( AST__NOWRT, "astClear: Invalid attempt to clear the \"%s\" "
                "value for a %s.", status, attrib, astGetClass( this ) );
      astError( AST__NOWRT, "This is a read-only attribute." , status);

/* If the attribute is still not recognised, pass it on to the parent
   method for further interpretation. */
   } else {
      (*parent_clearattrib)( this_object, attrib, status );
   }
}

static int BoundaryKeys( CellList *clist, AstPointSet *mesh, int minorder,
                         double spacing, int *status ){
/*
*  Name:
*     BoundaryKeys

*  Purpose:
*     Record the cells at each order that the boundary of a Region passes through.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int BoundaryKeys( CellList *clist, AstPointSet *mesh, int minorder,
*                       double spacing, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function finds the cell at order "clist->maxorder" that holds
*     each point of a mesh along the boundary of a Region, in grid
*     coordinates at that order, and then the ancestors of those cells at
*     each order down to "minorder". The cells at each order are stored in
*     the CellList as a sorted list of unique keys (see CellKey), so that
*     InBoundary can test a cell with a binary search.
*
*     The boundary between two neighbouring mesh points can pass through
*     cells that hold neither point. Such a cell is within "spacing" grid
*     units of a cell that holds a mesh point, so InBoundary treats the
*     cells within "brad" cells of a stored cell as boundary cells, where
*     "brad" is "spacing" in units of the cell size at that order, and at
*     least one.

*  Parameters:
*     clist
*        Pointer to the CellList. Its "maxorder" field must be set. On
*        exit its "bkey", "nbkey" and "brad" fields are set for each order
*        from "minorder" to "maxorder - 1", and its "boundary" field is
*        set non-zero.
*     mesh
*        A PointSet holding the mesh points, in grid coordinates at order
*        "clist->maxorder". No point may be bad.
*     minorder
*        The order of the initial grid of the search.
*     spacing
*        The mean distance between neighbouring mesh points, in grid units
*        at order "clist->maxorder" (see BoundaryMesh).
*     status
*        Inherited status value.

*  Returned Value:
*     Non-zero if the cells were stored, zero if the mesh is empty or an
*     error occurred.

*/

/* Local Variables: */
   AstDim gx;
   AstDim gy;
   double **ptr;
   double *px;
   double *py;
   double side;
   int ip;
   int np;
   int order;
   int64_t *keys;
   int64_t *next;
   int64_t *src;
   size_t i;
   size_t j;
   size_t nkey;

/* Check the global error status. */
   if( !astOK ) return 0;

/* Get the mesh points. */
   np = astGetNpoint( mesh );
   ptr = astGetPoints( mesh );
   if( !astOK || np < 1 ) return 0;
   px = ptr[ 0 ];
   py = ptr[ 1 ];

/* Form the key of the cell at order "maxorder" holding each mesh point. */
   keys = astMalloc( np*sizeof( *keys ) );
   if( !astOK ) return 0;
   for( ip = 0; ip < np; ip++ ) {
      gx = (AstDim) floor( px[ ip ] + 0.5 );
      gy = (AstDim) floor( py[ ip ] + 0.5 );
      keys[ ip ] = CellKey( gx, gy );
   }
   nkey = (size_t) np;

/* Work down the orders. At each order the keys are those of the parents
   of the cells at the order above, sorted with duplicates removed. The
   keys at "maxorder" itself are not stored, since the cells there are
   decided from their centres. */
   src = keys;
   for( order = clist->maxorder - 1; order >= minorder; order-- ) {
      next = astMalloc( nkey*sizeof( *next ) );
      if( !astOK ) break;
      for( i = 0; i < nkey; i++ ) {
         gx = ParentIndex( (AstDim) ( ( src[ i ] & 0xFFFFFFFF ) - KEYBIAS ) );
         gy = ParentIndex( (AstDim) ( ( src[ i ] >> 32 ) - KEYBIAS ) );
         next[ i ] = CellKey( gx, gy );
      }
      qsort( next, nkey, sizeof( *next ), Comp_int64 );
      for( i = 0, j = 0; i < nkey; i++ ) {
         if( j == 0 || next[ i ] != next[ j - 1 ] ) next[ j++ ] = next[ i ];
      }
      nkey = j;
      next = astRealloc( next, nkey*sizeof( *next ) );

/* Store the keys for this order, which become the source for the order
   below, and the number of cells either side of a stored cell within
   which the boundary may lie. */
      clist->bkey[ order ] = next;
      clist->nbkey[ order ] = nkey;
      side = (double) ( (int64_t) 1 << ( clist->maxorder - order ) );
      clist->brad[ order ] = (int) ceil( spacing/side );
      if( clist->brad[ order ] < 1 ) clist->brad[ order ] = 1;
      src = next;
   }
   keys = astFree( keys );

   if( astOK ) clist->boundary = 1;
   return astOK;
}

static AstPointSet *BoundaryMesh( AstRegion *region, int maxorder,
                                  double *spacing, int *status ){
/*
*  Name:
*     BoundaryMesh

*  Purpose:
*     Get a mesh of points along the boundary of a Region, one per cell.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     AstPointSet *BoundaryMesh( AstRegion *region, int maxorder,
*                                double *spacing, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns a mesh of points along the boundary of a
*     Region whose current Frame is grid coordinates in an HPX-like
*     projection at order "maxorder". The MeshSize attribute of the
*     Region is set so that neighbouring mesh points are about one grid
*     unit apart, with a lower limit of 200 points and an upper limit of
*     MESHMAX points, and the largest spacing that results is returned.
*
*     The MeshSize is chosen from the longest boundary of any leaf of the
*     Region tree (see MeshScale), each measured from its own mesh at its
*     current MeshSize as the sum of the distances between neighbouring
*     mesh points. A compound Region passes its MeshSize to every leaf,
*     so a leaf of which only a short piece survives on the compound
*     boundary is still sampled as densely along that piece as the
*     longest leaf is along its whole boundary. The spacing returned is
*     the larger of the mean gap along the longest leaf and the spacing of
*     the mesh of any Moc leaf, whose mesh ignores MeshSize.
*
*     The mean is used rather than the largest gap because the mesh of a
*     Region on the sky jumps in grid coordinates wherever neighbouring
*     points on the sky fall on opposite sides of a seam of the projection
*     or in different facets around a pole (see MeshLength). The largest
*     gap of such a mesh is the size of a jump, not of the boundary's
*     sampling, and a margin that wide would subdivide nearly every cell.
*     The boundary between two neighbouring points of a mesh of the
*     chosen size is within about half a grid unit of one of them, while
*     the margin at the finest order classified (one cell at order
*     "maxorder" - 1) reaches at least two grid units beyond the cell
*     holding the point, so the unevenness of an honest mesh is covered.

*  Parameters:
*     region
*        Pointer to the Region. Its MeshSize attribute is changed, so this
*        should be a private copy.
*     maxorder
*        The HEALPix order of the grid coordinates.
*     spacing
*        Address of a double in which to return the mean distance between
*        neighbouring mesh points along the longest leaf boundary, in grid
*        units, or the spacing of the mesh of a Moc leaf if that is larger.
*     status
*        Inherited status value.

*  Returned Value:
*     A pointer to a PointSet holding the mesh, or NULL if the Region has
*     no usable mesh (an empty mesh, a mesh with a bad point, or an error
*     while finding it). The error status is cleared in that case.

*/

/* Local Variables: */
   AstPointSet *result;
   double length;
   double mocspacing;
   int meshsize;
   int rep;

/* Initialise. */
   result = NULL;
   *spacing = 0.0;

/* Check the global error status. */
   if( !astOK ) return NULL;

/* Work without error reporting, since a Region with no usable mesh is
   handled by the caller rather than being an error. */
   rep = astReporting( 0 );

/* Measure the longest leaf boundary in grid units, and the spacing of
   the mesh of any Moc leaf. */
   length = 0.0;
   mocspacing = 0.0;

/* Choose the mesh size that puts the points about one grid unit apart
   along the longest leaf boundary, and get the mesh at that size. */
   if( MeshScale( region, NULL, maxorder, &length, &mocspacing, status ) ) {
      if( length > (double) MESHMAX ) {
         meshsize = MESHMAX;
      } else if( length < 200.0 ) {
         meshsize = 200;
      } else {
         meshsize = (int) ceil( length );
      }
      astSetMeshSize( region, meshsize );
      result = astRegMesh( region );
      if( MeshLength( result, status ) == AST__BAD ) {
         result = astAnnul( result );
      } else {
         *spacing = length/meshsize;
         if( mocspacing > *spacing ) *spacing = mocspacing;
      }
   }

/* Clear any error, and reinstate error reporting. */
   if( !astOK ) {
      astClearStatus;
      if( result ) result = astAnnul( result );
   }
   astReporting( rep );

   return result;
}

static int64_t CellKey( AstDim ix, AstDim iy ){
/*
*  Name:
*     CellKey

*  Purpose:
*     Pack the grid indices of a cell into a single key.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int64_t CellKey( AstDim ix, AstDim iy )

*  Class Membership:
*     Moc member function

*  Description:
*     This function packs the two grid indices of a cell into one 64 bit
*     value that orders and compares as an integer. Each index has KEYBIAS
*     added so that an index made negative by the safety margins round a
*     bounding box packs as a non-negative value; the biased index fits in
*     32 bits at every supported order.

*  Parameters:
*     ix
*        The grid index on the first axis.
*     iy
*        The grid index on the second axis.

*  Returned Value:
*     The key.

*/
   return ( ( (int64_t) iy + KEYBIAS ) << 32 ) | ( (int64_t) ix + KEYBIAS );
}

static void ClearCache( AstMoc *this, int *status ){
/*
*
*  Name:
*     ClearCache

*  Purpose:
*     Clear the cached values stored in a Moc structure.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void ClearCache( AstMoc *this, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     Clears the cached values stored in a Moc structure. It should be
*     called whenever anythiong modifies the region represented by the Moc.

*  Parameters:
*     this
*        The Moc.
*     status
*        Pointer to the inherited status variable.

*/

/* Check the global error status. */
   if ( !astOK ) return;

/* Delete the normalised form so that it is recalculated when it is
   next required. */
   this->inorm = astFree( this->inorm );
   this->knorm = astFree( this->knorm );

/* Delete the Moc's base mesh and the index of the base mesh that
   orders the mesh points around the perimeter. */
   if( this->basemesh ) this->basemesh = astAnnul( this->basemesh );
   this->meshdist = astFree( this->meshdist );
   this->mdlen = 0;

/* Indicate the bounding box needs to be recalculated. */
   this->lbnd[ 0 ] = AST__BAD;
   this->lbnd[ 1 ] = AST__BAD;
   this->ubnd[ 0 ] = AST__BAD;
   this->ubnd[ 1 ] = AST__BAD;

/* Indicate the Moc's area needs to be recalculated. */
   this->mocarea = AST__BAD;

/* The default uncertainty. */
   if( this->unc ) this->unc = astAnnul( this->unc );
}

static void ClearMaxOrder( AstMoc *this, int *status ){
/*
*
*  Name:
*     ClearMaxOrder

*  Purpose:
*     Clear the value for the MaxOrder attribute

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void ClearMaxOrder( AstMoc *this, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     Clears the value of the MaxOrder attribute.

*  Parameters:
*     this
*        The Moc.
*     status
*        Pointer to the inherited status variable.

*/

/* Check the global error status. */
   if ( !astOK ) return;

/* Clear the value */
   this->maxorder = -INT_MAX;

/* Clear cached items that depend on the max order value. */
   ClearCache( this, status );
}

static void CombineRanges( AstMoc *this, int cmode, const char *method,
                           int *status ){
/*
*  Name:
*     CombineRanges

*  Purpose:
*     Combine the ranges of nested indices currently stored in a Moc.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void CombineRanges( AstMoc *this, int cmode, const char *method,
*                         int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function combines the separate ranges of nested index stored
*     in a Moc, using the specified combination method.

*  Parameters:
*     this
*        Pointer to the Moc.
*     cmode
*        Indicates how the ranges are to be combined. Any of the following
*        values may be supplied:
*        - AST__AND: The modified Moc is the intersection of the original
*        Moc and the cell list.
*        - AST__OR: The modified Moc is the union of the original Moc and
*        the cell list.
*        - AST__XOR: The modified Moc is the exclusive disjunction of the
*        original Moc and the cell list.
*     method:
*        Name of calling method.
*     status
*        The inherited status.

*/

/* Local Variables: */
   EndPoint *list;
   EndPoint *plist;
   int depth;
   int ipoint;
   int irange;
   int isstart;
   int nnew = 0;
   int npoint;
   int64_t *newranges = NULL;
   int64_t *pnew;
   int64_t *pcur;
   int64_t *pw;
   int64_t *pr;

/* Check inherited status */
   if( !astOK ) return;

/* Nothing to do if there are fewer than 2 ranges in the Moc. */
   if( this->nrange > 1 ) {

/* Create an array of structures, each holding the start or end value of
   a range, and a flag indicating if the value is the start or the end. */
      npoint = 2*this->nrange;
      list = astCalloc( npoint, sizeof( *list ) );
      if( astOK ) {
         plist = list;
         pnew = this->range;
         isstart = 1;
         for( ipoint = 0; ipoint < npoint; ipoint++,plist++,pnew++ ) {
            plist->value = *pnew;
            plist->start = isstart;
            isstart = ( isstart == 0 );
         }

/* Sort these structures into ascending value. */
         qsort( list, npoint, sizeof(*list), Comp_endpoint );

/* Allocate an initial array to hold the new list of merged ranges. This
   array will grow in size dynamically if required. */
         newranges = astCalloc( npoint, sizeof( *(this->range) ) );
      }

      if( astOK ) {

/* Initialise the number of input ranges that encompass the current
   value. */
         depth = 0;

/* Result is union of old and new */
/* ------------------------------ */
         if( cmode == AST__OR ){

/* The number of new ranges will never be greater than the number of original
   ranges, so we can safely use the initial newranges array without checking
   its size. Loop round each end-point in the sorted list. Maintain a depth
   indicating how many input ranges are active at each point. */
            nnew = 0;
            pnew = newranges;
            plist = list;
            for( ipoint = 0; ipoint < npoint; ipoint++,plist++ ) {

/* If this end-point is the start of one of the original ranges, and we
   are not currently inside a range, record the start of a new range.
   Increment the number of original ranges that include the current value. */
               if( plist->start ) {
                  if( !depth ) pnew[ 0 ] = plist->value;
                  depth++;

/* If this end-point is the end of one of the original ranges, decrement
   the number of original ranges that include the current value. If we
   are then no longer inside a range, record the end of a new range. */
               } else {
                  depth--;
                  if( !depth ) {
                     pnew[ 1 ] = plist->value;
                     nnew++;
                     pnew += 2;
                  } else if( depth < 0 ) {
                     astError( AST__INTER, "CombineRanges(%s): Negative depth "
                               "at end-point %" PRId64 " (internal programming"
                               " error).", status, astGetClass(this),
                               plist->value );
                     break;
                  }
               }
            }

/* Result is intersection of old and new */
/* ------------------------------ */
         } else if( cmode == AST__AND ){

/* We cannot put a limit on how many ranges we shall end up with, so
   we grow the newranges array dynamically as required. Loop round
   each end-point in the sorted list. Maintain a depth indicating how many
   input ranges are active at each point. */
            nnew = 0;
            pnew = newranges;
            plist = list;
            for( ipoint = 0; ipoint < npoint; ipoint++,plist++ ) {

/* If this end-point is the start of one of the original ranges,
   increment the number of ranges that are active at the current value.
   Otherwise, decrement the number. */
               if( plist->start ) {
                  depth++;
               } else {
                  depth--;
               }

/* If the depth has risen to more than 2, report an error. */
               if( depth > 2 ) {
                  astError( AST__INTER, "CombineRanges(%s): More than 2 "
                            "active ranges at %" PRId64 " (internal programming "
                            "error).", status, astGetClass(this), plist->value );
                  break;

/* If the depth has risen to 2, record the start of a new range. */
               } else if( depth == 2 ) {
                  newranges = astGrow( newranges, nnew + 1,
                                       2*sizeof( *newranges ) );
                  if( astOK ) {
                     pnew = newranges + 2*nnew;
                     pnew[ 0 ] = plist->value;
                     nnew++;
                  } else {
                     break;
                  }

/* If the depth has dropped to 1, record the end of the new range. */
               } else if( depth == 1 && !plist->start ){
                  pnew[ 1 ] = plist->value;

/* If the depth has become negative, report an error. */
               } else if( depth < 0 ) {
                  astError( AST__INTER, "CombineRanges(%s): Negative depth at "
                            "%" PRId64 " (internal programming error).", status,
                            astGetClass(this), plist->value );
                  break;

/* Otherwise (depth has risen to 1 or dropped to 0), do nothing. */
               } else {
               }
            }

/* Result is exclusive disjunction of old and new */
/* ---------------------------------------------- */
         } else if( cmode == AST__XOR ){

/* We cannot put a limit on how many ranges we shall end up with, so
   we grow the newranges array dynamically as required. Loop round
   each end-point in the sorted list. Maintain a depth indicating how many
   input ranges are active at each point. */
            nnew = 0;
            pnew = newranges;
            plist = list;
            for( ipoint = 0; ipoint < npoint; ipoint++,plist++ ) {

/* If this end-point is the start of one of the original ranges,
   increment the number of ranges that are active at the current value.
   Otherwise, decrement the number. */
               if( plist->start ) {
                  depth++;
               } else {
                  depth--;
               }

/* If the depth has risen to more than 2, report an error. */
               if( depth > 2 ) {
                  astError( AST__INTER, "CombineRanges(%s): More than 2 "
                            "active ranges at %" PRId64 " (internal programming "
                            "error).", status, astGetClass(this), plist->value );
                  break;

/* If the depth has risen to 2, end the current range. Ignore ranges that
   have negative length. */
               } else if( depth == 2 ) {
                  pnew[ 1 ] = plist->value - 1;
                  if( pnew[ 1 ] < pnew[ 0 ] ) nnew--;

/* If the depth has dropped or risen to 1, record the start of a new range. */
               } else if( depth == 1 ){
                  newranges = astGrow( newranges, nnew + 1,
                                       2*sizeof( *newranges ) );
                  if( astOK ) {
                     pnew = newranges + 2*nnew;
                     pnew[ 0 ] = plist->value;
                     if( !plist->start ) pnew[ 0 ]++;
                     nnew++;
                  } else {
                     break;
                  }

/* If the depth has become negative, report an error. */
               } else if( depth < 0 ) {
                  astError( AST__INTER, "CombineRanges(%s): Negative depth at "
                            "%" PRId64 " (internal programming error).", status,
                            astGetClass(this), plist->value );
                  break;

/* Otherwise (depth has dropped to 0), end the current range. Ignore
   ranges that have negative length. */
               } else {
                  pnew[ 1 ] = plist->value;
                  if( pnew[ 1 ] < pnew[ 0 ] ) nnew--;
               }
            }

/* Unknown operation new */
/* --------------------- */
         } else if( astOK ){
            astError( AST__BDPAR, "%s(%s): Bad value (%d) suppied for "
                      "parameter 'cmode'.", status, method,
                      astGetClass(this), cmode );
         }

/* Report an error if the final depth is non-zero. */
         if( depth != 0 && astOK ) {
            astError( AST__INTER, "CombineRanges(%s): Un-balanced ranges - "
                      "final depth %d (internal programming error).", status,
                      astGetClass(this), depth );
         }
      }

/* Store the new ranges in the Moc. */
      if( astOK ) {
         (void) astFree( this->range );
         this->range = newranges;
         this->nrange =  nnew;
      }

/* Check the new ranges do not overlap and are not reversed. */
      if( astOK && this->nrange > 0 ) {
         pcur = this->range;
         if( pcur[ 1 ] < pcur[ 0 ] ) {
            astError( AST__INTER, "CombineRanges(%s): Range 0 [%" PRId64 ":%" PRId64 "]"
                      " - upper bound lower than lower bound (internal "
                      "programming error).", status, astGetClass(this),
                      pcur[ 0 ], pcur[ 1 ] );
         } else {
            pnew = this->range + 2;
            for( irange = 1; irange < this->nrange; irange++,pnew += 2 ) {
               if( pnew[ 1 ] < pnew[ 0 ] ) {
                  astError( AST__INTER, "CombineRanges(%s): Range %d [%" PRId64 ":%" PRId64 "]"
                            " - upper bound lower than lower bound (internal "
                            "programming error).", status, astGetClass(this),
                            irange, pnew[ 0 ], pnew[ 1 ] );
                  break;

               } else if( pcur[ 1 ] >= pnew[ 0 ] ) {
                  astError( AST__INTER, "CombineRanges(%s): Range %d [%" PRId64 ":%" PRId64 "]"
                            " overlaps range %d [%" PRId64 ":%" PRId64 "] (internal programming "
                            "error).", status, astGetClass(this), irange - 1,
                            pcur[ 0 ], pcur[ 1 ], irange, pnew[ 0 ], pnew[ 1 ] );
                  break;

/* Flag adjacent ranges to be merged. */
               } else if( pcur[ 1 ] == pnew[ 0 ] - 1 ) {
                  pcur[ 1 ] = INT64_MIN;
                  pnew[ 0 ] = INT64_MIN;
                  nnew--;
               }
               pcur = pnew;
            }

/* Merge any adjacent ranges. */
            if( nnew < this->nrange ) {
               npoint = 2*this->nrange;
               pr = this->range;
               pw = this->range;
               for( ipoint = 0; ipoint < npoint; ipoint++,pr++ ){
                  if( *pr != INT64_MIN ) *(pw++) = *pr;
               }
               this->nrange = nnew;
            }
         }
      }

/* Free resources */
      list = astFree( list );
   }

/* Clear the cached information stored in the Moc structure so that it is
   re-calculated when next needed. */
   ClearCache( this, status );
}

static int Comp_corner( const void *a, const void *b ){
/*
*  Name:
*     Comp_corner

*  Purpose:
*     A comparison function for use with the qsort function.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int Comp_corner( const void *a, const void *b )

*  Class Membership:
*     Moc member function

*  Description:
*     This function compares two sky positions (held in two Corner
*     structures) and returns a value indicating which comes first.
*     Positions are sorted first by Dec and then by RA.
*
*     Values that are close to each other in Dec and RA are considered
*     to be co-incident. The tolerance in Dec is given by Comp_Corner_Tol.
*     The tolerance in RA depends on the value of Comp_Corner_Exact:
*        0 - The RA equivalent of the arc-distance given by Comp_Corner_Tol
*        1 - Zero tolerance (i.e. RA values must match exactly to be
*            considered co-incident).

*  Parameters:
*     a
*        Pointer to the address of the first Corner.
*     b
*        Pointer to the address of the second Corner.

*  Returned Value:
*     An integer less than, equal to, or greater than  zero if  the
*     first  parameter  is considered to be respectively less than,
*     equal to, or greater than the second.

*/
   astDECLARE_GLOBALS
   astGET_GLOBALS(NULL);
   double ratol;

   Corner *ac = *((Corner **) a);
   Corner *bc = *((Corner **) b);

   double ra1 = ac->ra;
   double dec1 = ac->dec;
   double ra2 = bc->ra;
   double dec2 = bc->dec;

/* If required, shift the RA values from [0,2.PI[ to [-PI,+PI[. */
   if( Comp_Corner_Loop != 0 ) {
      if( fabs( ra1 ) > 1.0E6 ) ra1 = fmod( ra1, 2*AST__DPI );
      if( fabs( ra2 ) > 1.0E6 ) ra2 = fmod( ra2, 2*AST__DPI );
      while( ra1 < -AST__DPI ) ra1 += 2*AST__DPI;
      while( ra2 < -AST__DPI ) ra2 += 2*AST__DPI;
      while( ra1 >= AST__DPI ) ra1 -= 2*AST__DPI;
      while( ra2 >= AST__DPI ) ra2 -= 2*AST__DPI;
   }

/* Get the tolerance to allow in RA. */
   if( Comp_Corner_Exact ) {
      ratol = 0.0;
   } else if( ac->cosdec > bc->cosdec ){
      ratol = Comp_Corner_Tol/ac->cosdec;
   } else {
      ratol = Comp_Corner_Tol/bc->cosdec;
   }

/* Compare Dec, then RA. Allow some tolerance on Dec so that the cells on
   a single HEALPix ring (constant Dec) get sorted by RA together. */
   if( fabs( dec1 - dec2 ) <= Comp_Corner_Tol ) {
      if( fabs( ra1 - ra2 ) <= ratol ) {

/* In an exact sort, corners with the same RA and Decs within the
   tolerance are ordered by Dec, so that their order does not depend on
   how qsort orders elements that compare equal. */
         if( Comp_Corner_Exact ) {
            if( dec1 < dec2 ) return -1;
            if( dec1 > dec2 ) return 1;
         }
         return 0;
      } else if( ra1 < ra2 ) {
         return -1;
      } else {
         return 1;
      }
   } else if( dec1 < dec2 ) {
      return -1;
   } else {
      return 1;
   }
}

static int Comp_decra( const void *a, const void *b ){
/*
*  Name:
*     Comp_decra

*  Purpose:
*     A comparison function for use with the qsort function.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int Comp_decra( const void *a, const void *b )

*  Class Membership:
*     Moc member function

*  Description:
*     This function compares two sky positions (held in two double
*     arrays) and returns a value indicating which comes first.
*     Positions are sorted first by Dec and then by RA.

*  Parameters:
*     a
*        Pointer to the integer index of the first position within
*        the arrays pointed to by Comp_Decra_Ptr1/2. (Ptr1 holds RA
*        values, Ptr2 holds Dec values).
*     b
*        Pointer to the index of the second position.

*  Returned Value:
*     An integer less than, equal to, or greater than  zero if  the
*     first  parameter  is considered to be respectively less than,
*     equal to, or greater than the second.

*/
   astDECLARE_GLOBALS
   astGET_GLOBALS(NULL);

/* Get the integer indices of the two points */
   int ia = *((int *) a);
   int ib = *((int *) b);

/* Get the RA and Dec of the two points */
   double ra1 = Comp_Decra_Ptr1[ ia ];
   double dec1 = Comp_Decra_Ptr2[ ia ];
   double ra2 = Comp_Decra_Ptr1[ ib ];
   double dec2 = Comp_Decra_Ptr2[ ib ];

/* Compare Dec, then RA. */
   if( dec1 == dec2 ) {
      if( ra1 == ra2 ) {
         return 0;
      } else if( ra1 < ra2 ) {
         return -1;
      } else {
         return 1;
      }
   } else if( dec1 < dec2 ) {
      return -1;
   } else {
      return 1;
   }
}

static int Comp_endpoint( const void *a, const void *b ){
/*
*  Name:
*     Comp_endpoint

*  Purpose:
*     A comparison function for use with the qsort function.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int Comp_endpoint( const void *a, const void *b )

*  Class Membership:
*     Moc member function

*  Description:
*     This function compares two EndPoint structures and returns
*     a value indicating which has the larger value. If they are the
*     same, then the end point is considered larger than the start point.

*  Parameters:
*     a
*        Pointer to the first EndPoint.
*     b
*        Pointer to the second EndPoint.

*  Returned Value:
*     An integer less than, equal to, or greater than  zero if  the
*     first  parameter  is considered to be respectively less than,
*     equal to, or greater than the second.

*/
   if( ((EndPoint *) a)->value < ((EndPoint *) b)->value ) {
      return -1;
   } else if( ((EndPoint *) a)->value > ((EndPoint *) b)->value ) {
      return 1;
   } else if( ((EndPoint *) a)->start && !((EndPoint *) b)->start ) {
      return -1;
   } else if( !((EndPoint *) a)->start && ((EndPoint *) b)->start ) {
      return 1;
   } else {
      return 0;
   }
}

static int Comp_range( const void *a, const void *b ){
/*
*  Name:
*     Comp_range

*  Purpose:
*     A comparison function for use with the qsort function.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int Comp_range( const void *a, const void *b )

*  Class Membership:
*     Moc member function

*  Description:
*     This function compares two Moc ranges and returns a
*     value indicating which has the larger lower bound. A
*     range is a pair of consecutive int64_t values, in the
*     order (lower bound, upper bound).

*  Parameters:
*     a
*        Pointer to the first range.
*     b
*        Pointer to the second range.

*  Returned Value:
*     An integer less than, equal to, or greater than  zero if  the
*     first  parameter  is considered to be respectively less than,
*     equal to, or greater than the second.

*/
   if( *(int64_t *) a < *(int64_t *) b ) {
      return -1;
   } else if( *(int64_t *) a > *(int64_t *) b ) {
      return 1;
   } else {
      return 0;
   }
}

static int Comp_int64( const void *a, const void *b ){
/*
*  Name:
*     Comp_int64

*  Purpose:
*     A comparison function for use with the qsort function.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int Comp_int64( const void *a, const void *b )

*  Class Membership:
*     Moc member function

*  Description:
*     This function compares two signed 64 bit integers and returns a
*     value indicating which is larger.

*  Parameters:
*     a
*        Pointer to the first uint_64 value.
*     b
*        Pointer to the second uint_64 value.

*  Returned Value:
*     An integer less than, equal to, or greater than  zero if  the
*     first  parameter  is considered to be respectively less than,
*     equal to, or greater than the second.

*/
   if( *(int64_t *) a < *(int64_t *) b ) {
      return -1;
   } else if( *(int64_t *) a > *(int64_t *) b ) {
      return 1;
   } else {
      return 0;
   }
}

static int Equal( AstObject *this_object, AstObject *that_object, int *status ) {
/*
*  Name:
*     Equal

*  Purpose:
*     Test if two Objects are equivalent.

*  Type:
*     Private function.

*  Synopsis:
*     #include "object.h"
*     int Equal( AstObject *this_object, AstObject *that_object, int *status )

*  Class Membership:
*     Moc member function (over-rides the astEqual protected
*     method inherited from the Region class).

*  Description:
*     This function returns a boolean result (0 or 1) to indicate whether
*     two Mocs are equivalent.

*  Parameters:
*     this
*        Pointer to the first Moc.
*     that
*        Pointer to the second Moc.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     One if the Mocs are equivalent, zero otherwise.

*  Notes:
*     - A value of zero will be returned if this function is invoked
*     with the global status set, or if it should fail for any reason.
*/

/* Local Variables: */
   AstMoc *that;
   AstMoc *this;
   int irange;
   int result;
   int64_t *p1;
   int64_t *p2;

/* Initialise. */
   result = 0;

/* Check the global error status. */
   if ( !astOK ) return result;

/* Invoke the Equal method inherited from the parent Region class. This checks
   that the Objects are both of the same class, and have the same Negated
   and Closed flags (amongst other things). */
   if( (*parent_equal)( this_object, that_object, status ) ) {

/* Obtain pointers to the two Moc structures. */
      this = (AstMoc *) this_object;
      that = (AstMoc *) that_object;

/* Test their MaxOrder values are equal. */
      if( astGetMaxOrder(this) == astGetMaxOrder(that) ) {

/* Test the ranges of cells included in both are equal. */
         if( this->nrange == that->nrange ) {
            result = 1;
            p1 = this->range;
            p2 = that->range;
            for( irange = 0; irange < this->nrange; irange++ ) {
               if( p1[ 0 ] != p2[ 0 ] ||
                   p1[ 1 ] != p2[ 1 ] ) {
                  result = 0;
                  break;
               }
               p1 += 2;
               p2 += 2;
            }
         }
      }
   }

/* If an error occurred, clear the result value. */
   if ( !astOK ) result = 0;

/* Return the result, */
   return result;
}

static AstFrame *FindSkyAxes( AstFrame *frame, const char *method,
                              int *status ){
/*
*  Name:
*     FindSkyAxes

*  Purpose:
*     Extract the sky axes from a supplied Frame.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     AstFrame *FindSkyAxes( AstFrame *frame, const char *method,
*                            int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function searches the supplied Frame for a SkyFrame. If found,
*     it creates a new Frame containing just the sky axes and returns a
*     pointer to the new Frame. If the supplied Frame is itself a SkyFrame,
*     then the returned pointer is just a clone of the supplied pointer.
*
*     The supplied Frame must be either a Region or a FrameSet. If it is
*     a Region, an error will be reported if the returned Frame is not
*     also a Region. If it is a FrameSet, the returned Frame will be a
*     FrameSet in which the current Frame is a SkyFrame, and the base Frame
*     holds the two corresponding axes from the supplied baseFrame. An
*     error will be reported if the sky axes do not correspond to a
*     distinct pair of axes in the supplied FrameSet.

*  Parameters:
*     frame
*        Pointer to the Frame - a Region with any number of axes, or a
*        FrameSet with a 2D base Frame (the current frame can have any
*        number of axes).
*     method
*        The name of the calling method.
*     status
*        Inherited status value.

*  Returned Value:
*     Pointer to the new Frame.

*/

/* Local Variables: */
   AstFrame *bfrm;
   AstFrame *check_frame;
   AstFrame *frm;
   AstFrame *result = NULL;
   AstMapping *map2;
   AstMapping *map;
   AstPermMap *pm;
   int *perm;
   int iax;
   int nax;
   int pax;
   int skyaxes[ 2 ];

/* Check the global error status. */
   if( !astOK ) return result;

/* Get the Frame to check for sky axes. */
   if( astIsARegion( frame ) ){
      check_frame = astRegFrame( frame );
   } else if( astIsAFrameSet( frame ) ){
      check_frame = astGetFrame( frame, AST__CURRENT );
   } else {
      check_frame = astClone( frame );
   }

/* Get the indices of the sky axes in the supplied Frame. */
   skyaxes[ 0 ] = -1;
   skyaxes[ 1 ] = -1;
   nax = astGetNaxes( check_frame );
   for( iax = 0; iax < nax; iax++ ) {
      astPrimaryFrame( check_frame, iax, &frm, &pax );
      if( astIsASkyFrame( frm ) ){
         if( pax == 0 ){
            skyaxes[ 0 ] = iax;
         } else {
            skyaxes[ 1 ] = iax;
         }
      }
      frm = astAnnul( frm );
   }
   check_frame = astAnnul( check_frame );

/* Report an error if a pair of skyaxes was not found. */
   if( skyaxes[ 0 ] == -1 || skyaxes[ 1 ] == -1 ) {
      if( astOK ) {
         astError( AST__NOSKY, "%s(Moc): The supplied %s does not contain "
                   "a pair of celestial coordinate axes.", status, method,
                   astGetClass(frame) );
      }

/* We proceed only if a SkyFrame was found. First deal with Regions. */
   } else if( astIsARegion( frame ) ){

/* The Region may also contain other axes in addition to the sky axes. So
   attempt to pick the sky axes from the Region. Report an error if this is
   not possible (as indicated by the returned object not being a Region). */
      result = astPickAxes( frame, 2, skyaxes, NULL );
      if( !astIsARegion( result ) && astOK ){
         astError( AST__BDSKY, "%s(Moc): The region of sky described by the "
                   "supplied %s cannot be determined.", status, method,
                   astGetClass(frame) );
      }

/* Now deal with FrameSets. */
   } else if( astIsAFrameSet( frame ) ){

/* The astMapSplit has no "invert" parameter and so can only pick inputs, not
   outputs. But we want to pick the sky axis outputs, so we need to invert
   the FrameSet before calling astMapSplit. */
      astInvert( frame );

/* Split the mapping in parallel to obtain a Mapping from the output sky
   axes to the corresponding two inputs. This may or may not be possible
   depending on the nature of the Mapping. */
      perm = astMapSplit( (AstMapping *) frame, 2, skyaxes, &map );

/* Re-invert the FrameSet to bring it back top its original state. */
      astInvert( frame );

/* Check if the above map split was successful. */
      if( map && astGetNout( map ) == 2 ) {

/* Create the returned FrameSet, and initialise it to hold a copy of the
   required two axes from the base Frame in the supplied FrameSet. */
         bfrm = astGetFrame( frame, AST__BASE );
         frm = astPickAxes( bfrm, 2, skyaxes, NULL );
         result = (AstFrame *) astFrameSet( frm, "", status );
         frm = astAnnul( frm );
         bfrm = astAnnul( bfrm );

/* Invert the Mapping returned by astMapSplit so that it goes from grid
   coords to sky coords. */
         astInvert( map );

/* Create PermMap that permutes the grid coords from the order used in
   the supplied FrameSet to the order expected for the inputs of "map".
   No need to do this if there is no actual change of axes. */
         if( perm[ 0 ] != 0 ) {
            pm = astPermMap( 2, perm, 2, perm, NULL, "", status );
            map2 = (AstMapping *) astCmpMap( pm, map, 1, "", status );
            pm = astAnnul( pm );
            astAnnul( map );
            map = map2;
         }
         perm = astFree( perm );

/* Get a Frame containing the sky axes picked from the supplied current
   Frame. The Frame will be a SkyFrame. Add it into the returned
   FrameSet, using the above Mapping to connect it to the base Frame. It
   becomes the new current Frame. */
         frm = astPickAxes( frame, 2, skyaxes, NULL );
         astAddFrame( result, AST__BASE, map, frm );
         frm = astAnnul( frm );
         map = astAnnul( map );

/* Report an error if the sky axes are not independent of the other axes. */
      } else if( astOK ) {
         astError( AST__BDSKY, "%s(Moc): The sky axes in the supplied WCS "
                   "FrameSet cannot be split from the other axes.", status,
                   method );
      }

/* Report an error for any other class of Frame. */
   } else if( astOK ) {
      astError( AST__BDCLS, "FindSkyAxes(Moc): A %s was supplied but a "
                "Region or FrameSet is required.", status,
                astGetClass( frame ) );
   }

/* Return the resulting Frame. */
   return result;
}

static const char *GetAttrib( AstObject *this_object, const char *attrib, int *status ) {
/*
*  Name:
*     GetAttrib

*  Purpose:
*     Get the value of a specified attribute for a Moc.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     const char *GetAttrib( AstObject *this, const char *attrib, int *status )

*  Class Membership:
*     Moc member function (over-rides the protected astGetAttrib
*     method inherited from the Region class).

*  Description:
*     This function returns a pointer to the value of a specified
*     attribute for a Moc, formatted as a character string.

*  Parameters:
*     this
*        Pointer to the Moc.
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
*     within the Moc, or at static memory. The contents of the
*     string may be over-written or the pointer may become invalid
*     following a further invocation of the same function or any
*     modification of the Moc. A copy of the string should
*     therefore be made if necessary.
*     - A NULL pointer will be returned if this function is invoked
*     with the global error status set, or if it should fail for any
*     reason.
*/

/* Local Variables: */
   AstMoc *this;                 /* Pointer to the Moc structure */
   astDECLARE_GLOBALS            /* Pointer to thread-specific global data */
   const char *result;           /* Pointer value to return */
   double dval;                  /* Floating point attribute value */
   int ival;                     /* Integer attribute value */

/* Initialise. */
   result = NULL;

/* Check the global error status. */
   if ( !astOK ) return result;

/* Get a pointer to the thread specific global data structure. */
   astGET_GLOBALS(this_object);

/* Obtain a pointer to the Moc structure. */
   this = (AstMoc *) this_object;

/* Compare "attrib" with each recognised attribute name in turn,
   obtaining the value of the required attribute. If necessary, write
   the value into "getattrib_buff" as a null-terminated string in an appropriate
   format.  Set "result" to point at the result string. */

/* MaxOrder. */
/* --------- */
   if ( !strcmp( attrib, "maxorder" ) ) {
      ival = astGetMaxOrder( this );
      if ( astOK ) {
         (void) sprintf( getattrib_buff, "%d", ival );
         result = getattrib_buff;
      }

/* MaxRes. */
/* ------- */
   } else if ( !strcmp( attrib, "maxres" ) ) {
      if( !astTestMaxOrder( this ) ) {
         dval = 0.0;
      } else {
         ival = astGetMaxOrder( this );
         dval = OrderToRes( ival );
      }
      if ( astOK ) {
         (void) sprintf( getattrib_buff, "%.*g", AST__DBL_DIG, dval );
         result = getattrib_buff;
      }

/* MinOrder. */
/* --------- */
   } else if ( !strcmp( attrib, "minorder" ) ) {
      ival = astGetMinOrder( this );
      if ( astOK ) {
         (void) sprintf( getattrib_buff, "%d", ival );
         result = getattrib_buff;
      }

/* MinRes. */
/* ------- */
   } else if ( !strcmp( attrib, "minres" ) ) {
      ival = astGetMinOrder( this );
      dval = OrderToRes( ival );
      if ( astOK ) {
         (void) sprintf( getattrib_buff, "%.*g", AST__DBL_DIG, dval );
         result = getattrib_buff;
      }

/* MocArea. */
/* -------- */
   } else if ( !strcmp( attrib, "mocarea" ) ) {
      dval = astGetMocArea( this );
      if ( astOK ) {
         (void) sprintf( getattrib_buff, "%.*g", AST__DBL_DIG, dval );
         result = getattrib_buff;
      }

/* MocType. */
/* -------- */
   } else if ( !strcmp( attrib, "moctype" ) ) {
      ival = astGetMocType( this );
      if ( astOK ) {
         (void) sprintf( getattrib_buff, "%d", ival );
         result = getattrib_buff;
      }

/* MocLength. */
/* ---------- */
   } else if ( !strcmp( attrib, "moclength" ) ) {
      ival = astGetMocLength( this );
      if ( astOK ) {
         (void) sprintf( getattrib_buff, "%d", ival );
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

static AstMapping *GetCachedMapping( AstMoc *this, int order,
                                     const char *method, int *status ){
/*
*  Name:
*     GetCachedMapping

*  Purpose:
*     Get a Mapping from ICRS to HPX12 grid coords.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     AstMapping *GetCachedMapping( AstMoc *this, int order,
*                                   const char *method, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns a Mapping that goes from ICRS to grid
*     coordinates within an all-sky HPX12 projection.

*  Parameters:
*     this
*        The Moc.
*     order
*        The required HEALPix order.
*     method
*        A string holding the name of the calling methid. Used in error
*        messages.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     The Mapping. This is a direct copy of the cached pointer, so it
*     should not be annulled by the calling function when no longer needed.

*/

/* Local Variables: */
   AstFrameSet *fs;

/* Check the global error status. */
   if ( !astOK ) return NULL;

/* If the cache does not contain a Mapping for the requested order,
   create one now. */
   if( !this->cached_maps[ order ] ) {

/* Get a FrameSet describing a map of the whole sky in ICRS using an
   HPX12 projection, with the maximum MOC order. The current frame
   represents ICRS and the base Frame represents HPX12 grid coordinates.
   Each pixel in the grid corresponds to a HEALPix cell on the sky. */
      fs = GetHPX12FrameSet( this, order, status );

/* Get the Mapping and store the cache. */
      this->cached_maps[ order ] = astGetMapping( fs, AST__CURRENT,
                                                  AST__BASE );
/* Free resources */
      fs = astAnnul( fs );
   }

/* Return the cached Mapping. */
   return this->cached_maps[ order ];
}

static void GetCell( AstMoc *this, int icell, int *order, int64_t *npix,
                     int *status ) {
/*
*++
*  Name:
c     astGetCell
f     AST_GETCELL

*  Purpose:
*     Identify the next cell in a normalised Moc.

*  Type:
*     Public virtual function.

*  Synopsis:
c     #include "moc.h"
c     void astGetCell( AstMoc *this, int icell, int *order, int64_t *npix )
f     CALL AST_GETCELL( THIS, ICELL, ORDER, NPIX, STATUS )

*  Class Membership:
*     Moc method.

*  Description:
*     This function returns the order and "npix" value for the cell at a
*     specified index in the normalised Moc. See the MOC recommendation
*     for more information about "npix" values and MOC normalisation.

*  Parameters:
c     this
f     THIS = INTEGER (Given)
*        Pointer to the Moc to be modified.
c     icell
f     ICELL = INTEGER (Given)
*        The index of the cell for which information is required. The
*        first cell has index
c        zero.
f        one.
*        An error will be reported if the supplied value is greater than
c        or equal to
*        the value of the MocLength attribute.
c     order
f     ORDER = INTEGER (Returned)
*        Returned holding the HEALPix order of the cell at the requested
*        index.
c     npix
f     NPIX = INTEGER*8 (Returned)
*        Returned holding the "npix" value of the cell at the requested
*        index.
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*--
*/

/* Local Variables: */
   int moclen;

/* Check the global error status. */
   if ( !astOK ) return;

/* Ensure we have the normalised form available in the Moc structure. */
   GetNorm( this, "astGetCell", status );

/* Validate. */
   moclen = astGetMocLength( this );
   if( icell < 0 ) {
      astError( AST__INVAR, "astGetCell(%s): Invalid value (%d "
                "zero-based) supplied for parameter 'icell' - "
                "must be greater than or equal to zero.", status,
                astGetClass( this ), icell );

   } else if( icell >= moclen ) {
      astError( AST__INVAR, "astGetCell(%s): Invalid value (%d "
                "zero-based) supplied for parameter 'icell' - "
                "must be less than %d.", status, astGetClass( this ),
                 icell, moclen );

/* Decode the nuniq value to get the order and npix, using a fast log2
   function. */
   } else {
      if( this->inorm ) {
         *order = log2_32( (this->inorm)[ icell ] / 4 ) / 2;
         *npix = (this->inorm)[ icell ] - ( 1 << (2 + 2*(*order)) );
      } else {
         *order = log2_64( (this->knorm)[ icell ] / 4 ) / 2;
         *npix = (this->knorm)[ icell ] - ( ONE << (2 + 2*(*order)) );
      }
   }
}

static AstRegion *GetDefUnc( AstRegion *this_region, int *status ) {
/*
*  Name:
*     GetDefUnc

*  Purpose:
*     Obtain a pointer to the default uncertainty Region for a mOC.

*  Type:
*     Private function.

*  Synopsis:
*     #include "region.h"
*     AstRegion *GetDefUnc( AstRegion *this, int *status )

*  Class Membership:
*     Moc member function (over-rides the astGetDefUnc protected
*     method inherited from the Region class).

*  Description:
*     This function returns a pointer to a Region which represents the
*     default uncertainty associated with a position on the boundary of the
*     given Moc. The returned Region refers to the base Frame within the
*     FrameSet encapsulated by the Moc (always ICRS).

*  Parameters:
*     this
*        Pointer to the Moc.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     A pointer to the Region. This should be annulled (using astAnnul)
*     when no longer needed.

*  Notes:
*     - A NULL pointer will be returned if this function is invoked
*     with the global error status set, or if it should fail for any
*     reason.
*/

/* Local Variables: */
   AstFrame *bfrm;
   AstMoc *this;
   AstRegion *result;
   double centre[ 2 ];
   double res;

/* Initialise */
   result = NULL;

/* Check the global error status. */
   if ( !astOK ) return result;

/* Get a pointer to the Moc structure. */
   this = (AstMoc *) this_region;

/* If the default uncertainty Region is not available within the Moc
   structure, create it now. */
   if( !this->unc ) {

/* Get the resolution in rads. */
      res = AST__DD2R*OrderToRes( astGetMaxOrder( this ) )/3600.0;

/* Create a Circle centred at the origin of ICRS with a radius equal to
   the resolution. The base Frame of the FrameSet encapsulated by the
   parent Region structure will always be ICRS. */
      bfrm = astGetFrame( this_region->frameset, AST__BASE );
      centre[ 0 ] = 0.0;
      centre[ 1 ] = 0.0;
      this->unc = (AstRegion *) astCircle( bfrm, 1, centre, &res, NULL,
                                           " ", status );
      bfrm = astAnnul( bfrm );
   }

/* Return a pointer to the cached unertainty Region. */
   result = astClone( this->unc );

/* Return NULL if an error occurred. */
   if( !astOK ) result = astAnnul( result );

/* Return the required pointer. */
   return result;
}

static AstFrameSet *GetHPX12FrameSet( AstMoc *this, int order, int *status ){
/*
*  Name:
*     GetHPX12FrameSet

*  Purpose:
*     Get a WCS FrameSet for an all-sky HPX12 projection.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     AstFrameSet *GetHPX12FrameSet( AstMoc *this, int order, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns a FrameSet containing two Frames. The base
*     Frame represents grid coordinates in an all-sky HPX12 projection.
*     The current Frame represents ICRS.

*  Parameters:
*     this
*        The Moc.
*     order
*        The HEALPix order.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     The WCS FrameSet.

*/

/* Local Variables: */
   AstCmpMap *map1;
   AstCmpMap *map2;
   AstCmpMap *map3;
   AstFrame *gf;
   AstFrameSet *result;
   AstMatrixMap *mm;
   AstShiftMap *sm1;
   AstShiftMap *sm2;
   AstSkyFrame *sf;
   AstWcsMap *wm;
   double m;
   double matrix[ 4 ];
   double shift[ 2 ];
   int nppf;

/* Check the global error status. */
   if ( !astOK ) return NULL;

/* Get the number of pixels along one edge of a facet. */
   nppf = ( 1 << order );

/* A ShiftMap that puts the origin at the centre of the array. The array
   of values has dimensions (5*nppf,5*nppf). */
   shift[ 0 ] = -0.5*( 1.0 + 5*nppf );
   shift[ 1 ] = shift[ 0 ];
   sm1 = astShiftMap( 2, shift, " ", status );

/* A MatrixMap that converts grid coordinates into radians and rotates by
   45 degrees. */
   m = AST__DPI/( 4.0*nppf );
   matrix[ 0 ] = m;
   matrix[ 1 ] = m;
   matrix[ 2 ] = -m;
   matrix[ 3 ] = m;
   mm = astMatrixMap( 2, 2, 0, matrix, " ", status );

/* The HPX projection, with "LONPOLE" set to 180 degrees. This needs to
   be inverted so it goes from cartesian to spherical coords. Set the
   protected LonCheck attribute so that the projection is not clipped for
   longitude values outside the primary range. */
   wm = astWcsMap( 2, AST__HPX, 1, 2, "PV1_3=180", status );
   astSetLonCheck( wm, 0 );
   astInvert( wm );

/* A shiftmap to put the origin of native spherical coords at 12 hours. */
   shift[ 0 ] = AST__DPI;
   shift[ 1 ] = 0.0;
   sm2 = astShiftMap( 2, shift, " ", status );

/* Join them all together in series to get the mapping form grid coords
   to ICRS (lon,lat). */
   map1 = astCmpMap( sm1, mm, 1, " ", status );
   sm1 = astAnnul( sm1 );
   mm = astAnnul( mm );

   map2 = astCmpMap( map1, wm, 1, " ", status );
   map1 = astAnnul( map1 );
   wm = astAnnul( wm );

   map3 = astCmpMap( map2, sm2, 1, " ", status );
   map2 = astAnnul( map2 );
   sm2 = astAnnul( sm2 );

/* Create a basic 2D Frame to represent grid coords. */
   gf = astFrame( 2, "Domain=GRID", status );

/* Create a SkyFrame representing ICRS. */
   sf = astSkyFrame( "System=ICRS", status );

/* Create the required FrameSet, initially containing just the grid frame. */
   result = astFrameSet( gf, " ", status );
   gf = astAnnul( gf );

/* Add in the ICRS Frame. */
   astAddFrame( result, AST__BASE, map3, sf );
   map3 = astAnnul( map3 );
   sf = astAnnul( sf );

/* Return the FrameSet. */
   return result;
}

static void GetMocData( AstMoc *this, size_t mxsize, void *data, int *status ) {
/*
*++
*  Name:
c     astGetMocData
f     AST_GETMOCDATA

*  Purpose:
*     Get the FITS binary table data describing a Moc

*  Type:
*     Public function.

*  Synopsis:
c     #include "moc.h"
c     void astGetMocData( AstMoc *this, size_t mxsize, void *data )
f     CALL AST_GETMOCDATA( THIS, MXSIZE, DATA, STATUS )

*  Class Membership:
*     Moc method.

*  Description:
*     This function retrieves the data values that form the FITS binary
*     table representation of the MOC and stores them in a supplied array.
*     Such a table contains a single scalar-valued column in which each
*     row holds a signed integer identifier for a single HEALPix cell,
*     following the scheme described in the MOC recommendation. Depending
*     on the order of the Moc, these integers may be 4 bytes or 8 bytes.
*
*     The number of rows in the table and the required integer data type
*     are available through the MocType and MocLength attributes of the
*     Moc class.
*
*     The FITS headers to store in the FITS binary table can be obtained
*     using function
c     astGetMocHeader.
f     AST_GETMOCHEADER.

*  Parameters:
c     this
f     THIS = INTEGER (Given)
*        Pointer to the Moc to be modified.
c     mxsize
f     MXSIZE = INTEGER (Given)
*        The length of the supplied array in bytes. An error will be reported
*        if this value is smaller than the number required to describe the
*        Moc (the product of the MocType and MocLength attributes).
c     data
f     DATA( * ) = BYTE (Returned)
c        Pointer to the
f        The
*        area of memory in which to return the signed integer cell
*        identifiers. This area is assumed to contain at least
c        "mxsize" bytes.
f        MXSIZE bytes.
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*--
*/

/* Local Variables: */
   size_t nbyte;
   int moclen;
   int type;

/* Check the global error status. */
   if ( !astOK ) return;

/* Ensure we have the normalised form available in the Moc structure. */
   GetNorm( this, "astGetMocData", status );

/* Validate. */
   type = astGetMocType( this );
   moclen = astGetMocLength( this );
   nbyte = type*moclen;
   if( mxsize < nbyte && astOK ) {
      astError( AST__BADSIZ, "astGetMocData(%s): The supplied array "
                "has %zu bytes but %zu are required.", status,
                astGetClass(this), mxsize, nbyte );

/* Copy the data into the supplied array. */
   } else {
      if( this->inorm ) {
         memcpy( data, this->inorm, nbyte );
      } else {
         memcpy( data, this->knorm, nbyte );
      }
   }
}

static AstFitsChan *GetMocHeader( AstMoc *this, int *status ){
/*
*++
*  Name:
c     astGetMocHeader
f     AST_GETMOCHEADER

*  Purpose:
*     Get the FITS binary table headers describing a Moc

*  Type:
*     Public virtual function.

*  Synopsis:
c     #include "moc.h"
c     AstFitsCHan *astGetMocHeader( AstMoc *this )
f     RESULT = AST_GETMOCHEADER( THIS, STATUS )

*  Class Membership:
*     Moc method.

*  Description:
*     This function returns a FitsChan holding the headers that should be
*     stored in a FITS binary table extension describing the supplied Moc.
*     The data values for the extension can be obtained using method
c     astGetMocData.
f     AST_GETMOCDATA.

*  Parameters:
c     this
f     THIS = INTEGER (Given)
*        Pointer to the Moc to be modified.
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*--
*/

/* Local Variables: */
   AstFitsChan *result;
   int maxorder;
   int type;
   int moclen;

/* Initialise. */
   result = NULL;

/* Check the global error status. */
   if ( !astOK ) return result;

/* Create an empty FitsChan. */
   result = astFitsChan( NULL, NULL, "", status );

/* Get the Moc data type, length and highest order. */
   type = astGetMocType( this );
   moclen = astGetMocLength( this );
   maxorder = astGetMaxOrder( this );

/* Store the required values in it. */
   astSetFitsS( result, "XTENSION", "BINTABLE", "HEALPix Multi Order"
                " Coverage map", 1 );
   astSetFitsI( result, "BITPIX", 8, NULL, 1 );
   astSetFitsI( result, "NAXIS", 2, NULL, 1 );
   astSetFitsI( result, "NAXIS1", type, "Bytes per row", 1 );
   astSetFitsI( result, "NAXIS2", moclen, "No. of rows", 1 );
   astSetFitsI( result, "PCOUNT", 0, NULL, 1 );
   astSetFitsI( result, "GCOUNT", 1, NULL, 1 );
   astSetFitsI( result, "TFIELDS", 1, NULL, 1 );
   astSetFitsS( result, "TFORM1", (type==4)?"1J":"1K", NULL, 1 );
   astSetFitsS( result, "TTYPE1", "UNIQ", "HEALPix UNIQ pixel number", 1 );
   astSetFitsS( result, "PIXTYPE", "HEALPIX", "HEALPix magic code", 1 );
   astSetFitsS( result, "ORDERING", "NUNIQ", "NUNIQ coding method", 1 );
   astSetFitsS( result, "COORDSYS", "C", "ICRS coordinates", 1 );
   astSetFitsI( result, "MOCORDER", maxorder, "MOC resolution (best order)", 1 );
#ifdef PACKAGE_STRING
   astSetFitsS( result, "MOCTOOL", PACKAGE_STRING,  "Name of the MOC generator", 1 );
#endif

/* If an error occurred, annul the returned FitsChan. */
   if ( !astOK ) result = astAnnul( result );

/* Return the result. */
   return result;
}

static double GetMocArea( AstMoc *this, int *status ){
/*
*  Name:
*     GetMocArea

*  Purpose:
*     Get the value of the MocArea attribute.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     double GetMocArea( AstMoc *this, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns the value of the MocArea attribute.

*  Parameters:
*     this
*        Pointer to the Moc.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     The MocArea value.

*/

/* Local Variables; */
   double res;
   int irange;
   int64_t *pr;
   int64_t count;

/* Check the global error status. */
   if ( !astOK ) return 0.0;

/* If the area of the moc has not yet been calculated, calculate it now. */
   if( this->mocarea == AST__BAD ) {

/* All cells in a MOC have equal area, so first Count the number of cells
   in the Moc. These are all at HEALPix order given by the MaxOrder
   attribute. The "this->range" array contains the lower and upper bounds
   of a set of contiguous ranges in nested index at order MaxOrder. */
      count = 0;
      pr = this->range;
      for( irange = 0; irange < this->nrange; irange++, pr += 2 ) { \

/* Increment count by the length of the current range of nested index. */
         count += ( pr[ 1 ] - pr[ 0 ] + 1 );
      }

/* Get the mean resolution of the MOC, in arc-mins. This is the square root
   of the cell area. */
      res = OrderToRes( astGetMaxOrder( this ) )/60.0;

/* Get the total area. */
      this->mocarea = res*res*count;
   }

/* Return the MocArea value. */
   return this->mocarea;
}

static int GetMocLength( AstMoc *this, int *status ){
/*
*  Name:
*     GetMocLength

*  Purpose:
*     Get the value of the MocLength attribute.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int GetMocLength( AstMoc *this, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns the value of the MocLength attribute.

*  Parameters:
*     this
*        Pointer to the Moc.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     The Moclength value.

*/


/* Check the global error status. */
   if ( !astOK ) return 0;

/* Ensure the the normalised form of the MOC is available. */
   GetNorm( this, "astGetMocLength", status );

/* Return the MocLength value. */
   return this->moclength;
}

static void GetMocString( AstMoc *this, int json, size_t mxsize, char *string,
                          size_t *size, int *status ){
/*
*++
*  Name:
c     astGetMocString
f     AST_GETMOCSTRING

*  Purpose:
*     Get the JSON or string-encoded representation of a Moc

*  Type:
*     Public function.

*  Synopsis:
c     #include "moc.h"
c     void astGetMocString( AstMoc *this, int json, size_t mxsize,
c                           char *string, size_t *size, int *status )
f     CALL AST_GETMOCSTRING( THIS, JSON, MXSIZE, STRING, SIZE, STATUS )

*  Class Membership:
*     Moc method.

*  Description:
*     This function stores the JSON or string-encoded representation of
*     the supplied Moc in the supplied string buffer.

*  Parameters:
c     this
f     THIS = INTEGER (Given)
*        Pointer to the Moc.
c     json
f     JSON = LOGICAL (Given)
c        If non-zero,
f        If .TRUE.,
*        the Moc is encoded using JSON serialisation. Otherwise it is
*        encoded using string-serialisation.
c     mxsize
f     MXSIZE = INTEGER (Given)
*        The length of the supplied string buffer in bytes. An error will
*        be reported if this value is smaller than the number required to
*        describe the Moc. However, if zero is supplied, the buffer will
*        be ignored - no string will be returned but the required size of
*        the buffer will still be returned in
c        'size'.
f        SIZE.
c     string
f     STRING( * ) = BYTE (Returned)
c        Pointer to the
f        The
*        area of memory in which to return the JSON or string-encoded
*        representation of the Moc. This area is assumed to contain at least
c        'mxsize' bytes. Only used if 'mxsize' is greater than zero.
f        MXSIZE bytes. Only used if MXSIZE is greater than zero.
c        Note, the string is not null-terminated.
c     size
f     SIZE = INTEGER*8 (Returned)
*        Returned holding the number of bytes needed to store the complete
*        JSON or string-encoded representation of the Moc.
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*--
*/

/* Local Variables: */
   SinkData data2;
   void *data;
   void (*sink)( void *, size_t, const char *, int * );
   size_t buflen;

/* Initialise */
   *size = 0;

/* Check the global error status. */
   if ( !astOK ) return;

/* If a buffer size of zero has been supplied, use a sink function that
   just accumulates the length of the strings. */
   if( mxsize == 0 ) {
      data = size;
      sink = Sink1;

/* Otherwise use a sink function that appends the strings to the supplied
   buffer. */
   } else {
      data2.string = string;
      data2.mxsize = mxsize;
      data = &data2;
      sink = Sink2;
   }

/* Do the work. The sink function is called to write out the buffer each
   time the buffer is filled. */
   buflen = ( mxsize > 0 ) ? mxsize : 80;
   astGetMocText( this, json, buflen, sink, data, "astGetMocString" );

/* Return the used size, if it is not already there. */
   if( mxsize > 0 ) *size = mxsize - data2.mxsize;
}

void astGetMocText_( AstMoc *this, int json, size_t buflen,
                     void (*sink)( void *, size_t, const char *, int * ),
                     void *data, const char *method, int *status ){
/*
*+
*  Name:
*     astGetMocText

*  Purpose:
*     Gets a JSON or string-encoded representation of the supplied Moc.

*  Type:
*     Protected function.

*  Synopsis:
*     #include "moc.h"
*     void astGetMocText( AstMoc *this, int json, size_t buflen,
*                         void (*sink)( void *, size_t, const char *, int * ),
*                         void *data, const char *method, int *status )

*  Class Membership:
*     Moc method.

*  Description:
*     This function converts the supplied Moc to a text string using the
*     JSON or string serialisation described in the MOC recommendation.

*  Parameters:
*     this
*        Pointer to the Moc.
*     json
*        If non-zero, the Moc is encoded using JSON serialisation. Otherwise
*        it is encoded using string-serialisation.
*     buflen
*        The maximum number of characters sent to the sink function in each
*        call.
*     sink
*        A function to call to write out each section of the MOC's JSON or
*        string representation. It should have the following synopsis:
*
*        void sink( void *data, size_t bufsize, const char *buf, int *status )
*
*        The sink function should write out the first "bufsize" bytes
*        from "buf" to the appropriate external destination. The "data"
*        pointer can be used for any purpose. The text supplied to the
*        sink function in the buffer will not be null terminated. A NULL
*        pointer may be supplied, in which case the text will be written
*        out to standard output.
*     data
*        A pointer to an arbitrary structure to be passed to the sink
*        function. Can be NULL.
*     method
*        Method name to include in error messages.
*-
*/

/* Macro to write a number of characters from the buffer to the sink
   function or to standard output. */
#define STRING_WRITE(NC) \
   if( sink ) { \
      (*sink)( data, (NC), buf, status ); \
   } else { \
      printf( "%.*s\n", (int) (NC), buf ); \
   }

/* Macro to append a token to the buffer, flushing the buffer using the
   sink function if the buffer fills up. */
#define TOKEN_WRITE \
\
/* Copy characters from the token to the buffer until the whole token has \
   been copied or the end of the buffer is reached. */ \
   ptok = token; \
   mc = nc; \
   while( nleft > 0 && mc > 0 ) { \
      *(pwrite++) = *(ptok++); \
      nleft--; \
      mc--; \
   } \
\
/* If the end of the buffer was reached before the whole token had been \
   copied, find the last space or comma in the buffer. */ \
   if( nleft == 0 && mc > 0 ) { \
      pc = pwrite; \
      while( pc > buf && pc[ -1 ] != ' ' && pc[ -1 ] != ',' ) pc--; \
\
/* Write out the buffer up to and including the final space or comma, \
   which is the character before "pc". */ \
      if( pc > buf ) { \
         STRING_WRITE( pc - buf ); \
\
/* Copy any remaining characters following the comma or space to the  \
   start of the buffer. */ \
         nleft = pc - buf; \
         pwrite = buf  + buflen - nleft; \
         memcpy( buf, pc, pwrite - buf ); \
\
/* Append the remaining part of the token to the buffer. */ \
         while( nleft > 0 && mc > 0 ) { \
            *(pwrite++) = *(ptok++); \
            nleft--; \
            mc--; \
         } \
\
/* Report an error if the whole token has still not been copied. */ \
         if( nleft == 0 && mc > 0 ) { \
            astError( AST__SMBUF, "%s(%s): Supplied buffer length (%zu) " \
                      "is too small.", status, method, astGetClass(this), \
                      buflen ); \
         } \
\
/* Report an error if no previous comma or space was found in the buffer. */ \
      } else { \
         astError( AST__SMBUF, "%s(%s): Supplied buffer length (%zu) " \
                   "is too small.", status, method, astGetClass(this), \
                   buflen ); \
      } \
   }


/* Local Variables: */
   char *buf;
   char *pc;
   char *ptok;
   char *pwrite;
   char token[ 30 ];
   int first;
   int icell;
   int maxorder;
   int moclen;
   int neworder;
   int order;
   int64_t npix;
   int64_t npix_prev;
   int64_t npix_start;
   size_t mc;
   size_t nc;
   size_t nleft;

/* Check the global error status. */
   if ( !astOK ) return;

/* Ensure we have the normalised form available in the Moc structure. */
   GetNorm( this, method, status );

/* Allocate a suitable buffer */
   buf = astMalloc( buflen );

/* Initialise a pointer into the buffer at which to store the next
   character, and the number of elements currently left in the buffer. */
   pwrite = buf;
   nleft = buflen;

/* Loop over all cells in the Moc. */
   first = 1;
   order = -1;
   npix_start = 0;
   npix_prev = 0;
   npix = 0;
   moclen = astGetMocLength( this );
   for( icell = 0; icell < moclen; icell++ ){

/* Decode the nuniq value to get the order and npix, using a fast log2
   function. */
      if( this->inorm ) {
         neworder = log2_32( (this->inorm)[ icell ] / 4 ) / 2;
         npix = (this->inorm)[ icell ] - ( 1 << (2 + 2*(neworder)) );
      } else {
         neworder = log2_64( (this->knorm)[ icell ] / 4 ) / 2;
         npix = (this->knorm)[ icell ] - ( ONE << (2 + 2*(neworder)) );
      }

/* First do JSON serialisatioon... */
      if( json ) {

/* If the order has changed, complete any previous pixlist, and start a
   new one. */
         if( neworder != order){
            order = neworder;
            nc = sprintf( token, first?"{\"%d\":[%" PRId64 "":"],\"%d\":[%"PRId64,
                          order, npix );
            first = 0;
            TOKEN_WRITE;

/* If the order has not changed, just append the new npix value to the
   existing pixlist. */
         } else {
            nc = sprintf( token, ",%" PRId64, npix );
            TOKEN_WRITE;
         }

/* Now do string serialisation... */
      } else {

/* If the order has changed, finish any previous pixlist, record the new
   order then append " <order>/<npix>" to the sink. */
         if( neworder != order){
            if( npix_start < npix_prev ) {
               nc = sprintf( token, "-%" PRId64, npix_prev );
               TOKEN_WRITE;
            }
            order = neworder;
            npix_start = npix;
            nc = sprintf( token, first?"%d/%" PRId64 "":" %d/%" PRId64, order, npix );
            first = 0;
            TOKEN_WRITE;

/* If we have reached the first non-contiguous npix value, write out the
   end of the previous range. */
         } else if( npix > npix_prev + 1 ) {
            if( npix_start < npix_prev ) {
               nc = sprintf( token, "-%" PRId64, npix_prev );
               TOKEN_WRITE;
            }

/* Then write the (potential) start of the new range. The MOC
   recommendation separates the elements of a string MOC with spaces. */
            nc = sprintf( token, " %" PRId64, npix );
            TOKEN_WRITE;
            npix_start = npix;
         }
         npix_prev = npix;
      }
   }

/* Terminate the last pixlist (if any pixlist has been started). */
   if( !first ) {
      if( json ) {
         nc = sprintf( token, "]" );
         TOKEN_WRITE;
      } else if( npix_start < npix ) {
         nc = sprintf( token, "-%" PRId64, npix );
         TOKEN_WRITE;
      }
   }

/* If the Moc's maximum order has not yet been reached, append it
   explicity. */
   maxorder = astGetMaxOrder( this );
   if( order < maxorder ) {
      if( json ) {
         nc = sprintf( token, first?"{\"%d\":[]":",\"%d\":[]", maxorder );
      } else {
         nc = sprintf( token, first?"%d/":" %d/", maxorder );
      }
      first = 0;
      TOKEN_WRITE;
   }

/* Terminate the complete JSON string. A Moc with no cells and no MaxOrder
   has written nothing yet, so is an empty JSON object. */
   if( json ) {
      nc = sprintf( token, first ? "{}" : "}" );
      TOKEN_WRITE;
   }

/* Flush anything remaining in the buffer. */
   if( pwrite > buf ) {
      STRING_WRITE(pwrite - buf);
   }

/* Free the buffer. */
   buf = astFree( buf );
}

#undef TOKEN_WRITE
#undef STRING_WRITE

static int GetMocType( AstMoc *this, int *status ){
/*
*  Name:
*     GetMocType

*  Purpose:
*     Get the value of the MocType attribute.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int GetMocType( AstMoc *this, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns the value of the MocType attribute.

*  Parameters:
*     this
*        Pointer to the Moc.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     The MocType value - 4 or 8.

*/


/* Check the global error status. */
   if ( !astOK ) return 4;

/* Ensure the the normalised form of the MOC is available. */
   GetNorm( this, "astGetMocType", status );

/* Return 4 or 8, depending on whether "iorm" or "knorm" is used to store
   the normalised data within the moc structure. */
   return ( this->inorm == NULL ) ? 8 : 4;
}


static void GetNorm( AstMoc *this, const char *method, int *status ){
/*
*  Name:
*     GetNorm

*  Purpose:
*     Get the normalised form of a Moc.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void GetNorm( AstMoc *this, const char *method, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function ensures that a normalised form of the Moc is
*     available within the Moc structure. It uses the "unmap"
*     algorithm described in the MOC recommendation.

*  Parameters:
*     this
*        Pointer to the Moc.
*     method
*        The name of the calling method, for error messages.
*     status
*        Pointer to the inherited status variable.

*/

/* Local Variables: */
   int maxorder;
   int order;
   size_t irange;
   int moclen;
   size_t nnew;
   size_t nrange;
   size_t shift;
   int64_t *newranges;
   int64_t *pr;
   int64_t *ranges;
   int64_t m1;
   int64_t m2;
   int64_t max;
   int64_t min;
   int64_t npix;
   int64_t offset;

/* Check the global error status. */
   if ( !astOK ) return;

/* Do nothing if the normalised form is already available. */
   if( !this->inorm && !this->knorm ) {
      nrange = this->nrange;
      ranges = astStore( NULL, this->range, 2*nrange*sizeof(*ranges));
      moclen = 0;
      maxorder = astGetMaxOrder( this );
      if( astOK ) {

/* Define a macro to do the work for a generic data type. */
#define UNMAP \
         norm = NULL; \
         for( order = 0; order <= maxorder && nrange > 0; order++ ) { \
            nuniq_offset = ( ONE << 2*( order + 1 ) ); \
\
            shift = 2*( maxorder - order ); \
            offset = ( ONE << shift ) - 1; \
\
            newranges = NULL; \
            nnew = 0; \
            pr = ranges; \
            for( irange = 0; irange < nrange; irange++ ) { \
               min = *(pr++); \
               max = *(pr++); \
               m1 = ( ( min + offset ) >> shift ); \
               m2 = ( ( max + 1 ) >> shift ); \
               if( m2 > m1 ) { \
                  if( INT_MAX - moclen < m2 - m1 + 2 ) { \
                     astError( AST__BGMOC, "%s(%s): The normalised MOC " \
                               "has too many elements.", status, method, \
                               astGetClass( this ) ); \
                     break; \
                  } else { \
                     for( npix = m1; npix < m2; npix++ ) { \
                        norm = astGrow( norm, moclen+1, sizeof(*norm) ); \
                        if( astOK ) { \
                           norm[ moclen++ ] =  nuniq_offset + npix; \
                       } \
                     } \
                  } \
                  m1 = ( m1 << shift ); \
                  m2 = ( m2 << shift ) - 1; \
                  if( m1 <= min ) { \
                     if( m2 >= max ) { \
                        /* Nothing to do if whole range has been removed */ \
                     } else { \
                        newranges = astGrow( newranges, nnew+1, 2*sizeof(*newranges) ); \
                        if( astOK ) { \
                           newranges[ 2*nnew ] = m2 + 1; \
                           newranges[ 2*nnew + 1 ] = max; \
                           nnew++; \
                        } \
                     } \
                  } else { \
                     if( m2 >= max ) { \
                        newranges = astGrow( newranges, nnew+1, 2*sizeof(*newranges) ); \
                        if( astOK ) { \
                           newranges[ 2*nnew ] = min; \
                           newranges[ 2*nnew + 1 ] = m1 - 1; \
                           nnew++; \
                        } \
                     } else { \
                        newranges = astGrow( newranges, nnew+2, 2*sizeof(*newranges) ); \
                        if( astOK ) { \
                           newranges[ 2*nnew ] = min; \
                           newranges[ 2*nnew + 1 ] = m1 - 1; \
                           newranges[ 2*nnew + 2 ] = m2 + 1; \
                           newranges[ 2*nnew + 3 ] = max; \
                           nnew += 2; \
                        } \
                     } \
                  } \
               } else { \
                  newranges = astGrow( newranges, nnew+1, 2*sizeof(*newranges) ); \
                  if( astOK ) { \
                     newranges[ 2*nnew ] = min; \
                     newranges[ 2*nnew + 1 ] = max; \
                     nnew++; \
                  } \
               } \
            } \
\
            ranges = astFree( ranges ); \
            ranges = newranges; \
            nrange = nnew; \
         } \
\
         ranges = astFree( ranges ); \
         this->moclength = moclen;

/* Use the above macro to do the work for 4 byte identifiers... */
         if( maxorder < 14 ) {
            int *norm, nuniq_offset;
            UNMAP
            this->inorm = norm;
            this->knorm = astFree( this->knorm );

/* Use the above macro to do the work for 8 byte identifiers... */
         } else {
            int64_t *norm, nuniq_offset;
            UNMAP
            this->knorm = norm;
            this->inorm = astFree( this->inorm );
         }
      }
   }

#undef UNMAP

}

static double GetPixelArea( AstFrameSet *wcs, const AstDim *dims, int *status ){
/*
*  Name:
*     GetPixelArea

*  Purpose:
*     Get the area of a pixel in the centre of a 2D array.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     double GetPixelArea( AstFrameSet *wcs, const AstDim *dims, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns the area of a pixel at the centre of the
*     supplied 2-dimensional array, in square arc-seconds.

*  Parameters:
*     wcs
*        Pointer to the WCS FrameSet describing the 2D array. The base
*        Frame is assumed to describe grid coordinates. The current Frame
*        should be a SkyFrame.
*     dims
*        Pointer to an array holding the dimensions of the array, in
*        pixels.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     The pixel area, in square arc-seconds.

*/

/* Local Variables: */
   double a[ 3 ];
   double b[ 3 ];
   double d1;
   double d2;
   double p1[ 2];
   double p2[ 2];
   double result;
   double x[ 3 ];
   double y[ 3 ];

/* Initialise. */
   result = AST__BAD;

/* Check the global error status. */
   if ( !astOK ) return result;

/* Transform the central grid coords, plus the grid coords at positions
   offset one pixel along each grid axis, into sky coords. */
   x[ 0 ] = 0.5*( dims[ 0 ] + 1.0 );
   x[ 1 ] = x[ 0 ] + 1.0;
   x[ 2 ] = x[ 0 ];
   y[ 0 ] = 0.5*( dims[ 1 ] + 1.0 );
   y[ 1 ] = y[ 0 ];
   y[ 2 ] = y[ 0 ] + 1.0;
   astTran2( wcs, 3, x, y, 1, a, b );

/* Find the arc-distances, in radians, from the centre to the other two
   positions. */
   p1[ 0 ] = a[ 0 ];
   p1[ 1 ] = b[ 0 ];
   p2[ 0 ] = a[ 1 ];
   p2[ 1 ] = b[ 1 ];
   d1 = astDistance( wcs, p1, p2 );
   p2[ 0 ] = a[ 2 ];
   p2[ 1 ] = b[ 2 ];
   d2 = astDistance( wcs, p1, p2 );

/* Calculate the area, converting to square arc-seconds. */
   if( d1 != AST__BAD && d2 != AST__BAD ) {
      d1 *= AST__DR2D*3600.0;
      d2 *= AST__DR2D*3600.0;
      result = d1*d2;
   }

/* Return the pixel size. */
   return result;
}

/*
*  Name:
*     GetSelectionBounds

*  Purpose:
*     Get the grid bounds of a box containing all selected pixels.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int GetSelectionBounds<Oper><X>( <Xtype> value, const <Xtype> array[],
*                                      const AstDim dims[ 2 ], AstDim *lx, AstDim *hx,
*                                      AstDim *ly, AstDim *hy, int *status );

*  Class Membership:
*     Moc member function

*  Description:
*     The bounds of a box in grid coordinates that contain all selected
*     pixels is returned.

*  Parameters:
*     value
*        The data value defining selected pixels.
*     array
*        The data array.
*     dims
*        The number of pixels along each pixel axis.
*     lx
*        Returned holding the lowest index on the first grid axis
*        of the selected pixels.
*     hx
*        Returned holding the highest index on the first grid axis
*        of the selected pixels.
*     ly
*        Returned holding the lowest index on the second grid axis
*        of the selected pixels.
*     hy
*        Returned holding the highest index on the second grid axis
*        of the selected pixels.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     A flag indicating if one or more selected pixels were found. Zero
*     is returned if no selected pixels were found.

*  Notes:
*     - <Oper> must be one of LT, LE, EQ, NE, GE, GT.

*/

/* Define a macro to implement the function for a specific data
   type and operation. */
#define MAKE_GETSELECTIONBOUNDS(X,Xtype,Oper,OperI) \
static int GetSelectionBounds##Oper##X( Xtype value, const Xtype array[], \
                                        const AstDim dims[ 2 ], AstDim *lx, AstDim *hx, \
                                        AstDim *ly, AstDim *hy, int *status ){ \
\
/* Local Variables: */ \
   const Xtype *pv;     /* Pointer to next data value to test */ \
   AstDim ix;           /* Pixel column */ \
   AstDim iy;           /* Pixel row */ \
\
/* Initialise the bounding box. */ \
   *lx = INT64_MAX; \
   *hx = -INT64_MAX; \
   *ly = INT64_MAX; \
   *hy = -INT64_MAX; \
\
/* Check the global error status. */ \
   if ( !astOK ) return 0; \
\
/* Loop round all pixels in the array. */ \
   pv = array;  \
   for( iy = 1; iy <= dims[ 1 ]; iy++ ) { \
      for( ix = 1; ix <= dims[ 0 ]; ix++,pv++ ) { \
\
/* Test the pixel value, extending the bounding box if the test is \
   passed. This relies on the compiler optimisation to remove the  \
   "if" statements for all but the operation appropriate to the  \
   function being defined. */  \
         if( OperI == AST__LT ) {  \
            if( *pv < value ) EXTEND_BOX; \
         } else if( OperI == AST__LE ) { \
            if( *pv <= value ) EXTEND_BOX; \
         } else if( OperI == AST__EQ ) { \
            if( *pv == value ) EXTEND_BOX; \
         } else if( OperI == AST__NE ) { \
            if( *pv != value ) EXTEND_BOX; \
         } else if( OperI == AST__GE ) { \
            if( *pv >= value ) EXTEND_BOX; \
         } else  if( OperI == AST__GT ) { \
            if( *pv > value ) EXTEND_BOX; \
         }  \
      } \
   } \
\
/* Return the appropriate flag value. */ \
   return ( *lx <= *hx ) && ( *ly <= *hy ); \
}




/* Define a macro to extend the bound box. */
#define EXTEND_BOX { \
   if( ix < *lx ) *lx = ix; \
   if( ix > *hx ) *hx = ix; \
   if( iy < *ly ) *ly = iy; \
   if( iy > *hy ) *hy = iy; \
}

/* Define a macro that uses the above macros to to create implementations
   of GetSelectionBounds for all operations. */
#define MAKEALL_GETSELECTIONBOUNDS(X,Xtype) \
MAKE_GETSELECTIONBOUNDS(X,Xtype,LT,AST__LT) \
MAKE_GETSELECTIONBOUNDS(X,Xtype,LE,AST__LE) \
MAKE_GETSELECTIONBOUNDS(X,Xtype,EQ,AST__EQ) \
MAKE_GETSELECTIONBOUNDS(X,Xtype,GE,AST__GE) \
MAKE_GETSELECTIONBOUNDS(X,Xtype,GT,AST__GT) \
MAKE_GETSELECTIONBOUNDS(X,Xtype,NE,AST__NE)

/* Expand the above macro to generate a function for each required
   data type and operation. */
#if HAVE_LONG_DOUBLE     /* Not normally implemented */
MAKEALL_GETSELECTIONBOUNDS(LD,long double)
#endif
MAKEALL_GETSELECTIONBOUNDS(D,double)
MAKEALL_GETSELECTIONBOUNDS(L,long int)
MAKEALL_GETSELECTIONBOUNDS(UL,unsigned long int)
MAKEALL_GETSELECTIONBOUNDS(I,int)
MAKEALL_GETSELECTIONBOUNDS(UI,unsigned int)
MAKEALL_GETSELECTIONBOUNDS(S,short int)
MAKEALL_GETSELECTIONBOUNDS(US,unsigned short int)
MAKEALL_GETSELECTIONBOUNDS(B,signed char)
MAKEALL_GETSELECTIONBOUNDS(UB,unsigned char)
MAKEALL_GETSELECTIONBOUNDS(F,float)

/* Undefine the macros. */
#undef MAKE_GETSELECTIONBOUNDS
#undef MAKEALL_GETSELECTIONBOUNDS
#undef EXTEND_BOX


static int InBoundary( const CellList *clist, int order, AstDim ix,
                       AstDim iy ){
/*
*  Name:
*     InBoundary

*  Purpose:
*     See if the boundary of the Region may pass through a cell.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int InBoundary( const CellList *clist, int order, AstDim ix,
*                     AstDim iy )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns non-zero if the cell with grid indices (ix,iy)
*     at the given order, or any cell within "clist->brad[ order ]" cells
*     of it on both axes, holds a point of the boundary mesh recorded by
*     BoundaryKeys. Such a cell may be crossed by the boundary and so must
*     be subdivided rather than decided from its centre.

*  Parameters:
*     clist
*        Pointer to the CellList holding the boundary cells.
*     order
*        The order of the cell.
*     ix
*        The grid index of the cell on the first axis.
*     iy
*        The grid index of the cell on the second axis.

*  Returned Value:
*     Non-zero if the boundary may pass through the cell.

*/

/* Local Variables: */
   AstDim dx;
   AstDim dy;
   int64_t key;
   int rad;

   if( clist->nbkey[ order ] == 0 ) return 0;
   rad = clist->brad[ order ];
   for( dy = -rad; dy <= rad; dy++ ) {
      for( dx = -rad; dx <= rad; dx++ ) {
         key = CellKey( ix + dx, iy + dy );
         if( bsearch( &key, clist->bkey[ order ], clist->nbkey[ order ],
                      sizeof( key ), Comp_int64 ) ) return 1;
      }
   }
   return 0;
}

static void IncorporateCells( AstMoc *this, CellList *clist,
                              int oversample, int negate,
                              int cmode, const char *method, int *status ){
/*
*  Name:
*     IncorporateCells

*  Purpose:
*     Incorporate a list of HEALPix cells into the given Moc.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void IncorporateCells( AstMoc *this, CellList *clist,
*                            int oversample, int negate,
*                            int cmode, const char *method, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function incorporates the supplied list of HEALPix cells into
*     the Moc.

*  Parameters:
*     this
*        Pointer to the Moc.
*     clist
*        Structure holding information about the cells to be incorporated
*        in the Moc.
*     oversample
*        Number of orders by which the given cells exceed the maximum order.
*     negate
*        If zero, the list of HEALPix cells to incorporate into the
*        Moc are those included in "clist". If non-zero, the list of
*        HEALPix cells to incorporate into the Moc are those NOT included
*        in "clist".
*     cmode
*        Indicates how the Moc is to be combined with the incorporated
*        cells. Any of the following values may be supplied:
*        - AST__AND: The modified Moc is the intersection of the original
*        Moc and the cell list.
*        - AST__OR: The modified Moc is the union of the original Moc and
*        the cell list.
*        - AST__XOR: The modified Moc is the exclusive disjunction of the
*        original Moc and the cell list.
*     method:
*        Name of calling method.
*     status
*        The inherited status.

*/

/* Local Variables: */
   AstPointSet *ps1;
   AstPointSet *ps2;
   double **ptr2;
   double *ptr1[ 2 ];
   double *px;
   double *py;
   int i;
   int irange;
   int nold;
   int order;
   int shift;
   int64_t *nested;
   int64_t *pend;
   int64_t *pn;
   int64_t *pr;
   int64_t ihigh;
   int64_t ilow;

/* Check inherited status */
   if( !astOK ) return;

/* Record the original number of ranges of nested indices in the Moc. */
   nold = this->nrange;

/* Loop over each order present in the CellList structure. */
   for( order = 0; order <= clist->maxorder; order++ ) {
      if( clist->len[ order ] > 0 ) {
         nested = astCalloc( clist->len[ order ], sizeof( *nested ) );

/* Transform the grid coords at the current order from their own
   HPX-like projection to the HPX12 projection. */
         ps1 = astPointSet( clist->len[ order ], 2, "", status );
         ptr1[ 0 ] = clist->ix[ order ];
         ptr1[ 1 ] = clist->iy[ order ];
         astSetPoints( ps1, ptr1 );
         ps2 = astTransform( clist->maps[ order ], ps1, 1, NULL );
         ptr2 = astGetPoints( ps2 );
         if( astOK ) {

/* Round each one to the nearest pixel centre and convert to a nested
   HEALPix index at the current order. */
            pn = nested;
            px = ptr2[ 0 ];
            py = ptr2[ 1 ];
            for( i = 0; i < clist->len[ order ]; i++ ) {
               if( *px != AST__BAD && *py != AST__BAD ) {
                  *(pn++) = XyToNested( order, (int)round( *(px++) ),
                                               (int)round( *(py++) ) );
               } else if( astOK ) {
                  astError( AST__INTER, "%s(%s): Bad HPX12 grid coord "
                            "element %d order %d (internal programming "
                            "error).", status, method, astGetClass(this ),
                             i, order );
                  break;
               }
            }
         }

/* Check no errors above. */
         if( astOK ) {

/* Sort them into ascending order. */
            qsort( nested, clist->len[ order ], sizeof(*nested),
                   Comp_int64 );

/* Look for ranges within the sorted list of indices. */
            shift = 2*( clist->maxorder - order - oversample );
            pn = nested;
            pend = nested + clist->len[ order ];
            while( pn < pend ) {
               ilow = *pn;
               ihigh = ilow;
               while( ++pn < pend && *pn == ihigh + 1 ) ihigh++;

/* Process index range ilow->ihigh. Get the equivalent range at order
   "maxorder", and append to the list of ranges in the Moc. */
               irange = this->nrange++;
               this->range = astGrow( this->range, this->nrange, 2*sizeof(*(this->range)) );
               if( astOK ) {
                  pr = this->range + 2*irange;
                  if( shift > 0 ) {
                     pr[ 0 ] = ( ilow << shift );
                     pr[ 1 ] = ( ( ihigh + 1 ) << shift ) - 1;
                  } else {
                     pr[ 0 ] = ( ilow >> -shift );
                     pr[ 1 ] = ( ihigh >> -shift );
                  }
               } else {
                  break;
               }
            }
         }

/* Free resources. */
         ps1 = astAnnul( ps1 );
         ps2 = astAnnul( ps2 );
         nested = astFree( nested );
      }
   }

/* Normalise the Moc. The ranges are at the Moc's own MaxOrder, which is
   below the order of the finest cells by "oversample". */
   astMocNorm( this, negate, cmode, nold, clist->maxorder - oversample,
               method );
}

void astInitMocVtab_(  AstMocVtab *vtab, const char *name, int *status ) {
/*
*+
*  Name:
*     astInitMocVtab

*  Purpose:
*     Initialise a virtual function table for a Moc.

*  Type:
*     Protected function.

*  Synopsis:
*     #include "moc.h"
*     void astInitMocVtab( AstMocVtab *vtab, const char *name )

*  Class Membership:
*     Moc vtab initialiser.

*  Description:
*     This function initialises the component of a virtual function
*     table which is used by the Moc class.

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
   AstMappingVtab *mapping;      /* Pointer to Mapping component of Vtab */
   AstObjectVtab *object;        /* Pointer to Object component of Vtab */
   AstRegionVtab *region;        /* Pointer to Region component of Vtab */

/* Check the local error status. */
   if ( !astOK ) return;

/* Get a pointer to the thread specific global data structure. */
   astGET_GLOBALS(NULL);

/* Initialize the component of the virtual function table used by the
   parent class. */
   astInitRegionVtab( (AstRegionVtab *) vtab, name );

/* Store a unique "magic" value in the virtual function table. This
   will be used (by astIsAMoc) to determine if an object belongs
   to this class.  We can conveniently use the address of the (static)
   class_check variable to generate this unique value. */
   vtab->id.check = &class_check;
   vtab->id.parent = &(((AstRegionVtab *) vtab)->id);

/* Initialise member function pointers. */
/* ------------------------------------ */
/* Store pointers to the member functions (implemented here) that provide
   virtual methods for this class. */
   vtab->AddRegion = AddRegion;
   vtab->AddMocData = AddMocData;
   vtab->AddMocString = AddMocString;
   vtab->GetMocString = GetMocString;
   vtab->AddCell = AddCell;
   vtab->GetCell = GetCell;
   vtab->TestCell = TestCell;

#if HAVE_LONG_DOUBLE     /* Not normally implemented */
   vtab->AddPixelMaskLD = AddPixelMaskLD;
#endif
   vtab->AddPixelMaskB  = AddPixelMaskB;
   vtab->AddPixelMaskD  = AddPixelMaskD;
   vtab->AddPixelMaskF  = AddPixelMaskF;
   vtab->AddPixelMaskI  = AddPixelMaskI;
   vtab->AddPixelMaskL  = AddPixelMaskL;
   vtab->AddPixelMaskS  = AddPixelMaskS;
   vtab->AddPixelMaskUB = AddPixelMaskUB;
   vtab->AddPixelMaskUI = AddPixelMaskUI;
   vtab->AddPixelMaskUL = AddPixelMaskUL;
   vtab->AddPixelMaskUS = AddPixelMaskUS;

   vtab->GetMocArea = GetMocArea;
   vtab->GetMocData = GetMocData;
   vtab->GetMocType = GetMocType;
   vtab->GetMocLength = GetMocLength;
   vtab->GetMocHeader = GetMocHeader;

   vtab->ClearMaxOrder = ClearMaxOrder;
   vtab->GetMaxOrder = GetMaxOrder;
   vtab->SetMaxOrder = SetMaxOrder;
   vtab->TestMaxOrder = TestMaxOrder;

   vtab->ClearMinOrder = ClearMinOrder;
   vtab->GetMinOrder = GetMinOrder;
   vtab->SetMinOrder = SetMinOrder;
   vtab->TestMinOrder = TestMinOrder;

/* Save the inherited pointers to methods that will be extended, and
   replace them with pointers to the new member functions. */
   object = (AstObjectVtab *) vtab;
   mapping = (AstMappingVtab *) vtab;
   region = (AstRegionVtab *) vtab;

   astSaveParent( parent_clearattrib, object->ClearAttrib );
   object->ClearAttrib = ClearAttrib;
   astSaveParent( parent_getattrib, object->GetAttrib );
   object->GetAttrib = GetAttrib;
   astSaveParent( parent_setattrib, object->SetAttrib );
   object->SetAttrib = SetAttrib;
   astSaveParent( parent_testattrib, object->TestAttrib );
   object->TestAttrib = TestAttrib;
   astSaveParent( parent_equal, object->Equal );
   object->Equal = Equal;

   astSaveParent( parent_transform, mapping->Transform );
   mapping->Transform = Transform;

   region->RegBaseBox = RegBaseBox;
   region->RegBaseMesh = RegBaseMesh;
   region->RegPins = RegPins;
   region->GetDefUnc = GetDefUnc;
   region->RegTrace = RegTrace;

/* Declare the copy constructor, destructor and class dump
   functions. */
   astSetDump( vtab, Dump, "Moc", "IVOA Multi-Order Coverage map" );
   astSetDelete( vtab, Delete );
   astSetCopy( vtab, Copy );

/* If we have just initialised the vtab for the current class, indicate
   that the vtab is now initialised, and store a pointer to the class
   identifier in the base "object" level of the vtab. */
   if( vtab == &class_vtab ) {
      class_init = 1;
      astSetVtabClassIdentifier( vtab, &(vtab->id) );
   }
}

static int log2_64( int64_t svalue ) {
/*
*  Name:
*     log2_64

*  Purpose:
*     Fast log2 function for signed 64 bit integers.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int log2_64( int64_t svalue )

*  Description:
*     This function returns the log base 2 of the supplied 64 bit integer
*     value. By Desmond Hume.

*/
    uint64_t value = svalue;
    value |= value >> 1;
    value |= value >> 2;
    value |= value >> 4;
    value |= value >> 8;
    value |= value >> 16;
    value |= value >> 32;
    return Tab64[((uint64_t)((value - (value >> 1))*0x07EDD5E59A4E28C2)) >> 58];
}

static int log2_32( int svalue ) {
/*
*  Name:
*     log2_32

*  Purpose:
*     Fast log2 forunction for 32 bit integers.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int log2_32( int svalue )

*  Description:
*     This function returns the log base 2 of the supplied 32 bit integer
*     value. By Desmond Hume.

*/
    unsigned int value = svalue;
    value |= value >> 1;
    value |= value >> 2;
    value |= value >> 4;
    value |= value >> 8;
    value |= value >> 16;
    return Tab32[(unsigned int)(value*0x07C4ACDD) >> 27];
}

static Cell *MakeCell( int ix, int iy, int order, Cell **foot, int *status ){
/*
*  Name:
*     MakeCell

*  Purpose:
*     Create a structure holding a descripion of a single HEALPix cell.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     Cell *MakeCell( int ix, int iy, int order, Cell **foot, int *status )

*  Description:
*     This function creates a Cell structure, initialising its contents
*     to null values, and then stores the supplied grid indices in the
*     Cell and adds it to the end of the linked list of Cell structures.

*  Parameters:
*     ix
*        The one-based integer grid X index for the HPX12 pixel to be
*        described by the Cell.
*     iy
*        The one-based integer grid Y index for the HPX12 pixel to be
*        described by the Cell.
*     order
*        The HEALPix order at which the pixel is defined.
*     foot
*        Address of the last existing Cell pointer currently on the
*        linked list of Cell pointers. It is updated on exit to point to
*        the new Cell.
*     status
*        Pointer to the inherited status.

*  Returned Value:
*     Pointer to the new Cell. It should be freed using astFree when no
*     longer needed.

*/

/* Local Variables: */
   Cell *new;

/* Check inherited status */
   if( !astOK ) return NULL;

/* Allocate new structure, initialising it to all zeros to nullify all
   fields. */
   new = astCalloc( 1, sizeof( *new ) );
   if( new ) {

/* Store supplied values in the new Cell. */
      new->ix = ix;
      new->iy = iy;

/* Append it to the end of the chain of Cells at the same order. */
      new->prev = foot[ order ];
      foot[ order ] = new;
   }

   return new;
}

static void MakeCorners( AstMoc *this, int order, Cell *cell_foot,
                         Corner **corner_foot, int sort, int isolated, int *status ){
/*
*  Name:
*     MakeCorners

*  Purpose:
*     Incorporate cell information into a linked list of structures
*     holding information about corners.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void MakeCorners( AstMoc *this, int order, Cell *cell_foot,
*                       Corner **corner_foot, int sort, int isolated, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function finds the four corner positions of each Cell
*     in the chain specified by "cell_foot", and for each one registers
*     the cell with the corresponding Corner structure. New Corner
*     structures are created for any corner positions that do not
*     already have a corresponding structure, and appended to the
*     end of the supplied linked list of Corner structures. Co-incident
*     Corner structures are then merged.

*  Parameters:
*     this
*        The Moc.
*     order
*        The HEALPix order of the supplied cells.
*     cell_foot
*        Pointer to the last Cell structure in a chain of linked structures
*        holding information about the cells for which corners are to be
*        created.
*     corner_foot
*        Pointer to a Corner pointer, in which to return a pointer to the
*        last Corner created by this function. This is the last Corner in
*        a chain of linked Corner structures holding information about
*        the corners at the corresponding order. All RA values are in the
*        range [0,2.PI[.
*     sort
*        If non-zero, the created chain of Corner structures is sorted,
*        first by Dec then by RA.
*     isolated
*        If non-zero, then attempt to label isolated cells and their
*        corners, including cells which only neighbour other cells
*        diagonally.  A corner is labelled isolated if it only
*        belongs to one cell or if it belongs to two cells which
*        do not share an edge.  A cell is labelled isolated if all of
*        its corners are isolated.
*     status
*        Pointer to the inherited status variable.

*/

/* Local Variables; */
   AstMapping *map;
   AstPointSet *ps1;
   AstPointSet *ps2;
   Cell **pcell;
   Cell *cell;
   Corner *root;
   Corner **index;
   Corner *foot;
   Corner *prev;
   Corner *next;
   Corner *corner;
   Corner **pi;
   astDECLARE_GLOBALS
   double **ptr2;
   double **ptr1;
   double *p1;
   double *p0;
   double dectol;
   double ratol;
   int cross = 0;
   int icell;
   int icorner;
   int lim;
   int ncell;
   int ncorner = 0;
   int nppf;
   int s1;
   int s2;
   int sxy;

/* Check inherited status */
   if( !astOK ) return;

/* Get a pointer to the thread specific global data structure. */
   astGET_GLOBALS(this);

/* Initialise */
   foot = NULL;

/* Count the number of Cells in the supplied chain of cells. Create four
   new empty Corner structures for each one, and append them to the end
   of the chain of Corners. */
   ncell = 0;
   cell = cell_foot;
   while( cell ) {
      ncell++;
      cell = cell->prev;
      for( icorner = 0; icorner < 4; icorner++ ) {
         corner = astCalloc( 1, sizeof( *corner ) );
         corner->prev = foot;
         foot = corner;
      }
   }

/* The number of new corners - four per cell. */
   if( ncell > INT_MAX/4 - 2 ) {
      astError( AST__BGMOC, "astRegBaseMesh(%s): The normalised MOC has "
                "too many elements.", status, astGetClass( this ) );
   } else {
      ncorner = 4*ncell;
   }

/* Get a pointset to hold the grid coords at the four corners of each
   cell. */
   ps1 = astPointSet( ncorner, 2, " ", status );
   ptr1 = astGetPoints( ps1 );

/* Get a pointset to hold the corresponding sky coords at the four
   corners of each cell. */
   ps2 = astPointSet( ncorner, 2, " ", status );
   ptr2 = astGetPoints( ps2 );

/* Check all pointers are safe to use. */
   if( astOK ) {

/* Get the sums of ix and iy that correspond to the RA=0h/24h line. */
      nppf = ( 1 << order );
      s1 = nppf + 1;
      s2 = 9*nppf + 1;
      lim = nppf;

/* Get the grid coords at the corners, within an HPX12 projection at the
   specified order. Note, to avoid problems at discontinuities, the corner
   positions are very slighly inside the cell rather than being exactly
   on the boundary. Also get a flag ("cross") which indicates if any cell
   falls on the RA=0h/RA=24h discontinuity. */
      cross = 0;
      p0 = ptr1[ 0 ];
      p1 = ptr1[ 1 ];
      cell = cell_foot;
      for( icell = 0; icell < ncell; icell++ ) {
         *(p0++) = cell->ix - HALF;
         *(p0++) = cell->ix - HALF;
         *(p0++) = cell->ix + HALF;
         *(p0++) = cell->ix + HALF;
         *(p1++) = cell->iy - HALF;
         *(p1++) = cell->iy + HALF;
         *(p1++) = cell->iy + HALF;
         *(p1++) = cell->iy - HALF;

         sxy = cell->ix + cell->iy;
         if( abs( sxy - s1 ) <= lim || abs( sxy - s2 ) <= lim ) cross = 1;

         cell = cell->prev;
      }

/* Get a Mapping that goes from ICRS to grid coordinates in an HPX12
   projection of the whole sky at the specified order. Do not annul
   the Mapping pointer since it has not been cloned in GetCachedMapping. */
      map = GetCachedMapping( this, order, "astRegBaseMesh", status );

/* Use the inverse transformation of this mapping to convert the grid
   coords at the cell corners into sky coords. */
      (void) astTransform( map, ps1, 0, ps2 );

/* Ensure all RA values are in range [0,2PI[ and store the (RA,Dec) values
   in the relevant Corner structures. Set up the links between the new
   Corners and the Cells to which they refer. */
      p0 = ptr2[ 0 ];
      p1 = ptr2[ 1 ];
      cell = cell_foot;
      corner = foot;
      for( icell = 0; icell < ncell && astOK; icell++ ){

         for( icorner = 0; icorner < 4; icorner++,p0++,p1++ ){
            if( *p0 == AST__BAD || *p1 == AST__BAD ) {
               astError( AST__INTER, "astRegBaseMesh(%s): Bad sky coords "
                         "at corner (internal programming error).", status,
                         astGetClass( this ) );
               break;
            }


/* Remove whole turns first if the value is far out of range. The loops
   below remove one turn at a time, so they would take a time in proportion
   to the value, and would never end for a value that is too large to be
   changed by one turn. */
            if( fabs( *p0 ) > 1.0E6 ) *p0 = fmod( *p0, 2*AST__DPI );
            while( *p0 >= 2*AST__DPI ) *p0 -= 2*AST__DPI;
            while( *p0 < 0 ) *p0 += 2*AST__DPI;

            corner->ra = *p0;
            corner->dec = *p1;
            corner->cosdec = cos( *p1 );
            corner->ncell = 1;
            corner->cells[ 0 ] = cell;

            if( icorner == 0 ) {
               cell->bl = corner;
            } else if( icorner == 1 ) {
               cell->tl = corner;
            } else if( icorner == 2 ) {
               cell->tr = corner;
            } else {
               cell->br = corner;
            }
            corner = corner->prev;
         }

         cell = cell->prev;
      }
   }

/* Free resources. */
   ps1 = astAnnul( ps1 );
   ps2 = astAnnul( ps2 );

/* If any cells cross the RA=0/24 line, we need to sort and merge adjacent
   corners twice, once centred on RA=12 and once centred on RA=0. Otherwise
   adjacent corners on either side of the RA=0/24 line will not be merged. */
   for( Comp_Corner_Loop = 0; Comp_Corner_Loop <= cross; Comp_Corner_Loop++ ) {

/* We now sort the corners, using DEC as the primary key and Ra as the
   secondary key (Dec is primary because the HEALPix cells form a number
   of rings on the sky, each at constant Dec). First create an index of
   the Corners in the linked list. This index is simply an array of
   pointers to the Corners in their initial positions within the linked
   list. */
      index = astCalloc( ncorner, sizeof(*index) );
      if( astOK ) {
         pi = index;
         icorner = 0;
         corner = foot;
         while( corner ) {
            icorner++;
            *(pi++) = corner;
            corner = corner->prev;
         }

/* Sanity check. */
         if( icorner != ncorner && astOK ) {
            astError( AST__INTER, "astRegBaseMesh(%s): Expected %d corners "
                      "but found %d (internal programming error).", status,
                      astGetClass(this), ncorner, icorner );
         }

/* Sort the index. For Comp_Corner_Loop==0 they are sorted around RA=12h.
   For Comp_Corner_Loop==1 they are sorted around RA=0/24h. Sort them
   exactly in RA (i.e. zero tolerance in RA) */
         Comp_Corner_Exact = 1;
         if( astOK ) qsort( index, ncorner, sizeof(*index), Comp_corner );

/* Merge corners that are co-incident. To begin with, use the first
   corner as the reference (root) corner and compare each subsequent
   corner to it. Allow some tolerance in RA. */
         Comp_Corner_Exact = 0;
         root = index[ 0 ];
         pi = index + 1;
         for( icorner = 1; icorner < ncorner; icorner++,pi++ ) {

/* If the current Corner is co-incident with the root corner, transfer
   information from the current Corner to the root Corner, and then mark
   the current Corner as unused by setting its RA bad. */
            if( Comp_corner( &root, pi ) == 0 ) {

/* Check the merged Corner will not be used by more than four cells. */
               if( root->ncell + (*pi)->ncell > 4 ) {
                  astError( AST__INTER, "astRegBaseMesh(%s): Corner is used "
                            "more than 4 times (internal programming error).",
                            status, astGetClass( this ) );
                  break;

/* Merge the cells from the current Corner into the root Corner. Update
   the pointers within each cell to point to the root corner instead of
   the current corner. */
               } else {
                  pcell = (*pi)->cells;
                  for( icell = 0; icell < (*pi)->ncell; icell++,pcell++ ) {
                     root->cells[ (root->ncell)++ ] = *pcell;

                     if( (*pcell)->bl == *pi ) {
                        (*pcell)->bl = root;
                     } else if( (*pcell)->tl == *pi ) {
                        (*pcell)->tl = root;
                     } else if( (*pcell)->tr == *pi ) {
                        (*pcell)->tr = root;
                     } else if( (*pcell)->br == *pi ) {
                        (*pcell)->br = root;
                     } else {
                        astError( AST__INTER, "astRegBaseMesh(%s): Orphaned "
                               "Corner (internal programming error).", status,
                               astGetClass( this ) );
                        break;
                     }
                  }
                  (*pi)->ra = AST__BAD;
               }

/* If the current cell is not co-incident with the root cell, use the
   current cell as the root cell from now on.  */
            } else {
               root = *pi;
            }
         }

/* If required, re-order the Corner structures within the chain so that
   they follow the same order as the index (i.e. sorted into increasing
   Dec). */
         if( sort ) {
            pi = index + ncorner - 1;
            foot = *pi;
            foot->prev = NULL;
            for( icorner = 1; icorner < ncorner; icorner++ ) {
               corner = *(--pi);
               corner->prev = foot;
               foot = corner;
            }
         }

/* Remove corners that have been flagged with a bad RA value, and fix up
   the links between the corners on either side. */
         ncorner = 0;
         next = NULL;
         corner = foot;
         while( corner ) {
            prev = corner->prev;

            if( corner->ra == AST__BAD ) {
               if( next ) next->prev = prev;
               if( corner == foot ) foot = prev;
               corner = astFree( corner );
            } else {
               ncorner++;
               next = corner;
            }

            corner = prev;
         }
      }

/* Free resources. */
      index = astFree( index );
   }

/* Indicate if each remaining corner is an interior position (i.e. surrounded
   by cells on all sides OR is at the corner of at least one interior cell
   from an earlier order). */
   corner = foot;
   while( corner ) {

/* If the corner touches a cell that has been flagged as interior at a
   previous order, then it must be interior at this order too. */
      pcell = corner->cells;
      for( icell = 0; icell < corner->ncell; icell++,pcell++ ) {
         if( (*pcell)->interior ) {
            corner->interior = 1;
            break;
         }
      }

/* In general, each corner of a cell is coincident with three other
   corners from three neighbouring cells. So each corner position occurs
   four times at an interior position. However, there are 8 corner
   positions where only three cells meet. These are at the southern and
   northern corners of the equatorial facets. If the current corner is
   used three times, we need to see if this is a four-corner position
   that is missing a corner, or a three-corner position which is not
   missing a corner (i.e. an interior position). */
      if( !corner->interior ) {
         if( corner->ncell == 3 ) {
            dectol = Comp_Corner_Tol;
            ratol = dectol/cos(THETAX);
            if( fabs( corner->ra ) < ratol ||
                fabs( corner->ra - AST__DPIBY2 ) < ratol ||
                fabs( corner->ra - AST__DPI ) < ratol ||
                fabs( corner->ra - 3*AST__DPIBY2 ) < ratol ||
                fabs( corner->ra - 2*AST__DPI ) < ratol ) {
               if( fabs( corner->dec - THETAX ) < dectol ||
                   fabs( corner->dec + THETAX ) < dectol ) {
                  corner->interior = 1;
               }
            }

/* Other corners are interior if they are used 4 times. */
         } else if( corner->ncell == 4 ) {
            corner->interior = 1;
         }
      }

/* If requested, attempt to determine whether this is an isolated corner. */
      if( isolated && !corner->interior ) {
         if( corner->ncell < 2 ) {
            corner->isolated = 1;
         } else if( corner->ncell == 2 && ! (
               ( corner->cells[0]->tl == corner->cells[1]->bl ) ||
               ( corner->cells[0]->tr == corner->cells[1]->tl ) ||
               ( corner->cells[0]->br == corner->cells[1]->tr ) ||
               ( corner->cells[0]->bl == corner->cells[1]->br ) ) ) {
            corner->isolated = 1;
         }
      }

/* Initialise the distance of the corner around the perimeter to indicate
   no distance has yet been found. */
      corner->dist = INT_MAX;
      corner->dist2 = INT_MAX;
      corner->prev_dist_backtrack = INT_MAX;

/* Move on to the next corner in the chain. */
      corner = corner->prev;
   }

/* If requested, mark isolated cells. */
   if( isolated ) {
      for( cell = cell_foot; cell; cell = cell->prev ) {
          if( cell->bl->isolated &&
                cell->tl->isolated &&
                cell->tr->isolated &&
                cell->br->isolated ) {
             cell->isolated = 1;
          }
      }
   }

/* Return a pointer to the corner that's now at the foot of the chain. */
   *corner_foot = foot;

}

static double MeshLength( AstPointSet *mesh, int *status ){
/*
*  Name:
*     MeshLength

*  Purpose:
*     Measure the length of a closed boundary from a mesh of points along it.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     double MeshLength( AstPointSet *mesh, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns the sum of the distances between neighbouring
*     points of a 2-dimensional mesh, including the distance from the last
*     point back to the first, in the coordinates of the mesh.
*
*     The mesh of a Region on the sky is not continuous in the grid
*     coordinates of the projection: neighbouring points on the sky fall
*     on opposite sides of a seam, or in different facets around a pole,
*     and the distance between them in grid coordinates is then a large
*     jump that is included in the length. The sum is therefore an upper
*     limit on the length of the boundary within the grid.

*  Parameters:
*     mesh
*        Pointer to the PointSet holding the mesh.
*     status
*        Inherited status value.

*  Returned Value:
*     The length, or AST__BAD if the mesh is NULL, has no points, has a
*     bad point, or an error occurs.

*/

/* Local Variables: */
   double **ptr;
   double *px;
   double *py;
   double dx;
   double dy;
   double result;
   int ip;
   int jp;
   int np;

   if( !astOK || !mesh ) return AST__BAD;
   np = astGetNpoint( mesh );
   ptr = astGetPoints( mesh );
   if( !astOK || np < 1 ) return AST__BAD;
   px = ptr[ 0 ];
   py = ptr[ 1 ];

   result = 0.0;
   for( ip = 0; ip < np; ip++ ) {
      if( px[ ip ] == AST__BAD || py[ ip ] == AST__BAD ) return AST__BAD;
      jp = ( ip + 1 < np ) ? ip + 1 : 0;
      dx = px[ jp ] - px[ ip ];
      dy = py[ jp ] - py[ ip ];
      result += sqrt( dx*dx + dy*dy );
   }
   return result;
}

static int MeshScale( AstRegion *region, AstMapping *map, int maxorder,
                      double *length, double *spacing, int *status ){
/*
*  Name:
*     MeshScale

*  Purpose:
*     Find the longest boundary and the coarsest mesh among the leaves of
*     a Region.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int MeshScale( AstRegion *region, AstMapping *map, int maxorder,
*                    double *length, double *spacing, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function walks the tree of Regions below a Region, through
*     the two components of each CmpRegion, and measures each leaf. The
*     boundary length of a leaf is the length of its mesh in grid
*     coordinates at order "maxorder", and the longest is returned in
*     "length". The MeshSize of a compound Region is passed on to every
*     leaf, so a mesh of that many points along the longest leaf boundary
*     puts the points of every leaf no further apart than those of the
*     longest, however little of a leaf's boundary survives on the
*     boundary of the compound Region.
*
*     A Moc leaf is not measured, since its mesh holds the corners of its
*     boundary cells at its own order whatever its MeshSize, and may be
*     sparser than the grid: the spacing of its points in grid units at
*     order "maxorder" is returned in "spacing" instead. A PointList leaf
*     has no boundary and contributes nothing.

*  Parameters:
*     region
*        Pointer to the Region.
*     map
*        Pointer to a Mapping from the current Frame of "region" to grid
*        coordinates at order "maxorder", or NULL if the current Frame of
*        "region" is those grid coordinates. The components of a CmpRegion
*        are held in its base Frame, so a CmpRegion supplies its components
*        with its own base to current Mapping followed by "map".
*     maxorder
*        The HEALPix order of the grid coordinates.
*     length
*        Address of a double holding the longest leaf boundary found so
*        far, in grid units. Updated on exit. Should be zero on the first
*        call.
*     spacing
*        Address of a double holding the largest Moc mesh spacing found so
*        far, in grid units. Updated on exit. Should be zero on the first
*        call.
*     status
*        Inherited status value.

*  Returned Value:
*     Non-zero if every leaf was measured. Zero if a leaf has no usable
*     mesh (an empty mesh, a mesh with a bad point or an error while
*     finding it).

*  Notes:
*     - An Stc is not looked into. The Regions given to this function have
*     had their sky axes picked by astAddRegion, which replaces an Stc at
*     any depth by the Region it encapsulates.
*/

/* Local Variables: */
   AstMapping *cmap;
   AstMapping *smap;
   AstPointSet *mesh;
   AstPointSet *tmesh;
   AstRegion *child1;
   AstRegion *child2;
   double leaflen;
   double leafsp;
   int inv1;
   int inv2;
   int result;
   int series;

/* Initialise. */
   result = 0;

/* Check the global error status. */
   if( !astOK ) return result;

/* A CmpRegion holds its components in its base Frame, so they need this
   Region's base to current Mapping followed by "map". A CmpRegion that
   has itself been mapped, or whose components were given in different
   Frames, has a base to current Mapping that is not a UnitMap. */
   if( astIsACmpRegion( region ) ) {
      cmap = astRegMapping( region );
      if( map ) {
         smap = astSimplify( cmap );
         cmap = astAnnul( cmap );
         if( astIsAUnitMap( smap ) ) {
            cmap = astClone( map );
         } else {
            cmap = (AstMapping *) astCmpMap( smap, map, 1, " ", status );
         }
         smap = astAnnul( smap );
      }

      astDecompose( region, &child1, &child2, &series, &inv1, &inv2 );
      result = MeshScale( child1, cmap, maxorder, length, spacing, status ) &&
               MeshScale( child2, cmap, maxorder, length, spacing, status );
      child1 = astAnnul( child1 );
      child2 = astAnnul( child2 );
      cmap = astAnnul( cmap );

/* The mesh of a Moc holds the corners of its boundary cells at its own
   order, so its points are one cell at that order apart. */
   } else if( astIsAMoc( region ) ) {
      if( astTestMaxOrder( (AstMoc *) region ) ) {
         leafsp = ldexp( 1.0, maxorder - astGetMaxOrder( (AstMoc *) region ) );
         if( leafsp > *spacing ) *spacing = leafsp;
      }
      result = 1;

/* A PointList has no boundary. */
   } else if( astIsAPointList( region ) ) {
      result = 1;

/* Any other leaf: measure its mesh in grid coordinates. */
   } else {
      mesh = astRegMesh( region );
      if( map ) {
         tmesh = astTransform( map, mesh, 1, NULL );
         mesh = astAnnul( mesh );
         mesh = tmesh;
      }
      leaflen = MeshLength( mesh, status );
      mesh = astAnnul( mesh );
      if( astOK && leaflen != AST__BAD ) {
         if( leaflen > *length ) *length = leaflen;
         result = 1;
      }
   }

/* Return the result. */
   if( !astOK ) result = 0;
   return result;
}

static void MergeRanges( AstMoc *this, int start, int *status ){
/*
*  Name:
*     MergeRanges

*  Purpose:
*     Merge contiguous cell ranges in a Moc.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void MergeRanges( AstMoc *this, int start, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function merges any conntiguous ranges of cells within a Moc,
*     starting at a specified range (earlier ranges are left unchanged).
*     The merged ranges are also ordered into increasing lower bound.

*  Parameters:
*     this
*        The Moc to use.
*     start
*        The index of the first range to check.
*     status
*        Pointer to the inherited status.

*/

/* Local Variables: */
   int irange;
   int nnew;
   int64_t *pr;
   int64_t *pw;

/* Check inherited status */
   if( !astOK ) return;

/* Nothing to do if the Moc is empty or has only one range, or if the
   first range to be merged is the last range. */
   if( this->nrange > 1 && start < this->nrange - 1 ) {

/* Sort the specified ranges into increasing order of lower bound. */
      qsort( this->range + 2*start, this->nrange - start,
             2*sizeof(*(this->range)), Comp_range );

/* "nnew" is the number of ranges in the Moc after the merge. Initialise
   it to the number of ranges not being merged, plus one (because the
   two or more ranges being merged must produce at least one merged
   range). */
      nnew = start + 1;

/* Merge contiguous or overlapping ranges. */
      pw = this->range + 2*start;
      pr = this->range + 2*start + 2;
      for( irange = nnew; irange < this->nrange; irange++, pr += 2 ) {

/* If the new range starts at or before the end of the current range, and
   the new range ends after the end of the current range, extend the
   current range to include the new range. */
         if( pr[ 0 ] <= pw[ 1 ] + 1 ) {
            if( pr[ 1 ] > pw[ 1 ] ) {
               pw[ 1 ] = pr[ 1 ];
            }

/* If the new range starts after the end of the current range, increment
   the current range and initialise it to the bounds of the current
   range. */
         } else {
            pw += 2;
            pw[ 0 ] = pr[ 0 ];
            pw[ 1 ] = pr[ 1 ];
            nnew++;
         }
      }

/* Store the new number of ranges in the Moc. This may be smaller than
   the original number, but will never be greater. Then realloc the
   ranges array to save space. */
      this->nrange = nnew;
      this->range = astRealloc( this->range, 2*nnew*sizeof(*(this->range)) );
   }

/* Clear the cached information stored in the Moc structure so that it is
   re-calculated when next needed. */
   ClearCache( this, status );
}

void astMocNorm_( AstMoc *this, int negate, int cmode, int nold,
                  int maxorder, const char *method, int *status ){
/*
*+
*  Name:
*     astMocNorm

*  Purpose:
*     Normalise the supplied Moc.

*  Type:
*     Protected function.

*  Synopsis:
*     #include "moc.h"
*     void astMocNorm( AstMoc *this, int negate, int cmode, int nold,
*                      int maxorder, const char *method )

*  Class Membership:
*     Moc member function

*  Description:
*     This function normalises the supplied Moc. It is assumed that the
*     ranges of HEALPix cell indices within the Moc structure are in two
*     groups: 1) range zero to range 'nold-1' are assumed to be already
*     normalised, 2) ranges 'nold' to the end are assumed not be be
*     normalised.

*  Parameters:
*     this
*        Pointer to the Moc.
*     negate
*        If non-zero, the HEALPix cells in ranges "nold" to the end are
*        negated before being merged with the earlier ranges.
*     cmode
*        Indicates how ranges 'nold' to the end are to be combined with the
*        earlier ranges. Any of the following values may be supplied:
*        - AST__AND: The modified Moc is the intersection of the original
*        Moc and the cell list.
*        - AST__OR: The modified Moc is the union of the original Moc and
*        the cell list.
*        - AST__XOR: The modified Moc is the exclusive disjunction of the
*        original Moc and the cell list.
*     nold
*        The number of cell ranges that are already normalised.
*     maxorder
*        The maximum HEALPix order.
*     method:
*        Name of calling method to include in error messages.
*     status
*        The inherited status.

*/

/* Check inherited status */
   if( !astOK ) return;

/* Sort the new ranges into increasing order of lower bound. */
   MergeRanges( this, nold, status );

/* If the cell list is to be inverted, we replace the new ranges
   with the gaps between the new ranges. */
   if( negate ) NegateRanges( this, nold, maxorder, status );

/* Combine all the ranges using the specified combination method. */
   CombineRanges( this, cmode, method, status );
}

static void NegateRanges( AstMoc *this, int start, int order,
                          int *status ){
/*
*  Name:
*     NegateRanges

*  Purpose:
*     Negate the ranges of contiguous cells in a Moc.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void NegateRanges( AstMoc *this, int start, int order,
*                        int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function negates the specified ranges of cells within a Moc
*     by replacing the ranges with new ranges that describe the gaps
*     between the original ranges. Ranges before "start" are left
*     unchanged.
*
*     Note, it is assumed that the ranges being negated are sorted into
*     increasing order of lower bound and that they do not overlap or
*     touch. These conditions can be achieved by calling CombineRanges
*     before calling this function.

*  Parameters:
*     this
*        The Moc to use.
*     start
*        The index of the first range to negate.
*     order
*        The HEALPix order to which the ranges refer.
*     status
*        Pointer to the inherited status.

*/

/* Local Variables: */
   int irange;
   int64_t *pr;
   int64_t istart;
   int64_t max_nest;
   int64_t next_start;

/* Check inherited status */
   if( !astOK ) return;

/* Nothing to do if the Moc is empty, or no ranges are to be negated. */
   if( this->nrange > 0 && start < this->nrange ) {

/* Get the maximum number of nested indices at the highest order in use.
   The indices go from zero to (max_nest-1). */
      max_nest = 12*( ONE << 2*order );

/* Does the first range to be negated start at zero? If so, there is no
   gap before it. */
      if( this->range[ 2*start ] == 0 ) {

/* Loop round all the ranges to be negated. Replace each range with the gap
   between it and the following range. */
         pr = this->range + 2*start;
         for( irange = start; irange < this->nrange; irange++ ) {

/* If the current range extends all the way to the last nested index
   value, there is no gap after it, so break out of the loop without
   storing another gap. */
            if( pr[ 1 ] >= max_nest - 1 ) {
               break;

/* Otherwise, if there is another range to do, store the gap between the
   end of the current range and the start of the next range. */
            } else if( irange < this->nrange - 1 ) {
               pr[ 0 ] = pr[ 1 ] + 1;
               pr[ 1 ] = pr[ 2 ] - 1;

/* Otherwise, if this is the last range, store the gap between the
   end of the current range and the last nested index value. */
            } else {
               pr[ 0 ] = pr[ 1 ] + 1;
               pr[ 1 ] = max_nest - 1;
            }

/* Increment the pointer to the next range. */
            pr += 2;
         }

/* If the last range extended to the last nested index value, we will end
   up with one fewer range than we had to begin with. */
         this->nrange = irange;

/* Now handle cases where the first range does not start at zero. There
   will be a gap before it. */
      } else {

/* Loop round all the ranges to be negated. Replace each range with the
   gap between it and the preceding range (or cell zero if there is no
   preceding range). */
         istart = 0;
         pr = this->range + 2*start;
         for( irange = start; irange < this->nrange; irange++ ) {

/* Record the index at which the next gap (if any) starts. */
            next_start = pr[ 1 ] + 1;

/* The end of the "current range" is changed to be the end of the gap
   between the previous range and the current range. Note, we have
   already checked that "pr[0]" is greater than zero. */
            pr[ 1 ] = pr[ 0 ] - 1;

/* The start of the "current range" is changed to be the start of the gap
   between the previous range and the current range. */
            pr[ 0 ] = istart;

/* Update the start of the next gap. */
            istart = next_start;

/* Increment the pointer to the next range. */
            pr += 2;
         }

/* If the last range ended before the last nested index value, there
   is a gap after it and so we will end up with one more range than we
   had to begin with. Extend the ranges array and then add in the gap
   following the final range. */
         if( istart < max_nest ) {
            irange = this->nrange++;
            this->range = astGrow( this->range, this->nrange, 2*sizeof(*(this->range)) );
            pr = this->range + 2*irange;
            if( astOK ) {
               pr[ 0 ] = istart;
               pr[ 1 ] = max_nest - 1;
            }
         }
      }
   }
}

static void NestedToXy( int64_t nested, int order, int *ix, int *iy ){
/*
*  Name:
*     NestedToXy

*  Purpose:
*     Get the HPX12 grid coords of the cell at given HEALPix nested index

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void NestedToXy( int64_t nested, int order, int *ix, int *iy )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns the HPX12 grid coords of the cell at given
*     HEALPix nested index. This function is the inverse of XyToNested.

*  Parameters:
*     nested
*        The nested index of the required HEALPix cell.
*     order
*        The HEALPix order.
*     ix
*        Pointer to an int returned holding the one-based grid X index of
*        the cell within the HPX12 projection.
*     iy
*        Pointer to an int returned holding the one-based grid Y index of
*        the cell within the HPX12 projection.

*/

/* Local Variables: */
   int fi;
   int fx;
   int fy;
   int nppf;
   int64_t tx;
   int64_t ty;
   int64_t tj;

/* The least significant "2*order" bits hold the x index in the even bits
   and the y index in the odd bits (both relative to the south corner of
   the facet). The next more significant four bits holds the facet index.
   Get the zero-based facet index. */
   fi = ( nested >> (2*order) );

/* Facet indices must be in the range 0-11. */
   if( fi < 12 ) {

/* Get the lowest "2*order" bits. */
      tj = nested & ( ( ONE << (2*order) ) - 1 );

/* Reverse the process in XyToNested to extract the even and odd bits
   from "tj" into "tx" and "ty" - the zero-based offsets from the bottom
   left (i.e. south) corner of the facet to the requested cell. */
      tx = (tj >> 1 ) & 0x5555555555555555;
      ty = tj & 0x5555555555555555;

      tx = (tx | (tx >> 1))  & 0x3333333333333333;
      tx = (tx | (tx >> 2))  & 0x0F0F0F0F0F0F0F0F;
      tx = (tx | (tx >> 4))  & 0x00FF00FF00FF00FF;
      tx = (tx | (tx >> 8))  & 0x0000FFFF0000FFFF;
      tx = (tx | (tx >> 16)) & 0x00000000FFFFFFFF;

      ty = (ty | (ty >> 1))  & 0x3333333333333333;
      ty = (ty | (ty >> 2))  & 0x0F0F0F0F0F0F0F0F;
      ty = (ty | (ty >> 4))  & 0x00FF00FF00FF00FF;
      ty = (ty | (ty >> 8))  & 0x0000FFFF0000FFFF;
      ty = (ty | (ty >> 16)) & 0x00000000FFFFFFFF;

/* Get the number of cells along one edge of a facet.*/
      nppf = ( 1 << order );

/* Change tx so that it is measured in the opposite direction, starting
   at the bottom left corner of the facet. */
      tx = nppf - 1 - tx;

/* Get the offset in facet along X and Y from the bottom left corner of
   the HPX12 projection to the botton left corner of the facet. */
      if( fi < 4 ) {
         fx = fi;
         fy = fx + 1;
      } else if( fi < 8 ) {
         fx = fi - 4;
         fy = fx;
      } else {
         fx = fi - 7;
         fy = fx - 1;
      }

/* Convert these offsets from facets to cells and add them onto the
   offsets within the facet found above. Increment to get the required
   1-based X and Y indices. */
      *ix = tx + fx*nppf + 1;
      *iy = ty + fy*nppf + 1;

/* Return -1 if the facet index is out of bounds */
   } else {
      *ix = -1;
      *iy = -1;
   }

}

static double OrderToRes( int order ){
/*
*  Name:
*     OrderToRes

*  Purpose:
*     Get the mean resolution of a specified HEALPix order.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     double OrderToRes( int order )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns the mean resolution, in arc-seconds, corresponding
*     to the supplied HEALPix order.

*  Parameters:
*     order
*        The HEALPix order.

*  Returned Value:
*     The mean resolution, in arc-seconds.
*/

/* Check the supplied value. */
   if ( order < 0 || order > AST__MXORDHPX ) return 0;

/* There are 12*4^(order) equal area pixels covering the whole sphere. So
   divide 4.pi steradians by 12*4^(order) to get the area of one pixel.
   Convert to square arc-seconds and then take the square root to get he
   mean pixel size. */
   return 211076.29/(double)( 1 << order );
}

static AstDim ParentIndex( AstDim g ){
/*
*  Name:
*     ParentIndex

*  Purpose:
*     Get a grid index of the parent of a cell.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     AstDim ParentIndex( AstDim g )

*  Class Membership:
*     Moc member function

*  Description:
*     The four children of the cell with grid indices (ix,iy) at order N
*     have indices (2*ix-1+a, 2*iy-1+b) at order N+1, for a and b in {0,1}
*     (see AppendChildren). This function inverts that on one axis: it
*     returns floor( (g + 1)/2 ), for an index "g" of either sign.

*  Parameters:
*     g
*        A grid index of a cell at order N+1.

*  Returned Value:
*     The corresponding grid index of its parent at order N.

*/
   AstDim h = g + 1;
   return ( h >= 0 ) ? h/2 : -( ( -h + 1 )/2 );
}

static int64_t PosToNested( int order, double x, double y ){
/*
*  Name:
*     PosToNested

*  Purpose:
*     Get the HEALPix nested index of the cell holding an HPX12 position.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int64_t PosToNested( int order, double x, double y )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns the HEALPix nested index of the cell that
*     holds a position given in grid coords within the HPX12 projection.
*
*     The cell used is the one with the nearest centre. A position on the
*     edge of the sky - for instance one on a meridian that divides two
*     polar facets - is on the edge of a cell, and the nearest centre can
*     then be that of a cell that is off the sky. If so, the cell on the
*     other side of the edge is used. Rounding errors in the calculation
*     of the grid coords can move such a position slightly off the edge,
*     so a position within a small distance of an edge is treated as
*     being on it. The distance is the margin that the HPX projection
*     allows for rounding (see AST__HPXTOL).

*  Parameters:
*     order
*        The HEALPix order.
*     x
*        The grid X coordinate of the position within the HPX12
*        projection. The centre of the first cell is at 1.0.
*     y
*        The grid Y coordinate of the position within the HPX12
*        projection.

*  Returned Value:
*     The HEALPix nested index, or INT64_MAX if the position is bad or is
*     not on the sky.
*/

/* Local Variables: */
   double edge;             /* Coordinate of the nearest cell edge */
   double ix[ 2 ];          /* Candidate one-based cell indices on X axis */
   double iy[ 2 ];          /* Candidate one-based cell indices on Y axis */
   double size;             /* Number of cells along each axis of the grid */
   double tol;              /* Width of the edge of a cell, in pixels */
   int i;                   /* Index of candidate on the X axis */
   int j;                   /* Index of candidate on the Y axis */
   int nx;                  /* Number of candidates on the X axis */
   int ny;                  /* Number of candidates on the Y axis */
   int64_t result;          /* Returned index */

/* Initialise the returned index to a "bad" value. */
   result = INT64_MAX;

/* Check the position is good. */
   if( x == AST__BAD || y == AST__BAD ) return result;

/* The grid has five facets along each axis. A step of one pixel along
   either axis changes each coordinate in the plane of the projection by
   45 degrees divided by the number of pixels along the edge of a facet. */
   size = 5.0*( 1 << order );
   tol = AST__HPXTOL*( 1 << order )/45.0;

/* On each axis, get the one-based index of the cell with the nearest
   centre. The edges of the cells are at half-integer coordinates. If the
   position is on an edge, also get the index of the cell on the other
   side of it. */
   ix[ 0 ] = round( x );
   nx = 1;
   edge = floor( x ) + 0.5;
   if( fabs( x - edge ) <= tol ) {
      ix[ nx++ ] = ( ix[ 0 ] > edge ) ? edge - 0.5 : edge + 0.5;
   }

   iy[ 0 ] = round( y );
   ny = 1;
   edge = floor( y ) + 0.5;
   if( fabs( y - edge ) <= tol ) {
      iy[ ny++ ] = ( iy[ 0 ] > edge ) ? edge - 0.5 : edge + 0.5;
   }

/* Try each combination, starting with the cell with the nearest centre,
   until one is found that is on the sky. The check that the cell is
   within the grid also ensures that its indices can be held in an int,
   and rejects a position that is not finite. */
   for( j = 0; j < ny && result == INT64_MAX; j++ ) {
      for( i = 0; i < nx && result == INT64_MAX; i++ ) {
         if( ix[ i ] >= 1.0 && ix[ i ] <= size &&
             iy[ j ] >= 1.0 && iy[ j ] <= size ) {
            result = XyToNested( order, (int) ix[ i ], (int) iy[ j ] );
         }
      }
   }

   return result;
}

static void PutBox( AstMoc *this, AstMapping **map, const AstDim lbnd[ 2 ],
                    const AstDim ubnd[ 2 ], int order, CellList *clist,
                    int regtype, void *data, int cmode, const char *method,
                    int *status ){
/*
*  Name:
*     PutBox

*  Purpose:
*     Add the cells of a box of HEALPix cells that are inside a region.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void PutBox( AstMoc *this, AstMapping **map, const AstDim lbnd[ 2 ],
*                  const AstDim ubnd[ 2 ], int order, CellList *clist,
*                  int regtype, void *data, int cmode, const char *method,
*                  int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function passes every cell in a box of HEALPix cells at a
*     given order to PutCell, which adds to the supplied CellList the
*     parts of each cell that are inside a region of interest. The cells
*     are passed in chunks of at most BOXCHUNK, so that the memory used
*     for the test points of the cells is bounded however many cells the
*     box holds.

*  Parameters:
*     this
*        Pointer to the Moc.
*     map
*        Pointer to an array of Mapping pointers, as for PutCell.
*     lbnd
*        The 1-based grid indices of the first cell in the box on each
*        axis.
*     ubnd
*        The 1-based grid indices of the last cell in the box on each
*        axis.
*     order
*        The 0-based order to which "lbnd" and "ubnd" refer.
*     clist
*        Pointer to the CellList to be updated, as for PutCell.
*     regtype
*        Indicates how the region of interest is defined, as for PutCell.
*     data
*        Pointer to the object that defines the region of interest, as for
*        PutCell.
*     cmode
*        The combination mode, as for PutCell.
*     method
*        Name of calling method - for error messages.
*     status
*        Inherited status value.
*/

/* Local Variables: */
   AstDim *ilist;           /* X indices of the cells in the chunk */
   AstDim *jlist;           /* Y indices of the cells in the chunk */
   AstDim icell;            /* Index of next cell within the box */
   AstDim ncell;            /* Number of cells in the box */
   AstDim nchunk;           /* Number of cells in the current chunk */
   AstDim nx;               /* Number of cells along the X axis of the box */
   AstDim k;                /* Index of cell within the chunk */

/* Check the global error status. */
   if( !astOK ) return;

/* The number of cells in the box, and in a chunk. */
   nx = ubnd[ 0 ] - lbnd[ 0 ] + 1;
   ncell = nx*( ubnd[ 1 ] - lbnd[ 1 ] + 1 );
   nchunk = ( ncell < BOXCHUNK ) ? ncell : BOXCHUNK;
   if( nchunk <= 0 ) return;

/* Allocate memory to hold the indices of the cells in a chunk. */
   ilist = astMalloc( nchunk*sizeof( *ilist ) );
   jlist = astMalloc( nchunk*sizeof( *jlist ) );

/* Pass each chunk of cells to PutCell. The cells are visited in raster
   order, X fastest. */
   for( icell = 0; icell < ncell && astOK; icell += nchunk ) {
      if( nchunk > ncell - icell ) nchunk = ncell - icell;
      for( k = 0; k < nchunk; k++ ) {
         ilist[ k ] = lbnd[ 0 ] + ( icell + k ) % nx;
         jlist[ k ] = lbnd[ 1 ] + ( icell + k ) / nx;
      }
      PutCell( this, map, nchunk, ilist, jlist, order, clist, regtype, data,
               cmode, NULL, method, status );
   }

/* Free resources. */
   ilist = astFree( ilist );
   jlist = astFree( jlist );
}

static void PutCell( AstMoc *this, AstMapping **map, AstDim ncell, AstDim *ix,
                     AstDim *iy, int order, CellList *clist, int regtype,
                     void *data, int cmode, int *inorout, const char *method,
                     int *status ){
/*
*  Name:
*     PutCell

*  Purpose:
*     Add a list of HEALPix cells into a CellList if it is an interior cell.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void PutCell( AstMoc *this, AstMapping **map, AstDim ncell, AstDim *ix,
*                   AstDim *iy, int order, CellList *clist, int regtype,
*                   void *data, int cmode, int *inorout, const char *method,
*                   int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function examines each specified HEALPix cell at a specified
*     order to see if it overlaps a specified region of interest on the
*     sky. If the cell is contained entirely within the region of
*     interest, the complete cell is added to the supplied CellList. If
*     the cell falls entirely outside the region of interest it is
*     ignored. If it falls on the edge of the region of interest, the
*     cell is subdivided into four child cells (i.e. the HEALPix order is
*     increased by one), and this function is called recursively to check
*     each child cell. At the maximum order each cell is tested at its
*     centre alone.
*
*     Whether a cell below the maximum order falls on the edge is decided
*     in one of two ways. If the region of interest is a Region and the
*     CellList records the cells its boundary passes through (see
*     BoundaryKeys), a cell is on the edge when InBoundary says so, and
*     every other used cell of the projection that lies wholly within one
*     gore is wholly inside or wholly outside and is decided from its
*     centre alone. A cell cut by a boundary between two gores is also
*     subdivided, since its sky is shown partly by used cells elsewhere in
*     the grid whose boundary cells are recorded there, and a cell with no
*     used children is dropped (see UsedChildren). This finds every cell
*     at the maximum order whose centre is inside the Region, however
*     small the features of the Region are compared with the cells of the
*     initial grid.
*     Otherwise, a 3x3 grid of points covering the cell is tested, the
*     cell is wholly inside if all nine are inside and wholly outside if
*     all nine are outside, and the corners found for its children are
*     passed down in "inorout" so that a child whose four corners agree
*     is not tested again.

*  Parameters:
*     this
*        Pointer to the Moc.
*     map
*        Pointer to an array of Mapping pointers. Each Mapping transforms
*        from grid coordinates within an all-sky HPX-like projection
*        to  the coordinate system used for determining if a given position
*        is inside or outside the region of interest (as indicated by the
*        value of parameter "regtype"). The Mapping stored at index "i"
*        within the supplied array of pointers is for HEALPix order "i".
*        The supplied array should have "maxorder+1" elements. The
*        HPX-like projection used is indicated by the "iproj" field in the
*        "clist" structure, as is the maxorder value.
*     ncell
*        The number of cells  supplied in "ix" and "iy", each to be put
*        into the CellList.
*     ix
*        A list of the 1-based grid index of each cell to be added, on the
*        first (X) input axis of Mapping "map[order]". Length of this
*        array is given by "ncell".
*     iy
*        A list of the 1-based grid index of the cell to be added, on the
*        second (Y) input axis of Mapping "map[order]". Length of this
*        array is given by "ncell".
*     order
*        The 0-based order to which "ix" and "iy" refer.
*     clist
*        Pointer to a structure holding a list of the grid coords, at
*        all orders, at the centre of the cells that are inside the region
*        of interest. The contents of this structure are updated on exit to
*        hold any parts of the supplied cell that are inside the region of
*        intertest. If "regtype" is 0 and the "outside" field of the
*        structure is non-zero, the region of interest is the set of
*        points on the sky that the Region does not contain.
*     regtype
*        Indicates how the region of interest is defined:
*        0: By an AST Region object. The outputs of "map" should be in
*        the Frame represented by the Region. The "data" pointer should
*        be a pointer to the Region.
*        1: By a 2D pixel array. The outputs of "map" should be in grid
*        coordinates within the pixel array. The "data" pointer should
*        be a pointer to a PixelMask structure.
*     data
*        Pointer to an object that defines the region of interest. See
*        "regtype".
*     inorout
*        Array of flags, one for each cell to be put into the cell list.
*        If a flag is positive, all corners of the corresponding cell are
*        outside the region of interest, so assume the whole cell is outside.
*        If negative, all corners are inside the region of interest, so
*        assume the whole cell is inside.
*        If zero, some corners of the cell are inside and some are
*        outside the region of interest, so subdivide.
*        If NULL is supplied, zero is assumed for all cells. The Region
*        path with known boundary cells never passes corner knowledge
*        down, so it always supplies NULL.
*     method
*        Name of calling method - for error messages.
*     status
*        Inherited status value.

*  Notes:
*     - The nine-point path can miss an island or a hole smaller than a
*     cell of the initial grid, and decides a cell at the maximum order
*     from its corners when they agree, even if its centre is on the
*     other side of the boundary. Pixel masks have no boundary mesh and
*     so always use it.

*/

/* Local Variables: */
   AstDim *ilist;
   AstDim *jlist;
   AstDim icell;
   AstDim ipoint;
   AstDim ixc;
   AstDim iyc;
   AstDim nput;
   AstDim psize;
   AstPointSet *ps2;
   AstPointSet *ps1;
   AstPointSet *ps3;
   AstPointSet *ps4;
   AstRegion *region;
   double **ptr3;
   double **ptr1;
   double **ptr4;
   double *px;
   double *py;
   int *bstate;
   int *inside;
   int *iolist;
   int *nused;
   int *pin;
   int allin;
   int allout;
   int bpath;
   int i;
   int ii = 0;
   int j;
   int k;
   int npoint;
   int pinc;

/* Check the global error status. */
   if( !astOK ) return;

/* Initialise */
   inside = NULL;
   bstate = NULL;

/* Is the region of interest a Region whose boundary cells are known? If
   so, a cell the boundary passes through is subdivided without being
   tested and every other used cell is decided from its centre alone. */
   bpath = ( regtype == 0 && clist->boundary && order < clist->maxorder );

/* How many test points per cell? If we have reached the maximum order,
   or the boundary cells are known, just test the centre of each specified
   cell. Otherwise, test a 3x3 grid of points. */
   if( order == clist->maxorder || bpath ) {
      npoint = 1;
   } else {
      npoint = 9;
   }

/* On the boundary path, decide how to treat each cell. A cell that is cut
   by a boundary of the projection between two gores (see UsedChildren),
   or that the boundary of the Region passes through, is subdivided
   without being tested. A cell with no used children is dropped without
   being tested, since any sky it shows is shown by used cells elsewhere
   in the grid, where it is tested. Every other cell is a used cell wholly
   within one gore that the Region's boundary misses, so it is wholly
   inside or wholly outside and its centre decides it. */
   if( bpath ) {
      bstate = astCalloc( ncell, sizeof( *bstate ) );
      nused = astMalloc( ncell*sizeof( *nused ) );
      UsedChildren( clist, order, ncell, ix, iy, nused, status );
      if( astOK ) {
         for( icell = 0; icell < ncell; icell++ ) {
            if( nused[ icell ] == 0 ) {
               bstate[ icell ] = BSTATE_OUT;
            } else if( nused[ icell ] < 4 ||
                       InBoundary( clist, order, ix[ icell ], iy[ icell ] ) ) {
               bstate[ icell ] = BSTATE_SPLIT;
            } else {
               bstate[ icell ] = BSTATE_CENTRE;
            }
         }
      }
      nused = astFree( nused );
   }

/* Count the cells whose state must be found from test points: those not
   known from "inorout" (a NULL pointer means none are known) and, on the
   boundary path, to be decided from their centres. Each needs 1 or 9
   test points. */
   psize = 0;
   for( icell = 0; icell < ncell; icell++ ) {
      if( ( !inorout || !inorout[ icell ] ) &&
          ( !bstate || bstate[ icell ] == BSTATE_CENTRE ) ) psize++;
   }

/* If the in/out state of any cell is not known, we find it now. */
   if( psize > 0 ) {

/* Create a PointSet that will be needed and get pointers to its data
   arrays. */
      ps1 = astPointSet( psize*npoint, 2, "", status );
      ptr1 = astGetPoints( ps1 );
      if( astOK ) {
         px = ptr1[ 0 ];
         py = ptr1[ 1 ];

/* Loop round each cell to be added to the moc. */
         for( icell = 0; icell < ncell; icell++ ) {

/* If we do not yet know if the cell is either completely inside or
   completely outside the ROI, and its centre is to decide it, we test a
   grid of points (1 or 9) spread over the cell. So add the grid of
   points to be tested to the relevant PointSet. */
            if( ( !inorout || !inorout[ icell ] ) &&
                ( !bstate || bstate[ icell ] == BSTATE_CENTRE ) ) {

/* If only the centre is to be tested, add it. */
               if( npoint == 1 ) {
                  *(px++) = ix[ icell ];
                  *(py++) = iy[ icell ];

/* Otherwise, test a 3x3 grid of points covering each specified cell. */
               } else {
                  for( j = -1; j <= 1; j++ ) {
                     for( i = -1; i <= 1; i++ ) {
                        *(px++) = ix[ icell ] + HALF*i;
                        *(py++) = iy[ icell ] + HALF*j;
                     }
                  }
               }
            }
         }

/* Transform these positions into region of interest coordinates. */
         ps2 = astTransform( map[order], ps1, 1, NULL );

/* Allocate room to hold a flag for each test point indicating if the
   test point isiinside the ROI.  */
         inside = astCalloc( npoint*psize, sizeof(*inside) );
         if( astOK ) {

/* If all the positions for a single cell are inside the region of interest,
   set the flag inicating that the entire cell is inside the region of
   interest.  First do ROIs defined by a Region... */
            if( regtype == 0 ) {

/* If the ROI is defined by an AST Region object, use the Region to
   transform the points in ps2. The results will be bad if the point is
   outside the Region. Construct an array of 9 flags indicating which
   points on the 3x3 grid covering the cell are inside the ROI. The array
   of flags is in raster order, bottom left to top right. */
               region = (AstRegion *) data;
               ps3 = astTransform( region, ps2, 1, NULL );
               ptr3 = astGetPoints( ps3 );
               if( astOK ) {
                  px = ptr3[ 0 ];
                  pin = inside;
                  for( icell = 0; icell < psize; icell++ ) {

/* If only a single point is being tested, test it. */
                     if( npoint == 1  ){
                        *(pin++) = ( *(px++) != AST__BAD );

/* Otherwise a 3x3 grid of points is being tested. */
                     } else {
                        for( i = 0; i < npoint; i++ ) {
                           *(pin++) = ( *(px++) != AST__BAD );
                        }
                     }
                  }
               }
               ps3 = astAnnul( ps3 );

/* If the CellList is to collect the cells outside the Region, the ROI
   is the set of points on the sky that the Region does not contain. The
   Region gives bad values both for a point outside it and for a point
   that is not on the sky, so transform the test points into HPX12 to
   tell the two apart: a point that is not on the sky, in a gore of the
   projection or in the unused half of a cell cut by a gore boundary of an
   XPH projection, has bad HPX12 coordinates (see UsedChildren). A point
   in an unused copy of a cell of an HPX projection is on the sky and is
   moved to the used copy, so it is tested like any other point. */
               if( clist->outside ) {
                  ps4 = astTransform( clist->maps[ order ], ps1, 1, NULL );
                  ptr4 = astGetPoints( ps4 );
                  if( astOK ) {
                     for( ipoint = 0; ipoint < npoint*psize; ipoint++ ) {
                        inside[ ipoint ] = !inside[ ipoint ] &&
                                           ptr4[ 0 ][ ipoint ] != AST__BAD &&
                                           ptr4[ 1 ][ ipoint ] != AST__BAD;
                     }
                  }
                  ps4 = astAnnul( ps4 );
               }

/* If the ROI is defined by a pixel array, see which of the positions
   correspond to selected pixels in the array and fill the "inside"
   array with appropriate values. */
            } else {
               TestPixels( (PixelMask *) data, npoint*psize, ps2, inside,
                           status );
            }
         }

/* Free resources. */
         ps2 = astAnnul( ps2 );
      }
      ps1 = astAnnul( ps1 );
   }

/* If all has gone OK, do each supplied cell in turn. */
   if( astOK ){
      nput = 0;
      ilist = NULL;
      jlist = NULL;
      iolist = NULL;
      pin = inside;
      for( icell = 0; icell < ncell; icell++ ) {

/* Determine if the cell is all inside or all outside the region of
   interest. On the boundary path, a cell to be subdivided is neither,
   and a cell to be dropped is all outside; neither has test points. */
         if( bstate && bstate[ icell ] == BSTATE_SPLIT ) {
            pinc = 0;
            allin = 0;
            allout = 0;

         } else if( bstate && bstate[ icell ] == BSTATE_OUT ) {
            pinc = 0;
            allin = 0;
            allout = 1;

/* Otherwise, if we were not told if the cell is in or out, use the test
   points determined above. */
         } else if( !inorout || !inorout[ icell ] ) {
            pinc = 1;
            allin = 1;
            allout = 1;
            for( i = 0; i < npoint; i++ ) {
               if( pin[ i ] ) {
                  allout = 0;
               } else {
                  allin = 0;
               }
            }

/* Otherwise, set the allin and allout flags approprtiately. */
         } else if( inorout[ icell ] > 0 ) {
            pinc = 0;
            allout = 1;
            allin = 0;
         } else {
            pinc = 0;
            allout = 0;
            allin = 1;
         }

/* If the current cell appears to be inside the region of interest, add it
   to the supplied CellList. */
         if( allin ) {
            if( clist->len[ order ] < INT_MAX - 2 ) {
               ii = clist->len[ order ]++;
               clist->ix[ order ] = astGrow( clist->ix[ order ], ii + 1,
                                             sizeof(*(clist->ix[ order ])));
               clist->iy[ order ] = astGrow( clist->iy[ order ], ii + 1,
                                             sizeof(*(clist->iy[ order ])));
            } else {
               astError( AST__BGMOC, "%s(%s): The normalised MOC has too "
                         "many elements.", status, method, astGetClass( this ) );
            }
            if( astOK ) {
               clist->ix[ order ][ ii ] = ix[ icell ];
               clist->iy[ order ][ ii ] = iy[ icell ];
            }

/* Otherwise, if the cell appears to be partially inside the region of
   interest, divide up the current cell into 4 cells at order "order+1", and
   call this function recursively to add the bits of each one that are inside
   the region of interest. Do not do this if we are at the maximum order.
   Of the four sub-cells, only sub-divide the ones for which at least one
   corner is inside and at least one corner is outside. */
         } else if( !allout && order < clist->maxorder ) {
            k = 0;
            iyc = 2*iy[ icell ] - 1;
            for( j = 0; j < 2; j++,iyc++,k++ ) {
               ixc = 2*ix[ icell ] - 1;
               for( i = 0; i < 2; i++,ixc++,k++ ) {

/* On the nine-point path, see if the four corners of the current sub-cell
   are entirely inside or entirely outside the ROI. On the boundary path
   nothing is known about the sub-cell. */
                  allin = 0;
                  allout = 0;
                  if( npoint == 9 ) {
                     allin = 1;
                     allout = 1;

                     if( pin[k] ) {
                        allout = 0;
                     } else {
                        allin = 0;
                     }

                     if( pin[k+1] ) {
                        allout = 0;
                     } else {
                        allin = 0;
                     }

                     if( pin[k+3] ) {
                        allout = 0;
                     } else {
                        allin = 0;
                     }

                     if( pin[k+4] ) {
                        allout = 0;
                     } else {
                        allin = 0;
                     }
                  }

/* Add the current sub-cell to the list to be put into the moc, with its
   corner knowledge on the nine-point path. */
                  nput++;
                  ilist = astGrow( ilist,  nput, sizeof(*ilist) );
                  jlist = astGrow( jlist,  nput, sizeof(*jlist) );
                  if( npoint == 9 ) {
                     iolist = astGrow( iolist,  nput, sizeof(*iolist) );
                  }
                  if( astOK ) {
                     ilist[ nput - 1 ] = ixc;
                     jlist[ nput - 1 ] = iyc;
                     if( iolist ) iolist[ nput - 1 ] = allout-allin;
                  }
               }
            }
         }

/* Move on to the next "inside" flag if this cell had an associated set
   of "inside" flags. */
         if( pinc ) pin += npoint;
      }

/* If there are any subcells to be put into the moc, do it then free the
   lists. */
      if( nput ) {
         PutCell( this, map, nput, ilist, jlist, order + 1, clist, regtype,
                  data, cmode, iolist, method, status );
         ilist = astFree( ilist );
         jlist = astFree( jlist );
         iolist = astFree( iolist );
      }
   }

/* Free the arrays of inside flags and cell states. */
   inside = astFree( inside );
   bstate = astFree( bstate );
}

static int RegionBeyondBox( AstRegion *region, AstMapping *map,
                            const AstDim lbnd[ 2 ], const AstDim ubnd[ 2 ],
                            int *status ){
/*
*  Name:
*     RegionBeyondBox

*  Purpose:
*     See if a Region extends beyond a box that bounds its boundary.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int RegionBeyondBox( AstRegion *region, AstMapping *map,
*                          const AstDim lbnd[ 2 ], const AstDim ubnd[ 2 ],
*                          int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function is given a box of grid cells that contains the whole
*     of the boundary of a Region, with a margin of at least one cell,
*     and determines whether the Region extends beyond the box.
*
*     Since no part of the boundary is outside the box, each connected
*     part of the sky outside the box is either all inside or all outside
*     the Region, and each such part adjoins the box. So the Region
*     extends beyond the box if, and only if, it contains positions in
*     the ring of cells that surrounds the box. Each cell in the ring is
*     tested at its corners, edge-centres and centre.

*  Parameters:
*     region
*        Pointer to the Region.
*     map
*        Pointer to a Mapping from the grid coordinates in which the box
*        is defined to the Frame represented by the Region.
*     lbnd
*        The one-based indices of the first cell in the box on each axis.
*     ubnd
*        The one-based indices of the last cell in the box on each axis.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     Non-zero if the Region extends beyond the box. Zero if it does not,
*     or if an error occurs.
*/

/* Local Variables: */
   AstDim i;                /* X coordinate of test point, in half cells */
   AstDim ihi;              /* Last value of "i" */
   AstDim ilo;              /* First value of "i" */
   AstDim j;                /* Y coordinate of test point, in half cells */
   AstDim jhi;              /* Last value of "j" */
   AstDim jlo;              /* First value of "j" */
   AstDim npoint;           /* Number of test points */
   AstPointSet *ps1;        /* Test points in grid coords */
   AstPointSet *ps2;        /* Test points in the Frame of the Region */
   AstPointSet *ps3;        /* Test points masked by the Region */
   double **ptr1;           /* Pointers to grid coords */
   double **ptr3;           /* Pointers to masked values */
   double *px;              /* Pointer to next X value */
   double *py;              /* Pointer to next Y value */
   int result;              /* Returned flag */

/* Initialise */
   result = 0;

/* Check the global error status. */
   if( !astOK ) return result;

/* The test points are spaced half a cell apart. In units of half a cell,
   the outer edge of the box is at ( 2*lbnd - 1 ) and ( 2*ubnd + 1 ), and
   the outer edge of the ring of cells around the box is one cell further
   out. */
   ilo = 2*lbnd[ 0 ] - 3;
   ihi = 2*ubnd[ 0 ] + 3;
   jlo = 2*lbnd[ 1 ] - 3;
   jhi = 2*ubnd[ 1 ] + 3;

/* The test points are those on or outside the outer edge of the box:
   three complete rows below the box and three above it, and three points
   at each end of each of the rows between. */
   npoint = 6*( ihi - ilo + 1 ) + 6*( jhi - jlo - 5 );

/* Store the grid coords of the test points. */
   ps1 = astPointSet( npoint, 2, "", status );
   ptr1 = astGetPoints( ps1 );
   if( astOK ) {
      px = ptr1[ 0 ];
      py = ptr1[ 1 ];
      for( j = jlo; j <= jhi; j++ ) {
         for( i = ilo; i <= ihi; i++ ) {
            if( j < jlo + 3 || j > jhi - 3 || i < ilo + 3 || i > ihi - 3 ) {
               *(px++) = 0.5*i;
               *(py++) = 0.5*j;
            } else {
               i = ihi - 3;
            }
         }
      }

/* Transform them into the Frame of the Region, and then use the Region
   to set bad those that are outside the Region. A test point that is not
   on the sky is already bad. */
      ps2 = astTransform( map, ps1, 1, NULL );
      ps3 = astTransform( region, ps2, 1, NULL );
      ptr3 = astGetPoints( ps3 );
      if( astOK ) {
         px = ptr3[ 0 ];
         for( i = 0; i < npoint; i++ ) {
            if( *(px++) != AST__BAD ) {
               result = 1;
               break;
            }
         }
      }
      ps3 = astAnnul( ps3 );
      ps2 = astAnnul( ps2 );
   }
   ps1 = astAnnul( ps1 );

   return result;
}

static void RegBaseBox( AstRegion *this_region, double *lbnd,
                        double *ubnd, int *status ){
/*
*  Name:
*     RegBaseBox

*  Purpose:
*     Returns the bounding box of an un-negated Region in the base Frame of
*     the encapsulated FrameSet.

*  Type:
*     Private function.

*  Synopsis:
*     #include "circle.h"
*     void RegBaseBox( AstRegion *this, double *lbnd, double *ubnd,
*                      int *status )

*  Class Membership:
*     Circle member function (over-rides the astRegBaseBox protected
*     method inherited from the Region class).

*  Description:
*     This function returns the upper and lower axis bounds of a Region in
*     the base Frame of the encapsulated FrameSet, assuming the Region
*     has not been negated. That is, the value of the Negated attribute
*     is ignored.

*  Parameters:
*     this
*        Pointer to the Region.
*     lbnd
*        Pointer to an array in which to return the lower axis bounds
*        covered by the Region in the base Frame of the encapsulated
*        FrameSet. It should have at least as many elements as there are
*        axes in the base Frame.
*     ubnd
*        Pointer to an array in which to return the upper axis bounds
*        covered by the Region in the base Frame of the encapsulated
*        FrameSet. It should have at least as many elements as there are
*        axes in the base Frame.
*     status
*        Pointer to the inherited status variable.

*/

/* Local Variables: */
   AstMoc *this;
   AstPointSet *ps;
   double **ptr;
   double *pdec;
   double *pra;
   double maxdec;
   double maxra0;
   double maxra12;
   double mindec;
   double minra0;
   double minra12;
   double ra0;
   double ra12;
   double wid0;
   double wid12;
   int ip;
   int np;

/* Check the global error status. */
   if ( !astOK ) return;

/* Get a pointer to the Moc structure */
   this = (AstMoc *) this_region;

/* The bounding box is cached in the Moc structure, in the form of RA and
   Dec values. If the bounds have not yet been calculated, calculate them
   now. */
   if( this->lbnd[ 0 ] == AST__BAD ) {

/* An empty Moc, or one of the whole sky, has no boundary, and its mesh is
   a single bad point. Give an empty Moc the box NullRegion gives (upper
   bounds below lower bounds), and a Moc of the whole sky the whole sky. */
     if( this->nrange == 0 ) {
        this->lbnd[ 0 ] = 1.0;
        this->lbnd[ 1 ] = 1.0;
        this->ubnd[ 0 ] = -1.0;
        this->ubnd[ 1 ] = -1.0;
     } else if( this->range[ 0 ] == 0 &&
                this->range[ 1 ] == 12*( ONE << 2*astGetMaxOrder( this ) ) - 1 ) {
        this->lbnd[ 0 ] = 0.0;
        this->lbnd[ 1 ] = -AST__DPIBY2;
        this->ubnd[ 0 ] = 2*AST__DPI;
        this->ubnd[ 1 ] = AST__DPIBY2;

/* Otherwise, get a mesh of points over the boundary of the MOC, in ICRS
   (the base Frame). */
     } else {
     ps = astRegBaseMesh( this );
     ptr = astGetPoints( ps );
     np = astGetNpoint( ps );
     if( astOK ) {

/* Go though all the positions in the mesh, maintaining two bounding
   boxes - one centred on RA=0 and one centred on RA=12. */
        mindec = DBL_MAX;
        maxdec = -DBL_MAX;
        minra0 = DBL_MAX;
        maxra0 = -DBL_MAX;
        minra12 = DBL_MAX;
        maxra12 = -DBL_MAX;

        pra = ptr[ 0 ];
        pdec = ptr[ 1 ];
        for( ip = 0; ip < np; ip++,pdec++,pra++ ){
           if( *pdec < mindec ) mindec = *pdec;
           if( *pdec > maxdec ) maxdec = *pdec;

           ra12 = *pra;

/* Remove whole turns first if the value is far out of range. The loops
   below remove one turn at a time, so they would take a time in proportion
   to the value, and would never end for a value that is too large to be
   changed by one turn. */
           if( fabs( ra12 ) > 1.0E6 ) ra12 = fmod( ra12, 2*AST__DPI );
           while( ra12 < 0.0 ) ra12 += 2*AST__DPI;
           while( ra12 > 2*AST__DPI ) ra12 -= 2*AST__DPI;
           if( ra12 < minra12 ) minra12 = ra12;
           if( ra12 > maxra12 ) maxra12 = ra12;

           ra0 = *pra;
           if( fabs( ra0 ) > 1.0E6 ) ra0 = fmod( ra0, 2*AST__DPI );
           while( ra0 < -AST__DPI ) ra0 += 2*AST__DPI;
           while( ra0 > AST__DPI ) ra0 -= 2*AST__DPI;
           if( ra0 < minra0 ) minra0 = ra0;
           if( ra0 > maxra0 ) maxra0 = ra0;
         }

/* Get the width of the two bounding boxes, and choose the narrower. */
         wid0 = maxra0 - minra0;
         wid12 = maxra12 - minra12;
         if( wid0 < wid12 ) {
            this->lbnd[ 0 ] = minra0;
            this->ubnd[ 0 ] = maxra0;
         } else {
            this->lbnd[ 0 ] = minra12;
            this->ubnd[ 0 ] = maxra12;
         }

         this->lbnd[ 1 ] = mindec;
         this->ubnd[ 1 ] = maxdec;
      }

/* Free resources */
      ps = astAnnul( ps );
     }
   }

/* Return the bounds. */
   lbnd[ 0 ] = this->lbnd[ 0 ];
   ubnd[ 0 ] = this->ubnd[ 0 ];
   lbnd[ 1 ] = this->lbnd[ 1 ];
   ubnd[ 1 ] = this->ubnd[ 1 ];
}

static AstPointSet *RegBaseMesh( AstRegion *this_region, int *status ){
/*
*  Name:
*     RegBaseMesh

*  Purpose:
*     Return a PointSet containing points spread around the boundary of a
*     Region.

*  Type:
*     Private function.

*  Synopsis:
*     #include "region.h"
*     AstPointSet *RegBaseMesh( AstRegion *this )

*  Class Membership:
*     Region virtual function.

*  Description:
*     This function returns a PointSet containing a set of points on
*     the boundary of the Moc. The points refer to the base Frame of
*     the encapsulated FrameSet (which is always ICRS for a Moc). The
*     points in the returned PointSet are ordered so that Dec increased
*     from start to end. Points with equal Dec (allowing for rounding
*     error) are sorted into increasing RA. All RA values are in the
*     range [0,2PI[.

*  Parameters:
*     this
*        Pointer to the Region.

*  Returned Value:
*     Pointer to the PointSet.

*  Notes:
*    - A NULL pointer is returned if an error has already occurred, or if
*    this function should fail for any reason.
*    - The implementation for the Moc class ignores the MeshSize
*    attribute defined by the parent Region class. Instead, a mesh point is
*    placed at every normalised Moc cell corner that falls on the boundary.
*/

/* Local Variables: */
   AstMoc *this;
   AstPointSet *result;
   Cell **neb;
   Cell *cells[ 3 ];
   Cell *cell;
   Cell *cell_foot[ AST__MXORDHPX + 1 ];
   Cell *prev_cell;
   Corner *corner;
   Corner *corner_foot;
   Corner *new_corner;
   Corner *old_corner;
   Corner *prev_corner;
   Corner *start;
   astDECLARE_GLOBALS
   double **ptr;
   double *pdec;
   double *pra;
   int *newdist;
   int *pni;
   int core;
   int dist;
   int dstart;
   int icell;
   int icorner;
   int i;
   int i_pass;
   int i_try;
   int is_backtrack;
   int ix;
   int iy;
   int j;
   int maxorder;
   int minorder;
   int ndis = 0;
   int nisolated;
   int npoint;
   int npoint1 = 0;
   int npoint2 = 0;
   int order;
   int prev_dist;
   int new_dist;
   int64_t *pnk;
   int64_t npix;

/* Initialise */
   result = NULL;

/* Check the local error status. */
   if ( !astOK ) return result;

/* Get a pointer to the Moc structure. */
   this = (AstMoc *) this_region;

/* Get a pointer to the thread specific global data structure. */
   astGET_GLOBALS(this);

/* If the Moc structure contains a pointer to a PointSet holding
   a previously created mesh, return it. */
   if( this->basemesh ) {
      result = astClone( this->basemesh );

/* Otherwise, if the Moc is empty, or covers the whole sky, indicate that
   it has no boundary by returned a PointSet containing a single point with
   a value of AST__BAD on every axis. */
   } else if( this->nrange == 0 || ( this->range[0] == 0 &&
              this->range[1] == 12*( ONE << 2*astGetMaxOrder(this) ) - 1 )){

      this->basemesh = astPointSet( 1, 2, "", status );
      ptr = astGetPoints( this->basemesh );
      this->meshdist = astMalloc( sizeof( *(this->meshdist ) ) );
      this->mdlen = 1;
      if( ptr ) {
         ptr[ 0 ][ 0 ] = AST__BAD;
         ptr[ 1 ][ 0 ] = AST__BAD;
         this->meshdist[ 0 ] = 0.0;
      }
      result = astClone( this->basemesh );

/* Otherwise, create a new mesh. */
   } else {

/* Get the resolution of the Moc. Convert from arc-seconds to radians.
   Use a tenth of the MOC resolution at the current order. */
      Comp_Corner_Tol = 0.1*AST__DD2R*OrderToRes( astGetMaxOrder( this ) )/3600.0;

/* Initialise pointers to the end of the chain of Cell structures at each
   order. */
      for( order = 0; order <= AST__MXORDHPX; order++ ) {
         cell_foot[ order ] = NULL;
      }

/* Ensure the normalised form of the MOC is available. */
      GetNorm( this, "astRegBaseMesh", status );

/* Set the pointer to the first nuniq value in the normalised moc. Use a
   local variable appropriate to the type of the normalised moc. */
      if( this->knorm ) {
         pnk = this->knorm;
         pni = NULL;
      } else {
         pni = this->inorm;
         pnk = NULL;
      }

/* Go through all the nuniq values in the normalised MOC. */
      minorder = -1;
      maxorder = -1;
      for( icell = 0; icell < this->moclength; icell++ ) {

/* Decode the nuniq value to get the order and npix, using a fast log2
   function. Increment the pointer to the next nuniq value. */
         if( pnk ) {
            order = log2_64( *pnk / 4 ) / 2;
            npix = *pnk - ( ONE << (2 + 2*order) );
            pnk++;
         } else {
            order = log2_32( *pni / 4 ) / 2;
            npix = *pni - ( 1 << (2 + 2*order) );
            pni++;
         }

/* Convert the nested index (npix) to grid coords in an HPX12 projection. */
         NestedToXy( npix, order, &ix, &iy );

/* Create a Cell structure to describe the current nuniq value and append it
   to the end of the chain of Cell structures at the current order. */
         (void) MakeCell( ix, iy, order, cell_foot, status );

/* Keep track of the highest and lowest order for which we have cells. */
         if( cell_foot[ order ] ) {
            if( minorder == -1 ) minorder = order;
            maxorder = order;
         }
      }

/* Find the edges of the cells at increasing orders. Each pass round this
   loop moves boundary cells from 'order' to the equivalent 4 child cells
   at 'order+1', and then deletes all remaining (i.e. non-boundary) cells
   at 'order'. So after the final pass (which has order = maxorder-1), all
   cells will be at order 'maxorder'. */
      for( order = minorder; order < maxorder; order++ ) {

/* Skip this order if there are no cells at it. */
         if( cell_foot[ order ] && astOK ) {

/* Create chains of Corner structures for all cells at the current order.
   A Corner holds the (RA,Dec) of a point on the sky, plus pointers to
   up to four Cell structures that have that point at one of its corners.
   A Corner is an "interior position" if it corresponds to a corner of
   exactly four cells (there are a few special cases where interior
   points may only be used by 3 cells). Note, whether a corner is
   interior does not depend on whether the adjacent cells are flagged
   as interior, it just depends on how many cells touch the corner. */
            MakeCorners( this, order, cell_foot[ order ],
                         &corner_foot, 0, 0, status );

/* Identify interior cells (cells for which all the corners are
   interior positions). Cells which are children of interior cells
   at the next lower order will already be flagged as interior. */
            cell = cell_foot[ order ];
            while( cell ) {
               if( cell->bl->interior && cell->tl->interior &&
                   cell->tr->interior && cell->br->interior ) {
                  cell->interior = 1;
               }
               cell = cell->prev;
            }

/* Find interior cells that are adjacent to at least one boundary cell
   (i.e. find interior cells that are not also "core" cells). Subdivide
   these, plus all boundary cells, into four child cells at the next
   order, and add these child cells to the chain of cells at the next
   order. We need to retain a layer of interior cells that are on the
   inside of the boundary layer to prevent the inside edge of the hole
   of unused cells in the middle of the region being mistaken for a
   boundary of the region. */
            cell = cell_foot[ order ];
            while( cell ) {

/* Assume this cell is a core cell (i.e. surrounded by interior cells on
   all sides). */
               core = 1;

/* If the bottom left corner touches a cell that is not interior, then
   the current cell is not a core cell. */
               neb = cell->bl->cells;
               for( icell = 0; icell < cell->bl->ncell; icell++ ) {
                  if( !((*(neb++))->interior) ) {
                     core = 0;
                     break;
                  }
               }

/* Otherwise, if the top left corner touches a cell that is not interior,
   then the current cell is not a core cell. */
               if( core ) {
                  neb = cell->tl->cells;
                  for( icell = 0; icell < cell->tl->ncell; icell++ ) {
                     if( !((*(neb++))->interior) ) {
                        core = 0;
                        break;
                     }
                  }
               }

/* Otherwise, if the top right corner touches a cell that is not interior,
   then the current cell is not a core cell. */
               if( core ) {
                  neb = cell->tr->cells;
                  for( icell = 0; icell < cell->tr->ncell; icell++ ) {
                     if( !((*(neb++))->interior) ) {
                        core = 0;
                        break;
                     }
                  }
               }

/* Otherwise, if the bottom right corner touches a cell that is not interior,
   then the current cell is not a core cell. */
               if( core ) {
                  neb = cell->br->cells;
                  for( icell = 0; icell < cell->br->ncell; icell++ ) {
                     if( !((*(neb++))->interior) ) {
                        core = 0;
                        break;
                     }
                  }
               }

/* If the current cell is core, check it is flagged as interior. */
               if( core ) {
                  if( !( cell->interior ) && astOK ) {
                     astError( AST__INTER, "astRegBaseMesh(%s): Core cell "
                               "not flagged as interior (internal programming "
                               "error).", status, astGetClass( this ) );
                     break;
                  }

/* If the current cell is not core, append its children to the end of the
   chain of cells at the next order. These child cells will be flagged as
   interior if the parent cell is interior. */
               } else {
                  AppendChildren( this, cell, order, cell_foot, status );
               }

/* Move on to the next cell. */
               cell = cell->prev;
            }

/* Delete all cells at the current order */
            cell = cell_foot[ order ];
            while( cell ) {
                prev_cell = cell->prev;
                (void) astFree( cell );
                cell = prev_cell;
            }

/* Delete all corners at the current order */
            corner = corner_foot;
            while( corner ) {
                prev_corner = corner->prev;
                (void) astFree( corner );
                corner = prev_corner;
            }

/* Ensure the Cell foot pointer is nullified for this order. */
            cell_foot[ order ] = NULL;
         }
      }

/* All cells are now at the maximum order and "core" cells have been
   removed (i.e. each remaining cell is either a boundary cell or
   adjacent to a boundary cell). Create the chain of Corners for the
   cells at this order.  Indicate that the chain should be sorted
   (primary key is Dec, secondary key is RA) and that isolated
   corners and cells should be labelled. */
      MakeCorners( this, maxorder, cell_foot[ maxorder ], &corner_foot,
                   1, 1, status );


#ifdef MESH_DEBUG
cell = cell_foot[ maxorder ];
while( cell ) {
   dump_cell( this, cell, maxorder );
   cell = cell->prev;
}

FILE *fd = fopen( "path.asc", "w" );
fprintf( fd, "# corner dist ndist\n" );
#endif



/* We now measure how far around the perimeter we need to go to reach
   each non-interior corner, starting from an arbitrary starting point.
   This information is needed by the astRegTrace method. The distance
   to each non-interior corner (in units of corners) is stored in the
   "dist" component of the Corner structure. These will have been
   initialised above to INT_MAX, indicating "no distance yet found".
   Initialise the distance from the start to zero and then loop
   until all non-interior corners have a distance. */
      dist = 0;
      while( astOK ) {

/* Find the first non-interior corner that has not yet been assigned a
   perimeter distance, leaving isolated corners for later. */
         corner = corner_foot;
         while( corner && ( corner->interior || corner->isolated || corner->dist != INT_MAX ) ) {
             corner = corner->prev;
         }

/* We are done if no such non-interior corner was found. */
         if( !corner ) break;

/* There could be several disjoint areas in the Moc, each having its own
   permimeter. The corner we have found above marks the start of such a
   perimeter. Loop until we arrive back at the starting corner. */
         old_corner = NULL;
         start = corner;
         prev_dist = INT_MAX;
         is_backtrack = 0;
         while( astOK  ) {

/* Store the distance (as a number of corners) along the perimeter from the
   start to the current corner. If the corner already has a distance
   (i.e. because it is the touching point between two otherwise disjoint
   regions), leave the existing distance unchanged. */
            if( ! is_backtrack ) {
               if( corner->dist == INT_MAX ) {
                  corner->dist = dist++;

/* The Moc may contain several disjoint regions. We mark the start of each such
   region with a negative "dist" value ( "dist" == 0 marks the start of
   the first disjoint region). */
                  if( !old_corner ) corner->dist = -corner->dist;

#ifdef MESH_DEBUG
fprintf( fd, "%p %d 0\n", corner, corner->dist );
#endif

               } else if( corner->dist2 == INT_MAX ) {
                  corner->dist2 = dist++;

#ifdef MESH_DEBUG
fprintf( fd, "%p %d 1\n", corner, corner->dist2 );
#endif

               } else {
                  astError( AST__INTER, "astRegBaseMesh(%s): Corner found "
                            "in more than 2 regions (internal programming error).",
                            status, astGetClass( this ) );
               }

/* Record which disjoint region we are searching in the corner to avoid
   entering a loop, except for the start point to which we must return. */
               if( old_corner ) {
                  corner->path_start = start;
                  corner->path_backtrack = old_corner;
                  corner->prev_dist_backtrack = prev_dist;
               }
               else {
                  corner->path_backtrack = NULL;
                  corner->prev_dist_backtrack = INT_MAX;
               }

               corner->path_wrong[0] = NULL;
               corner->path_wrong[1] = NULL;
               corner->path_wrong[2] = NULL;
               corner->path_wrong[3] = NULL;
            } else {
              prev_dist = corner->prev_dist_backtrack;
              is_backtrack = 0;
            }

/* Indicate we have not yet chosen the next corner on the path. */
            new_corner = NULL;

/* Since the current corner is not interior it can be used by at most 3
   cells. Save convenience pointers to them. These pointers are checked
   in the order "cells[0]", "cells[1]", "cells[2]" to see if an onward route can
   be found to a corner of the cell. If the corner is used by only one
   cell, it becomes "cells[0]". */
            if( corner->ncell == 1 ) {
               cells[0] = corner->cells[ 0 ];
               cells[1] = NULL;
               cells[2] = NULL;

/* If the corner is used by two cells, the cell that contains the old
   corner as well as the current corner becomes "cells[1]", and the other
   cell becomes "cells[0]". This gives priority to onward routes that go to
   the new cell ("cells[0]") rather than going back to the old cell. If
   there is no old corner (i.e. this is the start of a new disjoint
   region), the choice is arbitrary. */
            } else if( corner->ncell == 2 ) {
               cells[1] = corner->cells[ 0 ];
               if( cells[1]->bl == old_corner ||
                   cells[1]->tl == old_corner ||
                   cells[1]->tr == old_corner ||
                   cells[1]->br == old_corner ) {
                  cells[0] = corner->cells[ 1 ];
               } else {
                  cells[0] = cells[1];
                  cells[1] = corner->cells[ 1 ];
               }
               cells[2] = NULL;

/* If the corner is used by three cells, the cell that contains the old
   corner as well as the current corner becomes "cells[2]" (lowest priority),
   and the other two cells become "cells[0]" and "cells[1]". This gives priority
   to onward routes that do not go back to the old cell. If there is no
   old corner (i.e. this is the start of a new disjoint region), the choice
   is arbitrary. */
            } else if( corner->ncell == 3 ) {
               if( old_corner ) {
                  for( icell = 0; icell < 3; icell++ ) {
                     cells[2] = corner->cells[ icell ];
                     if( cells[2]->bl == old_corner ||
                         cells[2]->tl == old_corner ||
                         cells[2]->tr == old_corner ||
                         cells[2]->br == old_corner ) break;
                  }
                  if( icell == 3 ) {
                     astError( AST__INTER, "astRegBaseMesh(%s): Old corner "
                               "not found (internal programming error).",
                               status, astGetClass( this ) );
                     break;
                  }
               } else {
                  icell = 0;
                  cells[2] = corner->cells[ 0 ];
               }

/* Of the other two cells, prefer routes that continue to the cell that
   is diagonally opposite the cell containing the old corner. Assign the
   remaining two cells to "cells[0]" and "cells[1]", then swap them if cells[1]
   is diagonally opposite "cells[2]". */
               cells[0] = corner->cells[ ( icell + 1 ) % 3 ];
               cells[1] = corner->cells[ ( icell + 2 ) % 3 ];
               if( ( cells[2]->tr == corner && cells[1]->bl == corner ) ||
                   ( cells[2]->br == corner && cells[1]->tl == corner ) ||
                   ( cells[2]->bl == corner && cells[1]->tr == corner ) ||
                   ( cells[2]->tl == corner && cells[1]->br == corner ) ) {
                  cell = cells[0];
                  cells[0] = cells[1];
                  cells[1] = cell;
               }

/* The corner should never be used by more than 3 cells. */
            } else {
               astError( AST__INTER, "astRegBaseMesh(%s): Boundary corner "
                         "used by %d cells (internal programming error).",
                         status, astGetClass( this ), corner->ncell );
               break;
            }

/* Find the corner in each cell, starting with cells[0],
   and see if the neighbouring corner in the
   clockwise direction within that cell is a boundary point that has not yet
   been included in the path. If so, we use it as the next corner.

   The above may fail to find a suitable new corner if two disjoint
   regions touch at the new corner, since that corner will already
   have a distance assigned to it when it comes to be checked as part of
   tracing the second disjoint region. So perform two passes, on the
   second pass allowing the new corner to have a pre-assigned distance (i.e.
   to already have been used). This means we give priority to adjacent
   corners that have not already been used, but allow used corners to be
   re-used if necessary. */
            new_corner = NULL;
            for( i_try = 0; (i_try < 4) && astOK && ! new_corner; i_try ++ ) {
               for( i_pass = 0; (i_pass < 2) && ! new_corner; i_pass ++ ) {
                  for( icell = 0; (icell < 3) && ! new_corner; icell ++ ) {
                     cell = cells[icell];
                     if( ! cell ) {
                        continue;
                     }

                     if( corner == cell->bl && !cell->tl->interior ) {
                        new_corner = cell->tl;
                     } else if( corner == cell->tl && !cell->tr->interior ) {
                        new_corner = cell->tr;
                     } else if( corner == cell->tr && !cell->br->interior ) {
                        new_corner = cell->br;
                     } else if( corner == cell->br && !cell->bl->interior ) {
                        new_corner = cell->bl;
                     }

                     if( new_corner && (
                           ( new_corner->path_start == start ) ||
                           ( i_pass
                              ? ( new_corner->dist2 != INT_MAX )
                              : ( new_corner->dist != INT_MAX ) ) ||
                           ( new_corner == corner->path_wrong[0] ) ||
                           ( new_corner == corner->path_wrong[1] ) ||
                           ( new_corner == corner->path_wrong[2] ) ||
                           ( new_corner == corner->path_wrong[3] ) ) ) {
                        new_corner = NULL;
                     }

/* If both the original corner and the new corner are corners of one of the
   neighbouring cells, then the boundary cannot pass between them since the
   line between the two corners must be a border between the two cells. */
                     cell = cells[(icell + 1) % 3];
                     if( new_corner && cell ) {
                        if( new_corner == cell->tl ||
                            new_corner == cell->tr ||
                            new_corner == cell->br ||
                            new_corner == cell->bl ){
                           new_corner = NULL;
                        }
                     }
                     cell = cells[(icell + 2) % 3];
                     if( new_corner && cell ) {
                        if( new_corner == cell->tl ||
                            new_corner == cell->tr ||
                            new_corner == cell->br ||
                            new_corner == cell->bl ){
                           new_corner = NULL;
                        }
                     }
                  }
/* Check if we are drawing over an existing path.  When this happens
   the "dist" values at this corner and the previous one will
   be consecutive numbers.  If this happens break out of the
   i_pass loop to go to the next i_try. */
                  if( new_corner ) {
                     if( i_pass ) {
                        new_dist = new_corner->dist;
                        if( new_dist != INT_MAX ) {
                           if( prev_dist != INT_MAX ) {
                              if( (new_dist == ABS(prev_dist) + 1) || (prev_dist == ABS(new_dist) + 1) ) {
                                 corner->path_wrong[i_try] = new_corner;
                                 new_corner = NULL;
                                 break;
                              }
                           }
                        }
                        prev_dist = new_dist;
                     } else  {
                        prev_dist = INT_MAX;
                     }
                  }
               }
            }

/* If we have arrived back at the first corner, break out of the loop. */
            if( new_corner == start ) {
#ifdef MESH_DEBUG
fprintf( fd, "%p %d 2\n", new_corner, - new_corner->dist );
#endif
               break;
            }

/* Sanity check. Check the next corner selected above is OK. */
            if( astOK ) {
               if( !new_corner ) {
                  if( corner->path_backtrack ) {
/* We reached a dead end.  Mark the current corner as not part of the
   path from our start corner and begin again.  Need to clear the
   "dist" and "path_start" attributes for the attempted path.

   An example of a way in which this can happen is if we pass through
   a 1-corner linkage between two holes, thereby getting stuck in the second. */

#ifdef MESH_DEBUG
fprintf( fd, "%p %d -1\n", corner, -1 );
#endif

                     if( corner->dist2 == -- dist ) {
                        corner->dist2 = INT_MAX;
                     } else if( corner->dist == dist ) {
                        corner->dist = INT_MAX;
                     }

                     corner = corner->path_backtrack;
                     old_corner = corner->path_backtrack;

                     is_backtrack = 1;
                     continue;
                  }

                  astError( AST__INTER, "astRegBaseMesh(%s): Next perimeter "
                            "corner is undefined (internal programming error).",
                            status, astGetClass( this ) );
               } else if( new_corner->interior ) {
                  astError( AST__INTER, "astRegBaseMesh(%s): Next perimeter "
                            "corner is interior (internal programming error).",
                            status, astGetClass( this ) );
               }
            }

/* Record the previous corner, and move on to the next corner. */
            old_corner = corner;
            corner = new_corner;
         }
      }

/* Count the isolated cells which have not been drawn.  First
   clear the corner isolated marks so that we can mark only those
   which have not been drawn. */
      nisolated = 0;
      for( corner = corner_foot; corner; corner = corner->prev ) {
         if( !corner->interior ) {
            corner->isolated = 0;
         }
      }
#define CONSECUTIVE(a,b) ( \
   (ABS(a->dist) == ABS(b->dist) + 1) || \
   (ABS(b->dist) == ABS(a->dist) + 1) || \
   ((a->dist2 != INT_MAX) && ( \
      (a->dist2 == ABS(b->dist) + 1) || \
      (ABS(b->dist) == a->dist2 + 1) \
   )) || \
   ((b->dist2 != INT_MAX) && ( \
      (ABS(a->dist) == b->dist2 + 1) || \
      (b->dist2 == ABS(a->dist) + 1) \
   )) || \
   ((a->dist2 != INT_MAX) && (b->dist2 != INT_MAX) && ( \
      (a->dist2 == b->dist2 + 1) || \
      (b->dist2 == a->dist2 + 1) \
   )) )
      for( cell = cell_foot[ maxorder ]; cell; cell = cell->prev ) {
         if( cell->isolated ) {
            if( ( cell->tl->dist != INT_MAX ) &&
                  ( cell->tr->dist != INT_MAX ) &&
                  ( cell->br->dist != INT_MAX ) &&
                  ( cell->bl->dist != INT_MAX ) &&
                  CONSECUTIVE(cell->tl, cell->tr) &&
                  CONSECUTIVE(cell->tr, cell->br) &&
                  CONSECUTIVE(cell->br, cell->bl) &&
                  CONSECUTIVE(cell->bl, cell->tl) ) {
               cell->isolated = 0;
            } else {
               nisolated += 1;
               cell->tl->isolated = 1;
               cell->tr->isolated = 1;
               cell->br->isolated = 1;
               cell->bl->isolated = 1;
            }
         }
      }
#undef CONSECUTIVE

#ifdef MESH_DEBUG
corner = corner_foot;
while( corner ) {
   dump_corner( corner, maxorder );
   corner = corner->prev;
}
#endif

/* Create the returned PointSet and put the (ra,dec) values into it
   from each non-interior corner. First count the number of non-interior
   corners (npoint1) and the number of times a corner appears in a path
   (i.e. has a "dist" or "dist2" value, as npoint2). */
      if( astOK ){
         npoint1 = 0;
         npoint2 = 0;
         corner = corner_foot;
         while( corner ) {
            if( !(corner->interior) ) {
               npoint1++;
               if( corner->dist != INT_MAX ) {
                  npoint2++;
                  if( corner->dist2 != INT_MAX ) {
                     npoint2++;
                  }
               }
               else if( !corner->isolated ) {
                  astError( AST__INTER, "astRegBaseMesh(%s): Non-isolated exterior "
                            "cell was not assigned to a path (internal programming error).",
                            status, astGetClass( this ) );
                  break;
               }
            }
            corner = corner->prev;
         }
      }

/* Create the PointSet, and get pointers to its data arrays. */
      result = astPointSet( npoint1, 2, " ", status );
      ptr = astGetPoints( result );

/* Allocate an array to hold the indices within the returned PointSet in
   order of increasing perimeter distance.  We now include the extra points
   to allow for isolated corners which have not already been drawn. */
      npoint = npoint2 + (4 * nisolated);
      this->meshdist = astCalloc( npoint, sizeof( *(this->meshdist ) ) );

      if( astOK ) {
         pra = ptr[ 0 ];
         pdec = ptr[ 1 ];

/* Store the RA and Dec values at all non-interior corners, then delete
   the corners, but not until we have dealt with isolated corners
   as we well need to store the "icorner" numbers here temporarily.
   Also invert the "distance" values stored in the Corner
   structures to get an array that indexes the mesh in order of distance
   around the perimeter. Negative values in this array indicate breaks
   in the perimeter between separate disjoint regions. Count the number
   of disjoint regions. */
         ndis = 1;
         icorner = 0;
         for( corner = corner_foot; corner; corner = corner->prev ) {
            if( !corner->interior ) {
               *(pra++) = corner->ra;
               *(pdec++) = corner->dec;
               if( corner->dist != INT_MAX ) {

                  if( corner->dist >= 0 ) {
                     (this->meshdist)[ corner->dist ] = icorner;
                  } else {
                     (this->meshdist)[ -corner->dist ] = -(icorner);
                     ndis++;
                  }

                  if( corner->dist2 != INT_MAX ) {
                     (this->meshdist)[ corner->dist2 ] = icorner;
                  }
               }
               corner->icorner = icorner;
               icorner++;
            }
         }
         for( cell = cell_foot[ maxorder ]; cell; cell = cell->prev ) {
            if( cell->isolated ) {
               ndis++;
#ifdef MESH_DEBUG
fprintf( fd, "%p %d 3\n", cell->tl, - dist );
#endif
               (this->meshdist)[ dist ++ ] = - cell->tl->icorner;
#ifdef MESH_DEBUG
fprintf( fd, "%p %d 3\n", cell->tr, dist );
#endif
               (this->meshdist)[ dist ++ ] = cell->tr->icorner;
#ifdef MESH_DEBUG
fprintf( fd, "%p %d 3\n", cell->br, dist );
#endif
               (this->meshdist)[ dist ++ ] = cell->br->icorner;
#ifdef MESH_DEBUG
fprintf( fd, "%p %d 3\n", cell->bl, dist );
fprintf( fd, "%p %d 2\n", cell->tl, dist - 3 );
#endif
               (this->meshdist)[ dist ++ ] = cell->bl->icorner;
            }
         }

/* Free the resources used by the curners. */
         corner = corner_foot;
         while( corner ) {
            prev_corner = corner->prev;
            (void) astFree( corner );
            corner = prev_corner;
         }

#ifdef MESH_DEBUG
fclose( fd );

fd = fopen( "meshdist.asc", "w" );
fprintf( fd, "# i icorner\n" );
for( i = 0; i < npoint; i ++ ) {
   fprintf( fd, "%d %d\n", i, (this->meshdist)[i] );
}
fclose( fd );
#endif

         if( icorner != npoint1 && astOK ) {
            astError( AST__INTER, "astRegBaseMesh(%s): PointSet "
                      "array has wrong length (internal programming error).",
                      status, astGetClass( this ) );
         }

         if( dist != npoint && astOK ) {
            astError( AST__INTER, "astRegBaseMesh(%s): Initial mesh distance "
                      "array has wrong length (internal programming error).",
                      status, astGetClass( this ) );
         }

/* Store it in the parent Region structure for future use. */
         this->basemesh = astClone( result );
      }

/* Add an extra point into the meshdist array at the end of each disjoint
   region. This extra point is set to be a copy of the first point in the
   same disjoint region, and causes each region to be closed (last point
   joined to first point). */
      this->mdlen = npoint + ndis;
      newdist = astCalloc( this->mdlen, sizeof( *newdist ) );
      if( astOK ) {
         j = 0;
         dstart = (this->meshdist)[ 0 ];

/* Loop round each point in the existing meshdist array. */
         for( i = 0; i < npoint; i++ ) {

/* If the meshdist value is negative, insert a copy of the meshdist value
   from the start of the current disjoint region. Then record the
   distance at the start of the new disjoint region, negating it to make
   it positive. */
            if( (this->meshdist)[ i ] < 0 ) {
               newdist[ j++ ] = dstart;
               dstart = -(this->meshdist)[ i ];
            }

/* Copy the current meshdist value to the new array. */
            newdist[ j++ ] = (this->meshdist)[ i ];
         }

/* Finish with a copy of the distance at the start of the final disjoint
   region. */
         newdist[ j++ ] = dstart;

/* Sanity check. */
         if( j != this->mdlen && astOK ) {
            astError( AST__INTER, "astRegBaseMesh(%s): Mesh distance "
                      "array has wrong length (internal programming error).",
                      status, astGetClass( this ) );
         }

/* Free the original meshdist array and use the new one instead. */
         (void) astFree( this->meshdist );
         this->meshdist = newdist;
      }

/* Free the remaining cells. */
      cell = cell_foot[ maxorder ];
      while( cell ) {
          prev_cell = cell->prev;
          (void) astFree( cell );
          cell = prev_cell;
      }
   }

/* Annul the result if an error has occurred. */
   if( !astOK ) result = astAnnul( result );

/* Return a pointer to the output PointSet. */
   return result;
}

static int RegPins( AstRegion *this_region, AstPointSet *pset, AstRegion *unc,
                    int **mask, int *status ){
/*
*  Name:
*     RegPins

*  Purpose:
*     Check if a set of points fall on the boundary of a given Moc.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int RegPins( AstRegion *this, AstPointSet *pset, AstRegion *unc,
*                  int **mask, int *status ){

*  Class Membership:
*     Moc member function (over-rides the astRegPins protected
*     method inherited from the Region class).

*  Description:
*     This function returns a flag indicating if the supplied set of
*     points all fall on the boundary of the given Moc.
*
*     Some tolerance is allowed, as specified by the resolution of the Moc,
*     and the supplied uncertainty Region "unc" which describes the
*     uncertainty of the supplied points.

*  Parameters:
*     this
*        Pointer to the Moc.
*     pset
*        Pointer to the PointSet. The points are assumed to refer to the
*        base Frame of the FrameSet encapsulated by "this" (always ICRS
*        for a Moc)
*     unc
*        Pointer to a Region representing the uncertainties in the points
*        given by "pset". The Region is assumed to represent the base Frame
*        of the FrameSet encapsulated by "this". Zero uncertainity is assumed
*        if NULL is supplied.
*     mask
*        Pointer to location at which to return a pointer to a newly
*        allocated dynamic array of ints. The number of elements in this
*        array is equal to the value of the Npoint attribute of "pset".
*        Each element in the returned array is set to 1 if the
*        corresponding position in "pset" is on the boundary of the Region
*        and is set to zero otherwise. A NULL value may be supplied
*        in which case no array is created. If created, the array should
*        be freed using astFree when no longer needed.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     Non-zero if the points all fall on the boundary of the given
*     Region, to within the tolerance specified. Zero otherwise.

*/

/* Local variables: */
   AstMoc *this;
   AstPointSet *mesh;
   astDECLARE_GLOBALS
   double **ptr_mesh;
   double **ptr_pins;
   double *pdec_mesh2;
   double *pdec_mesh;
   double *pra_mesh;
   double *pra_mesh2;
   double *safe;
   double cosdec;
   double dec_high;
   double dec_low;
   double dec_pin;
   double dra;
   double drad;
   double l1;
   double l2;
   double lbnd_unc[ 2 ];
   double ra_high;
   double ra_low;
   double ra_pin;
   double ubnd_unc[ 2 ];
   int *index;
   int *pi;
   int imesh2;
   int imesh;
   int ipin;
   int len_mesh;
   int len_pins;
   int on;
   int result;

/* Initialise */
   result = 0;
   if( mask ) *mask = NULL;

/* Check the inherited status. */
   if( !astOK ) return result;

/* Get a pointer to the thread specific global data structure. */
   astGET_GLOBALS(this_region);

/* Get a pointer to the Moc structure. */
   this = (AstMoc *) this_region;

/* Check the supplied PointSet has the 2 axis values per point. */
   if( astGetNcoord( pset ) != 2 && astOK ) {
      astError( AST__INTER, "astRegPins(%s): Illegal number of axis "
                "values per point (%d) in the supplied PointSet - should be "
                "2 (internal AST programming error).", status, astGetClass( this ),
                astGetNcoord( pset ) );
   }

/* Get the number of axes in the uncertainty Region and check it is the
   same as above. */
   if( unc && astGetNaxes( unc ) != 2 && astOK ) {
      astError( AST__INTER, "astRegPins(%s): Illegal number of axes "
                "(%d) in the supplied uncertainty Region - should be 2 "
                "(internal AST programming error).", status,
                astGetClass( this ), astGetNaxes( unc ) );
   }

/* Get the centre of the region in the base Frame. We use this as a "safe"
   interior point within the region. */
   safe = astRegCentre( this, NULL, NULL, 0, AST__BASE );

/* We now find the maximum distance on each axis that a point can be from the
   boundary of the Moc for it still to be considered to be on the boundary.
   First get the resolution of the Moc, in radians. */
   l1 = AST__DD2R*OrderToRes( astGetMaxOrder( this ) )/3600.0;

/* Get the Region which defines the uncertainty of the supplied points and
   get its bounding box. First re-centre the uncertainty at the interior
   position to avoid problems from uncertainties that straddle a discontinuity. */
   if( unc ) {
      if( safe ) astRegCentre( unc, safe, NULL, 0, AST__CURRENT );
      astGetRegionBounds( unc, lbnd_unc, ubnd_unc );

/* Find the geodesic length of the diagonal of this bounding box. */
      l2 = astDistance( unc, lbnd_unc, ubnd_unc );

/* Use a zero sized box "unc" if no box was supplied. */
   } else {
      l2 = 0.0;
   }

/* The required border width is the total diagonal of the two bounding
   boxes. */
   drad = l1 + l2;

/* Get a mesh of points on the boundary of the Moc. The mesh is sorted into
   increasing Dec (values with equal Dec are sorted into increasing RA).
   All RA values are in the range [0,2PI[. */
   mesh = astRegBaseMesh( this );
   ptr_mesh = astGetPoints( mesh );
   len_mesh = astGetNpoint( mesh );

/* Get pointers to the (ra,dec) values at all pis, and the number of
   pins. */
   ptr_pins = astGetPoints( pset );
   len_pins = astGetNpoint( pset );

/* If a mask is required, allocate it now, initialising it to all zeros. */
   if( mask ) *mask = astCalloc( len_pins, sizeof(**mask) );

/* Sort the supplied PointSet in the same way. Use an index to avoid
   modifying the supplied PointSet. */
   index = astCalloc( len_pins, sizeof( *index ) );
   if( astOK ) {
      Comp_Decra_Ptr1 = ptr_pins[ 0 ];
      Comp_Decra_Ptr2 = ptr_pins[ 1 ];
      pi = index;
      for( ipin = 0; ipin < len_pins; ipin++ ) *(pi++) = ipin;
      qsort( index, len_pins, sizeof(*index), Comp_decra );

/* Initialise pointers to the first point in the mesh, and its index. */
      pra_mesh = ptr_mesh[ 0 ];
      pdec_mesh = ptr_mesh[ 1 ];
      imesh = 0;

/* For the moment, assume all pins are on the boundary. */
      result = 1;

/* Now loop through the sorted pins. */
      pi = index;
      for( ipin = 0; ipin < len_pins; ipin++,pi++ ) {
         ra_pin = ptr_pins[ 0 ][ *pi ];
         dec_pin = ptr_pins[ 1 ][ *pi ];

/* Get the bounds of the box in which a mesh point must fall for the pin
   to be on the boundary. */
         cosdec= cos( dec_pin );
         if( cosdec > 0.0 ) {
            dra = drad/cos( dec_pin );
            ra_low = ra_pin - dra;
            ra_high = ra_pin + dra;
         } else {
            ra_low = -DBL_MAX;
            ra_high = DBL_MAX;
         }
         dec_low = dec_pin - drad;
         dec_high = dec_pin + drad;

/* Move forward through the mesh until a mesh point is found that has a
   Dec value larger than or equal to the lower Dec limit for the current
   pin. */
         for( ; imesh < len_mesh; imesh++,pra_mesh++,pdec_mesh++ ) {
            if( *pdec_mesh >= dec_low ) break;
         }

/* If no such mesh point is found, the current pin and all subsequent
   pins in the sorted list do not fall on the boundary. So we can break
   out of the pin loop. */
         if( imesh == len_mesh ) {
            result = 0;
            break;
         }

/* Move forward through the mesh until a mesh point is found that has a
   RA value within the RA limits for the current pin, or the upper Dec
   limit is exceeded. Modify each mesh RA value so that it is within
   [-PI,+PI[ of the pin's RA before checking if it is within the limits.
   If such a mesh point is found, the pin is on the boundary. */
         pra_mesh2 = pra_mesh;
         pdec_mesh2 = pdec_mesh;
         imesh2 = imesh;
         on = 0;
         for( ; imesh2 < len_mesh; imesh2++,pra_mesh2++,pdec_mesh2++ ) {
            if( *pdec_mesh2 > dec_high ) break;

            dra = *pra_mesh2 - ra_pin;
            if( fabs( dra ) > 1.0E6 ) dra = fmod( dra, 2*AST__DPI );
            while( dra >= AST__DPI ) dra -= 2*AST__DPI;
            while( dra < -AST__DPI ) dra += 2*AST__DPI;
            dra += ra_pin;

            if( dra >= ra_low && dra <= ra_high ) {
               on = 1;
               break;
            }
         }

/* If a suitable mesh point was found and a mask is being created, flag
   that the pin is on the boundary and continue to check further pins.
   The pins are taken in sorted order, so the flag goes at the pin's own
   index. */
         if( on ) {
            if( mask ) (*mask)[ *pi ] = 1;

/* If no suitable mesh point was found, the current pin does not fall on
   the boundary but later ones may do. We can break out of the pin loop
   unless a mask is being created, in which case we need to continue to
   check later pins. */
         } else {
            result = 0;
            if( !mask ) break;
         }
      }
   }

/* Free resources */
   mesh = astAnnul( mesh );
   index = astFree( index );
   safe = astFree( safe );

/* If an error has occurred, return zero. */
   if( !astOK ) {
      result = 0;
      if( mask ) *mask = astFree( *mask );
   }

/* Return the result. */
   return result;
}

static int RegTrace( AstRegion *this_region, int n, double *dist, double **ptr,
                     int *status ){
/*
*  Name:
*     RegTrace

*  Purpose:
*     Return requested positions on the boundary of a 2D Region.

*  Type:
*     Private function.

*  Synopsis:
*     #include "region.h"
*     int astRegTrace( AstRegion *this, int n, double *dist, double **ptr );

*  Class Membership:
*     Moc member function (overrides the astRegTrace method inherited from
*     the parent Region class).

*  Description:
*     This function returns positions on the boundary of the supplied
*     Region, if possible. The required positions are indicated by a
*     supplied list of scalar parameter values in the range zero to one.
*     Zero corresponds to some arbitrary starting point on the boundary,
*     and one corresponds to the end (which for a closed region will be
*     the same place as the start).

*  Parameters:
*     this
*        Pointer to the Region.
*     n
*        The number of positions to return. If this is zero, the function
*        returns without action (but the returned function value still
*        indicates if the method is supported or not).
*     dist
*        Pointer to an array of "n" scalar parameter values in the range
*        0 to 1.0.
*     ptr
*        A pointer to an array of pointers. The number of elements in
*        this array should equal tthe number of axes in the Frame spanned
*        by the Region. Each element of the array should be a pointer to
*        an array of "n" doubles, in which to return the "n" values for
*        the corresponding axis. The contents of the arrays are unchanged
*        if the supplied Region belongs to a class that does not
*        implement this method.

*  Returned Value:
*     Non-zero if the astRegTrace method is implemented by the class
*     of Region supplied, and zero if not.

*/

/* Local Variables; */
   AstMapping *map;
   AstMoc *this;
   AstPointSet *mesh;
   AstPointSet *bpset;
   AstPointSet *cpset;
   double **bptr;
   double **ptr_mesh;
   double whi;
   double wlo;
   double x;
   int i;
   int imesh;
   int imesh_lo;
   int imesh_hi;
   int jhi;
   int jlo;
   int len_mesh;
   int ncur;

/* Check inherited status. */
   if( ! astOK ) return 0;

/* Get a pointer to the Moc structure. */
   this = (AstMoc *) this_region;

/* Check we have some points to find. */
   if( n > 0 ) {

/* Determine whether the current frame is different from the base frame,
   in which case it will be necessary to transform the points returned
   by astRegBaseMesh. */
      map = astGetMapping( this_region->frameset, AST__BASE, AST__CURRENT );

      if( astIsAUnitMap( map ) ) {
         bpset = NULL;
         bptr = ptr;
         ncur = 2;

      } else {
         bpset = astPointSet( n, 2, " ", status );
         bptr = astGetPoints( bpset );
         ncur = astGetNout( map );
      }

/* Get a mesh of points on the boundary of the Moc. The mesh is sorted into
   increasing Dec (values with equal Dec are sorted into increasing RA).
   All RA values are in the range [0,2PI[. */
      mesh = astRegBaseMesh( this );
      ptr_mesh = astGetPoints( mesh );
      len_mesh = this->mdlen;  /* Length of this->meshdist array */
      if( astOK ) {

/* Another array is created at the same time as the above mesh, which
   holds indices into the mesh array. These index values are sorted
   so that the corresponding mesh positions move monotonically around
   the perimeter of the MOC. We use this array to find the required
   positions. Do each required distance in turn. */
         for( i = 0; i < n; i++ ) {

/* Scale the supplied distance (in the range 0 -> 1) into the range 0
   -> len_mesh-1. Do linear interpolation between adjacent points. A Moc
   may contain several disjoint regions. If so, the first point in the
   second and each subsequent region is indicated by a negative value in
   the "meshdist" array. Return bad values for positions between the
   start of each such regioon and the end of the previous. This tells the
   curve plotting algorithm in the Plot class to introduce a break, rather
   than connecting the two regions with a straight line. The
   "this->meshdist" converts distance values into indices into the mesh. */
            x = dist[ i ]*( len_mesh - 1 );
            jlo = (int)( x );
            jhi = jlo + 1;
            whi = x - jlo;
            wlo = 1.0 - whi;

            if( jlo < 0 ) {
               imesh =  (this->meshdist)[ 0 ];
               bptr[ 0 ][ i ] = ptr_mesh[ 0 ][ imesh ];
               bptr[ 1 ][ i ] = ptr_mesh[ 1 ][ imesh ];

            } else if( jhi >= len_mesh ) {
               imesh =  (this->meshdist)[ len_mesh - 1 ];
               bptr[ 0 ][ i ] = ptr_mesh[ 0 ][ imesh ];
               bptr[ 1 ][ i ] = ptr_mesh[ 1 ][ imesh ];

            } else {
               imesh_hi = (this->meshdist)[ jhi ];
               if( imesh_hi < 0 ) {
                  bptr[ 0 ][ i ] = AST__BAD;
                  bptr[ 1 ][ i ] = AST__BAD;
               } else {
                  imesh_lo = (this->meshdist)[ jlo ];
                  if( imesh_lo < 0 ) imesh_lo = -imesh_lo;

                  bptr[ 0 ][ i ] = wlo*ptr_mesh[ 0 ][ imesh_lo ] +
                                   whi*ptr_mesh[ 0 ][ imesh_hi ];
                  bptr[ 1 ][ i ] = wlo*ptr_mesh[ 1 ][ imesh_lo ] +
                                   whi*ptr_mesh[ 1 ][ imesh_hi ];
               }
            }
         }

/* Transform the base frame coordinates into the current frame. */
         if( bpset ) {
            cpset = astPointSet( n, ncur, " ", status );
            astSetPoints( cpset, ptr );

            (void) astTransform( map, bpset, 1, cpset );

            cpset = astAnnul( cpset );
         }
      }

/* Free resources. */
      mesh = astAnnul( mesh );

      if( bpset ) {
         bpset = astAnnul( bpset );
      }

      map = astAnnul( map );
   }

/* Return the result. */
   return 1;
}

static int ResToOrder( double res ){
/*
*  Name:
*     ResToOrder

*  Purpose:
*     Get the HEALPix order for a given resolution.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int ResToOrder( double res )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns the HEALPix order that gives a resolution
*     closest to the supplied resolution.

*  Parameters:
*     res
*        The resolution, in arc-seconds.

*  Returned Value:
*     The HEALPix order.
*/

/* Check the supplied value. */
   if ( res <= 0.0 ) return 0;

/* The inverse of OrderToRes. */
   return (int)( 0.5 + log( 211076.29/res )/0.6931472 );
}


static void SetAttrib( AstObject *this_object, const char *setting, int *status ) {
/*
*  Name:
*     SetAttrib

*  Purpose:
*     Set an attribute value for a Moc.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void SetAttrib( AstObject *this, const char *setting, int *status )

*  Class Membership:
*     Moc member function (extends the astSetAttrib method inherited from
*     the Region class).

*  Description:
*     This function assigns an attribute value for a Moc, the attribute
*     and its value being specified by means of a string of the form:
*
*        "attribute= value "
*
*     Here, "attribute" specifies the attribute name and should be in lower
*     case with no white space present. The value to the right of the "="
*     should be a suitable textual representation of the value to be assigned
*     and this will be interpreted according to the attribute's data type.
*     White space surrounding the value is only significant for string
*     attributes.

*  Parameters:
*     this
*        Pointer to the Moc.
*     setting
*        Pointer to a null terminated string specifying the new attribute
*        value.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     void
*/

/* Local Vaiables: */
   AstMoc *this;                 /* Pointer to the Moc structure */
   double dval;                  /* Floating point attribute value */
   int ival;                     /* Integer attribute value */
   int len;                      /* Length of setting string */
   int nc;                       /* Number of characters read by astSscanf */

/* Check the global error status. */
   if ( !astOK ) return;

/* Obtain a pointer to the Moc structure. */
   this = (AstMoc *) this_object;

/* Obtain the length of the setting string. */
   len = strlen( setting );

/* Test for each recognised attribute in turn, using "astSscanf" to parse the
   setting string and extract the attribute value (or an offset to it in the
   case of string values). In each case, use the value set in "nc" to check
   that the entire string was matched. Once a value has been obtained, use the
   appropriate method to set it. */

/* MaxOrder. */
/* --------- */
   if ( nc = 0,
               ( 1 == astSscanf( setting, "maxorder= %d %n", &ival, &nc ) )
               && ( nc >= len ) ) {
      if( astTestMaxOrder( this ) ) {
         astError( AST__NOWRT, "astSet: The setting \"%s\" is invalid for a %s.",
                   status, setting, astGetClass( this ) );
         astError( AST__NOWRT, "The previously set \"MaxOrder\" value cannot "
                   "be changed." , status );
      } else {
         astSetMaxOrder( this, ival );
      }

/* MaxRes. */
/* ------- */
   } else if ( nc = 0,
               ( 1 == astSscanf( setting, "maxres= %lg %n", &dval, &nc ) )
               && ( nc >= len ) ) {
      if( astTestMaxOrder( this ) ) {
         astError( AST__NOWRT, "astSet: The setting \"%s\" is invalid for a %s.",
                   status, setting, astGetClass( this ) );
         astError( AST__NOWRT, "The previously set \"MaxRes\" value cannot "
                   "be changed." , status );
      } else {
         ival = ResToOrder( dval );
         astSetMaxOrder( this, ival );
      }

/* MinOrder. */
/* --------- */
   } else if ( nc = 0,
               ( 1 == astSscanf( setting, "minorder= %d %n", &ival, &nc ) )
               && ( nc >= len ) ) {
      astSetMinOrder( this, ival );

/* MinRes. */
/* ------- */
   } else if ( nc = 0,
               ( 1 == astSscanf( setting, "minres= %lg %n", &dval, &nc ) )
               && ( nc >= len ) ) {
      ival = ResToOrder( dval );
      astSetMinOrder( this, ival );

/* Define a macro to see if the setting string matches any of the
   read-only attributes of this class. */
#define MATCH(attrib) \
        ( nc = 0, ( 0 == astSscanf( setting, attrib "=%*[^\n]%n", &nc ) ) && \
                  ( nc >= len ) )

/* If the attribute was not recognised, use this macro to report an error
   if a read-only attribute has been specified. */
   } else if ( MATCH( "moctype" ) ||
               MATCH( "moclength" ) ||
               MATCH( "mocarea" ) ){
      astError( AST__NOWRT, "astSet: The setting \"%s\" is invalid for a %s.", status,
                setting, astGetClass( this ) );
      astError( AST__NOWRT, "This is a read-only attribute." , status);

/* If the attribute is still not recognised, pass it on to the parent
   method for further interpretation. */
   } else {
      (*parent_setattrib)( this_object, setting, status );
   }

/* Undefine macros local to this function. */
#undef MATCH
}

static void SetMaxOrder( AstMoc *this, int value, int *status ){
/*
*
*  Name:
*     SetMaxOrder

*  Purpose:
*     Set the value for the MaxOrder attribute

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void SetMaxOrder( AstMoc *this, int value, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     Sets the value of the MaxOrder attribute.

*  Parameters:
*     this
*        The Moc.
*     value
*        The new attribute value.
*     status
*        Pointer to the inherited status variable.

*/

/* Check the global error status. */
   if ( !astOK ) return;

/* If out of bounds, report an error. Otherwise, store the supplied value. */
   if( value < 0 || value > AST__MXORDHPX ) {
      astError( AST__INVAR, "astSetMaxOrder(%s): Invalid value "
                "(%d) supplied for parameter 'MaxOrder'.", status,
                astGetClass(this), value );
   } else {
      this->maxorder = value;
   }

/* Clear the cached information stored in the Moc structure so that it is
   re-calculated when next needed. */
   ClearCache( this, status );
}

static void Sink1( void *data, size_t nc, const char *buf, int *status ){
/*
*  Name:
*     Sink1

*  Purpose:
*     A sink function for use with astGetMocText

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void Sink1( void *data, size_t nc, const char *buf, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function accumulates the length of the strings written out by
*     astGetMocText, but does not actually write the strings out anywhere.

*  Parameters:
*     data
*        Pointer to an arbitrary structure used to communicate with the
*        code that is calling astGetMocText.
*     nc
*        The number of character to be written out from "buf".
*     buf
*        A buffer holding the characters to be written out.
*     status
*        Pointer to the inherited status variable.

*/
   if( data ) *((size_t *) data) += nc;
}

static void Sink2( void *data, size_t nc, const char *buf, int *status ){
/*
*  Name:
*     Sink2

*  Purpose:
*     A sink function for use with astGetMocText

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void Sink2( void *data, size_t nc, const char *buf, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function appends the supplied strings to the string pointed to
*     by the supplied data structure, reporting an error if the string is
*     too small.

*  Parameters:
*     data
*        Pointer to an arbitrary structure used to communicate with the
*        code that is calling astGetMocText.
*     nc
*        The number of character to be written out from "buf".
*     buf
*        A buffer holding the characters to be written out.
*     status
*        Pointer to the inherited status variable.

*/
   if( !astOK ) return;

   SinkData *data2 = (SinkData *) data;

   if( nc > data2->mxsize ) {
      astError( AST__SMBUF, "astGetMocString(Moc): The supplied string "
                "buffer is too small.", status );
   } else {
      memcpy( data2->string, buf, nc );
      data2->string += nc;
      data2->mxsize -= nc;
   }
}

static const char *Source1( void *data, size_t *nc, int *status ){
/*
*  Name:
*     Source1

*  Purpose:
*     A source function for use with astAddMocText

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     const char *Source1( void *data, size_t *nc, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns a pointer to the next set of characters to be
*     added into the Moc by astAddMocText, together with the number of
*     characters in the set.

*  Parameters:
*     data
*        Pointer to an arbitrary structure used to communicate with the
*        code that is calling astAddMocText.
*     nc
*        Returned holding the number of character to be added into the Moc.
*     status
*        Pointer to the inherited status variable.

*  Returned Value:
*     A pointer to the characters to be added into the Moc, or NULL if no
*     more characters remain to be added or an error has occurred.

*/

   SourceData *data2 = (SourceData *) data;
   const char *result = NULL;
   *nc = 0;

   if( !astOK || ! data ) return result;

   result = data2->string;
   *nc = data2->mxsize;

   data2->string = NULL;
   data2->mxsize = 0;

   return result;
}

static int TestAttrib( AstObject *this_object, const char *attrib, int *status ) {
/*
*  Name:
*     TestAttrib

*  Purpose:
*     Test if a specified attribute value is set for a Moc.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int TestAttrib( AstObject *this, const char *attrib, int *status )

*  Class Membership:
*     Moc member function (over-rides the astTestAttrib protected
*     method inherited from the Region class).

*  Description:
*     This function returns a boolean result (0 or 1) to indicate whether
*     a value has been set for one of a Moc's attributes.

*  Parameters:
*     this
*        Pointer to the Moc.
*     attrib
*        Pointer to a null terminated string specifying the attribute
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
   AstMoc *this;             /* Pointer to the Moc structure */
   int result;                   /* Result value to return */

/* Initialise. */
   result = 0;

/* Check the global error status. */
   if ( !astOK ) return result;

/* Obtain a pointer to the Moc structure. */
   this = (AstMoc *) this_object;

/* Check the attribute name and test the appropriate attribute. */

/* MaxOrder. */
/* --------- */
   if ( !strcmp( attrib, "maxorder" ) ) {
      result = astTestMaxOrder( this );

/* MaxRes. */
/* ------- */
   } else if ( !strcmp( attrib, "maxres" ) ) {
      result = astTestMaxOrder( this );

/* MinOrder. */
/* --------- */
   } else if ( !strcmp( attrib, "minorder" ) ) {
      result = astTestMinOrder( this );

/* MinRes. */
/* ------- */
   } else if ( !strcmp( attrib, "minres" ) ) {
      result = astTestMinOrder( this );

/* If the name is not recognised, test if it matches any of the
   read-only attributes of this class. If it does, then return
   zero. */
   } else if ( !strcmp( attrib, "moctype" ) ||
               !strcmp( attrib, "moclength" ) ||
               !strcmp( attrib, "mocarea" ) ) {
      result = 0;

/* If the attribute is still not recognised, pass it on to the parent
   method for further interpretation. */
   } else {
      result = (*parent_testattrib)( this_object, attrib, status );
   }

/* Return the result, */
   return result;
}

static int TestCell( AstMoc *this, int order, int64_t npix, int parent,
                     int *status ) {
/*
*++
*  Name:
c     astTestCell
f     AST_TESTCELL

*  Purpose:
*     Tests if a single HEALPix cell is included in a Moc.

*  Type:
*     Public virtual function.

*  Synopsis:
c     #include "moc.h"
c     void astTestCell( AstMoc *this, int order, int64_t npix, int parent )
f     RESULT = AST_TESTCELL( THIS, ORDER, NPIX, PARENT, STATUS )

*  Class Membership:
*     Moc method.

*  Description:
*     This function returns
c     a non-zero value
f     .TRUE.
*     if the Moc includes the specified cell.

*  Parameters:
c     this
f     THIS = INTEGER (Given)
*        Pointer to the Moc to be modified.
c     order
f     ORDER = INTEGER (Given)
*        The HEALPix order of the cell to test.
c        Zero
f        .FALSE.
*        is returned if this is higher than the maximum order allowed in
*        the Moc (as given by its MaxOrder attribute).
c     npix
f     NPIX = INTEGER*8 (Given)
*        The "npix" value identifying the cell to test (see the MOC
*        recommendation for more details).
c     parent
f     PARENT = LOGICAL (Given)
*        Indicates the value to return if the tested cell is not included
*        at the specified order, but a parent cell (at a lower order) is
*        included.
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*  Returned Value:
c     astTestCell()
c        One if the specified cell is included in the Moc at the
c        specified order, of (if "parent" is non-zero) a parent cell is
c        included in the Moc. Zero otherwise.
f     AST_TESTCELL = LOGICAL
f        .TRUE. if the specified cell is included in the Moc at the
f        specified order, of (if PARENT is non-zero) a parent cell is
f        included in the Moc. .FALSE. otherwise.

*--
*/

/* Local Variables: */
   int irange;
   int maxorder;
   int shift;
   int64_t *pr;
   int64_t ihigh;
   int64_t ilow;
   int result;

/* Initialise */
   result = 0;

/* Check the global error status. */
   if ( !astOK ) return 0;

/* Validate */
   if( order < 0 || order > AST__MXORDHPX ) {
      astError( AST__INVAR, "astTestCell(%s): Invalid value (%d) "
                "supplied for parameter 'order' - must be no greater "
                "than %d.", status, astGetClass( this ), order,
                AST__MXORDHPX );

   } else if( npix < 0 || npix > MaxNpix( order ) ) {
      astError( AST__INVAR, "astTestCell(%s): Invalid value (%" PRId64 ") "
                "supplied for parameter 'npix' - must be greater "
                "than 0 and less than %" PRId64 ".", status, astGetClass( this ),
                npix, MaxNpix( order ) + 1 );
   }

/* If the specified order is greater than the MaxOrder attribute, return
   zero. */
   maxorder = astGetMaxOrder( this );
   if( order <= maxorder && astOK ) {

/* Get the upper and lower bounds of the range of cells at MaxOrder
   that corresponds to the specified cell. */
      shift = 2*( maxorder - order );
      ilow = ( npix << shift );
      ihigh = ( (npix + 1 ) << shift ) - 1;

/* See if this range of cells is included in the Moc. */
      pr = this->range;
      for( irange = 0; irange < this->nrange; irange++, pr += 2 ) {
         if( pr[ 0 ] <= ilow && pr[ 1 ] >= ihigh ) {
            result = 1;
            break;
         }
      }

/* If it is included, it may be that the entire parent cell is included.
   We should return non-zero for this only if "parent" is non-zero. So
   if parent is zero, check that the entire parent is NOT included in
   the MOC. */
      if( result && !parent ) {

/* Get the npix value for the immediate parent cell at order (order-1). */
         npix = ( npix >> 2 );

/* Get the upper and lower bounds of the range of cells at MaxOrder
   that corresponds to the immediate parent cell. */
         shift += 2;
         ilow = ( npix << shift );
         ihigh = ( (npix + 1 ) << shift ) - 1;

/* See if this range of cells is included in the Moc. If so return zero. */
         pr = this->range;
         for( irange = 0; irange < this->nrange; irange++, pr += 2 ) {
            if( pr[ 0 ] <= ilow && pr[ 1 ] >= ihigh ) {
               result = 0;
               break;
            }
         }
      }
   }

/* Return the result. */
   return result;
}



#define MAKE_TESTOP(test) \
\
/* First handle cases where a bad value is defined. */ \
   if( bad ) { \
\
/* Loop round all positions to be tested. */ \
      for( ipos = 0; ipos < npos; ipos++,px++,py++) { \
         inside[ ipos ] = 0; \
\
/* Get the 1-based grid indices of the pixel containing the position. */ \
         if( *px != AST__BAD && *py != AST__BAD ) { \
            ix = (AstDim)round( *px ); \
            iy = (AstDim)round( *py ); \
\
/* Check that the position is within the array. */ \
            if( ix > 0 && ix <= nx && \
                iy > 0 && iy <= ny ){ \
\
/* Get the vector index of the required array element. */ \
               ii = ( ix - 1 ) + ( iy - 1 )*nx; \
\
/* If it passes the selection test, set the returned flag to zero. */ \
               inside[ ipos ] = ( p[ii] != *bad && (test) ); \
            } \
         } \
      } \
\
/* Now handle cases where no bad value is defined. */ \
   } else { \
\
/* Loop round all positions to be tested. */ \
      for( ipos = 0; ipos < npos; ipos++,px++,py++ ) { \
         inside[ ipos ] = 0; \
\
/* Get the 1-based grid indices of the pixel containing the position. */ \
         if( *px != AST__BAD && *py != AST__BAD ) { \
            ix = (AstDim)round( *px ); \
            iy = (AstDim)round( *py ); \
\
/* Check that the position is within the array. */ \
            if( ix > 0 && ix <= nx && \
                iy > 0 && iy <= ny ){ \
\
/* Get the vector index of the required array element. */ \
               ii = ( ix - 1 ) + ( iy - 1 )*nx; \
\
/* If it passes the selection test, set the returned flag to zero. */ \
               inside[ ipos ] = ( test ); \
            } \
         } \
      } \
   }

#define MAKE_TESTTYPE(Xtype) \
\
   const Xtype *p = (Xtype *) pixelmask->data; \
   Xtype *v = (Xtype *) pixelmask->value; \
   Xtype *bad = (Xtype *) pixelmask->bad; \
 \
/* Do each type of test. */ \
   if( pixelmask->oper == AST__LT ) {  \
      MAKE_TESTOP( p[ii] < *v ); \
   } else if( pixelmask->oper == AST__LE ) { \
      MAKE_TESTOP( p[ii] <= *v ); \
   } else if( pixelmask->oper == AST__EQ ) { \
      MAKE_TESTOP( p[ii] == *v ); \
   } else if( pixelmask->oper == AST__NE ) { \
      MAKE_TESTOP( p[ii] != *v ); \
   } else if( pixelmask->oper == AST__GE ) { \
      MAKE_TESTOP( p[ii] >= *v ); \
   } else  if( pixelmask->oper == AST__GT ) { \
      MAKE_TESTOP( p[ii] > *v ); \
   }


static void TestPixels( PixelMask *pixelmask, AstDim npos, AstPointSet *ps,
                        int *inside, int *status ){
/*
*  Name:
*     TestPixels

*  Purpose:
*     Test if a set of positions are inside a pixel array.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void TestPixels( PixelMask *pixelmask, AstDim npos, AstPointSet *ps,
*                      int *inside, int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns flags indicating which of the supplied positions
*     correspond to selected pixels in the supplied pixel array.

*  Parameters:
*     pixelmask
*        Structure defining the pixel mask.
*     npos
*        Supplied holding the number of positions in the supplied PointSet.
*     ps
*        PointSet holding the 2D positions to be tested, in grid coords.
*     inside
*        Pointer to an array of "npos" ints that are returned non-zero
*        if the corresponding position is inside the region of interest.
*     status
*        Pointer to the inherited status variable.

*/

/* Local Variables: */
   AstDim ii;
   AstDim ipos;
   AstDim ix;
   AstDim iy;
   AstDim nx;
   AstDim ny;
   double **ptr;
   double *px;
   double *py;

/* Check the global error status. */
   if ( !astOK ) return;

/* Get pointers to the arrays of X and Y grid coordinate values. */
   ptr = astGetPoints( ps );
   if( astOK ) {
      px = ptr[ 0 ];
      py = ptr[ 1 ];

/* Store convenience values */
      nx = pixelmask->nx;
      ny = pixelmask->ny;

/* Do each data type in turn. This stores "npos" flags, corresponding to
   the "npos" positions in "ps", at the start of the "inside" array. */
      if( pixelmask->type == DOUBLE ){
         MAKE_TESTTYPE(double)
      } else if( pixelmask->type == LONG_INT ){
         MAKE_TESTTYPE(long int)
      } else if( pixelmask->type == UNSIGNED_LONG_INT ){
         MAKE_TESTTYPE(unsigned long int)
      } else if( pixelmask->type == INT ){
         MAKE_TESTTYPE(int)
      } else if( pixelmask->type == UNSIGNED_INT ){
         MAKE_TESTTYPE(unsigned int)
      } else if( pixelmask->type == SHORT_INT ){
         MAKE_TESTTYPE(short int)
      } else if( pixelmask->type == UNSIGNED_SHORT_INT ){
         MAKE_TESTTYPE(unsigned short int)
      } else if( pixelmask->type == SIGNED_CHAR ){
         MAKE_TESTTYPE(signed char)
      } else if( pixelmask->type == UNSIGNED_CHAR ){
         MAKE_TESTTYPE(unsigned char)
      } else if( pixelmask->type == FLOAT ){
         MAKE_TESTTYPE(float)

#if HAVE_LONG_DOUBLE     /* Not normally implemented */
      } else if( pixelmask->type == LONG_DOUBLE ){
         MAKE_TESTTYPE(long double)
#endif

      } else {
        astError( AST__INTER, "TestPixel(Moc): Unsupported data type %d "
                  "(internal programming error).", status, pixelmask->type );
      }
   }
}

#undef MAKE_TESTOP
#undef MAKE_TESTTYPE

static AstPointSet *Transform( AstMapping *this_mapping, AstPointSet *in,
                               int forward, AstPointSet *out, int *status ) {
/*
*  Name:
*     Transform

*  Purpose:
*     Apply a Moc to transform a set of points.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     AstPointSet *Transform( AstMapping *this, AstPointSet *in,
*                             int forward, AstPointSet *out, int *status )

*  Class Membership:
*     Moc member function (over-rides the astTransform protected
*     method inherited from the Region class).

*  Description:
*     This function takes a Moc and a set of points encapsulated in a
*     PointSet and transforms the points by setting axis values to
*     AST__BAD for all points which are outside the Moc. Points inside
*     the Moc are copied unchanged from input to output.

*  Parameters:
*     this
*        Pointer to the Moc.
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
*     -  The forward and inverse transformations are identical for a
*     Region.
*     -  A null pointer will be returned if this function is invoked with the
*     global error status set, or if it should fail for any reason.
*     -  The number of coordinate values per point in the input PointSet must
*     match the number of axes in the Frame represented by the Moc.
*     -  If an output PointSet is supplied, it must have space for sufficient
*     number of points and coordinate values per point to accommodate the
*     result. Any excess space will be ignored.
*/

/* Local Variables: */
   AstMapping *map1;        /* Sky->HPX12 grid coords Mapping */
   AstMoc *this;            /* Pointer to Moc */
   AstPointSet *ps1;        /* PointSet holding HPX12 grid coords */
   AstPointSet *pset_tmp;   /* Pointer to PointSet holding ICRS positions */
   AstPointSet *result;     /* Pointer to output PointSet */
   double **ptr;            /* Pointer to grid (x,y) coordinate data */
   double **ptr_out;        /* Pointer to output current Frame coordinate data */
   double *px;              /* Pointer to grid X values */
   double *px_out;          /* Pointer to output X values */
   double *py;              /* Pointer to grid Y values */
   double *py_out;          /* Pointer to output Y values */
   int inside;              /* Point inside Moc? */
   int ipoint;              /* Index of input point */
   int irange;              /* Index of current range */
   int neg;                 /* Has the Region been negated? */
   int npoint;              /* No. of input points */
   int order;               /* HEALPix order used by the moc */
   int64_t *pn;            /* Pointer to range of nested index */
   int64_t inest;          /* Nested index of cell holding current position */

/* Check the global error status. */
   if ( !astOK ) return NULL;

/* Obtain a pointer to the Moc structure. */
   this = (AstMoc *) this_mapping;

/* Apply the parent mapping using the stored pointer to the Transform member
   function inherited from the parent Region class. This function validates
   all parameters and generates an output PointSet if necessary,
   containing a copy of the input PointSet. */
   result = (*parent_transform)( this_mapping, in, forward, out, status );

/* First use the encapsulated FrameSet to transform the supplied positions
   from the current Frame in the encapsulated FrameSet (the Frame
   represented by the Region), to the base Frame (the Frame in which the
   Moc is defined - i.e. ICRS). Note, the returned pointer may be a clone
   of the "in" pointer, and so we must be carefull not to modify the
   contents of the returned PointSet. */
   pset_tmp = astRegTransform( this, in, 0, NULL, NULL );

/* Get the number of points to be transformed. */
   npoint = astGetNpoint( pset_tmp );

/* Get a pointer to the output axis values. */
   ptr_out = astGetPoints( result );

/* See if the Region has been negated. */
   neg = astGetNegated( this );

/* We will now extend the parent astTransform method by performing the
   calculations needed to generate the output coordinate values. */

/* Perform coordinate arithmetic. */
/* ------------------------------ */
   if ( astOK ) {

/* Get the HEALPix order used by the Moc. */
      order = astGetMaxOrder( this );

/* Get a Mapping that goes from ICRS to grid coordinates in an HPX12
   projection of the whole sky with the Moc's order. An empty Moc may have
   no order, and contains no position, so it needs no Mapping. */
      ps1 = NULL;
      px = NULL;
      py = NULL;
      if( this->nrange > 0 ) {
      map1 = GetCachedMapping( this, order, "astTransform", status );

/* Use this Mapping to convert all the ICRS positions to HPX12 grid
   coords. Note the inverse and forward transformations of a Moc are
   identical so we do not need to consider the value of the Invert
   attribute. */
      ps1 = astTransform( map1, pset_tmp, 1, NULL );

/* Get pointers to the first X and Y grid coordinate values. */
      ptr = astGetPoints( ps1 );
      px = ptr[ 0 ];
      py = ptr[ 1 ];
      }

/* Get pointers to the first output sky coordinate values. */
      ptr_out = astGetPoints( result );
      px_out = ptr_out[ 0 ];
      py_out = ptr_out[ 1 ];

/* Check all the positions. */
      for( ipoint = 0; ipoint < npoint; ipoint++ ) {

/* Convert from grid (x,y) to nested index. */
         inest = px ? PosToNested( order, *(px++), *(py++) ) : INT64_MAX;

/* Test if this nested index is contained in the Moc. Each pair of
   adjacent values in the "this->range" array are the upper and lower
   bounds of a range of nested index contained in the Moc. The ranges are
   stored in ascending order. Loop until a range is found that ends
   after or at the value of "inest". */
         inside = 0;
         pn = this->range;
         for( irange = 0; irange < this->nrange; irange++ ) {
            if( pn[ 1 ] >= inest ) {

/* The current range ends at or after "inest". The current position is
   inside the Moc if the current range starts at or before "inest". */
               if( pn[ 0 ] <= inest ) inside = 1;

/* No need to check any more ranges. */
               break;
            }
            pn += 2;
         }

/* Negate the inside flag if the Region has been negated. */
         if( neg ) inside = !inside;

/* Set the output values bad if the current position is no inside the Moc. */
         if( !inside ) {
            *px_out = AST__BAD;
            *py_out = AST__BAD;
         }

/* Move on to the next output position. */
         px_out++;
         py_out++;
      }

/* Free resources */
      if( ps1 ) ps1 = astAnnul( ps1 );
   }
   pset_tmp = astAnnul( pset_tmp );

/* If an error has occurred, return a NULL pointer. Annul the output
   PointSet only if it was created by this function, since one supplied
   by the caller is the caller's to annul. */
   if( !astOK ) {
      if( !out ) result = astAnnul( result );
      result = NULL;
   }

/* Return a pointer to the output PointSet. */
   return result;
}

static void UsedChildren( CellList *clist, int order, AstDim ncell,
                          const AstDim *ix, const AstDim *iy, int *nused,
                          int *status ){
/*
*  Name:
*     UsedChildren

*  Purpose:
*     Count the used child cells of each cell in a list.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     void UsedChildren( CellList *clist, int order, AstDim ncell,
*                        const AstDim *ix, const AstDim *iy, int *nused,
*                        int *status )

*  Class Membership:
*     Moc member function

*  Description:
*     This function counts, for each cell in a list of cells at a given
*     order, how many of the cell's four children at the next order are
*     used cells of the HPX-like projection whose XphMaps are held in
*     the CellList.
*
*     Not every cell of such a projection is used. In an HPX projection
*     the cells of the bottom left and top right facets each appear
*     twice and only one copy of each is used. In an XPH projection the
*     boundaries between the four gores cut the cells of the equatorial
*     facets that they cross in half, and each such cell is used in only
*     one of its two gores. Since a cell at each order is used in a gore
*     when its centre is on that gore's side of the boundary, a cut cell
*     has children on both sides of the boundary that are used in
*     different gores. Hence a cell with four used children is used and
*     lies wholly within one gore, so all its descendants are used cells
*     of the same gore; a cell with no used children has no used
*     descendants and the sky it shows, if any, is shown by used cells
*     elsewhere in the grid; and a cell with some used children is cut by
*     a boundary of the projection.
*
*     A child is used if its centre is unchanged by a transformation from
*     the projection to HPX12 and back through the XphMap for the child's
*     order. The centre of an unused cell of an XPH projection transforms
*     to bad values, and the centre of an unused copy of a cell of an HPX
*     projection is moved to the used copy.

*  Parameters:
*     clist
*        Pointer to the CellList holding the XphMaps.
*     order
*        The order of the cells in "ix" and "iy". Must be less than the
*        maximum order recorded in the CellList.
*     ncell
*        The number of cells.
*     ix
*        The one-based grid index of each cell on the first axis.
*     iy
*        The one-based grid index of each cell on the second axis.
*     nused
*        Returned holding the number of used children (zero to four) of
*        each cell. Should have "ncell" elements.
*     status
*        Pointer to the inherited status variable.
*/

/* Local Variables: */
   AstDim icell;
   AstPointSet *ps1;
   AstPointSet *ps2;
   AstPointSet *ps3;
   double **ptr1;
   double **ptr3;
   double *px;
   double *py;
   double *qx;
   double *qy;
   int i;
   int j;

/* Check the global error status. */
   if( !astOK ) return;

/* Store the centres of the four children of each cell, in grid
   coordinates at the next order. */
   ps1 = astPointSet( 4*ncell, 2, "", status );
   ptr1 = astGetPoints( ps1 );
   if( astOK ) {
      px = ptr1[ 0 ];
      py = ptr1[ 1 ];
      for( icell = 0; icell < ncell; icell++ ) {
         for( j = 0; j < 2; j++ ) {
            for( i = 0; i < 2; i++ ) {
               *(px++) = 2*ix[ icell ] - 1 + i;
               *(py++) = 2*iy[ icell ] - 1 + j;
            }
         }
      }
   }

/* Transform them into HPX12 grid coordinates and back again. */
   ps2 = astTransform( clist->maps[ order + 1 ], ps1, 1, NULL );
   ps3 = astTransform( clist->maps[ order + 1 ], ps2, 0, NULL );
   ptr3 = astGetPoints( ps3 );

/* A child is used if its centre came back unchanged. An unused cell
   moves by at least a cell or becomes bad. */
   if( astOK ) {
      px = ptr1[ 0 ];
      py = ptr1[ 1 ];
      qx = ptr3[ 0 ];
      qy = ptr3[ 1 ];
      for( icell = 0; icell < ncell; icell++ ) {
         nused[ icell ] = 0;
         for( i = 0; i < 4; i++, px++, py++, qx++, qy++ ) {
            if( *qx != AST__BAD && *qy != AST__BAD &&
                fabs( *qx - *px ) < HALF && fabs( *qy - *py ) < HALF ) {
               nused[ icell ]++;
            }
         }
      }
   }

/* Free resources. */
   ps1 = astAnnul( ps1 );
   ps2 = astAnnul( ps2 );
   ps3 = astAnnul( ps3 );
}

static int64_t XyToNested( int order, int ix, int iy ){
/*
*  Name:
*     XyToNested

*  Purpose:
*     Get the HEALPix nested index of the cell at given HPX12 grid coords.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     int64_t XyToNested( int order, int ix, int iy )

*  Class Membership:
*     Moc member function

*  Description:
*     This function returns the HEALPix nested index of a cell with given
*     grid coords in the HPX12 projection.

*  Parameters:
*     order
*        The HEALPix order.
*     ix
*        The one-based grid X index of the cell within the HPX12
*        projection.
*     iy
*        The one-based grid Y index of the cell within the HPX12
*        projection.

*  Notes:
*     The (ix,iy) values give the grid coords within the all-sky projection
*     and so can be very large. For this reason, the AstMoc class
*     restricts the maximum order to 27, compared to the value of 29
*     included in the MOC recommendation. Using a value of 27 means that the
*     largest value of ix and iy will fit into a signed 4 byte integer.

*  Returned Value:
*     The HEALPix nested index, or int64_MAX if the supplied grid
*     indices do not correspond to a HEALPix cell.
*/

/* Local Variables: */
   int fi;
   int fx;
   int fy;
   int nppf;
   int64_t tx;
   int64_t ty;
   int64_t result;

/* Initialise the returned index to a "bad" value. */
   result = INT64_MAX;

/* Get the number of cells along one edge of a facet.*/
   nppf = ( 1 << order );

/* Convert ix and iy from one-based to zero-based. A negative index is
   off the grid. This check is needed because the divisions below round
   towards zero, and so would put such an index in the first facet. */
   if( --ix < 0 || --iy < 0 ) return result;

/* Get the zero based facet (x,y) indices - offsets from the bottom left
   facet in Calabretta & Roukema 2005 Fig 3. */
   fx = ix/nppf;
   fy = iy/nppf;

/* Get the (x,y) offsets of the cell into the facet, measured from the
   bottom left corner of the facet as shown in Calabretta & Roukema 2005
   Fig 3. Do this now before moving the top right facet to the bottom
   left. */
   tx = ix - nppf*fx;
   ty = iy - nppf*fy;

/* The top right facet is the same as the bottom left facet. */
   if( fx == 4 && fy == 4 ) {
      fx = 0;
      fy = 0;
   }

/* Check that the facet indices are legal. */
   if( fx >= 0 && fx < 5 && fy >= 0 && fy < 5 &&
       fx >= fy - 1 && fx <= fy + 1 ) {

/* Get the facet index in the range 0 - 11. The facet numbering scheme is
   shown in Fig 5 of the HEALPix paper (Gorski et al 2005). For instance
   (fx,fy)=(0,0) (bottom left facet in Calabretta & Roukema 2005 Fig 3) has
   fi=4, and (fx,fy)=(2,2) (centre facet) has fi=6. Facet 4 is duplicated,
   occupying at both the bottom left and the top right corners. */
      if( fx != 4 || fy != 4 ) {
         fi = ( fx + fy )/2 + ( fx - fy + 1 )*4;
      } else {
         fi = 4;
      }

/* Change tx so that it is measured in the opposite direction, starting
   at the bottom right corner of the facet. */
      tx = nppf - 1 - tx;

/* Get the scalar index of the tile within the facet. Interleave the bits
   of tx and ty (tx gives the even bits) and add this index onto
   the index of the first tile in the facet, to get the index of the
   required tile. Interleaving is performed using the "Binary
   Magic Numbers" method with code based on the public domain
   example (collection (C) 1997-2005 Sean Eron Anderson) available at:
   http://graphics.stanford.edu/~seander/bithacks.html#InterleaveBMN */
      tx = (tx | (tx << 16)) & 0x0000FFFF0000FFFF;
      tx = (tx | (tx <<  8)) & 0x00FF00FF00FF00FF;
      tx = (tx | (tx <<  4)) & 0x0F0F0F0F0F0F0F0F;
      tx = (tx | (tx <<  2)) & 0x3333333333333333;
      tx = (tx | (tx <<  1)) & 0x5555555555555555;

      ty = (ty | (ty << 16)) & 0x0000FFFF0000FFFF;
      ty = (ty | (ty <<  8)) & 0x00FF00FF00FF00FF;
      ty = (ty | (ty <<  4)) & 0x0F0F0F0F0F0F0F0F;
      ty = (ty | (ty <<  2)) & 0x3333333333333333;
      ty = (ty | (ty <<  1)) & 0x5555555555555555;

/* Combine them all together. to form the final index. */
      result = ( (int64_t) fi << ( 2*order ) ) | ty | (tx << 1);
   }

/* Return the result */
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
*     MaxOrder

*  Purpose:
*     The highest HEALPix order used in the MOC.

*  Type:
*     Public attribute.

*  Synopsis:
*     Integer.

*  Description:
*     This attribute gives the best resolution of the MOC expressed as a
*     HEALPix order in the range zero to 27 (this class does not support
*     orders greater than 27). It's value can only be set once (for
*     instance as an option when the Moc constructor is invoked). An
*     error will be reported if a subsequent attempt to set or clear the
*     attribute is made. If no value is supplied for MaxOrder before the
*     first area of sky is added to the empty Moc, then a default value
*     will be selected and set, depending on the method used to add the
*     first area to the Moc:

c     - astAddCell: the order of the specified cell.
f     - AST_ADDCELL: the order of the specified cell.
*
c     - astAddRegion: if the added Region is a Moc, then the Moc's MaxOrder
f     - AST_ADDREGION: if the added Region is a Moc, then the Moc's MaxOrder
*                     value is used, Otherwise the value used corresponds to
*                     the resolution closest to 0.1% of the linear size of
*                     the Region being added (determined using method
c                     astGetRegionDisc).
f                     AST_GETREGIONDISC).
*
c     - astAddPixelMask<X>: the smallest order that results in the cells in
f     - AST_ADDPIXELMASK<X>: the smallest order that results in the cells in
*     the Moc being no larger than the size of the pixels in the centre of
*     the pixel mask.
*
c     - astAddMocData: the largest order present in the supplied normalised
f     - AST_ADDMOCDATA: the largest order present in the supplied normalised
*      MOC data array.
*
c     - astAddMocString: the largest order present in the supplied MOC.
f     - AST_ADDMOCString: the largest order present in the supplied MOC.
*
*     A default value of -1 will be returned for the MaxOrder attribute
*     prior to its value being set.
*
*     The MaxRes attribute is equivalent to MaxOrder but expresses the
*     resolution as a number of arc-seconds rather than as a HEALPix order.
*
*     Increasing the HEALPix order by one roughly halves the resolution of the
*     Moc. For instance, a value of 18 corresponds to a resolution of about
*     0.8 arc-second, and 19 corresponds to about 0.4 arc-seconds.

*  Applicability:
*     Moc
*        All Mocs have this attribute.

*att--
*/
astMAKE_GET(Moc,MaxOrder,int,0,( ( this->maxorder != -INT_MAX ) ?
                                   this->maxorder : -1 ))
astMAKE_TEST(Moc,MaxOrder,( this->maxorder != -INT_MAX ))


/*
*att++
*  Name:
*     MinOrder

*  Purpose:
*     The HEALPix order at which to search when converting to MOC.

*  Type:
*     Public attribute.

*  Synopsis:
*     Integer.

*  Description:
*     This attribute gives the HEALPix order of the initial grid used by
c     methods astAddRegion and astAddPixelMask
f     methods AST_ADDREGION and AST_ADDPIXELMASK
*     to identify areas that are inside or outside the Region or pixel
*     mask, in the range zero to 27 (this class does not support orders
*     greater than 27).
*
c     For astAddRegion
f     For AST_ADDREGION
*     the value affects only the time taken. The search finds the cells
*     whose centres are inside the Region whatever the value of MinOrder,
*     and is fastest when MinOrder is a few orders below MaxOrder. The
*     exception is a Region with no usable boundary mesh (a NullRegion, or
*     an Interval that is unbounded on an axis), which is searched like a
*     pixel mask.
*
c     For astAddPixelMask<X>
f     For AST_ADDPIXELMASK<X>
*     the attribute controls the size of the largest hole or island that
*     could be missed. Unselected areas (i.e. bounded "holes" or "islands"
*     in the selection) that are smaller than one cell of the initial grid
*     may be missed (i.e. such holes may be "filled in" and islands omitted
*     in the resulting Moc).
*
*     The default value is (MaxOrder-5), with a lower limit of zero. For
*     instance, if MaxOrder is 16 (a resolution of 3.2 arc-seconds), then
*     MinOrder will be 11, meaning that bounded holes within a pixel mask
*     may be filled in if the hole is smaller than 103 arc-seconds. Increase
*     the value of this attribute to ensure that only holes smaller than
*     this value can be missed. Note, doing so will increase the time spent
*     creating the Moc.
*
*     If no value has been set for this attribute,
c     astAddRegion and astAddPixelMask<X>
f     AST_ADDREGION and AST_ADDPIXELMASK<X>
*     start at a lower order than the default if the bounding box of the
*     Region or pixel array would hold more than about 260000 cells at the
*     default order, so that the time and memory they need are bounded.
*     The value of the attribute itself is not changed. Set the attribute
*     explicitly to use a particular order whatever the size of the Region
*     or pixel array.
*
*     To ensure no pixels of a pixel mask are missed, set MinOrder equal to
*     MaxOrder, or slightly higher to include features smaller than cells
*     at MaxOrder.
*
*     The MinRes attribute is equivalent to MinOrder but expresses the
*     resolution as a number of arc-seconds rather than as a HEALPix order.
*     Any change made to MinOrder will cause a corresponding change in the
*     MinRes attribute.

*  Applicability:
*     Moc
*        All Mocs have this attribute.

*att--
*/
astMAKE_CLEAR(Moc,MinOrder,minorder,-INT_MAX)
astMAKE_GET(Moc,MinOrder,int,0,( ( this->minorder != -INT_MAX ) ?
                                this->minorder:astMAX(0,astGetMaxOrder(this)-5)))
astMAKE_SET(Moc,MinOrder,int,minorder, astMIN(astMAX(value,0),AST__MXORDHPX))
astMAKE_TEST(Moc,MinOrder,( this->minorder != -INT_MAX ))


/*
*att++
*  Name:
*     MaxRes

*  Purpose:
*     The best resolution of the MOC.

*  Type:
*     Public attribute.

*  Synopsis:
*     Floating point, read-only.

*  Description:
*     This attribute is an alternative to the MaxOrder attribute and gives
*     the best resolution of the MOC expressed as a number of arc-seconds.
*     It can be set only when the Moc is constructed - an error is
*     reported if any subsequent attempt is made to set or clear the value
*     of MaxRes. See attribute MaxOrder for more details.
*
*     A default value of zero will be returned for the MaxRes attribute
*     prior to its value (or the value of MaxOrder) being set.

*  Applicability:
*     Moc
*        All Mocs have this attribute.

*att--
*/

/*
*att++
*  Name:
*     MinRes

*  Purpose:
*     The resolution at which to search when converting to MOC.

*  Type:
*     Public attribute.

*  Synopsis:
*     Floating point.

*  Description:
*     This attribute gives the size of the largest hole or island that could
*     be missed when adding Regions or pixel masks into a Moc expressed as
*     a number of arc-seconds. When a new value is set for MinRes, the
*     MinOrder attribute will be set to the order that gives a resolution
*     closest to the requested resolution. When the current value of
*     MinRes is requested, the resolution corresponding to the current
*     value of MinOrder will be returned. When MinRes is tested or
*     cleared, the MinOrder attribute will be tested or cleared.

*  Applicability:
*     Moc
*        All Mocs have this attribute.

*att--
*/


/*
*att++
*  Name:
*     MocType

*  Purpose:
*     The data type used to describe a Moc in FITS

*  Type:
*     Public attribute.

*  Synopsis:
*     Integer, read-only.

*  Description:
*     This read-only attribute gives the data type to be used when
*     writing out the Moc to a FITS binary table. The attribute takes the
*     value 4 or 8. The binary table should contain a single column of
*     signed integer values in which each integer has 4 or 8 bytes, as
*     indicated by the value of this attribute.

*  Applicability:
*     Moc
*        All Mocs have this attribute.

*att--
*/

/*
*att++
*  Name:
*     MocArea

*  Purpose:
*     The area covered by the Moc, in square arc-minutes.

*  Type:
*     Public attribute.

*  Synopsis:
*     Floating point, read-only.

*  Description:
*     This read-only attribute gives the area covered by the Moc, in
*     square arc-minutes.

*  Applicability:
*     Moc
*        All Mocs have this attribute.

*att--
*/

/*
*att++
*  Name:
*     MocLength

*  Purpose:
*     The table length used to describe a Moc in FITS

*  Type:
*     Public attribute.

*  Synopsis:
*     Integer, read-only.

*  Description:
*     This read-only attribute gives the length of the number of rows
*     needed to describe the Moc in a FITS binary table. This is the
*     number of cells in the normalised Moc.

*  Applicability:
*     Moc
*        All Mocs have this attribute.

*att--
*/




/* Copy constructor. */
/* ----------------- */
static void Copy( const AstObject *objin, AstObject *objout, int *status ) {
/*
*  Name:
*     Copy

*  Purpose:
*     Copy constructor for Moc objects.

*  Type:
*     Private function.

*  Synopsis:
*     void Copy( const AstObject *objin, AstObject *objout, int *status )

*  Description:
*     This function implements the copy constructor for Moc objects.

*  Parameters:
*     objin
*        Pointer to the object to be copied.
*     objout
*        Pointer to the object being constructed.
*     status
*        Pointer to the inherited status variable.

*  Notes:
*     -  This constructor makes a deep copy.
*/

/* Local Variables: */
   AstMoc *out;
   AstMoc *in;
   int order;

/* Check the global error status. */
   if ( !astOK ) return;

/* Obtain pointers to the input and output Mocs. */
   in = (AstMoc *) objin;
   out = (AstMoc *) objout;

/* Ensure safe values. */
   out->range = NULL;
   out->knorm = NULL;
   out->inorm = NULL;
   out->basemesh = NULL;
   out->meshdist = NULL;
   out->unc = NULL;

/* Copy dynamic arrays */
   out->range = astStore( NULL, in->range, astSizeOf( in->range ) );
   if( in->knorm ) out->knorm = astStore( NULL, in->knorm,
                                          astSizeOf( in->knorm ));
   if( in->inorm ) out->inorm = astStore( NULL, in->inorm,
                                          astSizeOf( in->inorm ));
   if( in->meshdist ) out->meshdist = astStore( NULL, in->meshdist,
                                          astSizeOf( in->meshdist ));
   if( in->unc ) out->unc = astCopy( in->unc );
   if( in->basemesh ) out->basemesh = astCopy( in->basemesh );

/* Ensure the output has no cached Mappings. These will be re-generated
   when required. */
   for( order = 0; order <= AST__MXORDHPX; order++ ) {
      out->cached_maps[ order ] = NULL;
   }
}


/* Destructor. */
/* ----------- */
static void Delete( AstObject *obj, int *status ) {
/*
*  Name:
*     Delete

*  Purpose:
*     Destructor for Moc objects.

*  Type:
*     Private function.

*  Synopsis:
*     void Delete( AstObject *obj, int *status )

*  Description:
*     This function implements the destructor for Moc objects.

*  Parameters:
*     obj
*        Pointer to the object to be deleted.
*     status
*        Pointer to the inherited status variable.

*  Notes:
*     This function attempts to execute even if the global error status is
*     set.
*/

/* Local Variables: */
   AstMoc *this;
   int order;

/* Obtain a pointer to the Moc structure. */
   this = (AstMoc *) obj;

/* Free all resources. */
   this->range = astFree( this->range );
   this->knorm = astFree( this->knorm );
   this->inorm = astFree( this->inorm );
   this->meshdist = astFree( this->meshdist );

   for( order = 0; order <= AST__MXORDHPX; order++ ) {
      if( this->cached_maps[ order ] ) this->cached_maps[ order ] = astAnnul( this->cached_maps[ order ] );
   }

   if( this->unc ) this->unc = astAnnul( this->unc );
   if( this->basemesh ) this->basemesh = astAnnul( this->basemesh );
}

/* Dump function. */
/* -------------- */
static void Dump( AstObject *this_object, AstChannel *channel, int *status ) {
/*
*  Name:
*     Dump

*  Purpose:
*     Dump function for Moc objects.

*  Type:
*     Private function.

*  Synopsis:
*     void Dump( AstObject *this, AstChannel *channel, int *status )

*  Description:
*     This function implements the Dump function which writes out data
*     for the Moc class to an output Channel.

*  Parameters:
*     this
*        Pointer to the Moc whose data are being written.
*     channel
*        Pointer to the Channel to which the data are being written.
*     status
*        Pointer to the inherited status variable.
*/

/* Local Variables: */
   AstMoc *this;                 /* Pointer to the Moc structure */
   char name[50];                /* Name for output item */
   int irange;                   /* Index of current range */
   int ival;                     /* Integer attribute value */
   int set;                      /* Attribute value set? */
   int64_t *pr;                 /* Pointer to next range's bound value */

/* Channel fields I/K contain the low word and J/L the high word,
   independent of the host byte order. */
   int32_t low, high;

/* Check the global error status. */
   if ( !astOK ) return;

/* Obtain a pointer to the Moc structure. */
   this = (AstMoc *) this_object;

/* Write out values representing the instance variables for the
   Moc class.  Accompany these with appropriate comment strings,
   possibly depending on the values being written.*/

/* In the case of attributes, we first use the appropriate (private)
   Test...  member function to see if they are set. If so, we then use
   the (private) Get... function to obtain the value to be written
   out.

   For attributes which are not set, we use the astGet... method to
   obtain the value instead. This will supply a default value
   (possibly provided by a derived class which over-rides this method)
   which is more useful to a human reader as it corresponds to the
   actual default attribute value.  Since "set" will be zero, these
   values are for information only and will not be read back. */

/* MaxOrder. */
/* --------- */
/* Write out the MaxOrder attribute. */
   set = TestMaxOrder( this, status );
   ival = set ? GetMaxOrder( this, status ) : astGetMaxOrder( this );
   astWriteInt( channel, "MaxOrder", set, 0, ival, "Maximum HEALPix order" );

/* MinOrder. */
/* --------- */
/* Write out the MinOrder attribute. */
   set = TestMinOrder( this, status );
   ival = set ? GetMinOrder( this, status ) : astGetMinOrder( this );
   astWriteInt( channel, "MinOrder", set, 0, ival, "Minimum HEALPix order" );

/* Number of ranges. */
/* ----------------- */
   astWriteInt( channel, "NRange", 1, 0, this->nrange, "Number of ranges" );

/* The ranges of nested indices in the MOC. */
/* ---------------------------------------- */
/* Preserve the two signed 32-bit fields per bound used by existing
   little-endian dumps. Omit zero words and repeated upper bounds. */
   pr = this->range;
   for( irange = 0; irange < this->nrange; irange++, pr += 2 ) {
      low = (int32_t) pr[0];
      high = (int32_t) ( (uint64_t) pr[0] >> 32 );
      if( low ) {
         sprintf( name, "I%d", irange );
         astWriteInt( channel, name, 1, 0, low, "" );
      }
      if( high ) {
         sprintf( name, "J%d", irange );
         astWriteInt( channel, name, 1, 0, high, "" );
      }

      if( pr[1] != pr[0] ) {
         low = (int32_t) pr[1];
         high = (int32_t) ( (uint64_t) pr[1] >> 32 );
         if( low ) {
            sprintf( name, "K%d", irange );
            astWriteInt( channel, name, 1, 0, low, "" );
         }
         if( high ) {
            sprintf( name, "L%d", irange );
            astWriteInt( channel, name, 1, 0, high, "" );
         }
      }
   }

}

/* Standard class functions. */
/* ========================= */
/* Implement the astIsAMoc and astCheckMoc functions using the macros
   defined for this purpose in the "object.h" header file. */
astMAKE_ISA(Moc,Region)
astMAKE_CHECK(Moc)

AstMoc *astMoc_( const char *options, int *status, ...) {
/*
*++
*  Name:
c     astMoc
f     AST_MOC

*  Purpose:
*     Create a Moc.

*  Type:
*     Public function.

*  Synopsis:
c     #include "moc.h"
c     AstMoc *astMoc( const char *options, ... )
f     RESULT = AST_MOC( OPTIONS, STATUS )

*  Class Membership:
*     Moc constructor.

*  Description:
*     This function creates a new Moc object and optionally initialises
*     its attributes.
*
*     The Moc class uses the IVOA MOC (Multi-Order Coverage) recommendation
*     to describe a region on the sky. The region is made up of an
*     arbitrary collection of cells from the HEALPix sky tessellation,
*     and thus may represent any area on the sky, subject to the
*     constraint that the edges of the area correspond to edges of the
*     HEALPix cells. See the MOC recommendation for further information
*     (http://www.ivoa.net/documents/MOC/).
*
*     The Moc class describes an arbitrary collection of cells on the sky,
*     whereas other subclasses of Region describe exact geometric shapes
*     in any arbitrary domain. This results in some differences between
*     Mocs and other types of Region, the main one being that Mocs have
*     no associated uncertainty.
*
*     The MOC recommendation requires that a MOC always describes a sky
*     area using the ICRS coordinate system. However, the Moc class, like
*     other subclasses of Region, allows its attributes to be changed so
*     that it represents the equivalent area in any celestial coordinate
*     system that can be mapped to ICRS. See attribute Adaptive.
*
*     In practice, to use this class an empty Moc object (i.e. a Moc
*     describing a null area of the sky) should first be created using the
c     astMoc
f     AST_MOC
*     constructor. Areas of the sky should then be added into the empty
*     Moc using one or more of the class methods.
*
*     If it is required to write a Moc out to a FITS binary table, the
*     data value and headers to put in the table can be obtained using
*     methods
c     astGetMocData and astGetMocHeader
f     AST_GETMOCDATA and AST_GETMOCHEADER.
*     The MOC described by an existing FITS binary table can be added
*     into a Moc object using the
c     astAddMocData method.
f     AST_ADDMOCDATA method.
*
*     Note, this class is limited to MOCs for which the number of cells
*     in the normalised MOC can be represented in a four byte signed integer.

*  Parameters:
c     maxorder
f     MAXORDER = INTEGER (Given)
*
c     options
f     OPTIONS = CHARACTER * ( * ) (Given)
c        Pointer to a null-terminated string containing an optional
c        comma-separated list of attribute assignments to be used for
c        initialising the new Moc. The syntax used is identical to
c        that for the astSet function and may include "printf" format
c        specifiers identified by "%" symbols in the normal way.
f        A character string containing an optional comma-separated
f        list of attribute assignments to be used for initialising the
f        new Moc. The syntax used is identical to that for the
f        AST_SET routine.
c     ...
c        If the "options" string contains "%" format specifiers, then
c        an optional list of additional parameters may follow it in
c        order to supply values to be substituted for these
c        specifiers. The rules for supplying these are identical to
c        those for the astSet function (and for the C "printf"
c        function).
f     STATUS = INTEGER (Given and Returned)
f        The global status.

*  Returned Value:
c     astMoc()
f     AST_MOC = INTEGER
*        A pointer to the new Moc.

*  Notes:
*     - A null Object pointer (AST__NULL) will be returned if this
c     function is invoked with the AST error status set, or if it
f     function is invoked with STATUS set to an error value, or if it
*     should fail for any reason.

*  Status Handling:
*     The protected interface to this function includes an extra
*     parameter at the end of the parameter list descirbed above. This
*     parameter is a pointer to the integer inherited status
*     variable: "int *status".

*--
*/

/* Local Variables: */
   astDECLARE_GLOBALS            /* Pointer to thread-specific global data */
   AstMoc *new;                  /* Pointer to new Moc */
   va_list args;                 /* Variable parameter list */

/* Get a pointer to the thread specific global data structure. */
   astGET_GLOBALS(NULL);

/* Check the global status. */
   if ( !astOK ) return NULL;

/* Initialise the Moc, allocating memory and initialising the
   virtual function table as well if necessary. */
   new = astInitMoc( NULL, sizeof( AstMoc ), !class_init,
                     &class_vtab, "Moc" );

/* If successful, note that the virtual function table has been
   initialised. */
   if ( astOK ) {
      class_init = 1;

/* Obtain the variable parameter list and pass it along with the options string
   to the astVSet method to initialise the new Moc's attributes. */
      va_start( args, status );
      astVSet( new, options, NULL, args );
      va_end( args );

/* If an error occurred, clean up by deleting the new object. */
      if ( !astOK ) new = astDelete( new );
   }


/* Return a pointer to the new Moc. */
   return new;
}

AstMoc *astMocId_( const char *options, ... ) {
/*
*  Name:
*     astMocId_

*  Purpose:
*     Create a Moc.

*  Type:
*     Private function.

*  Synopsis:
*     #include "moc.h"
*     AstMoc *astMocId_( const char *options, ... )

*  Class Membership:
*     Moc constructor.

*  Description:
*     This function implements the external (public) interface to the
*     astMoc constructor function. It returns an ID value (instead
*     of a true C pointer) to external users, and must be provided
*     because astMoc_ has a variable parameter list which cannot be
*     encapsulated in a macro (where this conversion would otherwise
*     occur).
*
*     The variable parameter list also prevents this function from
*     invoking astMoc_ directly, so it must be a re-implementation
*     of it in all respects, except for the final conversion of the
*     result to an ID value.

*  Parameters:
*     As for astMoc_.

*  Returned Value:
*     The ID value associated with the new Moc.
*/

/* Local Variables: */
   astDECLARE_GLOBALS            /* Pointer to thread-specific global data */
   AstMoc *new;                  /* Pointer to new Moc */
   va_list args;                 /* Variable parameter list */
   int *status;                  /* Pointer to inherited status value */

/* Get a pointer to the inherited status value. */
   status = astGetStatusPtr;

/* Get a pointer to the thread specific global data structure. */
   astGET_GLOBALS(NULL);

/* Check the global status. */
   if ( !astOK ) return NULL;

/* Initialise the Moc, allocating memory and initialising the
   virtual function table as well if necessary. */
   new = astInitMoc( NULL, sizeof( AstMoc ), !class_init,
                     &class_vtab, "Moc" );

/* If successful, note that the virtual function table has been
   initialised. */
   if ( astOK ) {
      class_init = 1;

/* Obtain the variable parameter list and pass it along with the options string
   to the astVSet method to initialise the new Moc's attributes. */
      va_start( args, options );
      astVSet( new, options, NULL, args );
      va_end( args );

/* If an error occurred, clean up by deleting the new object. */
      if ( !astOK ) new = astDelete( new );
   }

/* Return an ID value for the new Moc. */
   return astMakeId( new );
}

AstMoc *astInitMoc_( void *mem, size_t size, int init, AstMocVtab *vtab,
                     const char *name, int *status ) {
/*
*+
*  Name:
*     astInitMoc

*  Purpose:
*     Initialise a Moc.

*  Type:
*     Protected function.

*  Synopsis:
*     #include "moc.h"
*     AstMoc *astInitMoc( void *mem, size_t size, int init, AstMocVtab *vtab,
*                         const char *name )

*  Class Membership:
*     Moc initialiser.

*  Description:
*     This function is provided for use by class implementations to initialise
*     a new Moc object. It allocates memory (if necessary) to accommodate
*     the Moc plus any additional data associated with the derived class.
*     It then initialises a Moc structure at the start of this memory. If
*     the "init" flag is set, it also initialises the contents of a virtual
*     function table for a Moc at the start of the memory passed via the
*     "vtab" parameter.

*  Parameters:
*     mem
*        A pointer to the memory in which the Moc is to be initialised.
*        This must be of sufficient size to accommodate the Moc data
*        (sizeof(Moc)) plus any data used by the derived class. If a value
*        of NULL is given, this function will allocate the memory itself using
*        the "size" parameter to determine its size.
*     size
*        The amount of memory used by the Moc (plus derived class data).
*        This will be used to allocate memory if a value of NULL is given for
*        the "mem" parameter. This value is also stored in the Moc
*        structure, so a valid value must be supplied even if not required for
*        allocating memory.
*     init
*        A logical flag indicating if the Moc's virtual function table is
*        to be initialised. If this value is non-zero, the virtual function
*        table will be initialised by this function.
*     vtab
*        Pointer to the start of the virtual function table to be associated
*        with the new Moc.
*     name
*        Pointer to a constant null-terminated character string which contains
*        the name of the class to which the new object belongs (it is this
*        pointer value that will subsequently be returned by the astGetClass
*        method).

*  Returned Value:
*     A pointer to the new Moc.

*  Notes:
*     -  A null pointer will be returned if this function is invoked with the
*     global error status set, or if it should fail for any reason.
*-
*/

/* Local Variables: */
   AstMoc *new;
   AstSkyFrame *sf;
   int order;

/* Check the global status. */
   if ( !astOK ) return NULL;

/* If necessary, initialise the virtual function table. */
   if ( init ) astInitMocVtab( vtab, name );

/* Initialise. */
   new = NULL;

/* Create an ICRS SkyFrame to be the Frame in which the Region is
   defined. */
   sf = astSkyFrame( "System=ICRS", status );

/* Initialise a Region structure (the parent class) as the first component
   within the Moc structure, allocating memory if necessary. */
   new = (AstMoc *) astInitRegion( mem, size, 0, (AstRegionVtab *) vtab,
                                   name, sf, NULL, NULL );
   if ( astOK ) {

/* Initialise the Moc data. */
/* ------------------------------ */
      new->unc = NULL;
      new->basemesh = NULL;
      new->knorm = NULL;
      new->inorm = NULL;
      new->moclength = 0;
      new->mocarea = AST__BAD;
      new->nrange = 0;
      new->meshdist = NULL;
      new->mdlen = 0;
      new->maxorder = -INT_MAX;
      new->minorder = -INT_MAX;
      new->lbnd[ 0 ] = AST__BAD;
      new->lbnd[ 1 ] = AST__BAD;
      new->ubnd[ 0 ] = AST__BAD;
      new->ubnd[ 1 ] = AST__BAD;

/* An array of cached Mappings, one for each HEALPix order. Each
   Mapping goes from ICRS to 1-based grid indices in an HPX12
   projection at the corresponding order. These Mappings are
   created as they are needed. */
      for( order = 0; order <= AST__MXORDHPX; order++ ) {
         new->cached_maps[ order ] = NULL;
      }

/* If an error occurred, clean up by deleting the new Moc. */
      if ( !astOK ) new = astDelete( new );
   }

/* Free the SkyFrame */
   sf = astAnnul( sf );

/* Return a pointer to the new Moc. */
   return new;
}

AstMoc *astLoadMoc_( void *mem, size_t size, AstMocVtab *vtab,
                     const char *name, AstChannel *channel, int *status ) {
/*
*+
*  Name:
*     astLoadMoc

*  Purpose:
*     Load a Moc.

*  Type:
*     Protected function.

*  Synopsis:
*     #include "moc.h"
*     AstMoc *astLoadMoc( void *mem, size_t size, AstMocVtab *vtab,
*                         const char *name, AstChannel *channel )

*  Class Membership:
*     Moc loader.

*  Description:
*     This function is provided to load a new Moc using data read
*     from a Channel. It first loads the data used by the parent class
*     (which allocates memory if necessary) and then initialises a
*     Moc structure in this memory, using data read from the input
*     Channel.
*
*     If the "init" flag is set, it also initialises the contents of a
*     virtual function table for a Moc at the start of the memory
*     passed via the "vtab" parameter.

*  Parameters:
*     mem
*        A pointer to the memory into which the Moc is to be
*        loaded.  This must be of sufficient size to accommodate the
*        Moc data (sizeof(Moc)) plus any data used by derived
*        classes. If a value of NULL is given, this function will
*        allocate the memory itself using the "size" parameter to
*        determine its size.
*     size
*        The amount of memory used by the Moc (plus derived class
*        data).  This will be used to allocate memory if a value of
*        NULL is given for the "mem" parameter. This value is also
*        stored in the Moc structure, so a valid value must be
*        supplied even if not required for allocating memory.
*
*        If the "vtab" parameter is NULL, the "size" value is ignored
*        and sizeof(AstMoc) is used instead.
*     vtab
*        Pointer to the start of the virtual function table to be
*        associated with the new Moc. If this is NULL, a pointer
*        to the (static) virtual function table for the Moc class
*        is used instead.
*     name
*        Pointer to a constant null-terminated character string which
*        contains the name of the class to which the new object
*        belongs (it is this pointer value that will subsequently be
*        returned by the astGetClass method).
*
*        If the "vtab" parameter is NULL, the "name" value is ignored
*        and a pointer to the string "Moc" is used instead.

*  Returned Value:
*     A pointer to the new Moc.

*  Notes:
*     - A null pointer will be returned if this function is invoked
*     with the global error status set, or if it should fail for any
*     reason.
*-
*/

/* Local Variables: */
   AstMoc *new;                  /* Pointer to the new Moc */
   astDECLARE_GLOBALS            /* Pointer to thread-specific global data */
   char buff[50];                /* Buffer for item name */
   int irange;                   /* The index of the current range */
   int order;                    /* HEALPix order */
   int64_t *pr;                 /* Pointer to next range */
   int64_t llast;               /* Lower bounds of last range */
   int64_t ulast;               /* Upper bounds of last range */
   int64_t max_nest;            /* No of cells in whole sky */

/* Channel fields I/K contain the low word and J/L the high word,
   independent of the host byte order. */
   int32_t low, high;

/* Initialise. */
   new = NULL;

/* Check the global error status. */
   if ( !astOK ) return new;

/* Get a pointer to the thread specific global data structure. */
   astGET_GLOBALS(channel);

/* If a NULL virtual function table has been supplied, then this is
   the first loader to be invoked for this Moc. In this case the
   Moc belongs to this class, so supply appropriate values to be
   passed to the parent class loader (and its parent, etc.). */
   if ( !vtab ) {
      size = sizeof( AstMoc );
      vtab = &class_vtab;
      name = "Moc";

/* If required, initialise the virtual function table for this class. */
      if ( !class_init ) {
         astInitMocVtab( vtab, name );
         class_init = 1;
      }
   }

/* Invoke the parent class loader to load data for all the ancestral
   classes of the current one, returning a pointer to the resulting
   partly-built Moc. */
   new = astLoadRegion( mem, size, (AstRegionVtab *) vtab, name,
                        channel );
   if ( astOK ) {

/* Read input data. */
/* ================ */
/* Request the input Channel to read all the input data appropriate to
   this class into the internal "values list". */
      astReadClassData( channel, "Moc" );

/* Now read each individual data item from this list and use it to
   initialise the appropriate instance variable(s) for this class. */

/* In the case of attributes, we first read the "raw" input value,
   supplying the "unset" value as the default. If a "set" value is
   obtained, we then use the appropriate (private) Set... member
   function to validate and set the value properly. */
      new->maxorder = astReadInt( channel, "maxorder", -INT_MAX );
      if ( TestMaxOrder( new, status ) ) SetMaxOrder( new, new->maxorder, status );

      new->minorder = astReadInt( channel, "minorder", -INT_MAX );
      if ( TestMinOrder( new, status ) ) SetMinOrder( new, new->minorder, status );

/* Get the number of ranges of nested indices stored in the dump. It cannot
   be negative. */
      new->nrange = astReadInt( channel, "nrange", 0 );
      if( astOK && new->nrange < 0 ) {
         astError( AST__LDERR, "astLoadMoc(Moc): Ill-formed Moc.", status );
         astError( AST__LDERR, "Invalid number of ranges (%d).", status,
                   new->nrange );
      }

/* A Moc that contains any ranges must have a valid MaxOrder. It is used
   below both to bound the nested indices read from the dump and to form the
   shift used to calculate "max_nest"; an unset or out-of-range value (the
   SetMaxOrder call above only rejects an explicitly supplied out-of-range
   value) would make that shift undefined. Reject such a dump. */
      if( astOK && new->nrange > 0 &&
          ( new->maxorder < 0 || new->maxorder > AST__MXORDHPX ) ) {
         astError( AST__LDERR, "astLoadMoc(Moc): Ill-formed Moc.", status );
         astError( AST__LDERR, "Missing or invalid MaxOrder (%d) for a Moc "
                   "containing %d range(s).", status, new->maxorder,
                   new->nrange );
      }

/* Get the maximum number of nested indices at the order in use. This is
   only well-defined when MaxOrder is valid, which is guaranteed above
   whenever any ranges are present. */
      max_nest = ( new->maxorder >= 0 && new->maxorder <= AST__MXORDHPX ) ?
                 12*( ONE << ( 2*new->maxorder ) ) : 0;

/* Read the ranges. The array holding them is extended as each range is
   read, rather than being allocated from the stated number of ranges, so
   that the memory used depends on the ranges actually present in the dump.
   A range that is missing from the dump reads as [0:0], which is rejected
   below as overlapping its predecessor. */
      new->range = NULL;
      llast = 0;
      ulast = 0;
      for( irange = 0; astOK && irange < new->nrange; irange++ ) {
         new->range = astGrow( new->range, irange + 1,
                               2*sizeof(*(new->range)) );
         if( !astOK ) break;
         pr = new->range + 2*irange;

         (void) sprintf( buff, "i%d", irange );
         low = astReadInt( channel, buff, 0 );
         (void) sprintf( buff, "j%d", irange );
         high = astReadInt( channel, buff, 0 );
         pr[ 0 ] = (int64_t) ( ( (uint64_t) (uint32_t) high << 32 ) | (uint32_t) low );

         (void) sprintf( buff, "k%d", irange );
         low = astReadInt( channel, buff, 0 );
         (void) sprintf( buff, "l%d", irange );
         high = astReadInt( channel, buff, 0 );
         pr[ 1 ] = (int64_t) ( ( (uint64_t) (uint32_t) high << 32 ) | (uint32_t) low );
         if( pr[ 1 ] <= 0 ) pr[ 1 ] = pr[ 0 ];

         if( pr[ 0 ] < 0 ) {
            astError( AST__LDERR, "astLoadMoc(Moc): Ill-formed Moc.",
                      status );
            astError( AST__LDERR, "Lower bound (%" PRId64 ") is negative.",
                      status, pr[ 0 ] );
            break;

         } else if( pr[ 1 ] >= max_nest ) {
            astError( AST__LDERR, "astLoadMoc(Moc): Ill-formed Moc.",
                      status );
            astError( AST__LDERR, "Upper bound (%" PRId64 ") is too high for "
                      "order %d.", status, pr[ 1 ], new->maxorder );
            break;

         } else if( pr[ 0 ] > pr[ 1 ] ) {
            astError( AST__LDERR, "astLoadMoc(Moc): Ill-formed Moc.",
                      status );
            astError( AST__LDERR, "Upper bound (%" PRId64 ") lower than lower "
                      "bound (%" PRId64 ").", status, pr[ 1 ], pr[ 0 ] );
            break;

         } else if( pr[ 0 ] <= ulast && irange != 0 ) {
            astError( AST__LDERR, "astLoadMoc(Moc): Ill-formed Moc.",
                      status );
            astError( AST__LDERR, "Range [%" PRId64 ":%" PRId64 "] overlaps range "
                      "[%" PRId64 ":%" PRId64 "].", status, pr[ 0 ], pr[ 1 ], llast,
                      ulast );
            break;
         }

         llast = pr[ 0 ];
         ulast = pr[ 1 ];
      }

/* Initialise other values */
      new->unc = NULL;
      new->basemesh = NULL;
      new->inorm = NULL;
      new->knorm = NULL;
      new->moclength = 0;
      new->mocarea = AST__BAD;
      new->meshdist = NULL;
      new->mdlen = 0;
      new->lbnd[ 0 ] = AST__BAD;
      new->lbnd[ 1 ] = AST__BAD;
      new->ubnd[ 0 ] = AST__BAD;
      new->ubnd[ 1 ] = AST__BAD;

/* An array of cached Mappings, one for each HEALPix order. Each
   Mapping goes from ICRS to 1-based grid indices in an HPX12
   projection at the corresponding order. These Mappings are
   created as they are needed. */
      for( order = 0; order <= AST__MXORDHPX; order++ ) {
         new->cached_maps[ order ] = NULL;
      }

/* If an error occurred, clean up by deleting the new Moc. */
      if ( !astOK ) new = astDelete( new );
   }

/* Return the new Moc pointer. */
   return new;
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

void astAddRegion_( AstMoc *this, int cmode, AstRegion *region, int *status ){
   if ( !astOK ) return;
   (**astMEMBER(this,Moc,AddRegion))( this, cmode, region, status );
}

int astGetMocType_( AstMoc *this, int *status ){
   if ( !astOK ) return 4;
   return (**astMEMBER(this,Moc,GetMocType))( this, status );
}

int astGetMocLength_( AstMoc *this, int *status ){
   if ( !astOK ) return 0;
   return (**astMEMBER(this,Moc,GetMocLength))( this, status );
}

double astGetMocArea_( AstMoc *this, int *status ) {
   if ( !astOK ) return 0.0;
   return (**astMEMBER(this,Moc,GetMocArea))( this, status );
}

AstFitsChan *astGetMocHeader_( AstMoc *this, int *status ) {
   if ( !astOK ) return NULL;
   return (**astMEMBER(this,Moc,GetMocHeader))( this, status );
}

void astGetMocData_( AstMoc *this, size_t mxsize, void *array, int *status ) {
   if ( !astOK ) return;
   (**astMEMBER(this,Moc,GetMocData))( this, mxsize, array, status );
}

void astGetMocString_( AstMoc *this, int json, size_t mxsize, char *string,
                       size_t *size, int *status ){
   if ( !astOK ) return;
   (**astMEMBER(this,Moc,GetMocString))( this, json, mxsize, string, size,
                                         status );
}

void astSetMaxOrder_( AstMoc *this, int value, int *status ){
   if ( !astOK ) return;
   (**astMEMBER(this,Moc,SetMaxOrder))( this, value, status );
}

void astClearMaxOrder_( AstMoc *this, int *status ){
   if ( !astOK ) return;
   (**astMEMBER(this,Moc,ClearMaxOrder))( this, status );
}

void astAddMocData_( AstMoc *this, int cmode, int negate, int maxorder,
                     int len, int nbyte, const void *data, int *status ) {
   if ( !astOK ) return;
   (**astMEMBER(this,Moc,AddMocData))( this, cmode, negate, maxorder, len,
                                       nbyte, data, status );
}

void astAddMocString_( AstMoc *this, int cmode, int negate, int maxorder,
                     size_t len, const char *string, int *json, int *status ) {
   if ( !astOK ) return;
   (**astMEMBER(this,Moc,AddMocString))( this, cmode, negate, maxorder, len,
                                         string, json, status );
}

void astAddCell_( AstMoc *this, int cmode, int order, int64_t npix, int *status ) {
   if ( !astOK ) return;
   (**astMEMBER(this,Moc,AddCell))( this, cmode, order, npix, status );
}

int astTestCell_( AstMoc *this, int order, int64_t npix, int parents, int *status ) {
   if ( !astOK ) return 0;
   return (**astMEMBER(this,Moc,TestCell))( this, order, npix, parents, status );
}

void astGetCell_( AstMoc *this, int icell, int *order, int64_t *npix,
                  int *status ) {
   if ( !astOK ) return;
   (**astMEMBER(this,Moc,GetCell))( this, icell, order, npix, status );
   return;
}



#define MAKE_ADDPIXELMASK_(X,Xtype) \
void astAddPixelMask8##X##_( AstMoc *this, int cmode, AstFrameSet *wcs, Xtype value, \
                            int oper, int flags, Xtype badval, const Xtype array[], \
                            const AstDim dims[2], int *status ) { \
   if ( !astOK ) return; \
   (**astMEMBER(this,Moc,AddPixelMask##X))( this, cmode, wcs, value, oper, \
                                            flags, badval, array, dims, status ); \
}
#if HAVE_LONG_DOUBLE     /* Not normally implemented */
MAKE_ADDPIXELMASK_(LD,long double)
#endif
MAKE_ADDPIXELMASK_(D,double)
MAKE_ADDPIXELMASK_(F,float)
MAKE_ADDPIXELMASK_(L,long int)
MAKE_ADDPIXELMASK_(UL,unsigned long int)
MAKE_ADDPIXELMASK_(I,int)
MAKE_ADDPIXELMASK_(UI,unsigned int)
MAKE_ADDPIXELMASK_(S,short int)
MAKE_ADDPIXELMASK_(US,unsigned short int)
MAKE_ADDPIXELMASK_(B,signed char)
MAKE_ADDPIXELMASK_(UB,unsigned char)
#undef MAKE_ADDPIXELMASK_


#define MAKE_ADDPIXELMASK_(X,Xtype) \
void astAddPixelMask4##X##_( AstMoc *this, int cmode, AstFrameSet *wcs, Xtype value, \
                            int oper, int flags, Xtype badval, const Xtype array[], \
                            const int dims[2], int *status ) { \
   AstDim dims8[2]; \
   if ( !astOK ) return; \
   dims8[ 0 ] = dims[ 0 ]; \
   dims8[ 1 ] = dims[ 1 ]; \
   (**astMEMBER(this,Moc,AddPixelMask##X))( this, cmode, wcs, value, oper, \
                                            flags, badval, array, dims8, status ); \
}
#if HAVE_LONG_DOUBLE     /* Not normally implemented */
MAKE_ADDPIXELMASK_(LD,long double)
#endif
MAKE_ADDPIXELMASK_(D,double)
MAKE_ADDPIXELMASK_(F,float)
MAKE_ADDPIXELMASK_(L,long int)
MAKE_ADDPIXELMASK_(UL,unsigned long int)
MAKE_ADDPIXELMASK_(I,int)
MAKE_ADDPIXELMASK_(UI,unsigned int)
MAKE_ADDPIXELMASK_(S,short int)
MAKE_ADDPIXELMASK_(US,unsigned short int)
MAKE_ADDPIXELMASK_(B,signed char)
MAKE_ADDPIXELMASK_(UB,unsigned char)
#undef MAKE_ADDPIXELMASK_





/* For debugging of astRegBaseMesh and astRegTrace...... */
#ifdef MESH_DEBUG

static void dump_corner( Corner *this, int order ) {
   static FILE *fd = NULL;
   int i;
   double alpha, beta;

   if( !fd ) {
      fd = fopen( "corners.asc", "w" );
      fprintf( fd, "# this ra dec alpha beta order int dist dist2 prev cell0 cell1 cell2 cell3\n");

   }

   alpha = cos( this->dec )*cos( this->ra );
   beta = cos( this->dec )*sin( this->ra );

   fprintf( fd, "%p %.10g %.10g %g %g %d %d ", this, this->ra, this->dec,
            alpha, beta, order, this->interior);
   if( this->dist == INT_MAX ) {
      fprintf(fd, "none " );
   } else {
      fprintf(fd, "%d ", this->dist );
   }
   if( this->dist2 == INT_MAX ) {
      fprintf(fd, "none " );
   } else {
      fprintf(fd, "%d ", this->dist2 );
   }
   fprintf( fd, "%p ", this->prev );
   for( i = 0; i < this->ncell; i++ ) fprintf(fd, "%p ", this->cells[i] );
   for( ; i < 4; i++ ) fprintf( fd, "null " );
   fprintf(fd, "\n");

}

static void dump_cell( AstMoc *this, Cell *cell, int order ) {
   int status_value;
   int *old_status;
   int *status;
   double x, y, ra, dec, alpha, beta;
   static FILE *fd = NULL;

   status_value = 0;
   status = &status_value;
   old_status = astWatch( status );

   if( !fd ) {
      fd = fopen( "cells.asc", "w" );
      fprintf( fd, "# this x18 y18 ix iy ra dec alpha beta order int iso prev bl tl tr br\n");

   }

   AstMapping *map = GetCachedMapping( this, order, "dump_cell",
                                       status );

   x = cell->ix;
   y = cell->iy;
   astTran2( map, 1, &x, &y, 0, &ra, &dec );
   alpha = cos( dec )*cos( ra );
   beta = cos( dec )*sin( ra );


   double x18 = ( ONE << (18 - order) )*( cell->ix - 0.5 ) + 0.5;
   double y18 = ( ONE << (18 - order) )*( cell->iy - 0.5 ) + 0.5;

   fprintf( fd, "%p %g %g %d %d %.10g %.10g %g %g %d %d %d %p ",
            cell, x18, y18, cell->ix, cell->iy,
            ra, dec, alpha, beta, order,
            cell->interior, cell->isolated, cell->prev );

   if( cell->bl ) {
      fprintf(fd, "%p ", cell->bl );
   } else {
      fprintf(fd, "null " );
   }

   if( cell->tl ) {
      fprintf(fd, "%p ", cell->tl );
   } else {
      fprintf(fd, "null " );
   }

   if( cell->tr ) {
      fprintf(fd, "%p ", cell->tr );
   } else {
      fprintf(fd, "null " );
   }

   if( cell->br ) {
      fprintf(fd, "%p ", cell->br );
   } else {
      fprintf(fd, "null " );
   }

   fprintf(fd, "\n");

   astWatch( old_status );

}


static void dump_moc( AstMoc *this, const char *fname, int *status ) {
   double *px, *py, *pa, *pb;
   FILE *fd;
   int64_t npix, *pr;
   int npoint, maxorder, irange, ix, iy;
   AstMapping *map;
   AstPointSet *ps, *ps2;
   double **ptr, **ptr2, alpha, beta;

   if( !astOK ) return;

   fd = fopen( fname, "w" );
   fprintf( fd, "# ix iy ra dec alpha beta\n");

   maxorder = astGetMaxOrder( this );
   map = GetCachedMapping( this, maxorder, "dump_moc", status );

   pr = this->range;
   for( irange = 0; irange < this->nrange; irange++, pr += 2 ){

      npoint = pr[ 1 ] - pr[ 0 ]  + 1;
      ps = astPointSet( npoint, 2, " ", status );
      ptr = astGetPoints( ps );
      if( astOK ) {
        px = ptr[ 0 ];
        py = ptr[ 1 ];
        for( npix = pr[ 0 ]; npix <= pr[1 ]; npix++ ) {
           NestedToXy( npix, maxorder, &ix, &iy );
           *(px++) = ix;
           *(py++) = iy;
        }
      }

      ps2 = astTransform( map, ps, 0, NULL );
      ptr2 = astGetPoints( ps2 );
      if( astOK ) {
        px = ptr[ 0 ];
        py = ptr[ 1 ];
        pa = ptr2[ 0 ];
        pb = ptr2[ 1 ];
        for( npix = pr[ 0 ]; npix <= pr[1 ]; npix++ ) {
           alpha = cos(*pb)*cos(*pa);
           beta = cos(*pb)*sin(*pa);
           fprintf( fd, "%g %g %g %g %g %g\n", *(px++), *(py++), *(pa++),
                    *(pb++), alpha, beta  );
        }
      }

      ps = astAnnul( ps );
      ps2 = astAnnul( ps2 );

   }

   fclose( fd );
}

#endif


