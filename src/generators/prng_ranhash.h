/**
 * prng_ranhash.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * `Ranhash` pseudorandom number generator from "Numerical Recipes.
 * The Art of Scientific Computation" (3rd edition). It is a counter
 * based generator that fails only `hamming_distr` test from `default`
 * and `full` batteries.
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

#define PRNG_NAME "ranhash"

/**
 * Ranhash PRNG state. The generator is taken from
 * "Numerical Recipes" (3rd edition).
 */
typedef struct {
    uint64_t ctr; ///< 64-bit counter
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t v = obj->ctr++ * 3935559000370003845ULL + 2691343689449507681ULL;
    v ^= v >> 21;
    v ^= v << 37;
    v ^= v >> 4;
    v *= 4768777513237032717ULL;
    v ^= v << 20;
    v ^= v >> 41;
    v ^= v << 5;
    return v;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->ctr = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
