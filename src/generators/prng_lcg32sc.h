/**
 * prng_lcg32sc.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A 32-bit LCG with a custom scrambler (developed by A.L. Voskov)
 * resembling PCG and PCG-DXSM.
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

#define PRNG_NAME "lcg32sc"

typedef struct {
    uint32_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t out = obj->x ^ (obj->x >> 16);
    out *= 69069U;
    out = out ^ rotl32(out, 7) ^ rotl32(out, 23);
    obj->x = 69069U * obj->x + 12345U;
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
