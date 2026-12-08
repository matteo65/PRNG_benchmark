/**
 * prng_mwc128x_32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * References:
 *
 * 1. Sebastiano Vigna. Scrambled Multiply-with-Carry Pseudorandom Number Generators
 *    https://arxiv.org/abs/2610.27313
 * 2. https://github.com/vigna/MWCPRNG
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "mwc128x_32"

typedef struct {
    uint32_t x; ///< x_{n-3}
    uint32_t c; ///< carry
    uint32_t y; ///< x_{n-2}
    uint32_t z; ///< x_{n-1}
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t out = obj->z ^ obj->c;
    const uint64_t t = 0xFFCCCC66U * (uint64_t)obj->x + obj->c;
    obj->x = obj->y;
    obj->y = obj->z;
    obj->z = (uint32_t) t;
    obj->c = (uint32_t) (t >> 32);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t s0 = 0x123456789ABCDEFull;
    const uint64_t s1 = 0x987654321FEDCBAull;
    obj->x = (uint32_t) s0;
    obj->y = (uint32_t) (s0 >> 32);
    obj->z = (uint32_t) s1;
    obj->c = (uint32_t) (s1 >> 48) | 0x1000;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
