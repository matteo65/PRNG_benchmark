/**
 * prng_ranq1.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * `Ranq1` pseudorandom number generator from "Numerical Recipes.
 * The Art of Scientific Computation" (3rd edition). It is a modification
 * of classical xorshift64* PRNG. Its lower bits have a low linear
 * complexity. It also fails the `bspace32_2d` test and the 64-bit birthday
 * paradox test.
 * The xorshift64* modiciation with non-linear output was suggesed by S.Vigna.
 * The `Ranq1` variant was suggested by the authors of "Numerical Recipes".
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

#define PRNG_NAME "ranq1"

/**
 * RanQ1 PRNG state. The generator is taken
 * from "Numerical Recipes" (3rd edition).
 */
typedef struct {
    uint64_t v; ///< xorshift64 state
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->v ^= obj->v >> 21;
    obj->v ^= obj->v << 35;
    obj->v ^= obj->v >> 4;
    return obj->v * 2685821657736338717ULL;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    obj->v = 4101842887655102017ULL;
    if (seed != obj->v) {
        obj->v ^= seed;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
