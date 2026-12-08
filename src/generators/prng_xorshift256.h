/**
 * prng_xorshift256.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xorshift256 is a 64-bit modification of the classical xorshift
 * generator suggested by G. Marsaglia.
 * The shifts triples for xorshift256 were found by Yura Sokolov.
 * especially `hamming_distr` and `bspace` tests.
 *
 * References:
 *
 * 1. https://github.com/funny-falcon/xorshift256and192
 * 2. Marsaglia G. Xorshift RNGs // Journal of Statistical Software. 2003.
 *   V. 8. N. 14. P.1-6. https://doi.org/10.18637/jss.v008.i14
 *
 * the xorshift256 modification was designed by Yura Sokolov. Tuning and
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

#define PRNG_NAME "xorshift256"

/**
 * Xorshift256 PRNG state
 */
typedef struct {
    uint64_t x;
    uint64_t y; 
    uint64_t z;
    uint64_t w;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t t = obj->x ^ (obj->x << 25); // a
    t ^= t >> 1; // b
    obj->x = obj->y;
    obj->y = obj->z;
    obj->z = obj->w;
    obj->w = (obj->w ^ (obj->w >> 36)) ^ t; // c
    return obj->z;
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
