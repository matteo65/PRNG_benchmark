/**
 * prng_mrsf64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * mrsf64 is a very fast chaotic PRNG.
 * This generator is taken from PractRand 0.96 source code.
 *
 * WARNING! It has no guaranteed minimal period, bad seeds are theoretically
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged!
 *
 * the author of PractRand (https://sourceforge.net/projects/pracrand/).
 * 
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

#define PRNG_NAME "mrsf64"

typedef struct {
    uint64_t a;
    uint64_t b;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t old = obj->a;
    obj->a = obj->b * 0xAE3769b9D3519D65ull;
    obj->b = rotl64(obj->b, 23) ^ old;
    return old + obj->a;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x123456789ABCDEF;
    obj->b = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
