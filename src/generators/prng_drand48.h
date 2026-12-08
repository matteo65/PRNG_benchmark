/**
 * prng_drand48.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Classical 48-bit LCG that returns the upper 32 bits used in
 * the `drand48` function. Fails a lot of statistical tests.
 * References:
 *
 * 1. https://pubs.opengroup.org/onlinepubs/7908799/xsh/drand48.html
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

#define PRNG_NAME "drand48"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t mask = (1ull << 48) - 1;
    obj->x = (obj->x * 0x5DEECE66D + 0xB) & mask;
    return obj->x >> 16;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
