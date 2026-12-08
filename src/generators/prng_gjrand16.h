/**
 * prng_gjrand16.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implementation of gjrand16 nonlinear chaotic generator.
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

#define PRNG_NAME "gjrand16"

typedef struct {
    uint16_t a;
    uint16_t b;
    uint16_t c;
    uint16_t d;
} prng_state_t;

static uint16_t prng_state_t_get_bits(prng_state_t *obj)
{
    obj->b = (uint16_t) (obj->b + obj->c); // Part 1
    obj->a = rotl16(obj->a, 8);
    obj->c = (uint16_t) (obj->c ^ obj->b);

    obj->d = (uint16_t) (obj->d + 0x96A5U); // Part 2

    obj->a = (uint16_t) (obj->a + obj->b); // Part 3
    obj->c = rotl16(obj->c, 5);
    obj->b = (uint16_t) (obj->b ^ obj->a);

    obj->a = (uint16_t) (obj->a + obj->c); // Part 4
    obj->b = rotl16(obj->b, 10);
    obj->c = (uint16_t) (obj->c + obj->a);

    obj->b = (uint16_t) (obj->b + obj->d); // Part 5
    return obj->a;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t hi = prng_state_t_get_bits(obj);
    const uint32_t lo = prng_state_t_get_bits(obj);
    return (hi << 16) | lo;
}

static void prng_state_t_init(prng_state_t *obj, uint16_t seed)
{
    obj->a = seed;
    obj->b = 0;
    obj->c = 2001;
    obj->d = 0;
    for (int i = 0; i < 14; i++) {
        (void) prng_state_t_get_bits(obj);
    }
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, (uint16_t) 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
