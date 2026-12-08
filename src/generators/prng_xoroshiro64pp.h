/**
 * prng_xoroshiro64pp.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xoroshiro64++ is a modification of xoroshiro++ with 64-bit state.
 * It is based on xoroshiro64* and xoshiro128++ generators
 * by David Blackman and Sebastiano Vigna (vigna@acm.org). The transition
 * function is taken from xoroshiro64* and output function - from xoshiro128++.
 *
 * References:
 *
 * 1. https://prng.di.unimi.it/xoshiro128plusplus.c
 * 2. https://prng.di.unimi.it/xoroshiro64star.c
 *
 * and S.Vigna. They also developed +, ++, * and ** output mixers.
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

#define PRNG_NAME "xoroshiro64++"

/**
 * xoroshiro64++ generator state.
 */
typedef struct {
    uint32_t s[2];    
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t s0 = obj->s[0];
    uint32_t s1 = obj->s[1];
    const uint32_t result = rotl32(s0 + s1, 7) + s0;
    s1 ^= s0;
    obj->s[0] = rotl32(s0, 26) ^ s1 ^ (s1 << 9); // a, b
    obj->s[1] = rotl32(s1, 13); // c
    return result;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    obj->s[0] = (uint32_t) (seed >> 32);
    obj->s[1] = (uint32_t) (seed & 0xFFFFFFFF);
    if (obj->s[0] == 0 && obj->s[1] == 0) {
        obj->s[0] = 0x12345678;
        obj->s[1] = 0xDEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
