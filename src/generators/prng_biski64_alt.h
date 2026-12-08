/**
 * prng_biski64_alt.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * biski64_alt is a chaotic generator developed by Daniel Cota
 * modified by A.L. Voskov.
 * Its design resembles one round of Feistel network. Biski64
 * passes the `express`, `brief`, `default` and `full` battery. A minor
 * modification by A.L.Voskov allows it to passs the Hamming weights
 * distribution test (histogram) at large samples:
 *
 *    Hamming weights distribution test (histogram)
 *      Sample size, values:     274877906944 (2^38.00 or 10^11.44)
 *      Blocks analysis results
 *            bits |        z          p |    z_xor      p_xor
 *              64 |   -1.765      0.961 |   -1.302      0.903
 *             128 |   -0.840        0.8 |   -0.349      0.636
 *             256 |   -0.681      0.752 |    0.196      0.422
 *             512 |    0.491      0.312 |   -0.841        0.8
 *            1024 |   -0.764      0.778 |    1.257      0.104
 *            2048 |   -0.695      0.756 |    1.178      0.119
 *            4096 |    0.878       0.19 |    0.249      0.401
 *            8192 |   -0.201       0.58 |    0.335      0.369
 *           16384 |   -0.927      0.823 |    1.266      0.103
 *           32768 |   -1.086      0.861 |    0.838      0.201
 *      Final: z =  -1.765, p = 0.961
 *
 * However, it slightly slows it down.
 *
 * References:
 * 1. https://github.com/danielcota/biski64
 *
 * (c) 2025 Daniel Cota (https://github.com/danielcota/biski64)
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

#define PRNG_NAME "biski64_alt"

typedef struct {
    uint64_t loop_mix;
    uint64_t mix;
    uint64_t ctr;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t output = obj->mix + obj->loop_mix;
    const uint64_t old_loop_mix = obj->loop_mix;
    obj->loop_mix = obj->ctr ^ obj->mix;
    obj->mix = (obj->mix ^ rotl64(obj->mix, 16)) + rotl64(old_loop_mix, 40);
    obj->ctr += 0x9999999999999999;
    return output;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->loop_mix = 0x123456789ABCDEFull;
    obj->mix = 0x987654321FEDCBAull;
    obj->ctr = 0xABCDEF123456789ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
