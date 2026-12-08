/**
 * prng_sapparot2.h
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

#define PRNG_NAME "sapparot2"

typedef struct {
    uint32_t a;
    uint32_t b;
    uint32_t c;
} prng_state_t;

#define C_RTR 7
#define C_SH 27
#define PHI 0x9e3779b9

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t m;
    
    obj->c += obj->a;
    obj->c = rotl32(obj->c, (int) (obj->b >> C_SH));
    obj->b = (obj->b + ((obj->a << 1) + 1)) ^ rotl32(obj->b, 5);
    obj->a += PHI;
    obj->a = rotl32(obj->a, C_RTR);
    m = obj->a;
    obj->a = obj->b;
    obj->b = m;
    return obj->c ^ obj->b ^ obj->a;
}

static inline void prng_seed(prng_state_t *obj)
{
    seed64_to_2x32(&obj->a, &obj->b);
    obj->c = 0x12345678;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
