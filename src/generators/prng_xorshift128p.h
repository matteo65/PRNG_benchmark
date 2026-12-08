/**
 * prng_xorshift128p.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * An implementation of 128-bit LSFR generator proposed by G. Marsaglia.
 * 
 * Note: its upper 32 bits (`--filter=high32`) fail the `hamming_distr` and
 * `hamming_ot_values` test from the `full` battery.
 *
 * 
 *        # Test name                    xemp              p Interpretation  Thr#
 *    -------------------------------------------------------------------------------
 *       29 hamming_distr             7.79134       3.32e-15 FAIL               9
 *       33 hamming_ot_values           3.122       8.98e-04 SUSPICIOUS         7
 *    -------------------------------------------------------------------------------
 *
 * References:
 * 
 * 1. Marsaglia G. Xorshift RNGs // Journal of Statistical Software. 2003.
 *    V. 8. N. 14. P.1-6. https://doi.org/10.18637/jss.v008.i14
 * 2. Vigna S. Further scramblings of Marsaglia's xorshift generators //
 *    Journal of Computational and Applied Mathematics. 2017. V. 315.
 *    P.175-181. https://doi.org/10.1016/j.cam.2016.11.006.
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

#define PRNG_NAME "xorshift128+"

/**
 * Xorshift128+ PRNG state
 */
typedef struct {
    uint64_t s[2];
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t s1 = obj->s[0];
    const uint64_t s0 = obj->s[1];
    const uint64_t result = s0 + s1;
    obj->s[0] = s0;
    s1 ^= s1 << 23; // a
    obj->s[1] = s1 ^ s0 ^ (s1 >> 18) ^ (s0 >> 5); // b, c
    return result;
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
