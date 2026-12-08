/**
 * prng_jkiss32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * JKISS32 is a version of KISS algorithm (2007 version) by J. Marsaglia
 * with parameteres tuned by David Jones.
 * It doesn't use multiplication: it is a combination or xorshift32,
 * discrete Weyl sequence and AWC (add with carry) generator. Doesn't require
 * 64-bit integers.
 *
 * The next comment by G. Marsaglia should be taken into account during its
 * initialization:
 *
 * When b=2^31, b^2+b-1 is not prime, but factors into 610092078393289 * 7559
 * so the full period from KISS() requires that for the seeds x, y, z, w, c:
 *
 * - x can be any 32-bit integer,
 * - y can be any 32-bit integer not 0,
 * - z and w any 31-bit integers not multiples of 7559
 * - c can be 0 or 1.
 *
 * References:
 *
 * 1. David Jones, UCL Bioinformatics Group. Good Practice in (Pseudo) Random
 *    Number Generation for Bioinformatics Applications
 *    http://www0.cs.ucl.ac.uk/staff/D.Jones/GoodPracticeRNG.pdf
 * 2. https://groups.google.com/g/comp.lang.fortran/c/5Bi8cFoYwPE
 * 3. https://talkchess.com/viewtopic.php?t=38313&start=10
 *
 * The KISS algorithm is developed by George Marsaglia, its JKISS version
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

#define PRNG_NAME "jkiss32"

/**
 * JKISS32 PRNG state.
 */
typedef struct {
    uint32_t x; ///< Discrete Weyl sequence part.
    uint32_t y; ///< xorshift part.
    uint32_t z; ///< AWC part 1
    uint32_t w; ///< AWC part 2
    uint32_t c; ///< AWC carry bit
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    // xorshift part
    obj->y ^= obj->y << 5;
    obj->y ^= obj->y >> 7;
    obj->y ^= obj->y << 22;
    // AWC (add with carry) part
    // Note: sign bit hack!
    const int32_t t = (int32_t) (obj->z + obj->w + obj->c);
    obj->z = obj->w;
    obj->c = t < 0;
    obj->w = t & 0x7fffffff;
    // Discrete Weyl sequence part
    obj->x += 1411392427;
    // Combined output
    return obj->x + obj->y + obj->w;
}

static inline void prng_seed(prng_state_t *obj)
{
    static const uint32_t AWC_MAX = 0x7fffffff; // 2^31 - 1
    seed64_to_2x32(&obj->x, &obj->y);
    if (obj->y == 0) {
        obj->y = 0x12345678;
    }
    seed64_to_2x32(&obj->z, &obj->w);
    obj->z = obj->z & AWC_MAX;
    obj->w = obj->w & AWC_MAX;
    while (obj->z % 7559 == 0) { obj->z--; obj->z = (obj->z & AWC_MAX); }
    while (obj->w % 7559 == 0) { obj->w--; obj->w = (obj->w & AWC_MAX); }
    obj->c = 0;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
