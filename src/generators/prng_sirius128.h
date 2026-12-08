/**
 * prng_sirius128.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * References:
 *
 * - https://github.com/matteo65/Sirius128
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

#define PRNG_NAME "sirius128"

/**
 * Sirius128 PRNG state.
 */
typedef struct {
    uint64_t x;
    uint64_t y;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->x += 0xf39cc0605cedc835ull;
    obj->y += 0x9e3779b97f4a7c15ull + (obj->x < 0xf39cc0605cedc835ull);
    uint64_t z = 0x9e3779b97f4a7c15ull * (obj->y ^ (obj->y >> 17));
    z = (z << 32) | (z >> 32);
    return 0x9e3779b97f4a7c15ull * (obj->x ^ z ^ (z >> 17));
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0xFEDCBA987654321ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
