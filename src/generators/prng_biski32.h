/**
 * prng_biski32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * biski32 is a chaotic generator developed by Daniel Cota.
 * Its design resembles one round of Feistel network. It has
 * two version: `v2` (default) that passes based on the suggestion
 * from [2] and the `v1` (the original version) from [1] that 
 * fails the Hamming weights distribution test (histogram) at large
 * samples (`hamming_distr`):
 *
 *    Hamming weights distribution test (histogram)
 *      Sample size, values:     137438953472 (2^37.00 or 10^11.14)
 *      Blocks analysis results
 *            bits |        z          p |    z_xor      p_xor
 *              32 |   -0.400      0.656 |   -0.080      0.532
 *              64 |    1.165      0.122 |   -0.754      0.775
 *             128 |   -0.396      0.654 |    8.256   7.54e-17
 *             256 |   -0.711      0.762 |    4.613   1.99e-06
 *             512 |    0.625      0.266 |   -0.012      0.505
 *            1024 |    0.936      0.175 |    2.203     0.0138
 *            2048 |   -0.429      0.666 |    0.611      0.271
 *            4096 |   -1.041      0.851 |   -1.367      0.914
 *            8192 |   -1.407       0.92 |   -0.811      0.791
 *           16384 |    0.457      0.324 |   -0.099      0.539
 *      Final: z =   8.256, p = 7.54e-17
 *
 * References:
 * 1. https://github.com/danielcota/biski64
 * 2. https://www.reddit.com/r/RNG/comments/1ptyn5c/comment/nxoh0y7/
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

#define PRNG_NAME "biski32"

typedef struct {
    uint32_t loop_mix;
    uint32_t mix;
    uint32_t ctr;
} prng_state_t;

///////////////////////////////////////////////////
///// The newer version with optimized shifts /////
///////////////////////////////////////////////////

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t output = obj->mix + obj->loop_mix;
    const uint32_t old_loop_mix = obj->loop_mix;
    obj->loop_mix = obj->ctr ^ obj->mix;
    obj->mix = rotl32(obj->mix, 7) + rotl32(old_loop_mix, 19);
    obj->ctr += 0x99999999;
    return output;
}

/////////////////////////////////////////////////////////////////
///// The initial version that fails the hamming_distr test /////
/////////////////////////////////////////////////////////////////
/*
static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t output = obj->mix + obj->loop_mix;
    const uint32_t old_loop_mix = obj->loop_mix;
    obj->loop_mix = obj->ctr ^ obj->mix;
    obj->mix = rotl32(obj->mix, 8) + rotl32(old_loop_mix, 20);
    obj->ctr += 0x99999999;
    return output;
}
*/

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
