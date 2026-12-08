/**
 * prng_tf0_ctr64_v2.h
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

#define PRNG_NAME "tf0_ctr64_v2"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t x = 180006906969069U * obj->x++;
    x = rotl64(x ^ (x >> 32), 32);
    x += x * x | 0x40000005U; // Tf0 round 1
    x = rotl64(x ^ (x >> 32), 32);    
    x += x * x | 0x40000005U; // Tf0 round 2 (passes full)
    x = rotl64(x ^ (x >> 32), 32);    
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
