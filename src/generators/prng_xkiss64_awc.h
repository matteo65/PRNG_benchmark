/**
 * prng_xkiss64_awc.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * XKISS64/AWC is a 64-bit modificaiton of 32-bit KISS algorithm
 * (2007 version) by G. Marsaglia with parameters tuned by A.L. Voskov.
 * The initial 32-bit version with slightly altered parameters is known
 * as JKISS32 (see the paper by David Jones [1]).
 * It doesn't use multiplication: it is a combination or xorshift64,
 * discrete Weyl sequence and AWC (add with carry) generator.
 *
 * Note: AWC (add-with-carry) part is based on the next prime:
 *
 * \f[
 * m = (2^{55})^2 + (2^{55})^1 - 1
 * \f]
 *
 * So we use slightly more complex output function than the original KISS.
 * KISS64/AWC is probably one of the fastest modifications of KISS.
 *
 * References:
 *
 * 1. George Marsaglia. Fortran and C: United with a KISS. 2007.
 *    https://groups.google.com/g/comp.lang.fortran/c/5Bi8cFoYwPE
 * 2. George Marsaglia, Arif Zaman. A New Class of Random Number Generators //
 *    Ann. Appl. Probab. 1991. V. 1. N.3. P. 462-480
 *    https://doi.org/10.1214/aoap/1177005878
 * 3. David Jones, UCL Bioinformatics Group. Good Practice in (Pseudo) Random
 *    Number Generation for Bioinformatics Applications
 *    http://www0.cs.ucl.ac.uk/staff/D.Jones/GoodPracticeRNG.pdf
 * 4. https://talkchess.com/viewtopic.php?t=38313&start=10
 *
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "xkiss64_awc"

#define K64_AWC_MASK 0x7fffffffffffff
#define K64_AWC_SH 55
#define K64_WEYL_INC 0x9E3779B97F4A7C15

/**
 * KISS64/AWC PRNG state.
 */
typedef struct {
    uint64_t weyl; ///< Discrete Weyl sequence state.
    uint64_t xsh; ///< xorshift64 state.
    uint64_t awc_x0; ///< AWC state, \f$ x_{n-1}) \f$.
    uint64_t awc_x1; ///< AWC state, \f$ x_{n-2}) \f$.
    uint64_t awc_c; ///< AWC state, carry.
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    // xorshift64 part
    obj->xsh ^= obj->xsh << 13;
    obj->xsh ^= obj->xsh >> 17;
    obj->xsh ^= obj->xsh << 43;
    // AWC (add with carry) part
    uint64_t t = obj->awc_x0 + obj->awc_x1 + obj->awc_c;
    obj->awc_x1 = obj->awc_x0;
    obj->awc_c  = t >> K64_AWC_SH;
    obj->awc_x0 = t & K64_AWC_MASK;
    // Discrete Weyl sequence part
    obj->weyl += K64_WEYL_INC;
    // Combined output
    return ((obj->awc_x0 << 9) ^ obj->awc_x1) + obj->xsh + obj->weyl;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->awc_x0 = 0x123456789ABCDEFull & K64_AWC_MASK;
    obj->awc_x1 = 0x987654321FEDCBAull & K64_AWC_MASK;
    obj->awc_c  = (obj->awc_x0 == 0 && obj->awc_x1 == 0) ? 1 : 0;
    obj->xsh    = 0xABCDEF123456789ull;
    if (obj->xsh == 0) {
        obj->xsh = 0x123456789ABCDEF;
    }
    obj->weyl   = 0xFEDCBA987654321ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
