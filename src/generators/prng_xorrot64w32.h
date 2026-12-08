/**
 * prng_xorrot64w32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xorrot64w32 is a LFSR with 64-bit state consisting of two 32-bit
 * unsigned integers, its period is \f$2^{64} - 1\f$.
 * The algorithm is suggested by A. L. Voskov. It uses a reversible
 * operation based on XORs of odd numbers of rotations from [1].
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
 * - Good triple: (5,12,25) but fails bspace16_4d in `full`
 * - Probably acceptable triples (worse in HW tests): (3,8,29), (5,15,24)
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

#define PRNG_NAME "xorrot64w32"

typedef struct {
    uint32_t x;
    uint32_t y;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t x0 = obj->x, y0 = obj->y;
    obj->x = x0 ^ obj->y;
    obj->y = (x0 << 5) ^ obj->x ^ rotl32(y0, 12) ^ rotl32(y0, 25);
    return x0;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
    obj->y = 0x87654321;
    if (obj->x == 0) {
        obj->x = 0xDEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
