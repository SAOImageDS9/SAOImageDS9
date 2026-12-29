#if !defined( VMATH_BUILD_INCLUDED )
#define VMATH_BUILD_INCLUDED
/*
*  Name:
*     vmath_build.h

*  Purpose:
*     Choose how loops that a compiler can vectorise are built.

*  Description:
*     This private header is for the files of AST whose arithmetic must be
*     done exactly as it is written, and whose loops are compiled more than
*     once on x86-64 so that the best build for a processor can be chosen
*     when it is used. It holds the macros that say which builds there are,
*     the attributes for them, the functions that ask what the processor
*     has, and a fused multiply-add.

*  Notes:
*     - The build systems give each file that includes this one the compiler
*     options that it needs (see AST_VMATH_FLAGS in CMakeLists.txt and
*     VMATH_CFLAGS in configure.ac).
*     - It must be included after config.h, and at the top level of a file,
*     before any function.
*     - It uses no other part of AST, so that a test program can include it.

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
*        Original version, from vmath.c.
*/

#include <float.h>
#include <math.h>

/* Compilers without an option to stop them fusing a multiplication and an
   addition may obey this standard pragma. GCC does not know it, but has the
   option. */
#if !defined( __GNUC__ ) || defined( __clang__ )
#pragma STDC FP_CONTRACT OFF
#endif

/* Macros. */
/* ======= */

/* The arithmetic relies on each operation being rounded to a double, and on
   operations not being rearranged. Where the compiler does not promise that,
   vmath.c uses the platform's libm for everything. Not every compiler says so
   when it may rearrange operations, so the build systems also turn that
   off. */
#if defined( __FAST_MATH__ ) || defined( __ASSOCIATIVE_MATH__ ) || \
    !defined( FLT_EVAL_METHOD ) || FLT_EVAL_METHOD != 0
#define VMATH_LIBM_ONLY 1
#else
#define VMATH_LIBM_ONLY 0
#endif

/* Functions that must be inlined for the loops that use them to be
   vectorised, and functions that must not be. */
#if defined( __GNUC__ )
#define VMATH_INLINE inline __attribute__((always_inline))
#define VMATH_NOINLINE __attribute__((noinline))
#else
#define VMATH_INLINE inline
#define VMATH_NOINLINE
#endif

/* Whether every processor this file is being compiled for has a fused
   multiply-add. */
#if defined( __FMA__ ) || defined( __aarch64__ ) || \
    defined( __ARM_FEATURE_FMA ) || defined( __powerpc64__ ) || \
    defined( __s390x__ ) || ( defined( __riscv_flen ) && __riscv_flen >= 64 )
#define VMATH_HAS_FMA 1
#else
#define VMATH_HAS_FMA 0
#endif

/* Whether to hold a second build of the loops, for x86-64 processors with AVX2
   and FMA. There is no need if this file is being compiled for only such
   processors. */
#if HAVE_VMATH_AVX2 && defined( __x86_64__ ) && !VMATH_LIBM_ONLY && \
    !( defined( __AVX2__ ) && defined( __FMA__ ) )
#define VMATH_USE_AVX2 1
#else
#define VMATH_USE_AVX2 0
#endif

/* Whether to hold another build of the loops, for x86-64 processors with
   AVX-512. Again there is no need if this file is being compiled for only
   such processors. The build systems give this file an option that makes the
   vectors 512 bits wide in either case. */
#if HAVE_VMATH_AVX512 && defined( __x86_64__ ) && !VMATH_LIBM_ONLY && \
    !( defined( __AVX512F__ ) && defined( __AVX512DQ__ ) && \
       defined( __AVX512VL__ ) && defined( __FMA__ ) )
#define VMATH_USE_AVX512 1
#else
#define VMATH_USE_AVX512 0
#endif

/* The attributes of a function compiled for each of those builds. */
#define VMATH_AVX2 __attribute__((target("avx2,fma")))
#define VMATH_AVX512 \
   __attribute__((target("avx2,fma,avx512f,avx512dq,avx512vl")))

/* A fused multiply-add: a single instruction where the processor has one. */
#if defined( __GNUC__ )
#define VMATH_FMA(a,b,c) __builtin_fma( (a), (b), (c) )
#else
#define VMATH_FMA(a,b,c) fma( (a), (b), (c) )
#endif

/* a*b + c, rounded once if the local variable "use_fma" is non-zero and twice
   otherwise. In a loop to be vectorised "use_fma" should be a constant, and
   zero for a processor without the instruction, where VMATH_FMA is a call to
   a function. */
#define MA(a,b,c) ( use_fma ? VMATH_FMA( (a), (b), (c) ) : (a)*(b) + (c) )

/* Functions. */
/* ========== */

#if VMATH_USE_AVX2
static int HaveAvx2( void ) {
/*
*  Name:
*     HaveAvx2

*  Purpose:
*     Does the processor running this have AVX2 and FMA?

*  Description:
*     The compiler's support library asks the processor once and keeps the
*     answer, so this is cheap enough to ask for each block.
*/
   return __builtin_cpu_supports( "avx2" ) && __builtin_cpu_supports( "fma" );
}
#endif

#if VMATH_USE_AVX512
static int HaveAvx512( void ) {
/*
*  Name:
*     HaveAvx512

*  Purpose:
*     Does the processor running this have everything that the build for
*     AVX-512 uses?

*  Description:
*     This is as cheap as HaveAvx2. The answer is no if the operating system
*     does not support the wider registers.
*/
   return __builtin_cpu_supports( "avx512f" ) &&
          __builtin_cpu_supports( "avx512dq" ) &&
          __builtin_cpu_supports( "avx512vl" ) &&
          __builtin_cpu_supports( "avx2" ) && __builtin_cpu_supports( "fma" );
}
#endif

#endif
