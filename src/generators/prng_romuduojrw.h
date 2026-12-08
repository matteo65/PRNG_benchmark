/**
 * prng_romuduojrw.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modification of RomuDuoJr PRNG with the counter ("discrete Weyl
 * sequence").
 * Its exact period is unknown but cannot be lower than \f$2^{64}\f$,
 * the average period is likely close to \f$2^{191}\f$.
 *
 * References:
 *
 * 1. Mark A. Overton. Romu: Fast Nonlinear Pseudo-Random Number Generators
 *    Providing High Quality. https://doi.org/10.48550/arXiv.2002.11331
 * 2. Discussion of Romu: https://news.ycombinator.com/item?id=22447848
 *
 * the modification with counter was suggested by A.L. Voskov.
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

#define PRNG_NAME "romuduojrw"

/**
 * RomuDuoJr-Weyl state
 */
typedef struct {
    uint64_t x;
    uint64_t y;
    uint64_t w;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t x = obj->x;
    obj->x = 15241094284759029579ull * (obj->y + obj->w++);
    obj->y = rotl64(obj->y - x, 27);
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->y = 0x987654321FEDCBAull;
    obj->w = 0xABCDEF123456789ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
