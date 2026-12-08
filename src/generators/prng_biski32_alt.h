/**
 * prng_biski32_alt.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * biski32_alt is a chaotic generator developed by Daniel Cota
 * modified by A.L. Voskov.
 * Its design resembles one round of Feistel network. Biski64
 * passes the `express`, `brief`, `default` and `full` battery. A minor
 * modification by A.L.Voskov allows it to passs the Hamming weights
 * distribution test (histogram) at large samples:
 *
 *    Hamming weights distribution test (histogram)
 *      Sample size, values:     137438953472 (2^37.00 or 10^11.14)
 *      Blocks analysis results
 *            bits |        z          p |    z_xor      p_xor
 *              32 |   -0.642       0.74 |   -0.182      0.572
 *              64 |   -0.072      0.529 |   -0.126       0.55
 *             128 |   -2.410      0.992 |   -0.669      0.748
 *             256 |    0.809      0.209 |   -1.344      0.911
 *             512 |    0.778      0.218 |   -0.304       0.62
 *            1024 |    1.068      0.143 |    1.316     0.0941
 *            2048 |    1.235      0.109 |   -0.930      0.824
 *            4096 |   -0.349      0.636 |    0.482      0.315
 *            8192 |    0.828      0.204 |   -0.803      0.789
 *           16384 |   -1.058      0.855 |   -0.180      0.572
 *      Final: z =  -2.410, p = 0.992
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

#define PRNG_NAME "biski32_alt"

typedef struct {
    uint32_t loop_mix;
    uint32_t mix;
    uint32_t ctr;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t output = obj->mix + obj->loop_mix;
    const uint32_t old_loop_mix = obj->loop_mix;
    obj->loop_mix = obj->ctr ^ obj->mix;
    obj->mix = (obj->mix ^ rotl32(obj->mix, 8)) + rotl32(old_loop_mix, 20);
    obj->ctr += 0x99999999;
    return output;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->loop_mix = 0x12345678;
    obj->mix = 0x87654321;
    obj->ctr = 0xABCDEF98;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
