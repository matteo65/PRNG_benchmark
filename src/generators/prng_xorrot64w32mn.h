/**
 * prng_xorrot64w32mn.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xorrot64w32mn is a scrambler version of xorrot64w32,
 * its period is \f$2^{64} - 1\f$.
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

#define PRNG_NAME "xorrot64w32mn"

typedef struct {
    uint32_t x;
    uint32_t y;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t x0 = obj->x, y0 = obj->y;
    const uint32_t out = rotl32(x0 * 69069U, 5) - y0;
    obj->x = obj->y;
    obj->y = x0 ^ (x0 << 5) ^ y0 ^ rotl32(y0, 13) ^ rotl32(y0, 25);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
    obj->y = 0x87654321;
    if (obj->x == 0) {
        obj->x = 0xDEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
