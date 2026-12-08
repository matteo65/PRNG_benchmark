/**
 * prng_kiss99.h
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
 * NOTE: the two versions are implemented here:
 * - `corrected`, the default one that uses the (13, 17, 5) in the xorshift32
 *   part, i.e. it corrects the type in the original Marsaglia post.
 * - `original`, intentionally reproduces an error from the original code
 *    of G. Marsaglia, SHR constants are (17, 13, 5), should be (13, 17, 5).
 *    This error has been detected by Greg Rose.
 *
 * References:
 *
 * - https://groups.google.com/group/sci.stat.math/msg/b555f463a2959bb7/
 * - http://www0.cs.ucl.ac.uk/staff/d.jones/GoodPracticeRNG.pdf
 * - Greg Rose. KISS: A Bit Too Simple. 2011. https://eprint.iacr.org/2011/007.pdf
 * - Marsaglia G. Xorshift RNGs // Journal of Statistical Software. 2003.
 *   V. 8. N. 14. P.1-6. https://doi.org/10.18637/jss.v008.i14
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

#define PRNG_NAME "kiss99"

/**
 * KISS99 PRNG state.
 * Contains states of 3 PRNG: LCG, SHR3, MWC.
 * There are three rules:
 * - z and w are initialized as MWC generators
 * - jsr mustn't be initialized to 0
 */
typedef struct {
    uint32_t z;     ///< MWC state 1: c - upper half, x - lower half
    uint32_t w;     ///< MWC state 2: c - upper half, x - lower half
    uint32_t jsr;   ///< SHR3 state
    uint32_t jcong; ///< LCG state
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{ 
    obj->jcong = 69069u * obj->jcong + 1234567u; /* LCG part */ 
    obj->z = 36969u * (obj->z & 0xFFFF) + (obj->z >> 16); /* MWC part */ 
    obj->w = 18000u * (obj->w & 0xFFFF) + (obj->w >> 16); 
    const uint32_t mwc = (obj->z << 16) + obj->w; 
    obj->jsr ^= obj->jsr << (13);  /* xorshift32 part */ 
    obj->jsr ^= obj->jsr >> (17); 
    obj->jsr ^= obj->jsr << (5); 
    return (mwc ^ obj->jcong) + obj->jsr;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed0 = 0x123456789ABCDEFull; // For MWC
    uint64_t seed1 = 0x987654321FEDCBAull; // For SHR3 and LCG
    obj->z = (uint32_t) (seed0 & 0xFFFF) | 0x10000; // MWC generator 1: prevent bad seeds
    obj->w = (uint32_t) ((seed0 >> 16) & 0xFFFF) | 0x10000; // MWC generator 2: prevent bad seeds
    obj->jsr = (uint32_t) (seed1 >> 32) | 0x1; // SHR3 mustn't be init with 0
    obj->jcong = (uint32_t) seed1; // LCG accepts any seed
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
