/**
 * prng_msws64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implementatio of "Middle-Square Weyl Sequence PRNG" 
 * Passes SmallCrush, Crush, ??? and ???.
 * References:
 *
 * 1. Bernard Widynski Middle-Square Weyl Sequence RNG
 *    https://arxiv.org/abs/1704.00358
 * 2. https://news.ycombinator.com/item?id=39733685
 *
 * It uses 64-bit LCG instead of "discrete Weyl sequence", the multiplier
 * quality was tested by Knuth's spectral test and requirements from TAOCP2
 * for MCGs (see section 3.2.1.2).
 *
 * PractRand 0.94: >=1 TiB, 0.41 cpb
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

#define PRNG_NAME "msws64"

/**
 * Middle-square Weyl sequence PRNG state.
 */
typedef struct {
    uint64_t x; ///< Buffer for output function
    uint64_t mcg; ///< 64-bit MCG generator
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t s = 0xe9acc0f334e93bd5ull;
    obj->x = obj->x * obj->x + (obj->mcg *= s);
    obj->x = (obj->x >> 32) | (obj->x << 32);
    return obj->x ^ obj->mcg;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x   = 0x123456789ABCDEFull;
    obj->mcg = 0x987654321FEDCBAull | 0x1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
