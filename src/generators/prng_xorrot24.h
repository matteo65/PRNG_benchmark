/**
 * prng_lcg42.h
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

#define PRNG_NAME "xorrot24"

typedef struct {
    uint8_t x;
    uint8_t y;
    uint8_t z;
} prng_state_t;

static inline uint8_t get_byte(prng_state_t *obj)
{
    const uint8_t x0 = obj->x, z0 = obj->z;
    obj->x = (uint8_t) (x0 ^ obj->y);
    obj->y = (uint8_t) (x0 ^ z0);
    obj->z = (uint8_t) ((x0 << 1) ^ obj->y ^ rotl8(z0, 1) ^ rotl8(z0, 7));
    return (uint8_t) (x0 + z0);
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t out = get_byte(obj);
    out |= (uint32_t)get_byte(obj) << 8;
    out |= (uint32_t)get_byte(obj) << 16;
    out |= (uint32_t)get_byte(obj) << 24;
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint32_t seed = 0x12345678;
    obj->x = (uint8_t) seed;
    obj->y = (uint8_t) (seed >> 8);
    obj->z = (uint8_t) (seed >> 16);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
