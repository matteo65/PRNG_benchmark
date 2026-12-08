/**
 * prng_lcg64prime.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * 64-bit LCG with prime modulus \f$ m = 2^{64} - 59 \f$.
 * It passes SmallCrush, Crush and BigCrush.
 *
 * References:
 *
 * 1. P. L'Ecuyer. Tables of linear congruential generators of different
 *    sizes and good lattice structure // Mathematics of Computation. 1999.
 *    V. 68. N. 225. P. 249-260
 *    http://dx.doi.org/10.1090/S0025-5718-99-00996-5
 * 2. https://en.wikipedia.org/wiki/Linear_congruential_generator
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

#define PRNG_NAME "mwc16x6"

typedef struct {
    uint32_t k;
    uint32_t j;
    uint32_t i;
    uint32_t l;
    uint32_t m;
    uint32_t n;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->k = 30903U * (obj->k & 0xFFFFU) + (obj->k >> 16);
    obj->j = 18000U * (obj->j & 0xFFFFU) + (obj->j >> 16);
    obj->i = 29013U * (obj->i & 0xFFFFU) + (obj->i >> 16);
    obj->l = 30345U * (obj->l & 0xFFFFU) + (obj->l >> 16);
    obj->m = 30903U * (obj->m & 0xFFFFU) + (obj->m >> 16);
    obj->n = 31083U * (obj->n & 0xFFFFU) + (obj->n >> 16);
    return ((obj->k + obj->i + obj->m) >> 16) + obj->j + obj->l + obj->n;
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t s0 = 0x123456789ABCDEFull;
    const uint64_t s1 = 0x987654321FEDCBAull;
    obj->k = (uint32_t) (s0 & 0xFFFFU) | 0x10000U;
    obj->j = (uint32_t) ((s0 >> 16) & 0xFFFFU) | 0x10000U;
    obj->i = (uint32_t) ((s0 >> 32) & 0xFFFFU) | 0x10000U;
    obj->l = (uint32_t) ((s0 >> 48) & 0xFFFFU) | 0x10000U;
    obj->m = (uint32_t) (s1 & 0xFFFFU) | 0x10000U;
    obj->n = (uint32_t) ((s1 >> 16) & 0xFFFFU) | 0x10000U;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
