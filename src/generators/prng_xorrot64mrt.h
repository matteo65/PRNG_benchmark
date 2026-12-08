/**
 * prng_xorrot64mrt.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xorrot64mrt is scrambled version of xorrot64,
 * its period is \f$2^{64} - 1\f$. Uses the same scrambler as
 * xorrot128mrt.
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

#define PRNG_NAME "xorrot64mrt"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t out = rotl64(6906969069U * obj->x, 11);
    out += (out * out | 0x40000005);
    obj->x ^= obj->x << 5;
    obj->x ^= rotl64(obj->x, 13) ^ rotl64(obj->x, 47);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    if (obj->x == 0) {
        obj->x = 0xDEADBEEF;
    }
}

                           
#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
