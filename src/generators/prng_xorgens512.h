/**
 * prng_xorgens512.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xorgens512 is a xorshift-like PRNG developed by R.P. Brent.
 * Its period \f$ is 2^{512} - 1. \f$
 * The next parameteres are used in this file:
 *
 *    r = 8, s = 1, a = 37, b = 26, c = 29, d = 34
 *
 * NOTE: this implementation is intentionally suboptimal and uses the
 * entire state update instead of the circle buffer. It makes it suitable
 * for automated period deduction using the `lfsr` battery.
 *
 * References:
 *
 * - Brent R.P. Some long-period random number generators using shifts and xors
 *   // ANZIAM J. 2007. V.48. P. C188--C202. https://doi.org/10.21914/anziamj.v48i0.40
 *   Proceedings of the 13th Biennial Computational Techniques and Applications
 *   Conference, CTAC-2006. Editors: Wayne Read  and A. J. Roberts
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

#define PRNG_NAME "xorgens512"

/**
 * Xorgens512 PRNG state
 */
typedef struct {
    uint64_t x[8];
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t a = obj->x[0] ^ (obj->x[0] << 37); a ^= a >> 26; // shifts (a,b)
    uint64_t b = obj->x[7] ^ (obj->x[7] << 29); b ^= b >> 34; // shifts (c,d)
    obj->x[0] = obj->x[1];
    obj->x[1] = obj->x[2];
    obj->x[2] = obj->x[3];
    obj->x[3] = obj->x[4];
    obj->x[4] = obj->x[5];
    obj->x[5] = obj->x[6];
    obj->x[6] = obj->x[7];
    obj->x[7] = a ^ b;
    return obj->x[7];
}

static inline void prng_seed(prng_state_t *obj)
{
    seeds_to_array_u64(obj->x, 8);
    if (obj->x[7] == 0) { // State mustn't be all zeros
        obj->x[7] = 0xDEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
