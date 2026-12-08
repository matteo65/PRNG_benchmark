/**
 * prng_xorrot160.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A xorshift-style LFSR that has the \f$2^{160} - 1\f$ period.
 * It uses the next step matrix:
 *
 *                    | I 0 0 I A |
 *     |x y z w v | * | I 0 0 0 0 |
 *                    | 0 I 0 0 0 |
 *                    | 0 0 I 0 0 |
 *                    | 0 0 0 I B |
 *
 * The algorithm is designed by A.L. Voskov.
 *
 * The recommended triple is `[7 24 27]`:
 *
 * - passes the `full` battery
 * - passes >= 2 TiB in PractRand 0.96 (except the `BRank` test)
 * - fails MatrixRank/LinearComp tests in SmallCrush (L=60) and Crush
 *
 * Another `[3 19 31]`
 *
 * - passes the `full` battery
 * - fails the BCFN test at 1 TiB in PractRand 0.96
 * - passes SmallCrush, fails Crush (matrix rank for L > 60, linearcomp)
 *
 * Another `[13 4 11]`
 *
 * - passes the `full` battery
 * - passes >= 4 TiB in PractRand 0.96 (except the `Brank` test)
 * - passes SmallCrush, fails Crush and BigCrush (matrix rank for L > 60,
 *   linearcomp, other tests are passed)
 *
 * Acceptable triples (pass default and hamming.cfg/Hamming weight tests from full):
 *
 *     [ 3 19 31] [ 5  5 15] [ 7 24 27] [13  4 11]
 *     [13 11 23] [15  3 25] [17 17 27] [17 19 31]
 *     [19  2 15] [19  6 31] [23  9 24] [25 11 16]
 *     [29 23 29]
 *
 * Bad triple: `[13 11 13]` (susp. gap16_count0), 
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

#define PRNG_NAME "xorrot160"

typedef struct {
    uint32_t x;
    uint32_t y;
    uint32_t z;
    uint32_t w;
    uint32_t v;
} prng_state_t;

static inline uint32_t prng_next(prng_state_t *obj)
{
    static const int a = 13, b = 4, c = 11;
    const uint32_t x0 = obj->x, v0 = obj->v;
    obj->x = x0 ^ obj->y;
    obj->y = obj->z;
    obj->z = obj->w;
    obj->w = x0 ^ v0;
    obj->v = (x0 << a) ^ obj->w ^ rotl32(v0, b) ^ rotl32(v0, c);
    return x0;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
    obj->y = 0x87654321;
    obj->z = 0xABCDEF98;
    obj->w = 0x98FEDCBA;
    obj->v = 123456789;
    if (obj->v == 0) {
        obj->v = 0x12345678;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
