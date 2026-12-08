/**
 * prng_lcg64prime.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * 64-bit LCG with prime modulus \f$ m = 2^{64} - 59 \f$.
 * It passes SmallCrush, Crush and BigCrush.
 *
 * References:
 *
 * 1. P. L'Ecuyer. Tables of linear congruential generators of different
 *    sizes and good lattice structure // Mathematics of Computation. 1999.
 *    V. 68. N. 225. P. 249-260
 *    http://dx.doi.org/10.1090/S0025-5718-99-00996-5
 * 2. https://en.wikipedia.org/wiki/Linear_congruential_generator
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

#define PRNG_NAME "lcg64prime"

typedef struct {
    uint64_t x;
} prng_state_t;

/**
 * A cross-compiler implementation of 64-bit LCG with prime modulus.
 */
static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t a = 13891176665706064842ull;
    const uint64_t m = 18446744073709551557ull;  // 2^64 - 59
    const uint64_t d = 59;
    uint64_t hi, lo;
    lo = unsigned_mul128(a, obj->x, &hi);
    // r = lo + d*hi
    uint64_t r_lo, r_hi;
    r_lo = unsigned_mul128(d, hi, &r_hi);
    unsigned_add128(&r_hi, &r_lo, lo);
    int k = ((int) (r_hi)) - 1;
    if (k > 0) {
        // r -= (k << 64) - k*d
        uint64_t kd_hi, kd_lo;
        kd_lo = unsigned_mul128((uint64_t)k, d, &kd_hi);
        r_hi = 1;
        unsigned_add128(&kd_hi, &r_lo, kd_lo);
        r_hi += kd_hi;
    }
    if (r_hi != 0 || r_lo > m) { // r > m
        r_lo -= m; // We don't care about r_hi: it will be thrown out
    }
    obj->x = r_lo;
    return obj->x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull | 0x1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
