/**
 * prng_xorgens256.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xorgens256 is a xorshift-like PRNG developed by R.P. Brent.
 * Its period \f$ is 2^{256} - 1. \f$
 * The next parameteres are used in this file:
 *
 *     r = 4, s = 3, a = 37, b = 27, c = 29, d = 33
 *
 * References:
 *
 * - Brent R.P. Some long-period random number generators using shifts and xors
 *   // ANZIAM J. 2007. V.48. P. C188--C202. https://doi.org/10.21914/anziamj.v48i0.40
 *   Proceedings of the 13th Biennial Computational Techniques and Applications
 *   Conference, CTAC-2006. Editors: Wayne Read  and A. J. Roberts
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

#define PRNG_NAME "xorgens256"

/**
 * Xorgens PRNG state
 */
typedef struct {
    uint64_t x;
    uint64_t y; 
    uint64_t z;
    uint64_t w;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t a = obj->x ^ (obj->x << 37); a ^= a >> 27; // shifts (a,b)
    uint64_t b = obj->y ^ (obj->y << 29); b ^= b >> 33; // shifts (c,d)
    obj->x = obj->y;
    obj->y = obj->z;
    obj->z = obj->w;
    obj->w = a ^ b;
    return obj->w;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0x987654321FEDCBAull;
    obj->z = 0xABCDEF123456789ull;
    if (obj->w == 0) { // State mustn't be all zeros
        obj->w = 0xDEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
