/**
 * prng_well1024a.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * WELL1024a generator (Well equidistributed long-period linear).
 * This PRNG passes majority of statistical tests, fails tests based
 * on matrix ranks and linear complexity.
 *
 * References:
 *
 * 1. Panneton F., L'Ecuyer P., Matsumoto M. Improved long-period generators
 * based on linear recurrences modulo 2 // ACM Transactions on Mathematical
 * Software (TOMS). 2006. V. 32. N 1. P.1-16
 * https://doi.org/10.1145/1132973.1132974
 *
 * Matsumoto M.
 * 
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

#define PRNG_NAME "well1024a"

#define R 32
#define POS_MASK ( (unsigned int) (R - 1) )

typedef struct {
    uint32_t s[R];
    unsigned int pos;
} prng_state_t;

#define IND(ind) ( (obj->pos + (ind) ) & POS_MASK )

static inline uint32_t m3pos(int t, uint32_t v)
{
    return v ^ (v >> t);
}

static inline uint32_t m3neg(int t, uint32_t v)
{
    return v ^ (v << (-t));
}

static inline void prng_seed(prng_state_t *obj)
{
    int is_valid = 0;
    obj->pos = 0;
    for (unsigned int i = 0; i < R; i++) {
        obj->s[i] = 0x12345678;
        if (obj->s[i] != 0) {
            is_valid = 1;
        }
    }
    if (!is_valid) {
        obj->s[0] = 0x9E3779B9;
    }
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const unsigned int m1 = 3, m2 = 24, m3 = 10;
    const unsigned int neg1ind = IND(POS_MASK);
    uint32_t *s = obj->s;
    const uint32_t z0 = s[neg1ind]; // VRm1
    const uint32_t z1 = s[obj->pos] ^ m3pos(8, s[IND(m1)]);
    const uint32_t z2 = m3neg(-19, s[IND(m2)]) ^ m3neg(-14, s[IND(m3)]);
    s[obj->pos] = z1 ^ z2; // newV1
    s[neg1ind] = m3neg(-11, z0) ^ m3neg(-7, z1) ^ m3neg(-13, z2); // newV0
    obj->pos = neg1ind;
    return s[obj->pos];
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
