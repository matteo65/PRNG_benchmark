/**
 * prng_tf0_32sc2.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A scrambled version of the tf0_32 generator.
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

#define PRNG_NAME "tf0_32sc2"

typedef struct {
    uint32_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t out = (obj->x ^ (obj->x >> 16)) * 69069U;
    obj->x += obj->x * obj->x | 0x4005;
    return out ^ rotl32(out, 7) ^ rotl32(out, 23);
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
