/**
 * prng_arxfw64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * ARX-FW-64 experimental chaotic generator.
 * A simple and moderately fast chaotic generator. Its period
 * cannot be less than 2^64 due to a linear counter-based part.
 * The "FW" means "Feystel-Weyl"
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

#define PRNG_NAME "arxfw64"

/**
 * arxfw64 PRNG state.
 */
typedef struct {
    uint64_t a;
    uint64_t b;
    uint64_t w;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t a = obj->a, b = obj->b;
    const uint64_t out = a ^ b;
    b += obj->w;
    a += ( rotl64(b, 13) ^ rotl64(b, 32) ^ b );
    b ^= ( rotl64(a, 57) + rotl64(a, 32) + a );
    obj->a = b;
    obj->b = a;
    obj->w++;
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x123456789ABCDEFull;
    obj->b = 0x987654321FEDCBAull;
    obj->w = 0xABCDEF123456789ull;
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
