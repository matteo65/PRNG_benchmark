/**
 * prng_jkiss.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * JKISS pseudorandom number generator was suggested by David Jones,
 * is a modification of KISS99 algorithm by George Marsaglia.
 * Uses one MWC generator with \f$ b = 2^{32} \f$ instead of two 
 * MWC generators with \f$ b = 2^{64} \f$. It does require 64-bit integers
 * in the programming language (C99) but is friendly even to 32-bit CPUs
 * like Intel 80386.
 *
 * References:
 *
 * 1. David Jones, UCL Bioinformatics Group. Good Practice in (Pseudo) Random
 *    Number Generation for Bioinformatics Applications
 *    http://www0.cs.ucl.ac.uk/staff/D.Jones/GoodPracticeRNG.pdf
 * 2. https://groups.google.com/group/sci.stat.math/msg/b555f463a2959bb7/
 * 3. George Marsaglia. Random Number Generators // Journal of Modern Applied
 *    Statistical Methods. 2003. V. 2. N 1. P. 2-13.
 *    https://doi.org/10.22237/jmasm/1051747320
 *
 * The KISS03 algorithm is developed by George Marsaglia, its JKISS modification
 * was suggested by David Jones.
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "jkiss"

/**
 * JKISS PRNG state.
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
    obj->x = 314527869u * obj->x + 1234567u;
    // xorshift part
    obj->y ^= obj->y << 5;
    obj->y ^= obj->y >> 7;
    obj->y ^= obj->y << 22;
    // MWC part
    uint64_t t = 4294584393ULL * obj->z + obj->c;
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
    obj->c = (obj->c & 0x7FFFFFFF) + 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
