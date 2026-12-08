/**
 * prng_lcg32prime.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of classic 32-bit MCG with prime modulus.
 * The multiplier is taken from:
 *
 *  1. P. L'Ecuyer. Tables of linear congruential generators of different
 *  sizes and good lattice structure // Mathematics of Computation. 1999.
 *  V. 68. N. 225. P. 249-260
 *  http://dx.doi.org/10.1090/S0025-5718-99-00996-5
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

#define PRNG_NAME "lcg32prime"

typedef struct {
    uint32_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t a = 1588635695UL;
    const uint64_t m = 4294967291UL; // 2^32 - 5
    const uint64_t c = 123U;
    // Implementation for 64-bit systems
    obj->x = (uint32_t) ( (a * obj->x + c) % m );
    return obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
