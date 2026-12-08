/**
 * prng_xorrot64w16nn.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A scrambled version of xorrot64w16.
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

#define PRNG_NAME "xorrot64w16nn"

typedef struct {
    uint16_t x;
    uint16_t y;
    uint16_t z;
    uint16_t w;
} prng_state_t;

static inline uint16_t get_bits16(prng_state_t *obj)
{
    const uint16_t x0 = obj->x, w0 = obj->w;
    const uint16_t out = (uint16_t) (rotl16((uint16_t) (x0 - w0), 3) - w0);
    obj->x = (uint16_t) x0 ^ obj->y;
    obj->y = obj->z;
    obj->z = (uint16_t) (x0 ^ w0);
    obj->w = (uint16_t) ((x0 << 3) ^ obj->z ^ rotl16(w0, 7) ^ rotl16(w0, 13));
    return out;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t hi = get_bits16(obj);
    const uint32_t lo = get_bits16(obj);
    return (hi << 16) | lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    if (seed == 0) {
        seed = 0x123456789ABCDEF;
    }
    obj->x = (uint16_t) seed;
    obj->y = (uint16_t) (seed >> 16);
    obj->z = (uint16_t) (seed >> 32);
    obj->w = (uint16_t) (seed >> 48);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
