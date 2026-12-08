/**
 * prng_sapparot2_64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Sapparot2 is a chaotic generator.
 * References:
 *
 * 1. Ilya O. Levin. Sapparot-2 Fast Pseudo-Random Number Generator.
 *    http://www.literatecode.com/sapparot2
 *
 * WARNING! IT HAS NO GUARANTEED MINIMAL PERIOD! BAD SEEDS ARE POSSIBLE!
 * DON'T USE THIS PRNG FOR ANY SERIOUS WORK! The author uses rotations
 * in the "discrete Weyl sequence" part without proof of a minimal cycle
 * of an updated counter part.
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

#define PRNG_NAME "sapparot2_64"

typedef struct {
    uint64_t a;
    uint64_t b;
    uint64_t c;
} prng_state_t;

#define PHI 0x9E3779B97F4A7C55U
#define C_RTR 13
#define C_SH  58

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t m;
    
    obj->c += obj->a;
    obj->c = rotl64(obj->c, (int) (obj->b >> C_SH));
    obj->b = (obj->b + ((obj->a << 1) + 1)) ^ rotl64(obj->b, 5);
    obj->a += PHI;
    obj->a = rotl64(obj->a, C_RTR);
    m = obj->a;
    obj->a = obj->b;
    obj->b = m;
    return obj->c ^ obj->b ^ obj->a;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x123456789ABCDEFull;
    obj->b = 0x987654321FEDCBAull;
    obj->c = 0xABCDEF123456789ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
