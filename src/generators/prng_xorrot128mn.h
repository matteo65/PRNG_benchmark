/**
 * prng_xorrot128mn.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xorrot128mn is a scrambled version of xorrot128,
 * its period is \f$2^{128} - 1\f$.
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

#define PRNG_NAME "xorrot128mn"

typedef struct {
    uint64_t x;
    uint64_t y;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t x0 = obj->x, y0 = obj->y;
    const uint64_t out = rotl64(x0 * 6906969069U, 11) - y0;
    obj->x = x0 ^ obj->y;
    obj->y = (x0 << 3) ^ obj->x ^ rotl64(y0, 17) ^ rotl64(y0, 52);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0x987654321FEDCBAull;
    if (obj->x == 0) {
        obj->x = 0xDEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
