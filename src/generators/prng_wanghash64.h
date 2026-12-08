/**
 * prng_wanghash64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * wanghash64 is a PRNG based on a wanghash64 hash function mixer
 * developed by Thomas Wang. It fails the `hamming_distr` test (its part that
 * uses XORed pairs).
 *
 * If it is processed through the `interleaved32` filter (i.e. 64-bit output
 * is processed as two 32-bit integers) - then it fails gap test, birthday
 * spacings test and collision tests in the `brief`/`default` batteries
 *
 * References:
 * 1. https://github.com/love2d/love/blob/main/src/modules/math/RandomGenerator.cpp
 * 2. https://web.archive.org/web/20110807030012/http://www.cris.com/%7ETtwang/tech/inthash.htm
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

#define PRNG_NAME "wanghash64"

/**
 * WangHash64 PRNG state.
 */
typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t gamma = 0x9E3779B97F4A7C15U;
    uint64_t z = obj->x;
    z = (~z) + (z << 21);
    z ^= z >> 24;
    z += (z << 3) + (z << 8);
    z ^= z >> 14;
    z += (z << 2) + (z << 4);
    z ^= z >> 28;
    z += z << 31;
    obj->x += gamma;
    return z;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
