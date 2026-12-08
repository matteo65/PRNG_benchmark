/**
 * prng_pcg32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * PCG32 PRNG implementation.
 * PCG (permuted congruental generators) is a family of pseudorandom
 * number generators invented by M.E. O'Neill. The PCG32 is a version with
 * test suite. It also passes SmallCrush, Crush and BigCrush batteries from
 * TestU01. However, it fails the TMFn test from PractRand 0.94 at 64 TiB.
 * 
 * (https://pcg-random.org).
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

#define PRNG_NAME "pcg32"

typedef struct {
    uint64_t state; ///< LCG state
    uint64_t inc;   ///< LCG increment, must be odd
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t xorshifted = (uint32_t) ( ((obj->state >> 18) ^ obj->state) >> 27 );
    const int rot = (int) (obj->state >> 59);
    obj->state = obj->state * 6364136223846793005ull + obj->inc;

    return rotr32(xorshifted, rot);
}

static inline void prng_seed(prng_state_t *obj)
{

    obj->state = 0x123456789ABCDEFull;
    obj->inc   = 0x987654321FEDCBAull | 1;

}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
