/**
 * prng_gjrand64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implementation of gjrand64 nonlinear chaotic generator.
 * The gjrand64 algorithm is designed by D. Blackman (aka G. Jones),
 * its period is at least \f$ 2^{64} \f$.
 *
 * References:
 *
 * 1. https://sourceforge.net/p/gjrand/discussion/446985/thread/3f92306c58/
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

#define PRNG_NAME "gjrand64"

/**
 * gjrand64 generator state.
 */
typedef struct {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d; ///< Counter part.
} prng_state_t;

static uint64_t prng_next(prng_state_t *obj)
{
    obj->b += obj->c; obj->a = rotl64(obj->a, 32); obj->c ^= obj->b;
    obj->d += 0x55aa96a5;
    obj->a += obj->b; obj->c = rotl64(obj->c, 23); obj->b ^= obj->a;
    obj->a += obj->c; obj->b = rotl64(obj->b, 19); obj->c += obj->a;
    obj->b += obj->d;
    return obj->a;
}

static void prng_state_t_init(prng_state_t *obj, uint64_t seed)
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
    prng_state_t_init(obj, 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
