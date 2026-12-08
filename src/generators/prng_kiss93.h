/**
 * prng_kiss93.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * KISS93 pseudorandom number generator. It passes SmallCrush
 * but fails the LinearComp (r = 29) test in the Crush battery (N72).
 *
 * References:
 *
 * 1. G. Marsaglia, A. Zaman. Monkey tests for random number generators //
 *    // Computers & Mathematics with Applications. 1993. V. 26. N 9.
 *    P. 1-10. https://doi.org/10.1016/0898-1221(93)90001-C
 *
 * The KISS93 algorithm is developed by George Marsaglia.
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "kiss93"

/**
 * KISS93 PRNG state.
 */
typedef struct {
    uint32_t lcg;
    uint32_t xs1;
    uint32_t xs2;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    // LCG
    obj->lcg = 69069U * obj->lcg + 23606797U;
    // Some LFSRs
    // a) LFSR 1: b = b*(I + L**17)*(I + R**15) for 32-bit words
    obj->xs1 ^= obj->xs1 << 17;
    obj->xs1 ^= obj->xs1 >> 15;
    // b) LFSR 2: b = b*(I + L**18)*(I + R**13) for 31-bit words
    obj->xs2 = ((obj->xs2 << 18) ^ obj->xs2) & 0x7fffffffU;
    obj->xs2 ^= obj->xs2 >> 13;
    // Output function
    return obj->lcg + obj->xs1 + obj->xs2;
}

static inline void prng_seed(prng_state_t *obj)
{
    // Default seeds: 12345, 6789, 111213
    seed64_to_2x32(&obj->lcg, &obj->xs2);
    obj->xs1 = 6789; // The polynomial is not primitive, the default
                     // value will give the period close to 2^32.
    if (obj->xs2 == 0) { // The polynomial is primitive
        obj->xs2 = 111213;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
