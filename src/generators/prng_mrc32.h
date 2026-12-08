/**
 * prng_mrc32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * mrc32 is a multiplication-base chaotic generator with the linear
 * "discrete Weyl sequence" part. It was developed by Chris Doty-Humphrey.
 * It is a 32-bit version of mrc64.
 *
 * WARNING! The minimal guaranteed period is only 2^32, the average
 * period is about 2^95, bad seeds are theoretically possible.
 * Usage of this generator for statistical, scientific and engineering
 * computations is not recommended!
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

#define PRNG_NAME "mrc32"

/**
 * mrc32 PRNG state.
 */
typedef struct {
    uint32_t a;
    uint32_t b;
    uint32_t ctr;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t old = obj->a * 0x7f4a7c15U;
    obj->a = obj->b + obj->ctr++;
    obj->b = rotl32(obj->b, 19) ^ old;
    return old + obj->a;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x12345678;
    obj->b = 0x87654321;
    obj->ctr = 0xABCDEF98;
    for (int i = 0; i < 16; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
