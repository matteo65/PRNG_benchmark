/**
 * prng_ranrot64tiny.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modified RANROT generator with guaranteed minimal period 2^64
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

#define PRNG_NAME "ranrot64tiny"

typedef struct {
    uint64_t m1;
    uint64_t m2;
    uint64_t m3;
    uint64_t w;
} prng_state_t;

static uint64_t prng_next(prng_state_t *state)
{
    prng_state_t *obj = state;
    obj->w += 0x9E3779B97F4A7C15;
    uint64_t u = rotl64(obj->m1, 25) + rotl64(obj->m3, 17);
    u = u + rotl64(obj->w ^ (obj->w >> 32), obj->m2 & 0x3F);
    obj->m3 = obj->m2;
    obj->m2 = obj->m1;
    obj->m1 = u;
    return u;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->m1 = 0x123456789ABCDEFull;
    obj->m2 = 0x987654321FEDCBAull;
    obj->m3 = 0xABCDEF123456789ull;
    obj->w  = 0xFEDCBA987654321ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
