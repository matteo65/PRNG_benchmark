/**
 * prng_xoshiro256pp.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xoshiro256++ pseudorandom number generator.
 * The implementation is based on public domain code by D.Blackman
 * and S.Vigna (vigna@acm.org). This generator doesn't fail matrix rank and
 * linear complexity tests.
 *
 * References:
 * 1. PRNG: https://prng.di.unimi.it/xoshiro256plusplus.c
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

#define PRNG_NAME "xoshiro256++"

/**
 * PRNG state.
 */
typedef struct {
    uint64_t s[4];
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t result = rotl64(obj->s[0] + obj->s[3], 23) + obj->s[0];
    const uint64_t t = obj->s[1] << 17;
    obj->s[2] ^= obj->s[0];
    obj->s[3] ^= obj->s[1];
    obj->s[1] ^= obj->s[2];
    obj->s[0] ^= obj->s[3];
    obj->s[2] ^= t;
    obj->s[3] = rotl64(obj->s[3], 45);
    return result;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->s[0] = 0x123456789ABCDEFull;
    obj->s[1] = 0x987654321FEDCBAull;
    obj->s[2] = 0xABCDEF123456789ull;
    obj->s[3] = 0xFEDCBA987654321ull;
    if (obj->s[0] == 0 && obj->s[1] == 0 && obj->s[2] == 0 && obj->s[3] == 0) {
        obj->s[0] = 0x12345678;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
