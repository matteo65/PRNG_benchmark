/**
 * prng_tf0duper32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Tf0Duper32 is a high-quality combined PRNG inspired by SuperDuper
 * generators family developed by G.Marsaglia.
 * Differences from SuperDuper:
 *
 * 1. Klimov-Shamir "crazy" T-function TF0 instead of LCG.
 * 2. xorrot32 (custom LFSR developed by A.L.Voskov) instead of xorshift32.
 * 3. More advanced output function that hides artefacts in lower bits.
 *
 * Its period is \f$ (2^{32} - 1) 2^{32} \f$.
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

#define PRNG_NAME "tf0duper32"

/**
 * Tf0Duper32 PRNG state
 */
typedef struct {
    uint32_t tf; ///< TF0 part
    uint32_t xs; ///< xorrot64 (LFSR) part
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t s = rotl32(obj->tf, 5) + obj->xs;
    obj->tf += obj->tf * obj->tf | 0x4005;
    obj->xs ^= obj->xs << 1;
    obj->xs ^= rotl32(obj->xs, 9) ^ rotl32(obj->xs, 27);
    return s ^ (s >> 16); // To prevent PractRand failure at 8 TiB
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t seed = 0x123456789ABCDEFull;
    obj->tf = (uint32_t) (seed & 0xFFFFFFFF);
    obj->xs = (uint32_t) (seed >> 32);
    if (obj->xs == 0) {
        obj->xs = 0xDEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
