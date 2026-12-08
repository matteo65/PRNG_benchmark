/**
 * prng_pcg64_64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * PCG64 PRNG implementation with RXS-M-XS64 function.
 * PCG (permuted congruental generators) is a family of pseudorandom
 * number generators invented by M.E. O'Neill. This version has 64-bit state
 * and 64-bit output and its period is \f$2^{64}\f$. It passes almost all
 * absence of repeats in the output.
 *
 * PCG64 with RXS-M-XS64 output function also passes SmallCrush, Crush and
 * BigCrush batteries from TestU01.
 * 
 * (https://pcg-random.org).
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

#define PRNG_NAME "pcg64_64"

typedef struct {
    uint64_t state; ///< LCG state
    uint64_t inc;   ///< LCG increment, must be odd
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t word = ((obj->state >> ((obj->state >> 59) + 5)) ^ obj->state) *
        12605985483714917081ull;
    obj->state = obj->state * 6364136223846793005ull + obj->inc;
    return (word >> 43) ^ word;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->state = 0x123456789ABCDEFull;
    obj->inc   = 0x987654321FEDCBAull | 1; // Odd increment
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
