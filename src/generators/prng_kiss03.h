/**
 * prng_kiss03.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * KISS pseudorandom number generator was suggested by George Marsaglia.
 * Uses one MWC generator with \f$ b = 2^{32} \f$ instead of two 
 * MWC generators with \f$ b = 2^{64} \f$ in KISS99. It does require 64-bit
 * integers in the programming language (C99) but is friendly even to 32-bit
 * CPUs like Intel 80386.
 *
 * The later modificaton is JKISS by D. Jones with improved constants for LCG
 * and MWC generators.
 *
 * Spectral test results for MWC:
 *
 * - Marsaglia: 0.5111 0.0004 0.4002 1.1841 0.6442 0.8542 5.0674
 * - Jones:     3.1413 0      3.0008 0.1032 1.6091 1.8168 0.6183
 *
 * Spectral test results for LCG:
 *
 * - Marsaglia: 3.1037 2.9099 3.2036 5.0064 0.0170 0.0704 0.7892
 * - Jones:     1.8789 4.5781 4.6204 4.1266 4.1590 7.9539 5.9761
 *
 * References:
 *
 * 1. George Marsaglia. Random Number Generators // Journal of Modern Applied
 *    Statistical Methods. 2003. V. 2. N 1. P. 2-13.
 *    https://doi.org/10.22237/jmasm/1051747320
 * 2. David Jones, UCL Bioinformatics Group. Good Practice in (Pseudo) Random
 *    Number Generation for Bioinformatics Applications
 *    http://www0.cs.ucl.ac.uk/staff/D.Jones/GoodPracticeRNG.pdf
 * 3. https://groups.google.com/group/sci.stat.math/msg/b555f463a2959bb7/
 * 4. https://cmcmsu.info/1course/random.generators.algs.htm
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

#define PRNG_NAME "kiss03"

/**
 * Kiss03 PRNG state.
 */
typedef struct {
    uint32_t x; ///< 32-bit LCG state
    uint32_t y; ///< xorshift32 state
    uint32_t z; ///< MWC state: lower part
    uint32_t c; ///< MWC state: higher part (carry)
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    // LCG part
    obj->x = 69069U * obj->x + 12345U;
    // xorshift part
    obj->y ^= obj->y << 13;
    obj->y ^= obj->y >> 17;
    obj->y ^= obj->y << 5;
    // MWC part
    const uint64_t t = 698769069ULL * obj->z + obj->c;
    obj->c = (uint32_t) (t >> 32);
    obj->z = (uint32_t) t;
    // Combined output
    return obj->x + obj->y + obj->z;
}

static inline void prng_seed(prng_state_t *obj)
{
    seed64_to_2x32(&obj->x, &obj->y);
    seed64_to_2x32(&obj->z, &obj->c);
    if (obj->y == 0) {
        obj->y = 0x12345678;
    }
    obj->c = (obj->c & 0xFFFFFFF) + 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
