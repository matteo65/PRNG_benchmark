/**
 * prng_yasmarang.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * yasmarang is a chaotic PRNG with a short period.
 * This implementation was tested by means of reference vectors
 * supplied by Ilya Levin, the algorithm author. It fails a lot of tests
 * is very short.
 *
 * References:
 *
 * 1. http://www.literatecode.com/yasmarang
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

#define PRNG_NAME "yasmarang"

typedef struct {
    uint32_t pad;
    uint32_t n;
    uint32_t d;
    uint8_t dat;    
} prng_state_t;

void prng_state_t_init(prng_state_t *obj, uint32_t seed)
{
    obj->pad = seed;
    obj->n = 69;
    obj->d = 233;
    obj->dat = 0;
}

uint64_t prng_next(prng_state_t *obj)
{
    obj->pad += obj->dat + obj->d * obj->n;
    obj->pad = rotl32(obj->pad, 3);
    obj->n = obj->pad | 2;
    obj->d ^= rotl32(obj->pad, 31);
    obj->dat = (uint8_t) ( obj->dat ^ obj->pad ^ (obj->d >> 8) ^ 1);
    return (obj->pad ^ (obj->d << 5) ^ (obj->pad>>18) ^ (obj->dat << 1));
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x12345678);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
