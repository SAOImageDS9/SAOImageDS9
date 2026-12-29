#if !defined( VPOLY_INCLUDED )   /* Include this file only once */
#define VPOLY_INCLUDED
/*
*+
*  Name:
*     vpoly.h

*  Purpose:
*     Interface to the arithmetic of polynomials in vpoly.c.

*  Description:
*     These functions are for use within the AST library only. They form
*     powers and Chebyshev values of the inputs of a polynomial, and add up
*     its terms, for a block of points or for one. Both give the same bits.
*     They know nothing of bad values. The results do not depend on
*     the processor or the compiler.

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
*     26-DEC-2026 (TIMJ):
*        Original version.
*-
*/

/* Constants. */
/* ========== */
/* The largest number of points that the block functions take. */
#define AST__VPOLY_BLOCK 256

/* Function prototypes. */
/* ==================== */
void astVpolyPowers( int, int, int, double * );
void astVpolyCheby( int, int, int, double * );
void astVpolyScale( int, double, double, double * );
void astVpolySum( int, int, int, const double *, int *const *,
                  double *const *, int, double * );
void astVpolyPowers1( int, double * );
void astVpolyCheby1( int, double * );
double astVpolyScale1( double, double, double );
double astVpolySum1( int, int, const double *, int *const *,
                     double *const * );

#endif
