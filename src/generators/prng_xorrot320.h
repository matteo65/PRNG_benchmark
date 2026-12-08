/**
 * prng_xorrot320.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A xorshift-style LFSR that has the \f$2^{320} - 1\f$ period.
 * It uses the next step matrix:
 *
 *                    | I 0 0 I A |
 *     |x y z w v | * | I 0 0 0 0 |
 *                    | 0 I 0 0 0 |
 *                    | 0 0 I 0 0 |
 *                    | 0 0 0 I B |
 *
 * The recommended triple is `[11,9,43]`:
 *
 * - passes the `full` battery
 * - >= 40 TB in Vigna HWD test
 * - >= 8 TiB in PractRand except the `BRank` test
 *
 * Other fairly good triples that pass the `full` battery:
 *
 * - [1 25 55]  >= 4TB   (Vigna HWD)
 * - [7 9 60]   >= 2TB   (Vigna HWD)
 * - [9 6 43]   >= 2TB   (Vigna HWD)
 * - [13 25 38] >= 2.5TB (Vigna HWD)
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

#define PRNG_NAME "xorrot320"

typedef struct {
    uint64_t x;
    uint64_t y;
    uint64_t z;
    uint64_t w;
    uint64_t v;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const int a = 11, b = 9, c = 43;
    const uint64_t x0 = obj->x, v0 = obj->v;
    obj->x = x0 ^ obj->y;
    obj->y = obj->z;
    obj->z = obj->w;
    obj->w = x0 ^ v0;
    obj->v = (x0 << a) ^ obj->w ^ rotl64(v0, b) ^ rotl64(v0, c);
    return x0;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0x987654321FEDCBAull;
    obj->z = 0xABCDEF123456789ull;
    obj->w = 0xFEDCBA987654321ull;
    obj->v = 12345678987654321;
    if (obj->v == 0) {
        obj->v = 0x123456789ABCDEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
