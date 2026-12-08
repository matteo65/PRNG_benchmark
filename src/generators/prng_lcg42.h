/**
 * prng_lcg42.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Just 42-bit LCG that returns the upper 32 bits.
 * Taken from [1] (Chapter 17.3):
 *
 * 1. Demidovich B.P., Maron I.A. Computational Mathematics.
 *    Mir Publishers, 1981.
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

#define PRNG_NAME "lcg42"

#define P42_MASK 0x3FFFFFFFFFF

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->x = (obj->x * 762939453125ULL ) & P42_MASK;
    return obj->x >> 10;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = (0x123456789ABCDEFull & P42_MASK) | 0x1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
