/**
 * prng_sqxor.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * PRNG inspired by the Von Neumann middle squares method and
 * its modification by B.Widynski. Requires 128-bit integers.
 * Passes SmallCrush, Crush and BigCrush batteries
 * ("Weyl sequence" variant).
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

#define PRNG_NAME "sqxor"

/**
 * SQXOR 64-bit PRNG state.
 */
typedef struct {
    uint64_t w; ///< "Weyl sequence" counter state
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t s = 0x9E3779B97F4A7C15;
    const uint64_t ww = obj->w += s; // "Weyl sequence" variant
    uint64_t sq_hi;
    // Round 1
    uint64_t x = unsigned_mul128(ww, ww, &sq_hi); // |32bit|32bit||32bit|32bit||
    x ^= sq_hi; // Middle squares (64 bits) + XORing
    // Round 2
    //sq = ((__int128) x) * ww; // Slower but a little more reliable
    x = unsigned_mul128(x, x, &sq_hi);
    x ^= sq_hi; // Middle squares (64 bits) + XORing
    // Return the result
    return x;
}

/**
 * Self-test to prevent problems during re-implementation
 * in MSVC and other plaforms that don't support int128.
 */

static inline void prng_seed(prng_state_t *obj)
{
    obj->w = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
