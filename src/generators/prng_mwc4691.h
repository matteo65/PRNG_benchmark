/**
 * prng_mwc4691.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MWC4691 generator by G. Marsaglia.
 * A part of combined KISS4691 generator. Passes BigCrush but
 * `brief`, `default` and `full` tests batteries (taken from gjrand).
 *
 * Description from G.Marsaglia:
 *
 *     The MWC4691 sequence x[n]=8193*x[n-4691]+carry mod b=2^32
 *     is based on p=8193*b^4691-1, period ~ 2^150124 or 10^45192
 *     For the MWC (Multiply-With-Carry) process, given a current
 *     x and c, the new x is (8193*x+c) mod b,
 *     the new c is the integer part of (8193*x+c)/b.
 *
 * Marsaglia initalizes MWC4691 with some modification of SuperDuper PRNG, its
 * replacement to TRNG doesn't influence on `gap16_count0` test failure.
 * The 8193 multiplier is 0x2001 in hexadecimal representation, that allows
 * to replace the multiplication and modulo operators into some bit hacks.
 *
 * This generator is rather useful for testing the `gap16_count0` because it
 *
 * References:
 * 
 * 1. G. Marsaglia. KISS4691, a potentially top-ranked RNG.
 * https://www.thecodingforums.com/threads/kiss4691-a-potentially-top-ranked-rng.729111/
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

#define PRNG_NAME "mwc4691"

/**
 * MWC4691 state.
 */
typedef struct {
    uint32_t Q[4691];
    unsigned int c;
    int j;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->j = (obj->j < 4690) ? obj->j + 1 : 0;
    const uint32_t x = obj->Q[obj->j];
    const uint32_t t = (x << 13) + obj->c + x;
    obj->c = (t < x) + (x >> 19);
    obj->Q[obj->j] = t;
    return obj->Q[obj->j];
}

static void prng_state_t_init(prng_state_t *obj, uint32_t xcng, uint32_t xs)
{
    for (int i = 0; i < 4691; i++) {
        xcng = 69069u * xcng + 123u;
        xs ^= (xs << 13);
        xs ^= (xs >> 17);
        xs ^= (xs << 5);
        obj->Q[i] = xcng + xs;
    }
    obj->c = 0;
    obj->j = 4691;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    prng_state_t_init(obj, (uint32_t) (seed >> 32), (uint32_t)(seed & 0xFFFFFFFF) | 1);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
