/**
 * prng_mrg_denglin_2.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A variant of multiple recursive generator with 31-bit output,
 * period around `2**62`. Fails a lot of statistical tests.
 * It is based on the next recurrent formula:
 *
 * \f[
 * x_i = 46338 x_{i-2} - x_{i-1} \mod \left(2^{31} - 1\right)
 * \f]
 *
 * References:
 *
 * 1. Deng L., Lin D. Random Number Generation for the New Century // American
 *    Statistician. 2000. V. 54. N.2. P. 145-150.
 *    https://doi.org/10.1080/00031305.2000.10474528
 *
 * The script for the period verification:
 *
 *    import galois
 *    GFp = galois.GF(2**31 - 1)
 *    poly_to_test = galois.Poly([1, 1, -46338], field=GFp)
 *    is_primitive = poly_to_test.is_primitive()
 *    print(f"Is {poly_to_test} primitive? {is_primitive}")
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

#define PRNG_NAME "mrg_denglin_2"

typedef struct {
    uint32_t x[2];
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
    int64_t prod = 46338 * (int64_t) obj->x[1] - (int64_t) obj->x[0];
    if (prod < 0) {
        prod += 0x7FFFFFFF;
    }
    obj->x[1] = obj->x[0];
    obj->x[0] = mod_mp31((uint64_t) prod);
    return obj->x[0] << 1;
}

static inline void prng_seed(prng_state_t *obj)
{
    seed64_to_2x32(&obj->x[0], &obj->x[1]);
    for (int i = 0; i < 2; i++) {
        obj->x[i] &= 0x7FFFFFFF;
        if (obj->x[i] == 0 || obj->x[i] == 0x7FFFFFFF) {
            obj->x[i] = 1;
        }
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
