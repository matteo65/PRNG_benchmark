/**
 * prng_xorshift64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An optimized version of xorshift64 generator suggested by S.Vigna.
 * Behaves slightly better in birthday spacings/collision over tests
 * than the original XSH (xorshift64) with [13,17,43] parameters. And the
 * derived xorshift64* generator behaves better than `RanQ1` from "Numerical
 * Recipes" (doesn't fail birthday spacings/collision over tests in lower bits).
 *
 * References:
 * 
 * 1. Vigna S. An Experimental Exploration of Marsaglia's xorshift Generators,
 *    Scrambled // ACM Trans. Math. Softw. 2016. V. 42. N 4. Article ID 30.
 *    https://doi.org/10.1145/2845077
 *
 * The xorshift64* modiciation with non-linear output was suggesed by S.Vigna.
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

#define PRNG_NAME "xorshift64"

typedef struct {
    uint64_t x; ///< xorshift64 state
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->x ^= obj->x >> 12;
    obj->x ^= obj->x << 25;
    obj->x ^= obj->x >> 27;
    return obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
