/**
 * prng_rwc16446.h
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

#define PRNG_NAME "rwc64large"

typedef struct {
    uint64_t x[8];
    uint64_t c;
    unsigned int i;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t a = 12132979027010582507U;
    const unsigned int j = (obj->i + 1) & 0x7;
    const uint64_t x = obj->x[obj->i], y = obj->x[j]; // x_{n-1}, x_{n-8}
    uint64_t new_hi, new_lo;
    new_lo = unsigned_muladd128(a, y, x, &new_hi);
    unsigned_add128(&new_hi, &new_lo, obj->c);
    obj->x[j] = new_lo;
    obj->c = new_hi;
    obj->i = j;
    return new_lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    seeds_to_array_u64(obj->x, 8);
    obj->c = 1;
    obj->i = 6; // r_(i-1); note; r_(i-8) will be at pos 7
    // Warmup for possible stream decorrelation
    for (int i = 0; i < 16; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
