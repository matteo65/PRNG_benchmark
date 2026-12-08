/**
 * prng_randu.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of RANDU - low-quality 32-bit LCG.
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

#define PRNG_NAME "randu"

typedef struct {
    uint32_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->x = (uint32_t)65539u * obj->x + 12345u;
    return obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
