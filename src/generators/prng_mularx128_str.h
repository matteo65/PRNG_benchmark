/**
 * prng_mularx128_str.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A simple counter-based generator that passes `full` battery and
 * 64-bit birthday paradox test(?).
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "mularx128_str"

/**
 * Mularx128 PRNG state.
 */
typedef struct {
    uint64_t x[2];
    uint64_t ctr;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t mul0_high;
    uint64_t v0 = obj->x[0], v1 = obj->x[1];
    v0 = unsigned_mul128(0xB3F67E79490FFABB, v0, &mul0_high);
    v1 ^= mul0_high;
    v0 = v0 + rotl64(v1, 25) + (obj->ctr += 0x9E3779B97F4A7C15);
    obj->x[0] = v1; obj->x[1] = v0;
    return v0 + v1;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x[0] = 0;
    obj->x[1] = 0x123456789ABCDEFull;
    obj->ctr = 0;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
