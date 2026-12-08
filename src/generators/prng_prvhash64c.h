/**
 * prng_prvhash64c.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * prvhash64-core chaotic PRNG developed by Aleksey Vaneev.
 * It is a chaotic generator based on reversible mapping.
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

#define PRNG_NAME "prvhash64c"

typedef struct {
    uint64_t seed;
    uint64_t lcg;
    uint64_t hash;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->seed *= obj->lcg * 2U + 1U;
    const uint64_t rs = rotl64(obj->seed, 32);
    obj->hash += rs + 0xAAAAAAAAAAAAAAAA;
    obj->lcg += obj->seed + 0x5555555555555555;
    obj->seed ^= obj->hash;
    return obj->lcg ^ rs;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->seed = 0x123456789ABCDEFull;
    obj->lcg  = 0;
    obj->hash = 0;
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
