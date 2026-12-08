/**
 * prng_xorrot256.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A xorshift-style LFSR that has the \f$2^{256} - 1\f$ period.
 * It uses the next step matrix:
 *
 *                  | I 0 I A |
 *     |x y z w | * | I 0 0 0 |
 *                  | 0 I 0 0 |
 *                  | 0 0 I B |
 *
 * Known triples:
 *
 * - (3, 8, 37) - passes `hamming.cfg` and >= 8 Tib PractRand 0.96
 *                (except BRank test for binary matrices ranks)
 * - (5, 12, 35) - passes `hamming.cfg`.
 *
 * - (1, 1, 35) - doesn't give a full period but A^period = A
 *
 * The algorithm is designed by A.L. Voskov.
 *
 * References:
 *
 * 1. Ronald L. Rivest. On the invertibility of the XOR of rotations of
 *    a binary word https://people.csail.mit.edu/rivest/pubs/Riv11e.prepub.pdf
 * 2. Marsaglia G. Xorshift RNGs // Journal of Statistical Software. 2003.
 *    V. 8. N. 14. P.1-6. https://doi.org/10.18637/jss.v008.i14
 * 3. xoshiro / xoroshiro generators and the PRNG shootout
 *    https://prng.di.unimi.it/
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

#define PRNG_NAME "xorrot256"

typedef struct {
    uint64_t x;
    uint64_t y;
    uint64_t z;
    uint64_t w;
} prng_state_t;

///////////////////////////
///// Default version /////
///////////////////////////

/**
 * Its period is \f$ 2^{256} - 1 \f$.
 */
static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t x0 = obj->x, w0 = obj->w;
    obj->x = x0 ^ obj->y;
    obj->y = obj->z;
    obj->z = x0 ^ w0;
    obj->w = (x0 << 3) ^ obj->z ^ rotl64(w0, 8) ^ rotl64(w0, 37);
    return x0;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0x987654321FEDCBAull;
    obj->z = 0xABCDEF123456789ull;
    obj->w = 0xFEDCBA987654321ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
