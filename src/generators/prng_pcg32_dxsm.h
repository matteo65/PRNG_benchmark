/**
 * prng_pcg32_dxsm.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * PCG32-DXSM (Double xor shift multiply) pseudorandom number generator.
 * It is a 32-bit modification of the PCG64-DXSM generator suggested
 * by Melissa O'Neill in 2019.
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

#define PRNG_NAME "pcg32_dxsm"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t a = 6906969069ull;
    // Just ordinary 128-bit LCG
    obj->x = a * obj->x + 1;
    // Output DXSM (double xor, shift, multiply) function
    uint32_t high = (uint32_t) (obj->x >> 32), low = (uint32_t) obj->x | 0x1;
    high ^= high >> 16;
    high *= 69069u;
    high ^= high >> 24;
    return high * low;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
