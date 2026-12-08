/**
 * prng_mrc16.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * mrc16 is a multiplication-base chaotic generator with the linear
 * "discrete Weyl sequence" part. It was developed by Chris Doty-Humphrey.
 * It is a 16-bit version of mrc64.
 *
 * WARNING! The minimal guaranteed period is only 2^16, the average
 * period is small is only about 2^47, bad seeds are theoretically possible.
 * Usage of this generator for statistical, scientific and engineering
 * computations is strongly discouraged!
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

#define PRNG_NAME "mrc16"

/**
 * mrc16 PRNG state.
 */
typedef struct {
    uint16_t a;
    uint16_t b;
    uint16_t ctr;
} prng_state_t;

static inline uint16_t get_bits16(prng_state_t *obj)
{
    const uint16_t old = (uint16_t) (obj->a * 0xA965U);
    obj->a = (uint16_t) (obj->b + obj->ctr++);
    obj->b = (uint16_t) (rotl16(obj->b, 10) ^ old);
    return (uint16_t) (old + obj->a);
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t a = get_bits16(obj);
    const uint32_t b = get_bits16(obj);
    return a | (b << 16);
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t seed = 0x123456789ABCDEFull;
    obj->a = (uint16_t) seed;
    obj->b = (uint16_t) (seed >> 16);
    obj->ctr = (uint16_t) (seed >> 32);
    for (int i = 0; i < 16; i++) {
        (void) get_bits16(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
