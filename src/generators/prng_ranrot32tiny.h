/**
 * prng_ranrot32tiny.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modified RANROT generator with guaranteed minimal period 2^32
 * due to injection of the discrete Weyl sequence in its state. It is
 * a modification of RANROT PRNG made by A.L. Voskov.
 *
 * WARNING! The minimal guaranteed period is only 2^32, bad seeds are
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

#define PRNG_NAME "ranrot32tiny"

typedef struct {
    uint32_t m1;
    uint32_t m2;
    uint32_t m3;
    uint32_t w;
} prng_state_t;

static uint64_t prng_next(prng_state_t *state)
{
    prng_state_t *obj = state;
    obj->w += 0x9E3779B9;
    uint32_t u = rotl32(obj->m1, 11) + rotl32(obj->m3, 7);
    u = u + rotl32(obj->w ^ (obj->w >> 16), obj->m2 & 0x1F);
    obj->m3 = obj->m2;
    obj->m2 = obj->m1;
    obj->m1 = u;
    return u;
}

static inline void prng_seed(prng_state_t *obj)
{
    seed64_to_2x32(&obj->m1, &obj->m2);
    seed64_to_2x32(&obj->m3, &obj->w);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
