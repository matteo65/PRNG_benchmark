/**
 * prng_xorrot128w32mrt.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A scrambled version of xorrot128w32.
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

#define PRNG_NAME "xorrot128w32mrt"

typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t w;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t x0 = obj->x, w0 = obj->w;
    uint32_t out = rotl32(69069U * x0, 5);
    out += (out * out | 0x4005);
    obj->x = x0 ^ obj->y;
    obj->y = obj->z;
    obj->z = x0 ^ w0;
    obj->w = (x0 << 9) ^ obj->z ^ rotl32(w0, 4) ^ rotl32(w0, 17);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
    obj->y = 0x87654321;
    obj->z = 0xABCDEF98;
    obj->w = 0x98FEDCBA;
    if (obj->w == 0) {
        obj->w = 0x12345678;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
