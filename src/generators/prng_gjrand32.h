/**
 * prng_gjrand32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implementation of gjrand64 nonlinear chaotic generator.
 * The gjrand32 algorithm is designed by D. Blackman (aka G. Jones),
 * its period is at least \f$ 2^{32} \f$.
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

#define PRNG_NAME "gjrand32"

/**
 * gjrand64 generator state.
 */
typedef struct {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
} prng_state_t;

static uint32_t prng_next(prng_state_t *obj)
{
    obj->b += obj->c; obj->a = rotl32(obj->a, 16); obj->c ^= obj->b;
    obj->d += 0x96a5U;
    obj->a += obj->b; obj->c = rotl32(obj->c, 11); obj->b ^= obj->a;
    obj->a += obj->c; obj->b = rotl32(obj->b, 19); obj->c += obj->a;
    obj->b += obj->d;
    return obj->a;
}

static void prng_state_t_init(prng_state_t *obj, uint32_t seed)
{
    obj->a = seed;
    obj->b = 0;
    obj->c = 2000001;
    obj->d = 0;
    for (int i = 0; i < 14; i++) {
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
