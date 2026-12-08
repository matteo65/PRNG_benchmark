/**
 * prng_prvhash64cw.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * prvhash64-core-weyl is based on chaotic PRNG developed
 * by Aleksey Vaneev.
 * It is a chaotic generator based on reversible mapping.
 * The "discrete Weyl sequence" (a counter) was added by A.L. Voskov
 * to provide a proven period not less than 2^64.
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

#define PRNG_NAME "prvhash64cw"

typedef struct {
    uint64_t seed;
    uint64_t lcg;
    uint64_t hash;
    uint64_t w;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->w += 0x9E3779B97F4A7C15;
    obj->seed *= obj->lcg * 2U + 1U;
    const uint64_t rs = rotl64(obj->seed, 32);
    obj->hash += rs + 0xAAAAAAAAAAAAAAAA;
    obj->lcg += obj->seed + obj->w;
    obj->seed ^= obj->hash;
    return obj->lcg ^ rs;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->seed = 0x123456789ABCDEFull;
    obj->lcg  = 0x987654321FEDCBAull;
    obj->hash = 0xABCDEF123456789ull;
    obj->w    = 0xFEDCBA987654321ull;
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
