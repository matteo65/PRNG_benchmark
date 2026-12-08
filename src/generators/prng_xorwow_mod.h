/**
 * prng_xorwow_mod.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xorwow pseudorandom number generator.
 * 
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

#define PRNG_NAME "xorwow_mod"

/**
 * xorwow PRNG state.
 */
typedef struct {
    uint32_t x; ///< Xorshift register
    uint32_t y; ///< Xorshift register
    uint32_t z; ///< Xorshift register
    uint32_t w; ///< Xorshift register
    uint32_t v; ///< Xorshift register
    uint32_t d1; ///< "Weyl sequence" counter
    uint32_t d2; ///< "Weyl sequence" counter
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t t = obj->x ^ (obj->x << 19); // a
    t ^= t >> 3; // b
    obj->x = obj->y;
    obj->y = obj->z;
    obj->z = obj->w;
    obj->w = obj->v;
    obj->v = (obj->v ^ (obj->v >> 11)) ^ t; // c

    const uint32_t d1 = obj->d1;
    obj->d1 = d1 + obj->d2;
    obj->d2 = d1;

//    obj->d += 0x9E3779B9;
    const uint32_t ans = rotl32(d1, 1) + obj->v;
    return ans;
}

static inline void prng_seed(prng_state_t *obj)
{
    seed64_to_2x32(&obj->x, &obj->y);
    seed64_to_2x32(&obj->z, &obj->w);
    seed64_to_2x32(&obj->v, &obj->d1);
    if (obj->v == 0) {
        obj->v = 0x12345678;
    }
    obj->d2 = 1234567;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
