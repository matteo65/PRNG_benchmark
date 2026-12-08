/**
 * prng_lcg61prime.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Just 61-bit LCG that returns the lower 32 bits.
 *
 * References:
 *
 * 1. P. L'Ecuyer. Tables of linear congruential generators of different
 *    sizes and good lattice structure // Mathematics of Computation. 1999.
 *    V. 68. N. 225. P. 249-260
 *    http://dx.doi.org/10.1090/S0025-5718-99-00996-5
 * 2. https://programmingpraxis.com/2014/01/14/minimum-standard-random-number-generator/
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

#define PRNG_NAME "lcg61prime"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t m = 0x1FFFFFFFFFFFFFFFU; // 2^61 - 1
    uint64_t lo, hi;
    lo = unsigned_mul128(1070922063159934167U, obj->x, &hi);
    const uint64_t lo61 = lo & m, hi61 = (hi << 3) | (lo >> 61);
    obj->x = lo61 + hi61;
    if (obj->x >= m)
        obj->x -= m;
    return obj->x & 0xFFFFFFFFU;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull | 0x1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
