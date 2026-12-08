/**
 * prng_leptonflurry32x1.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Leptonflurry32x1 is a counter based PRNG developed by William Stafford
 * Parsons. It uses only 32-bit integers and is fairly slow at CPU (around 2-3 cpb).
 * 
 * References:
 *
 * 1. https://github.com/eightomic/leptonflurry/blob/master/leptonflurry.c
 * 2. https://eightomic.com/
 *
 * William Stafford Parsons.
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

#define PRNG_NAME "leptonflurry32x1"

/**
 * prng_state_t PRNG state.
 */
typedef struct {
    uint32_t ctr[2];
    uint32_t key[2];
} prng_state_t;

static inline uint32_t mix32(uint32_t x, int sh1, int sh2)
{
    return (x + (x << sh1)) ^ (x >> sh2);
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t a = obj->ctr[0] + obj->key[0] + 11111111U;
    uint32_t b = obj->ctr[1] + obj->key[1];

    a += (a << 9) + obj->ctr[1] + b;
    a += a << 17;
    a ^= a >> 13;
    b += obj->ctr[0] + a;

    if (++obj->ctr[0] == 0) obj->ctr[1]++;

    a += mix32(b, 7, 11);
    b += mix32(a, 17, 13);
    a += mix32(b, 7, 7);
    b += mix32(a, 13, 11);
    return a + mix32(b, 9, 5);
}

static inline void prng_seed(prng_state_t *obj)
{
    seed64_to_2x32(&obj->key[0], &obj->key[1]);
    obj->ctr[0] = 0; obj->ctr[1] = 0;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
