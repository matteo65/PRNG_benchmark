/**
 * prng_xorwow.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xorwow pseudorandom number generator.
 * Fails `bspace8_8d`, `linearcomp_low` and `matrixrank` tests.
 *
 * Failures in the `express` battery: `bspace4_8d`, `bspace4_8d_dec`
 *
 * 
 *
 * BigCrush failures:
 *
 *           Test                          p-value
 *     ----------------------------------------------
 *      7  CollisionOver, t = 7            2.3e-5
 *     27  SimpPoker, r = 27              4.0e-14
 *     81  LinearComp, r = 29             1 - eps1
 *     ----------------------------------------------
 *
 * References:
 *
 * 1. Marsaglia G. Xorshift RNGs // Journal of Statistical Software. 2003.
 *    V. 8. N 14. P. 1-6. https://doi.org/10.18637/jss.v008.i14
 * 2. cuRAND library programming guide.
 *    https://docs.nvidia.com/cuda/curand/testing.html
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

#define PRNG_NAME "xorwow"

/**
 * xorwow PRNG state.
 */
typedef struct {
    uint32_t x; ///< Xorshift register
    uint32_t y; ///< Xorshift register
    uint32_t z; ///< Xorshift register
    uint32_t w; ///< Xorshift register
    uint32_t v; ///< Xorshift register
    uint32_t d; ///< "Weyl sequence" counter
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t d_inc = 362437;
    const uint32_t t = (obj->x ^ (obj->x >> 2));
    obj->x = obj->y;
    obj->y = obj->z;
    obj->z = obj->w;
    obj->w = obj->v;
    obj->v = (obj->v ^ (obj->v << 4)) ^ (t ^ (t << 1));
    const uint32_t ans = (obj->d += d_inc) + obj->v;
    return ans;
}

static inline void prng_seed(prng_state_t *obj)
{
    seed64_to_2x32(&obj->x, &obj->y);
    seed64_to_2x32(&obj->z, &obj->w);
    seed64_to_2x32(&obj->v, &obj->d);
    if (obj->v == 0) {
        obj->v = 0x12345678;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
