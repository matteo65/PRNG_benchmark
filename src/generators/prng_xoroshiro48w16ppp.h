/**
 * prng_xoroshiro48w16ppp.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xoroshiro48w16+++ is a modification of xoroshiro++ with a 48-bit state
 * that operates 16-bit words and is suitable for 16-bit CPUs such as retro
 * platforms and microcontrollers. Its period is \f$ 2^{48} - 1 \f$.
 * The period of this PRNG is too small for any serious application,
 * so it is more a toy/hack for constrained conditions. However, it is still
 * but fails PractRand 0.96 at 64 TiB sample.
 *
 * The recommended shifts are `[7 6 2]`.
 *
 * Some intermediate results for not scrambled version:
 *
 * - `[3 6 1]`: brief 8/9 (including 5 collover/bspace)
 * - `[7 6 2]`: brief 6/1 (including 2/3 collover/bspace)
 * - `[9 5 13]`: brief 6/8 (includng 3/4 collover/bspace)
 * - `[15 5 3]`: brief 7/8 (include 3/4 collover/bspace)
 * - `[15 7 4]`: brief 6/9 (include 3/5 collover/bspace)
 *
 * The xoroshiro++ PRNG family was suggested by D. Blackman and S. Vigna,
 * see the https://doi.org/10.48550/arXiv.1805.01407 reference. The shifts
 * and the mixer for this 16-bit versions were optimized by A.L. Voskov.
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

#define PRNG_NAME "xoroshiro48w16+++"

typedef struct {
    uint16_t s[3];
} prng_state_t;

/**
 * Generates the next 16 bits.
 * The `++` variant (without the `+ obj->s[1]` in the output function)
 * fails PractRand at 1 TiB.
 */
static inline uint16_t prng_state_t_get_bits(prng_state_t *obj)
{
    const uint16_t s0 = obj->s[0];
    const uint16_t res = (uint16_t) (rotl16((uint16_t) (s0 + obj->s[2]), 5) + s0 + obj->s[1]);
    const uint16_t s0x2 = (uint16_t) (s0 ^ obj->s[2]);
    obj->s[0] = obj->s[1];
    obj->s[1] = (uint16_t) (rotl16(s0, 7) ^ s0x2 ^ (s0x2 << 6));
    obj->s[2] = rotl16(s0x2, 2);
    return res;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t hi = prng_state_t_get_bits(obj);
    const uint32_t lo = prng_state_t_get_bits(obj);
    return (hi << 16) | lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t seed = 0x123456789ABCDEFull;
    obj->s[0] = (uint16_t) (seed >> 32);
    obj->s[1] = (uint16_t) (seed >> 16);
    obj->s[2] = (uint16_t) seed;
    if (obj->s[0] == 0 && obj->s[1] == 0) {
        obj->s[0] = 0xDEAD;
        obj->s[1] = 0xBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
