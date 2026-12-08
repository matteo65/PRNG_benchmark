/**
 * prng_ultra64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A combined generator made from a tiny multiplicative lagged Fibonacci
 * generator and MWC generator with base 2^{32}.
 * The 32-bit version of this PRNG suggested by G. Marsaglia and implemented
 * in DIEHARD test suite. Its version with reduced state but 64-bit variables was
 * suggested by A.L. Voskov.
 *
 * \f[
 * x_{n} = x_{n - 17} \cdot x_{n - 5} \mod 2^{64}
 * \f]
 *
 * \f[
 * y_{n} = a*y_{n - 1} + c_{n-1} \mod 2^{64}
 * \f]
 *
 * \f[
 * u_{n} = x_{n} + y_{n} \mod 2^{64}
 * \f]
 *
 * References:
 *
 * 1. http://www.helsbreth.org/random/rng_combo.html
 * 2. https://www.azillionmonkeys.com/qed/programming.html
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

#define PRNG_NAME "ultra64"

#define ULTRA_R 17
#define ULTRA_S 5

typedef struct {
    uint64_t x[ULTRA_R]; ///< Lagged Fibonacci generator state.
    uint64_t mwc; ///< MWC generator state.
    int r; ///< Lagged Fibonacci generator state: pointer 1.
    int s; ///< Lagged Fibonacci generator state: pointer 2.
} prng_state_t;

static void prng_state_t_init(prng_state_t *obj, uint64_t seed)
{
    obj->mwc = ((~seed) & 0xFFFFFFFF) | (1ull << 33);
    for (size_t i = 0; i < ULTRA_R; i++) {
    seed += i;
        obj->x[i] = ( pcg_bits64(&seed) << 2 ) | 0x1;
    }
    obj->r = ULTRA_R - 1;
    obj->s = ULTRA_S - 1;
}

static uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t MWC_A = 0xff676488; // 2^32 - 10001272
    const uint64_t u = obj->x[obj->r] * obj->x[obj->s];
    obj->x[obj->r] = u;
    if (obj->r == 0) {
        obj->r = ULTRA_R;
    }
    --obj->r;
    if (obj->s == 0) {
        obj->s = ULTRA_R;
    }
    --obj->s;
    obj->mwc = (obj->mwc & 0xFFFFFFFFu) * MWC_A + (obj->mwc >> 32);
    return u + obj->mwc;
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
