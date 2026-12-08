/**
 * prng_sqxor32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * PRNG inspired by the Von Neumann middle squares method and
 * its modification by B.Widynski. This version has reduced 32-bit
 * state and reduced period (2^{32}).
 * "Weyl sequence" variant passes SmallCrush but fails
 * the next tests in Crush:
 * - 76  LongestHeadRun, r = 0          1.6e-10
 * - 78  PeriodsInStrings, r = 0         1.1e-8
 * It also fails PractRand after generating 32GiB of data.
 *
 * "Counter" variant rapidly fails PractRand.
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

#define PRNG_NAME "sqxor32"

/**
 * SQXOR 32-bit PRNG state.
 */
typedef struct {
    uint32_t w; ///< "Weyl sequence" counter state
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t s = 0x9E3779B9;
    const uint32_t ww = obj->w += s; // "Weyl sequence" variant
    // Round 1
    uint64_t sq = ((uint64_t) ww) * ww; // |16bit|16bit||16bit|16bit||
    uint32_t x = (uint32_t) ((sq >> 32) ^ sq); // Middle squares (32 bits) + XORing
    // Round 2
    sq = (uint64_t) x * ww;
    x = (uint32_t) ((sq >> 32) ^ sq); // Middle squares (64 bits) + XORing
    // Return the result
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->w = 0x12345678;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
