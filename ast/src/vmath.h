#if !defined( VMATH_INCLUDED )   /* Include this file only once */
#define VMATH_INCLUDED
/*
*+
*  Name:
*     vmath.h

*  Purpose:
*     Interface to the trigonometric kernels in vmath.c.

*  Description:
*     These functions are for use within the AST library only. They give
*     the arctangent, sine and cosine without calling the platform's libm
*     for any but unusual arguments, so their results do not depend on the
*     platform's libm. See vmath.c for their accuracy, and for how they
*     depend on the processor.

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
*     25-DEC-2026 (TIMJ):
*        Original version.
*-
*/

/* Constants. */
/* ========== */
/* The largest number of points that the block functions take. */
#define AST__VMATH_BLOCK 256

/* Function prototypes. */
/* ==================== */
void astVmathCartToSph( int, double, double, const double *, const double *,
                        const double *, double *, double * );
void astVmathSphToCart( int, double, const double *, const double *,
                        double *, double *, double * );

#endif
