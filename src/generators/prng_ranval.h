/**
 * prng_ranval.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implementation of ranval PRNG suggested by Bob Jenkins.
 * A simple non-linear PRNG that passes almost all statistical tests
 * modifications of ranval, the implemented variant is from PractRand 0.94
 * by Chris Doty-Humphrey.
 *
 * WARNING! It has no guaranteed minimal period, bad seeds are theoretically
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged!
 *
 * References:
 *
 * 1. Bob Jenkins. The testing and design of small state noncryptographic
 *    pseudorandom number generators
 *    https://burtleburtle.net/bob/rand/talksmall.html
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

#define PRNG_NAME "ranval"

/**
 * ranval PRNG state.
 */
typedef struct {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t e = obj->a - rotl32(obj->b, 23);
    obj->a = obj->b ^ rotl32(obj->c, 16);
    obj->b = obj->c + rotl32(obj->d, 11);
    obj->c = obj->d + e;
    obj->d = e + obj->a;
    return obj->d;
}

static void prng_state_t_init(prng_state_t *obj, uint32_t seed)
{
    obj->a = 0xf1ea5eed;
    obj->b = obj->c = obj->d = seed;
    for (int i = 0; i < 32; i++) {
        (void) prng_next(obj);
    }
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x12345678);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
