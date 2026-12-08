/**
 * prng_msws_ctr.h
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

#define PRNG_NAME "msws_ctr"

/**
 * Middle-square Weyl sequence PRNG state.
 */
typedef struct {
    uint64_t ctr; ///< Counter
    uint64_t key; ///< "Weyl sequence" counter.
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t key = obj->key;
    uint64_t t, x, y, z;
    y = x = (obj->ctr++) * key; z = y + key;
    x = x*x + y; x = (x>>32) | (x<<32); // Round 1
    x = x*x + z; x = (x>>32) | (x<<32); // Round 2
    x = x*x + y; x = (x>>32) | (x<<32); // Round 3
    t = x = x*x + z; x = (x>>32) | (x<<32); // Round 4
    return t ^ ((x*x + y) >> 32); // Round 5
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->ctr = 0x123456789ABCDEFull;
    obj->key = 0xb5ad4eceda1ce2a9;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
