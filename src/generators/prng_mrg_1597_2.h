/**
 * prng_mrg_1597_2.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MRG-1597-2 multiple recursive generator with 31-bit output, very high
 * period and good quality.
 * It uses the next recurrent formula:
 *
 * \f[
 * X i = 1057217510 X_{i-1} + 1066409146 X_{i-1597} \mod \left(2^{31} - 1\right)
 * \f]
 *
 * References:
 *
 * 1. Deng, Lih-Yuan. Efficient and portable multiple recursive generators of
 *    large order // ACM Trans. Model. Comput. Simul. 2005. V 15. N 1. P.1-13.
 *    https://doi.org/10.1145/1044322.1044323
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

#define PRNG_NAME "mrg_1597_2"

#define MRG_1597_2_N  1597

typedef struct {
    uint32_t x[MRG_1597_2_N];
    int i;
    int j;
} prng_state_t;

static inline uint32_t mod_mp31(uint64_t x)
{
    const uint32_t q = (uint32_t) (x & 0x7FFFFFFF);
    const uint32_t p = (uint32_t) (x >> 31);
    x = p + q;
    if (x >= 0x7FFFFFFF) {
        x -= 0x7FFFFFFF;
    }
    return (uint32_t) x;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t a[2] = {1057217510, 1066409146};
    const uint32_t x = mod_mp31(a[0]*obj->x[obj->j] + a[1]*obj->x[obj->i]);
    obj->x[obj->i] = x;
    if (++obj->j == MRG_1597_2_N) obj->j = 0;
    if (++obj->i == MRG_1597_2_N) obj->i = 0;
    return x << 1;
}

static inline void prng_seed(prng_state_t *obj)
{
    expand_seed64_to_u32(obj->x, MRG_1597_2_N, 0x123456789ABCDEFull);
    for (int i = 0; i < MRG_1597_2_N; i++) {
        obj->x[i] &= 0x7FFFFFFF;
        if (obj->x[i] == 0 || obj->x[i] == 0x7FFFFFFF) {
            obj->x[i] = 1;
        }
    }
    obj->i = 0;
    obj->j = MRG_1597_2_N - 1;
}

#undef MRG_1597_2_N
#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
