/**
 * prng_gjrand8.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implementation of gjrand8 nonlinear chaotic generator.
 * It is a modification of gjrand algorithm suggested by M. O'Neill
 * for testing purposes. The gjrand algorithm is designed by D. Blackman
 * (aka G. Jones).
 *
 * References:
 *
 * 1. https://sourceforge.net/p/gjrand/discussion/446985/thread/3f92306c58/
 * 2. https://gist.github.com/imneme/7a783e20f71259cc13e219829bcea4ac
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

#define PRNG_NAME "gjrand8"

typedef struct {
    uint8_t a;
    uint8_t b;
    uint8_t c;
    uint8_t d;
} prng_state_t;

static uint8_t prng_state_t_get_bits(prng_state_t *obj)
{
    obj->b = (uint8_t) (obj->b + obj->c); // Part 1
    obj->a = rotl8(obj->a, 4);
    obj->c = (uint8_t) (obj->c ^ obj->b);
    obj->d = (uint8_t) (obj->d + 0x35U);  // Part 2
    obj->a = (uint8_t) (obj->a + obj->b); // Part 3
    obj->c = rotl8(obj->c, 2);
    obj->b = (uint8_t) (obj->b ^ obj->a);
    obj->a = (uint8_t) (obj->a + obj->c); // Part 4
    obj->b = rotl8(obj->b, 5);
    obj->c = (uint8_t) (obj->c + obj->a);
    obj->b = (uint8_t) (obj->b + obj->d); // Part 5
    return obj->a;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    union {
        uint8_t  u8[4];
        uint32_t u32;
    } out;
    for (int i = 0; i < 4; i++) {
        out.u8[i] = prng_state_t_get_bits(obj);
    }
    return out.u32;
}

static void prng_state_t_init(prng_state_t *obj, uint8_t seed)
{
    obj->a = seed;
    obj->b = 0;
    obj->c = 201;
    obj->d = 0;
    for (int i = 0; i < 14; i++) {
        (void) prng_state_t_get_bits(obj);
    }
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, (uint8_t) 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
