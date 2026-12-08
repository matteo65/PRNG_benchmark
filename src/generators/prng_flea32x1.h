/**
 * prng_flea32x1.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implementation of flea32x1 PRNG suggested by Bob Jenkins.
 * A simple non-linear PRNG that passes almost all statistical tests
 * except `mod3`. There were several modifications of flea, the implemented
 * variant is from PractRand 0.94 by Chris Doty-Humphrey.
 *
 * WARNING! It has no guaranteed minimal period, bad seeds are theoretically
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged!
 *
 * The generator was added mainly for testing the `mod3` test: it is the
 * only test that it fails.
 *
 * References:
 *
 * 1. Bob Jenkins. The testing and design of small state noncryptographic
 *    pseudorandom number generators
 *    https://burtleburtle.net/bob/rand/talksmall.html
 * 2. https://pracrand.sourceforge.net/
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

#define PRNG_NAME "flea32x1"

/**
 * flea32x1 PRNG state.
 */
typedef struct {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t e = obj->a;
    obj->a = rotl32(obj->b, 15);
    obj->b = obj->c + rotl32(obj->d, 27);
    obj->c = obj->d + obj->a;
    obj->d = e + obj->c;
    return obj->c;
}

static inline void prng_seed(prng_state_t *obj)
{
    seed64_to_2x32(&obj->a, &obj->b);
    seed64_to_2x32(&obj->c, &obj->d);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
