/**
 * prng_tf0duper64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Tf0Duper64 is a high-quality combined PRNG inspired by SuperDuper
 * generators family developed by G.Marsaglia.
 * Differences from SuperDuper:
 *
 * 1. Klimov-Shamir "crazy" T-function TF0 instead of LCG.
 * 2. xorrot64 (custom LFSR developed by A.L.Voskov) instead of xorshift64.
 * 3. More advanced output function that hides artefacts in lower bits.
 *
 * Its period is \f$ (2^{64} - 1) 2^{64} \f$.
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

#define PRNG_NAME "tf0duper64"

/**
 * Tf0Duper64 PRNG state
 */
typedef struct {
    uint64_t tf; ///< TF0 part
    uint64_t xs; ///< xorrot64 (LFSR) part
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t s = rotl64(obj->tf, 11) + obj->xs;
    obj->tf += obj->tf * obj->tf | 0x40000005;
    obj->xs ^= obj->xs << 5;
    obj->xs ^= rotl64(obj->xs, 13) ^ rotl64(obj->xs, 47);
    return s ^ (s >> 32);
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->tf = 0x123456789ABCDEFull;
    obj->xs = 0x987654321FEDCBAull;
    if (obj->xs == 0) {
        obj->xs = 0xDEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
