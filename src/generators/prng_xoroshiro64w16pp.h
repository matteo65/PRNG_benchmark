/**
 * prng_xoroshiro64w16pp.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xoroshiro64w16++ is a modification of xoroshiro++ with a 64-bit state
 * that operates 16-bit words and is suitable for 16-bit CPUs such as retro
 * platforms and microcontrollers. Its period is \f$ 2^{64} - 1 \f$.
 * The parameters (shifts) were optimized by A.L. Voskov, the
 * without a ++ scrambler:
 *
 *   hammming_distr/hamming_ot tests but not such tests as birthday spacings,
 *   gap test etc.
 * - TestU01 Crush: fails matrixrank/linearcomp, also `RandomWalk1 H (L = 90)`
 *   and `WeightDistrib, r = 0`.
 *
 * The [10 1 7], [1 2 10], [3 4 8], [10 4 5] triples also provide a full period
 * probably shouldn't be used.
 *
 * Scrambled version:
 *
 * - Passes SmallCrush, Crush
 *
 * The xoroshiro++ PRNG family was suggested by D. Blackman and S. Vigna,
 * see the https://doi.org/10.48550/arXiv.1805.01407 reference. The shifts
 * for this 16-bit versions were optimized by A.L. Voskov.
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

#define PRNG_NAME "xoroshiro64w16++"

typedef struct {
    uint16_t s[4];
} prng_state_t;

static inline uint16_t prng_state_t_get_bits(prng_state_t *obj)
{
    const uint16_t s0 = obj->s[0];
    const uint16_t res = (uint16_t) (rotl16((uint16_t) (s0 + obj->s[3]), 5) + s0);
    const uint16_t s0x3 = (uint16_t) (s0 ^ obj->s[3]);
    obj->s[0] = obj->s[1];
    obj->s[1] = obj->s[2];
    obj->s[2] = (uint16_t) (rotl16(s0, 10) ^ s0x3 ^ (s0x3 << 1));
    obj->s[3] = rotl16(s0x3, 11);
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
    obj->s[0] = (uint16_t) (seed >> 48);
    obj->s[1] = (uint16_t) (seed >> 32);
    obj->s[2] = (uint16_t) (seed >> 16);
    obj->s[3] = (uint16_t) seed;
    if (obj->s[0] == 0 && obj->s[1] == 0) {
        obj->s[0] = 0xDEAD;
        obj->s[1] = 0xBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
