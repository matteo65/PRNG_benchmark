/**
 * prng_cwg64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * "Collatz-Weyl" generator.
 * A fast 64-bit generator with period not less than 2^{64}
 *
 * References:
 * 
 * 1. T.R. Dziala. Collatz-Weyl Generators: High Quality and High Throughput
 *    Parameterized Pseudorandom Number Generators
 *    https://arxiv.org/abs/2312.17043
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

#define PRNG_NAME "cwg64"

typedef struct {    
    uint64_t x;
    uint64_t a;
    uint64_t w;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{    
    obj->w += 0x9E3779B97F4A7C15;
    obj->a += obj->x;
    obj->x = (obj->x >> 1) * (obj->x | 1) ^ obj->w;
    return (obj->a >> 48) ^ obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->a = 0x987654321FEDCBAull;
    obj->w = 0xABCDEF123456789ull;
    for (int i = 0; i < 48; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
