/**
 * prng_romutrio.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Implementation of RomuTrio PRNG developed by Mark A. Overton.
 * it also passes BigCrush and PractRand.
 *
 * It is a chaotic generator based on the invertible nonlinear mapping.
 * Its average period can be estimated as \f$ 2^{191}\f$.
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

#define PRNG_NAME "romutrio"

/**
 * RomuTrio state
 */
typedef struct {
    uint64_t x;
    uint64_t y;
    uint64_t z;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    uint64_t x = obj->x, y = obj->y, z = obj->z;
    obj->x = 15241094284759029579ull * z;
    obj->y = rotl64(y - x, 12);
    obj->z = rotl64(z - y, 44);
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0x987654321FEDCBAull;
    obj->z = 0xABCDEF123456789ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
