/**
 * prng_lcg_hp48.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Decimal 48-bit pseudorandom number generator used in HP 48
 * programmable calculators.
 * It uses the next parameters set:
 *
 * \f[
 * x_{i+1} = 2851130928467 x_i \mod 10^{15}
 * \f]
 *
 * The next formula is used for fast modular reduction:
 *
 * \f[
 * (H 2^{64} + L) \mod m = \left(H(qm + r) + L\right) \mod m =
 * = (Hr + L) \mod m
 * \f]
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

#define PRNG_NAME "lcg_hp48"

#define MOD_10_POW_15 1000000000000000U

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t a = 2851130928467U;   // MCG multiplier
    const uint64_t r = 744073709551616U; // 2**64 % 10**15
    // a*x
    uint64_t prod_hi, prod_lo;
    prod_lo = unsigned_mul128(a, obj->x, &prod_hi);
    // a*x % m (modular reduction)
    do {
        prod_lo = unsigned_muladd128(r, prod_hi, prod_lo, &prod_hi);
    } while (prod_hi != 0);
    obj->x = prod_lo % MOD_10_POW_15;
    uint32_t out = (uint32_t) ((double) obj->x * 4.294967296e-06);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = (0x123456789ABCDEFull % MOD_10_POW_15) | 1;
    if (obj->x % 5 == 0) { // 10**15 - 5 won't exceed the [0;10^15-1] interval
        obj->x += 2;       // in this branch
    }
}

#undef MOD_10_POW_15
#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
