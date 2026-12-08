/**
 * prng_arxfw32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * ARX-FW-32 experimental chaotic generator.
 * A simple and moderately fast chaotic generator. Its period
 * cannot be less than 2^32 due to a linear counter-based part.
 * The "FW" means "Feystel-Weyl"
 *
 * WARNING! The minimal guaranteed period is only 2^32, the average
 * period is about 2^95, bad seeds are theoretically possible.
 * Usage of this generator for statistical, scientific and engineering
 * computations is not recommended!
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

#define PRNG_NAME "arxfw32"

/**
 * arxfw32 PRNG state.
 */
typedef struct {
    uint32_t a;
    uint32_t b;
    uint32_t w;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t a = obj->a, b = obj->b;
    const uint32_t out = a ^ b;
    b += obj->w;
    a += ( rotl32(b, 7) ^ rotl32(b, 16) ^ b );
    b ^= ( rotl32(a, 13) + rotl32(a, 16) + a );
    obj->a = b;
    obj->b = a;
    obj->w++;
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x12345678;
    obj->b = 0x87654321;
    obj->w = 0xABCDEF98;
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
