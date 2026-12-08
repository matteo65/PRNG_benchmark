/**
 * prng_ranrot16tiny.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modified RANROT generator with guaranteed minimal period 2^16
 * due to injection of the discrete Weyl sequence in its state. It is
 * a modification of RANROT PRNG made by A.L. Voskov.
 *
 * WARNING! The minimal guaranteed period is only 2^16, bad seeds are
 * theoretically possible. Usage of this generator for statistical, scientific
 * and engineering computations is strongly discouraged!
 *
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

#define PRNG_NAME "ranrot16tiny"

typedef struct {
    uint16_t m1;
    uint16_t m2;
    uint16_t m3;
    uint16_t w;
} prng_state_t;

static uint16_t prng_state_t_next(prng_state_t *obj)
{
    obj->w = (uint16_t) (obj->w + 0x9E37U);
    uint16_t u = (uint16_t) (rotl16(obj->m1, 7) + rotl16(obj->m3, 3));
    u = (uint16_t) (u + rotl16(obj->w ^ (obj->w >> 8), obj->m2 & 0xF));
    obj->m3 = obj->m2;
    obj->m2 = obj->m1;
    obj->m1 = u;
    return u;
}

static uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t hi = prng_state_t_next(obj);
    const uint32_t lo = prng_state_t_next(obj);
    return (hi << 16) | lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    obj->m1 = (uint16_t) seed;
    obj->m2 = (uint16_t) (seed >> 16);
    obj->m3 = (uint16_t) (seed >> 32);
    obj->w  = (uint16_t) (seed >> 48);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
