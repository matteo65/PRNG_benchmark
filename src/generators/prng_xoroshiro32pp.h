/**
 * prng_xoroshiro32pp.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xoroshiro32++ is a modification of xoroshiro++ with 32-bit state.
 * The parameters were taken from [1,2]. The generator has a very
 * short period around \f$ 2^{32} \f$ and shouldn't be used as a general
 * purpose generator. However, it is much better than LCG69069, minstd or
 * xorshift32 and still may be useful for retrocomputing and microcontrollers.
 *
 * References:
 *
 * 1. https://forums.parallax.com/discussion/comment/1448759/#Comment_1448759
 * 2. https://github.com/ZiCog/xoroshiro/blob/master/src/main/c/xoroshiro.h
 * 3. https://groups.google.com/g/prng/c/Ll-KDIbpO8k/m/bfHK4FlUCwAJ
 * 4. https://forums.parallax.com/discussion/comment/1423789/#Comment_1423789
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

#define PRNG_NAME "xoroshiro32++"

typedef struct {
    uint16_t s[2];    
} prng_state_t;

static inline uint16_t prng_state_t_get_bits(prng_state_t *obj)
{
    const uint16_t s0 = obj->s[0];
    uint16_t s1 = obj->s[1];
    const uint16_t result = (uint16_t) (rotl16((uint16_t)(s0 + s1), 9) + s0);
    s1 ^= s0;
    obj->s[0] = (uint16_t) (rotl16(s0, 13) ^ s1 ^ (s1 << 5)); // a, b
    obj->s[1] = rotl16(s1, 10); // c
    return result;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t hi = prng_state_t_get_bits(obj);
    const uint32_t lo = prng_state_t_get_bits(obj);
    return (hi << 16) | lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    obj->s[0] = (uint16_t) (seed >> 16);
    obj->s[1] = (uint16_t) (seed & 0xFFFF);
    if (obj->s[0] == 0 && obj->s[1] == 0) {
        obj->s[0] = 0xDEAD;
        obj->s[1] = 0xBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
