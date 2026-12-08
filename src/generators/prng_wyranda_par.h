/**
 * prng_wyrand.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * wyrand pseudorandom number generator. Passes BigCrush and PractRand
 * batteries of statistical tests. Requires 128-bit integers.
 * The original wyrand (v41, v42, v43) was developed by Wang Yi
 * (https://github.com/wangyi-fudan/), the `wyranda_par` modification was
 * designed by Reiner Pope (https://github.com/reinerp).
 *
 * References:
 *
 * - Wang Yi. wyhash project, public domain (Unlicense).
 *   https://github.com/wangyi-fudan/wyhash/blob/master/wyhash.h
 * - testingRNG, wyrand.h file by D. Lemire (Apache 2.0 license)
 *   https://github.com/lemire/testingRNG/blob/master/source/wyrand.h
 * - https://github.com/wangyi-fudan/wyhash/issues/156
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

#define PRNG_NAME "wyranda_par"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t x_old = obj->x;
    uint64_t hi, lo;    
    obj->x += 0x2d358dccaa6c78a5ULL;
    lo = unsigned_mul128(obj->x, x_old ^ 0x8bb84b93962eacc9ULL, &hi);
    return lo ^ hi;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
