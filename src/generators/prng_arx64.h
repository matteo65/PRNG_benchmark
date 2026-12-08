/**
 * prng_arx64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * arx64 (add, bit rotate, xor) pseudorandom number generator;
 * it is a modification of arx32 from PractRand 0.94.
 *
 * WARNING! It has no guaranteed minimal period, bad seeds are theoretically
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged!
 *
 * that was developed by Chris Doty-Humphrey.
 *
 * 64-bit modification:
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

#define PRNG_NAME "arx64"

/**
 * arx64 (add, bit rotate, xor) generator state
 */
typedef struct {
    uint64_t a;
    uint64_t b;
    uint64_t c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->a ^= rotl64(obj->b + obj->c, 13);
    obj->b ^= rotl64(obj->c + obj->a, 23);
    obj->c ^= rotl64(obj->a + obj->b, 31);
    return obj->a;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x123456789ABCDEFull;
    obj->b = 0x987654321FEDCBAull;
    obj->c = 0xABCDEF123456789ull | 0x1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
