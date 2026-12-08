/**
 * prng_tf0_ctr64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * https://github.com/tommyettinger/PractRand-With-Junk/blob/master/src/RNGs/other/mult.cpp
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

#define PRNG_NAME "tf0_ctr64"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t x = obj->x;
    obj->x += 5555555555555555555U;
    x += x * x | 999911U;
    x ^= x >> 29;
    x += x * x | 119119U;
    x ^= x >> 27;
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
