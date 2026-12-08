/**
 * prng_mrc64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * mrc64 is a multiplication-base chaotic generator with the linear
 * "discrete Weyl sequence" part. It was developed by Chris Doty-Humphrey.
 * It is a very fast algorithm that passes statistical tests well.
 * It is designed for 64-bit architectures.
 *
 * The minimal guaranteed period is 2^64, the average period is about 2^191.
 *
 * the author of PractRand (https://sourceforge.net/projects/pracrand/).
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

#define PRNG_NAME "mrc64"

/**
 * mrc64 PRNG state.
 */
typedef struct {
    uint64_t a;
    uint64_t b;
    uint64_t ctr;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t old = obj->a * 0x9e3779b97f4a7c15U;
    obj->a = obj->b + obj->ctr++;
    obj->b = rotl64(obj->b, 21) ^ old;
    return old + obj->a;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x123456789ABCDEFull;
    obj->b = 0x987654321FEDCBAull;
    obj->ctr = 0xABCDEF123456789ull;
    for (int i = 0; i < 16; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
