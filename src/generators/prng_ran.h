/**
 * prng_ran.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * `Ran` pseudorandom number generator from "Numerical Recipes.
 * The Art of Scientific Computation" (3rd edition). It is a combined
 * PractRand 0.94 up to 32 TiB.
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

#define PRNG_NAME "ran"

/**
 * Ran PRNG state. The generator is taken from
 * "Numerical Recipes" (3rd edition).
 */
typedef struct {
    uint64_t u; ///< 64-bit LCG state
    uint64_t v; ///< xorshift state
    uint64_t w; ///< MWC state
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    // 64-bit LCG part
    obj->u = obj->u * 2862933555777941757ull + 7046029254386353087ull;
    // xorshift32 part
    obj->v ^= obj->v >> 17;
    obj->v ^= obj->v << 31;
    obj->v ^= obj->v >> 8;
    // MWC part
    obj->w = 4294957665u * (obj->w & 0xffffffff) + (obj->w >> 32);
    // Output function (LCG is scrambled)
    uint64_t x = obj->u ^ (obj->u << 21);
    x ^= x >> 35;
    x ^= x << 4;
    return (x + obj->v) ^ obj->w;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    obj->v = 4101842887655102017ull;
    obj->w = 1;
    if (seed != 0) {
        seed ^= obj->v;
    }
    obj->u = seed ^ obj->v; (void) prng_next(obj);
    obj->v = obj->u; (void) prng_next(obj);
    obj->w = obj->v; (void) prng_next(obj);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
