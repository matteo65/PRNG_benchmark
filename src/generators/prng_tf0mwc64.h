/**
 * prng_tf0mwc64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Tf0mwc64 is a high-quality combined PRNG inspired by SuperDuper
 * generators family developed by G.Marsaglia.
 * Differences from SuperDuper:
 *
 * 1. Klimov-Shamir "crazy" T-function TF0 instead of LCG.
 * 2. mwc instead of xorshift32
 *
 * PractRand 0.96: >= 16 TiB (but unusual for `[Low1/64]Gap-16:A`)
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

#define PRNG_NAME "tf0mwc64"

/**
 * Tf0Mwc64 PRNG state
 */
typedef struct {
    uint64_t tf;  ///< TF0 part
    uint64_t mwc; ///< MWC (multiply-with-carry) part
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t out = rotl64(obj->tf, 8) + obj->mwc;
    obj->tf += obj->tf * obj->tf | 0x40000005U;
    obj->mwc = 4027340273U * (obj->mwc & 0xFFFFFFFFU) + (obj->mwc >> 32);
    return out ^ (out >> 32);
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->tf = 0x123456789ABCDEFull;
    obj->mwc = 0x987654321FEDCBAull >> 1;
    if (obj->mwc == 0) {
        obj->mwc = 0xDEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
