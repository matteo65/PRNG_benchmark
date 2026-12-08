/**
 * prng_ranq2.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * `Ranq2` pseudorandom number generator from "Numerical Recipes.
 * The Art of Scientific Computation" (3rd edition). It is a combined
 * generator resembling KISS or SuperDuper. However it fails the matrix rank
 * test batteries. It also rapidly fails PractRand 0.94.
 * Recipes".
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

#define PRNG_NAME "ranq2"

/**
 * RanQ2 PRNG state. It is a combination of xorshift64 LFSR and
 * MWC (multiply-with-carry) generator with 64-bit state. The generator
 * is taken from "Numerical Recipes".
 */
typedef struct {
    uint64_t v; ///< xorshift64 state
    uint64_t w; ///< MWC state
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->v ^= obj->v >> 17;
    obj->v ^= obj->v << 31;
    obj->v ^= obj->v >> 8;
    obj->w = 4294957665ULL * (obj->w & 0xFFFFFFFF) + (obj->w >> 32);
    return obj->w ^ obj->v;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->v = 0x123456789ABCDEFull;
    obj->w = 0x12345678 | (1ull << 32);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
