#if !defined( VSPLINE_INCLUDED )   /* Include this file only once */
#define VSPLINE_INCLUDED
/*
*+
*  Name:
*     vspline.h

*  Purpose:
*     Interface to the arithmetic of bivariate splines in vspline.c.

*  Description:
*     These functions are for use within the AST library only. They
*     evaluate a pair of splines, and their derivatives, for a block of
*     points, and do the arithmetic of an iterative inverse. The result for
*     a point does not depend on the others in the block, or on the
*     processor or the compiler. They know nothing of bad values, or of
*     positions at which a spline has no value.

*  Copyright:
*     Copyright (C) 2026 Association of Universities for Research in
*     Astronomy (AURA)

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
*     TIMJ: Tim Jenness (NOIRLab)

*  History:
*     27-DEC-2026 (TIMJ):
*        Original version.
*-
*/

/* Constants. */
/* ========== */
/* The highest order of a spline (six is a quintic). */
#define AST__VSPLINE_MAXK 6

/* The largest number of points in a block. */
#define AST__VSPLINE_BLOCK 64

/* Type definitions. */
/* ================= */
/* Two bivariate splines, u and v, with the same knots. "kx" and "ky" are
   their orders and "nx" and "ny" the numbers of coefficients on each axis.
   "tx" has nx + kx knots and "ty" has ny + ky, in increasing order. The
   coefficient with index i on the x axis and j on the y axis is element
   i + nx*j of "cu" or "cv". */
typedef struct AstVspline {
   int kx;
   int ky;
   int nx;
   int ny;
   const double *tx;
   const double *ty;
   const double *cu;
   const double *cv;
} AstVspline;

/* Function prototypes. */
/* ==================== */
void astVsplineEval( const AstVspline *, int, const double *, const double *,
                     int, double *const * );
void astVsplineGuess( int, const double *, const double *, double * );
void astVsplineStep( int, const double *const *, double, double, double,
                     double *, double *, int * );

#endif
