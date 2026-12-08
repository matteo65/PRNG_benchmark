/**
 * prng_ranval64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A 64-bit chaotic generator based on the flea32x1 PRNG suggested by Bob Jenkins.
 * Also known as rkiss64 and jsf64.
 * A simple non-linear PRNG that passes all statistical tests
 * modifications of ranval, the implemented variant is from Bob Jenkins homepage.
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

#define PRNG_NAME "ranval64"

/**
 * Ranval64 PRNG state.
 */
typedef struct {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t e = obj->a - rotl64(obj->b,  7);
    obj->a = obj->b ^ rotl64(obj->c, 13);
    obj->b = obj->c + rotl64(obj->d, 37);
    obj->c = obj->d + e;
    obj->d = e + obj->a;
    return obj->d;
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t seed = 0x123456789ABCDEFull;
    obj->a = 0xf1ea5eed;
    obj->b = obj->c = obj->d = seed;
    for (int i = 0; i < 20; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
