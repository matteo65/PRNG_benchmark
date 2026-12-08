/**
 * prng_w1rand.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A simple wyrand-style PRNG.
 * Developed by wangyi-fudan as a modification of wyrand with sligtly
 * improved performance.
 *
 * 1. https://github.com/wangyi-fudan/wyhash
 * 2. https://github.com/lemire/testingRNG/issues/28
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

#define PRNG_NAME "w1rand"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t c = 0xd07ebc63274654c7ull;
    uint64_t hi, lo;
    obj->x += c;
    lo = unsigned_mul128(obj->x, obj->x ^ c, &hi);
    return lo ^ hi;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
