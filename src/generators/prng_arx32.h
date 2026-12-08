/**
 * prng_arx32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * arx32 (add, bit rotate, xor) pseudorandom number generator
 * from PractRand 0.94. It has no lower boundary on its period.
 *
 * WARNING! It has no guaranteed minimal period, bad seeds are theoretically
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged!
 *
 * that was developed by Chris Doty-Humphrey.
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

#define PRNG_NAME "arx32"

/**
 * arx32 (add, bit rotate, xor) generator state
 */
typedef struct {
    uint32_t a;
    uint32_t b;
    uint32_t c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->a ^= rotl32(obj->b + obj->c, 7);
    obj->b ^= rotl32(obj->c + obj->a, 11);
    obj->c ^= rotl32(obj->a + obj->b, 15);
    return obj->a;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x12345678;
    obj->b = 0x87654321;
    obj->c = 0xABCDEF98 | 0x1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
