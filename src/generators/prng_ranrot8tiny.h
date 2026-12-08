/**
 * prng_ranrot8tiny.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modified RANROT generator with guaranteed minimal period 2^8
 * due to injection of the discrete Weyl sequence in its state. It is
 * a modification of RANROT PRNG made by A.L. Voskov.
 * pseudorandom number generator.
 * The RANROT generators were suggested by Agner Fog.
 *
 *  1. Agner Fog. Chaotic Random Number Generators with Random Cycle Lengths.
 *     2001. https://www.agner.org/random/theory/chaosran.pdf
 *  2. https://www.agner.org/random/discuss/read.php?i=138#138
 *  3. https://pracrand.sourceforge.net/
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

#define PRNG_NAME "ranrot8tiny"

typedef struct {
    uint8_t m1;
    uint8_t m2;
    uint8_t m3;
    uint8_t w;
} prng_state_t;

static uint8_t prng_state_t_next(prng_state_t *obj)
{
    obj->w = (uint8_t) (obj->w + 151u);
    uint8_t u = (uint8_t) (rotl8(obj->m1, 5) + rotl8(obj->m3, 3));
    u = (uint8_t) (u + rotl8(obj->w ^ (obj->w >> 4), obj->m2 & 0x7));
    obj->m3 = obj->m2;
    obj->m2 = obj->m1;
    obj->m1 = u;
    return u;
}

static uint64_t prng_next(prng_state_t *obj)
{
    union {
        uint8_t u8[4];
        uint32_t u32;
    } out;
    out.u8[0] = prng_state_t_next(obj);
    out.u8[1] = prng_state_t_next(obj);
    out.u8[2] = prng_state_t_next(obj);
    out.u8[3] = prng_state_t_next(obj);
    return out.u32;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    obj->m1 = (uint8_t) seed;
    obj->m2 = (uint8_t) (seed >> 8);
    obj->m3 = (uint8_t) (seed >> 16);
    obj->w  = (uint8_t) (seed >> 24);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
