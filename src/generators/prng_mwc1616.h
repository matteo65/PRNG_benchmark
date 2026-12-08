/**
 * prng_mwc1616.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * KISS99 pseudorandom number generator by George Marsaglia.
 * It passes SmallCrush, Crush and BigCrush batteries, has period about 2^123
 * and doesn't require 64-bit arithmetics.
 * Description by George Marsaglia:
 *
 * The KISS generator, (Keep It Simple Stupid), is designed to combine
 * the two multiply-with-carry generators in MWC with the 3-shift register
 * SHR3 and the congruential generator CONG, using addition and exclusive-or.
 * Period about 2^123. It is one of my favorite generators.
 * 
 * References:
 *
 * - https://groups.google.com/group/sci.stat.math/msg/b555f463a2959bb7/
 * - http://www0.cs.ucl.ac.uk/staff/d.jones/GoodPracticeRNG.pdf
 *
 * The KISS99 algorithm is developed by George Marsaglia.
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "mwc1616"

/**
 * MWC1616 PRNG state.
 */
typedef struct {
    uint32_t z; ///< MWC state 1: c - upper half, x - lower half
    uint32_t w; ///< MWC state 2: c - upper half, x - lower half
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->z = (uint32_t)36969U * (obj->z & 0xFFFF) + (obj->z >> 16);
    obj->w = (uint32_t)18000U * (obj->w & 0xFFFF) + (obj->w >> 16);
    uint32_t mwc = (obj->z << 16) + obj->w;
    return mwc;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed0 = 0x123456789ABCDEFull; // For MWC
    // MWC generator 1: prevent bad seeds
    obj->z = (uint32_t) ((seed0 & 0xFFFF) | 0x10000);
    // MWC generator 2: prevent bad seeds
    obj->w = (uint32_t) (((seed0 >> 16) & 0xFFFF) | 0x10000);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
