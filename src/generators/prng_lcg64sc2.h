/**
 * prng_lcg64sc2.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * LCG64: scrambled version.
 * PractRand 0.94: >= 1 TiB, `full`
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

#define PRNG_NAME "lcg64sc2"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t out = (uint32_t) (obj->x >> 32);
    out = (out >> 16) ^ out;
    out = 69069U * out;
    out = out ^ rotl32(out, 7) ^ rotl32(out, 23);
    obj->x = obj->x * 6906969069U + 12345U;
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
