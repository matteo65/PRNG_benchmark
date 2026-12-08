/**
 * prng_macmarsa.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of MacLaren-Marsaglia generator.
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

#define PRNG_NAME "macmarsa"

/**
 * MacLaren-Marsaglia PRNG state.
 */
typedef struct {
    uint32_t x; ///< 69069
    uint32_t y; ///< MWC
    uint32_t u[257];
} prng_state_t;

static inline uint32_t lcg32(prng_state_t *obj)
{
    return obj->x = 69069u * obj->x + 12345u;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->y = 63885u * (obj->y & 0xFFFF) + (obj->y >> 16);
    unsigned int i = obj->y % 257;
    uint32_t out = obj->u[i];
    obj->u[i] = lcg32(obj);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
    obj->y = (0x87654321 & 0xFFFF) | 0x10000;
    for (int i = 0; i < 257; i++) {
        obj->u[i] = lcg32(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
