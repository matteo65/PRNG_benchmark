/**
 * prng_msws64x.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modification of "Middle-Square Weyl Sequence PRNG" that
 * uses 128-bit multiplication and XOR instead of rotations.
 * Passes `express`, `brief`, `default` and `full` batteries.
 *
 * References:
 *
 * 1. Bernard Widynski Middle-Square Weyl Sequence RNG
 *    https://arxiv.org/abs/1704.00358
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

#define PRNG_NAME "msws64x"

/**
 * Middle-square Weyl sequence PRNG state.
 */
typedef struct {
    uint64_t x; ///< Buffer for output function/
    uint64_t w; ///< "Weyl sequence" counter.
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t s = 0x9e3779b97f4a7c15;
    uint64_t sq_hi;
    obj->x += (obj->w += s);
    obj->x = unsigned_mul128(obj->x, obj->x, &sq_hi); // |32bit|32bit||32bit|32bit||
    obj->x ^= sq_hi; // Middle squares (64 bits) + XORing
    return obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->w = 0x987654321FEDCBAull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
