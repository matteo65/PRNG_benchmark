/**
 * prng_xkiss32_awc_rot.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modification of KISS algorithm (2007 version) by J. Marsaglia
 * with parameters tuned by A.L. Voskov to get rid of integers overflows
 * that may be useful for porting to Modula-2 and Oberon.
 * It doesn't use multiplication: it is a combination or xoroshiro64,
 * and AWC (add with carry) generator. Doesn't require 64-bit integers.
 * Actually this is PRNG is an experimental attempt to make high quality PRNG
 * for Oberon-07 with the next restrictions:
 *
 * - No integer overflows during addition and multiplication.
 * - Only ROR, LSH and bitwise XOR are allowed inside LFSR part.
 * - Only 32-bit integers are allowed.
 *
 * PractRand 0.94 at least up to 16 TiB.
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

#define PRNG_NAME "xkiss32_awc_rot"

/**
 * XKISS32/AWC/ROT pseudorandom number generator state.
 */
typedef struct {
    uint32_t x;
    uint32_t awc_x0;
    uint32_t awc_x1;
    uint32_t awc_c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    // LFSR part
    obj->x ^= obj->x << 1;
    obj->x ^= rotl32(obj->x, 9) ^ rotl32(obj->x, 27);
    // AWC part
    uint32_t t = obj->awc_x0 + obj->awc_x1 + obj->awc_c;
    obj->awc_x1 = obj->awc_x0;
    obj->awc_c  = t >> 26;
    obj->awc_x0 = t & 0x3ffffff;
    // Output function
    uint32_t u = (obj->awc_x0 << 6) ^ (obj->awc_x1 * 29u);
    return obj->x ^ u;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
    if (obj->x == 0) {
        obj->x = 0xDEADBEEF;
    }
    uint64_t seed = 0x123456789ABCDEFull;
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
