/**
 * prng_prvhash16cw.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * It is a modification of the prvhash64-core chaotic PRNG developed
 * by Aleksey Vaneev.
 * It is designed for testing the algorithm quality, not for practical
 * applications.
 *
 * WARNING! It has no guaranteed minimal period, bad seeds are theoretically
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged!
 *
 * References:
 *
 * 1. https://github.com/avaneev/prvhash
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

#define PRNG_NAME "prvhash16cw"

typedef struct {
    uint16_t seed;
    uint16_t lcg;
    uint16_t hash;
    uint16_t w;
} prng_state_t;

static inline uint16_t prng_state_t_get_bits(prng_state_t *obj)
{
    obj->w    = (uint16_t) (obj->w + 0x9E37U);
    obj->seed = (uint16_t) (obj->seed * (obj->lcg * 2U + 1U));
    const uint16_t rs = rotl16(obj->seed, 8);
    obj->hash  = (uint16_t) (obj->hash + rs + 0xAAAA);
    obj->lcg   = (uint16_t) (obj->lcg + obj->seed + obj->w);
    obj->seed ^= obj->hash;
    return obj->lcg ^ rs;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t hi = prng_state_t_get_bits(obj);
    uint32_t lo = prng_state_t_get_bits(obj);
    return (hi << 16) | lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->seed = (uint16_t) 0x123456789ABCDEFull;
    obj->lcg  = (uint16_t) 0x987654321FEDCBAull;
    obj->hash = (uint16_t) 0xABCDEF123456789ull;
    obj->w    = (uint16_t) 0xFEDCBA987654321ull;
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
