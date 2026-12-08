/**
 * prng_xkiss32_awc.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modification of KISS algorithm (2007 version) by J. Marsaglia
 * with parameters tuned by A.L. Voskov.
 * It doesn't use multiplication: it is a combination or xoroshiro64,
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

#define PRNG_NAME "xkiss32_awc"

/**
 * Xkiss32/AWC PRNG state.
 */
typedef struct {
    uint32_t s[2];
    uint32_t awc_x0;
    uint32_t awc_x1;
    uint32_t awc_c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    // xoroshiro64 part
    uint32_t s0 = obj->s[0], s1 = obj->s[1];
    s1 ^= s0;
    s0 = rotl32(s0, 26) ^ s1 ^ (s1 << 9); // a, b
    s1 = rotl32(s1, 13); // c
    obj->s[0] = s0; obj->s[1] = s1;
    // AWC (add with carry) part
    uint32_t t = obj->awc_x0 + obj->awc_x1 + obj->awc_c;
    obj->awc_x1 = obj->awc_x0;
    obj->awc_c  = t >> 26;
    obj->awc_x0 = t & 0x3ffffff;
    // Combined output
    return s0 + s1 + ((obj->awc_x0 << 6) ^ obj->awc_x1);
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t seed_xs = 0x123456789ABCDEFull;
    const uint64_t seed = 0x987654321FEDCBAull;
    obj->s[0] = (uint32_t) (seed_xs & 0xFFFFFFFF);
    obj->s[1] = (uint32_t) ((seed_xs >> 32) | 0x1);
    obj->awc_x0 = (uint32_t) ((seed >> 32) & 0x3ffffff);
    obj->awc_x1 = (uint32_t) (seed & 0x3ffffff);
    obj->awc_c  = (obj->awc_x0 == 0 && obj->awc_x1 == 0) ? 1 : 0;
}

/**
 * Test values were obtained from the code itself.
 */

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
