/**
 * prng_kiss4691.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * KISS4691 generator by G. Marsaglia.
 * A part of combined KISS4691 generator that includes SuperDuper
 * (LCG32 + xorshift32) and MWC4691 subgenerators. It allows to hide numerous
 * flaws of SuperDuper and failure of the `gap16_count0` test of MWC4691.
 *
 * Description from G.Marsaglia:
 *
 *     The MWC4691 sequence x[n]=8193*x[n-4691]+carry mod b=2^32
 *     is based on p=8193*b^4691-1, period ~ 2^150124 or 10^45192
 *     For the MWC (Multiply-With-Carry) process, given a current
 *     x and c, the new x is (8193*x+c) mod b,
 *     the new c is the integer part of (8193*x+c)/b.
 *
 * Marsaglia initalizes MWC4691 with some modification of SuperDuper PRNG.
 * The 8193 multiplier is 0x2001 in hexadecimal representation, that allows
 * to replace the multiplication and modulo operators into some bit hacks.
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

#define PRNG_NAME "kiss4691"

/**
 * KISS4691 state.
 */
typedef struct {
    uint32_t q[4691];
    unsigned int c;
    int j;
    uint32_t xcng;
    uint32_t xs;
} prng_state_t;

static inline uint32_t prng_state_t_mwc_iter(prng_state_t *obj)
{
    obj->j = (obj->j < 4690) ? obj->j + 1 : 0;
    uint32_t x = obj->q[obj->j];
    uint32_t t = (x << 13) + obj->c + x;
    obj->c = (t < x) + (x >> 19);
    obj->q[obj->j] = t;
    return obj->q[obj->j];
}

static inline uint32_t prng_state_t_supdup_iter(prng_state_t *obj)
{
    obj->xcng = 69069u * obj->xcng + 123u;
    obj->xs ^= obj->xs << 13;
    obj->xs ^= obj->xs >> 17;
    obj->xs ^= obj->xs << 5;
    return obj->xcng + obj->xs;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t sd  = prng_state_t_supdup_iter(obj);
    uint32_t mwc = prng_state_t_mwc_iter(obj);
    return mwc + sd;
}

static void prng_state_t_init(prng_state_t *obj, uint32_t xcng, uint32_t xs)
{
    obj->xcng = xcng;
    obj->xs = (xs != 0) ? xs : 0x12345678;
    for (int i = 0; i < 4691; i++) {
        obj->q[i] = prng_state_t_supdup_iter(obj);
    }
    obj->c = 0;
    obj->j = 4691;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint32_t xcng, xs;
    seed64_to_2x32(&xcng, &xs);
    prng_state_t_init(obj, xcng, xs);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
