/**
 * prng_xoshiro512pp.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xoshiro512++ pseudorandom number generator.
 * The implementation is based on public domain code by D.Blackman
 * and S.Vigna (vigna@acm.org).
 *
 * Reference:
 * 
 * 1. https://prng.di.unimi.it/xoshiro512plusplus.c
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

#define PRNG_NAME "xoshiro512++"

typedef struct {
    uint64_t s[8];
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t *s = obj->s;
    const uint64_t result = rotl64(s[0] + s[2], 17) + s[2];
    const uint64_t t = s[1] << 11;
    s[2] ^= s[0];
    s[5] ^= s[1];
    s[1] ^= s[2];
    s[7] ^= s[3];
    s[3] ^= s[4];
    s[4] ^= s[5];
    s[0] ^= s[6];
    s[6] ^= s[7];
    s[6] ^= t;
    s[7] = rotl64(s[7], 21);
    return result;
}

static inline void prng_seed(prng_state_t *obj)
{
    seeds_to_array_u64(obj->s, 8);
    if (obj->s[7] == 0) {
        obj->s[7] = 0x123456789ABCDEFull;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
