/**
 * prng_jlkiss64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * JLKISS64 pseudorandom number generator with 64-bit output.
 * This modification of KISS99 algorithm was developed by 
 * David Jones.
 *
 * References:
 * 1. David Jones, UCL Bioinformatics Group. Good Practice in (Pseudo) Random
 *    Number Generation for Bioinformatics Applications
 *    http://www0.cs.ucl.ac.uk/staff/D.Jones/GoodPracticeRNG.pdf
 * 2. https://groups.google.com/group/sci.stat.math/msg/b555f463a2959bb7/
 *
 * The KISS99 algorithm is developed by George Marsaglia, its JLKISS64
 * modificaiton was suggested by David Jones.
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "jlkiss64"

/**
 * JLKISS64 PRNG state.
 */
typedef struct {
    uint64_t x; ///< 64-bit LCG state
    uint64_t y; ///< xorshift64 state
    uint64_t mwc1; ///< MWC 1 state
    uint64_t mwc2; ///< MWC 2 state
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    // LCG part
    obj->x = 1490024343005336237ULL * obj->x + 123456789;
    // xorshift part (don't set y to 0)
    obj->y ^= obj->y << 21;
    obj->y ^= obj->y >> 17;
    obj->y ^= obj->y << 30;
    // MWC 1 part
    obj->mwc1 = 4294584393ULL * (obj->mwc1 & 0xFFFFFFFF) + (obj->mwc1 >> 32);
    obj->mwc2 = 4246477509ULL * (obj->mwc2 & 0xFFFFFFFF) + (obj->mwc2 >> 32);
    // Combined 64-bit output
    uint32_t z1 = (uint32_t) obj->mwc1;
    return obj->x + obj->y + z1 + (obj->mwc2 << 32);
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t s_mwc = 0x123456789ABCDEFull;
    obj->x = 0x987654321FEDCBAull;
    obj->y = 0xABCDEF123456789ull | 0x1;
    obj->mwc1 = (s_mwc >> 32) | (1ull << 33);
    obj->mwc2 = (s_mwc & 0xFFFFFFFF) | (1ull << 33);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
