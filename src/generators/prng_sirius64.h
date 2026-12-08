/**
 * prng_sirius64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Sirius64 generator is based on scrambling of "discrete Weyl sequence".
 * The scrambler is non-bijective that allows it to pass the
 * 64-bit collision test.
 *
 * References:
 *
 * - https://github.com/matteo65/Sirius64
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

#define PRNG_NAME "sirius64"

/**
 * Sirius64 PRNG state.
 */
typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t gamma = 0x9E3779B97F4A7C15U;
    uint64_t z = (obj->x += gamma);
    z = gamma * (z ^ (z >> 17));
    z = rotl64(z, 32);
    return gamma * (obj->x ^ z ^ (z >> 17));
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
