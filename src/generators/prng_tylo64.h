/**
 * prng_tylo64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Tylo64 is a modification of SFC64 suggested by Tyge Løvset.
 * It uses a reduced state and arbitrary odd increment for the
 * counter ("discrete Weyl sequence") to implement threads.
 *
 * References:
 *
 * 1. https://github.com/numpy/numpy/issues/16313#issuecomment-641897028
 * 2. https://lemire.me/blog/2019/03/19/the-fastest-conventional-random-number-generator-that-can-pass-big-crush/
 *
 * The Tylo64 modification was suggested by Tyge Løvset.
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

#define PRNG_NAME "tylo64"

/**
 * tylo64 state.
 */
typedef struct {
    uint64_t a;
    uint64_t b;
    uint64_t counter;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t b = obj->b, out = obj->a ^ obj->counter++;
    obj->a = (b + (b << 3)) ^ (b >> 11);
    obj->b = rotl64(b, 24) + out;
    return out;
}

static void prng_state_t_init(prng_state_t *obj, uint64_t s0, uint64_t s1)
{
    obj->a = s0;
    obj->b = s1;
    obj->counter = 2;
    for (int i = 0; i < 64; i++) {
        (void) prng_next(obj);
    }
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t s0 = 0x123456789ABCDEFull;
    const uint64_t s1 = 0x987654321FEDCBAull;
    prng_state_t_init(obj, s0, s1);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
