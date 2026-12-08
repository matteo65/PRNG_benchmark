/**
 * prng_xkiss32sh_awc.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modification of KISS algorithm (2007 version) by J. Marsaglia
 * with parameters tuned by A.L. Voskov.
 * It doesn't use multiplication: it is a combination of SHR3
 * and AWC (add with carry) generator. Doesn't require 64-bit integers.
 *
 * References:
 *
 * 1. David Jones, UCL Bioinformatics Group. Good Practice in (Pseudo) Random
 *    Number Generation for Bioinformatics Applications
 *    http://www0.cs.ucl.ac.uk/staff/D.Jones/GoodPracticeRNG.pdf
 * 2. https://groups.google.com/g/comp.lang.fortran/c/5Bi8cFoYwPE
 * 3. https://talkchess.com/viewtopic.php?t=38313&start=10
 *
 * The KISS algorithm is developed by George Marsaglia, its JKISS version
 * was suggested by David Jones.
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "xkiss32sh_awc"

/**
 * prng_state_t PRNG state.
 */
typedef struct {
    uint32_t xs;
    uint32_t awc_x0;
    uint32_t awc_x1;
    uint32_t awc_c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    // xorshift32 part
    obj->xs ^= obj->xs << 13;
    obj->xs ^= obj->xs >> 17;
    obj->xs ^= obj->xs << 5;
    // AWC (add with carry) part
    uint32_t t = obj->awc_x0 + obj->awc_x1 + obj->awc_c;
    obj->awc_x1 = obj->awc_x0;
    obj->awc_c  = t >> 26;
    obj->awc_x0 = t & 0x3ffffff;
    // Combined output
    return obj->xs + ((obj->awc_x0 << 6) ^ obj->awc_x1);
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed_xs = 0x123456789ABCDEFull;
    uint64_t seed = 0x987654321FEDCBAull;
    obj->xs = seed_xs & 0xFFFFFFFF;
    if (obj->xs == 0) obj->xs = 0xDEADBEEF;
    obj->awc_x0 = (seed >> 32) & 0x3ffffff;
    obj->awc_x1 = seed & 0x3ffffff;
    obj->awc_c  = (obj->awc_x0 == 0 && obj->awc_x1 == 0) ? 1 : 0;
}

/**
 * Test values were obtained from the code itself.
 */

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
