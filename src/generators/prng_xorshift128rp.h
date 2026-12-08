/**
 * prng_xorshift128rp.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A chaotic generator inspired by xorshift family PRNG.
 * It resembles xorshift but includes an addition that eliminates
 * issues with low linear complexity. However, it has no theoretical proofs
 * of minimal period and it fails the `hamming_distr` test in the `default`
 * battery and several other tests in the `full` battery.
 *
 * References:
 * 
 * 1. ÇABUK, UMUT CAN; AYDIN, ÖMER; and DALKILIÇ, GÖKHAN "A random number
 *    generator for lightweight authentication protocols: xorshiftR+ // Turkish
 *    Journal of Electrical Engineering and Computer Sciences. 2017. Vol. 25.
 *  No. 6. Article 31. https://doi.org/10.3906/elk-1703-361 
 * 2. Marsaglia G. Xorshift RNGs // Journal of Statistical Software. 2003.
 *    V. 8. N. 14. P.1-6. https://doi.org/10.18637/jss.v008.i14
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

#define PRNG_NAME "xorshift128rp"

/**
 * Xorshift128R+ PRNG state
 */
typedef struct {
    uint64_t s[2];
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t x = obj->s[0];
    uint64_t const y = obj->s[1];
    obj->s[0] = y;
    x ^= x << 23;
    x ^= x >> 17;
    x ^= y;
    obj->s[1] = x + y;
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->s[0] = 0x123456789ABCDEFull;
    obj->s[1] = 0x987654321FEDCBAull;
    if (obj->s[0] == 0 && obj->s[1] == 0) {
        obj->s[1] = 0x9E3779B97F4A7C15;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
