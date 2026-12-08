/**
 * prng_xorrot128.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xorrot128 is a LFSR with 128-bit state, its period is \f$2^{128} - 1\f$.
 * The algorithm is suggested by A. L. Voskov. It uses a reversible
 * operation based on XORs of odd numbers of rotations from [1].
 *
 * The next binary matrix is used:
 *
 *    |x w| * | I A |
 *            | I B |
 *
 * Possible triples: (3,17,52) and (2,27,57)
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

#define PRNG_NAME "xorrot128"

typedef struct {
    uint64_t x;
    uint64_t y;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t x0 = obj->x, y0 = obj->y;
    obj->x = x0 ^ y0;
    obj->y = (x0 << 3) ^ obj->x ^ rotl64(y0, 17) ^ rotl64(y0, 52);
    return x0;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0x987654321FEDCBAull;
    if (obj->x == 0) {
        obj->x = 0xDEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
