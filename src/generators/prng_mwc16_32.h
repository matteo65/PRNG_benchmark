/**
 * prng_mwc16_32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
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

#define PRNG_NAME "mwc16_32"

typedef struct {
    uint32_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint16_t x_lo = (uint16_t) (obj->x & 0xFFFF);
    uint16_t x_hi = (uint16_t) (obj->x >> 16);
//    obj->x = (uint32_t)63885 * x_lo + x_hi;
//  Causes a glitch in GCC 10 (some UB during optimization?)
    obj->x = 63885U * x_lo + x_hi; 
    return obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint32_t seed0 = 0x12345678;
    obj->x = (seed0 & 0xFFFF) | ((uint32_t)1U << 16U);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
