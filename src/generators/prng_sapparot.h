/**
 * prng_sapparot.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Sapparot is a chaotic generator.
 * References:
 *
 * 1. Ilya O. Levin. Sapparot. http://www.literatecode.com/sapparot
 *
 * WARNING! It has no guaranteed minimal period, bad seeds are theoretically
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged! The author uses rotations
 * in the "discrete Weyl sequence" part without proof of a minimal cycle
 * of an updated counter part.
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

#define PRNG_NAME "sapparot"

typedef struct {
    uint32_t a;
    uint32_t b;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    obj->a += 0x9e3779b9;
    obj->a = (obj->a << 7) | (obj->a >> 25);
    obj->b ^= (~obj->a) ^ (obj->a << 3);
    obj->b = (obj->b << 7) | (obj->b >> 25);
    uint32_t t = obj->a;
    obj->a = obj->b;
    obj->b = t;
    return obj->a ^ obj->b;
}

static inline void prng_seed(prng_state_t *obj)
{
    seed64_to_2x32(&obj->a, &obj->b);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
