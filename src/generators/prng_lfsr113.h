/**
 * prng_lfsr113.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Combined 32-bit LFSR generator. Fails linear complexity
 * and matrix rank tests.
 *
 * References:
 * 1. L'Ecuyer P. Tables of Maximally Equidistributed Combined LFSR
 *    Generators // Mathematics of Computation. 1999. V. 68. N 225.
 *    P.261-269. https://doi.org/10.1090/S0025-5718-99-01039-X
 * 2. https://www-labs.iro.umontreal.ca/~simul/rng/lfsr113.c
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

#define PRNG_NAME "lfsr113"

/**
 * LFSR113 PRNG state.
 */
typedef struct {
    uint32_t y[4];
} prng_state_t;

#define ROUND(i, shl1, shr, mask, shl2) \
    b = ((y[(i)] << (shl1)) ^ y[(i)]) >> (shr); \
    y[(i)] = ((y[(i)] & mask) << (shl2)) ^ b;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t *y = obj->y, b;
    ROUND(0,  6, 13, 0xFFFFFFFE, 18)
    ROUND(1,  2, 27, 0xFFFFFFF8, 2)
    ROUND(2, 13, 21, 0xFFFFFFF0, 7)
    ROUND(3,  3, 12, 0xFFFFFF80, 13)
    return y[0] ^ y[1] ^ y[2] ^ y[3];
}

static inline void prng_seed(prng_state_t *obj)
{
    /**** VERY IMPORTANT **** :
      The initial seeds y1, y2, y3, y4  MUST be larger than
      1, 7, 15, and 127 respectively.
    ****/
    obj->y[0] = 11;
    obj->y[1] = 17;
    obj->y[2] = 115;
    obj->y[3] = 1127;
}


#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
