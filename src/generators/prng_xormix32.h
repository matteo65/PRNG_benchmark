/**
 * prng_xormix32.h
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

#define PRNG_NAME "xormix32"

typedef struct {
    uint32_t x;
    uint32_t w;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->w += 0xAC6D9BB7U;
    obj->x = (obj->x ^ rotl32(obj->x, 5) ^ rotl32(obj->x, 24)) + obj->w;
    return obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
    obj->w = 0x87654321;
    for (int i = 0; i < 32; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
