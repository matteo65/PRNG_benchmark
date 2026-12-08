/**
 * prng_pcg64_dxsm.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * PCG64-DXSM (Double xor shift multiply) pseudorandom number generator.
 * This generator was suggested by Melissa O'Neill in 2019.
 *
 * References:
 *
 * https://github.com/numpy/numpy/issues/13635#issuecomment-506088698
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

#define PRNG_NAME "pcg64_dxsm"

typedef struct {
    uint64_t x_low;
    uint64_t x_high;
} prng_state_t;

static inline uint64_t prng_state_t_a64_iter(prng_state_t *obj, const uint64_t a, const uint64_t c)
{
    uint64_t mul0_high;
    obj->x_low = unsigned_mul128(a, obj->x_low, &mul0_high);
    obj->x_high = a * obj->x_high + mul0_high;
    unsigned_add128(&obj->x_high, &obj->x_low, c);    
    return obj->x_high;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t a = 0xda942042e4dd58b5ULL;
    // Just ordinary 128-bit LCG
    (void) prng_state_t_a64_iter(obj, a, 1);
    // Output DXSM (double xor, shift, multiply) function
    uint64_t high = obj->x_high;
    high ^= high >> 32;
    high *= a;
    high ^= high >> 48;
    return high * (obj->x_low | 0x1);
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x_high = 0x123456789;
    obj->x_low = 0x987654321 | 0x1; // For MCG
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
