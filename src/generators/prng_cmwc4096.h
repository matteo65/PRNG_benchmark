/**
 * prng_cmwc4096.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * CMWC4096 ("Mother-of-All") PRNG implementation.
 * It has good statistical properties, huge period and high performance.
 * The CMWC4096 algorithm is developed by G.Marsaglia:
 *
 * - George Marsaglia. Random Number Generators // Journal of Modern Applied
 *   Statistical Methods. 2003. V. 2. N 1. P. 2-13.
 *   https://doi.org/10.22237/jmasm/1051747320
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

#define PRNG_NAME "cmwc4096"

typedef struct {
    uint32_t Q[4096];
    uint32_t c;
    uint32_t i;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t a = 18782ull;
    obj->i = (obj->i + 1) & 4095;
    const uint64_t t = a * obj->Q[obj->i] + obj->c;
    obj->c = (uint32_t) (t >> 32);
    uint32_t x = (uint32_t) (t + obj->c);
    if (x < obj->c) {
        x++;
        obj->c++;
    }
    return obj->Q[obj->i] = 0xfffffffe - x;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    uint32_t state = (uint32_t) (seed >> 32);
    obj->Q[0] = (uint32_t) seed;
    for (size_t i = 1; i < 4096; i++) {
        state = 69069u * state + 1u;
        obj->Q[i] = state;
    }
    obj->c = 123;
    obj->i = 4095;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
