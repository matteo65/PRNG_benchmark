/**
 * prng_mzran13.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A combined PRNG suggested by Marsaglia and Zaman.
 * This combined generator is probably better than `69069` but still
 * obsolete and fails a lot of tests, especially in its lower bits.
 *
 * References:
 *
 * 1. Marsaglia G., Zaman A. Some portable very-long-period random number
 *    generators // Comput. Phys. 1994. V. 8. N 1. P. 117-121.
 *    https://doi.org/10.1063/1.168514.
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

#define PRNG_NAME "mzran13"

/**
 * MZRAN13 combined PRNG state
 */
typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t c;
    uint32_t n;
} prng_state_t;

static uint32_t prng_next(prng_state_t *obj)
{
    uint32_t s;
    if (obj->y > obj->x + obj->c) {
        s = obj->y - (obj->x + obj->c);      obj->c = 0;
    } else {
        s = obj->y - (obj->x + obj->c) - 18; obj->c = 1;
    }
    obj->x = obj->y; obj->y = obj->z; obj->z = s;
    obj->n = 69069u * obj->n + 1013904243u;
    return obj->z + obj->n;    
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t seed0 = 0x123456789ABCDEFull;
    const uint64_t seed1 = 0x987654321FEDCBAull;
    obj->x = seed0 & 0x7FFFFFFF;
    obj->y = (seed0 >> 32) & 0x7FFFFFFF;
    obj->z = seed1 & 0x7FFFFFFF;
    obj->c = 1;
    obj->n = (uint32_t) (seed1 >> 32);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
