/**
 * prng_sezgin63.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implementation of 63-bit LCG with prime modulus.
 * Systematically gives suspiciuos p-values at `default` battery
 * and fails the `full` battery. It fails the 2-dimensional birthday spacings
 * test for 32-bit values.
 *
 * In passes SmallCrush and Crush from TestU01, but systematically gives
 * suspect p-values at BigCrush test N13 (BirthdaySpacings, t = 2). It uses
 * 31-bit values instead of 32-bit ones and is slightly less sensitive than
 * that this PRNG passes PractRand 0.94.
 *
 * Although the authors consider this LCG [1] as a high-quality generator,
 * it shouldn't be uses as a general purpose PRNG: it systematically fails
 * the birthday spacings test.
 *
 * References:
 *
 * 1. Sezgin F., Sezgin T.M. Finding the best portable congruential random
 *    number generators // Computer Physics Communications. 2013. V. 184.
 *    N 8. P. 1889-1897. http://dx.doi.org/10.1016/j.cpc.2013.03.013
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

#define PRNG_NAME "sezgin63"

typedef struct {
    int64_t x; ///< Must be signed!
} prng_state_t;

static inline uint64_t prng_state_t_get_bits(prng_state_t *obj)
{
    static const int64_t m = 9223372036854775783LL; // 2^63 - 25
    static const int64_t a = 3163036175LL; // See Line 4 in Table 1
    static const int64_t b = 2915986895LL;
    static const int64_t c = 2143849158LL;
    obj->x = a * (obj->x % b) - c * (obj->x / b);
    if (obj->x < 0LL) {
        obj->x += m;
    }
    return (uint64_t) obj->x;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    return prng_state_t_get_bits(obj) << 1;
}

static inline void prng_seed(prng_state_t *obj)
{
    do {
        obj->x = 0x123456789ABCDEFull & ((1ull << 63) - 1);
    } while (obj->x == 0);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
