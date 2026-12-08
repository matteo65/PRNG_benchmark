/**
 * prng_splitmix32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * References:
 *
 * 1. https://github.com/umireon/my-random-stuff/blob/master/xorshift/splitmix32.c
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

#define PRNG_NAME "splitmix32"

/**
 * SplitMix32 32-bit PRNG state.
 */
typedef struct {
    uint32_t w; /**< "Weyl sequence" counter state */
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    const uint32_t c = 0x9E3779B9;
    uint32_t s = (obj->w += c);
    s ^= s >> 16;
    s *= 0x85ebca6b;
    s ^= s >> 13;
    s *= 0xc2b2ae35;
    s ^= s >> 16;
    return s;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->w = 0x12345678;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
