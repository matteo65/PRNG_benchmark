/**
 * prng_lfsr258.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Combined 64-bit LFSR generator. Fails linear complexity
 * and matrix rank tests.
 *
 * References:
 * 1. L'Ecuyer P. Tables of Maximally Equidistributed Combined LFSR
 *    Generators // Mathematics of Computation. 1999. V. 68. N 225.
 *    P.261-269. https://doi.org/10.1090/S0025-5718-99-01039-X
 * 2. https://www-labs.iro.umontreal.ca/~simul/rng/lfsr258.c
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

#define PRNG_NAME "lfsr258"

/**
 * LFSR258 PRNG state.
 */
typedef struct {
    uint64_t y[5];
} prng_state_t;

#define ROUND(i, shl1, shr, mask, shl2) \
    b = ((y[(i)] << (shl1)) ^ y[(i)]) >> (shr); \
    y[(i)] = ((y[(i)] & mask) << (shl2)) ^ b;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t *y = obj->y, b;
    ROUND(0,  1, 53, 0xFFFFFFFFFFFFFFFE, 10)
    ROUND(1, 24, 50, 0xFFFFFFFFFFFFFE00, 5)
    ROUND(2,  3, 23, 0xFFFFFFFFFFFFF000, 29)
    ROUND(3,  5, 24, 0xFFFFFFFFFFFE0000, 23)
    ROUND(4,  3, 33, 0xFFFFFFFFFF800000, 8);
    return y[0] ^ y[1] ^ y[2] ^ y[3] ^ y[4];
}

static inline void prng_seed(prng_state_t *obj)
{
    /**** VERY IMPORTANT **** :
      The initial seeds y1, y2, y3, y4, y5  MUST be larger than
      1, 511, 4095, 131071 and 8388607 respectively.
    ****/
    obj->y[0] = 11;
    obj->y[1] = 1511;
    obj->y[2] = 14095;
    obj->y[3] = 1131071;
    obj->y[4] = 18388607;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
