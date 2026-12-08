/**
 * prng_mulberry32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Mulberry32 generator by Tommy Ettinger
 * Similar to SplitMix: based on 32-bit "discrete Weyl sequence"
 * scrambled by some output function.
 *
 * 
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

#define PRNG_NAME "mulberry32"

/**
 * Mulberry 32-bit PRNG state.
 */
typedef struct {
    uint32_t w; ///< "Weyl sequence" counter state
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t z = (obj->w += 0x6D2B79F5U);
    z = (z ^ (z >> 15)) * (z | 1U);
    z ^= z + (z ^ (z >> 7)) * (z | 61U);
    return z ^ (z >> 14);
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->w = 0x12345678;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
