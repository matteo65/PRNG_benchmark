/**
 * prng_coveyou128.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Coveyou128 PRNG.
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

#define PRNG_NAME "coveyou128"

typedef struct {
    uint64_t x_low;
    uint64_t x_high;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    //obj->x = (obj->x + 1) * obj->x;
    uint64_t hi = obj->x_high, lo = obj->x_low;
    unsigned_add128(&hi, &lo, 1);
    umuladd_128x128p64w(obj->x_high, obj->x_low, &hi, &lo, 0);
    obj->x_high = hi; obj->x_low = lo;
    return hi;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x_high = 0x123456789ABCDEFull;
    obj->x_low  = (0x987654321FEDCBAull << 2) + 2;  // x0 mod 4 = 2;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
