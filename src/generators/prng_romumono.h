/**
 * prng_romumono.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implementation of RomuMono PRNG developed by Mark A. Overton.
 * It is a chaotic generator based on the invertible nonlinear mapping.
 * Its average period can be estimated as \f$ 2^{63}\f$.
 *
 * WARNING! It has no guaranteed minimal period, bad seeds are theoretically
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged!
 *
 * References:
 *
 * 1. Mark A. Overton. Romu: Fast Nonlinear Pseudo-Random Number Generators
 *    Providing High Quality. https://doi.org/10.48550/arXiv.2002.11331
 * 2. Discussion of Romu: https://news.ycombinator.com/item?id=22447848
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

#define PRNG_NAME "romumono"

/**
 * RomuMono state
 */
typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t ans = (uint32_t) obj->x;
    obj->x = rotl64(obj->x, 32) * 15241094284759029579U;
    return ans;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    if (obj->x == 0) {
        obj->x = 0x123456789ABCDEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
