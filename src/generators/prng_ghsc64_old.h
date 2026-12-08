/**
 * prng_ghsc64_old.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * GhostScramble non-linear PRNG
 *
 * 1. https://www.reddit.com/r/RNG/comments/1ul2fc7/ghostscramble_the_fastest_prng_in_the_universe/
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "ghsc64_old"

typedef struct {
    uint64_t output[4];
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    int pos;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    if (obj->pos == 4) {
        obj->a = rotl64(obj->a, 25) ^ obj->b;
        obj->b += 11111111111111111;
        obj->c += obj->a;
        obj->d = rotl64(obj->d, 51) + obj->a;
        obj->output[0] = obj->a + obj->b;
        obj->output[1] = rotl64(obj->a, 47) ^ obj->b;
        obj->output[2] = obj->c;
        obj->output[3] = obj->d;
        obj->pos = 0;
    }
    return obj->output[obj->pos++];
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x123456789ABCDEFull;
    obj->b = 0x987654321FEDCBAull;
    obj->c = 0xABCDEF123456789ull;
    obj->d = 0xFEDCBA987654321ull;
    for (int i = 0; i < 16; i++) {
        (void) prng_next(obj);
    }
    obj->pos = 4;    
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
