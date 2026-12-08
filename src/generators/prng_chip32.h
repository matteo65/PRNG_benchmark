/**
 * prng_chip32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Chip32 is a 32-bit chaotic PRNG resembling SFC32.
 * The Chip32 was developed by Tommy Ettinger, it is a very
 * fast chaotic generator.
 *
 * WARNING! The minimial guaranteed period is only 2^{32}! It is not enough for
 * reliable practical usage, bad seeds are possible. The average period is
 * likely close to \f$ 2^{127} \f$.
 *
 * References:
 *
 * - https://github.com/tommyettinger/juniper/blob/main/src/main/java/com/github/tommyettinger/random/Chip32Random.java
 *
 * 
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

#define PRNG_NAME "chip32"

typedef struct {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t a = obj->a, b = obj->b, c = obj->c, d = obj->d;
    obj->a = b + c;
    obj->b = d ^ a;
    obj->c = rotl32(b, 11);
    obj->d += 0x9E3779B9U;
    return rotl32(a, 14) ^ (rotl32(b, 23) + c);
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x12345678;
    obj->b = 0x87654321;
    obj->c = 0xABCDEF98;
    obj->d = 0x98FEDCBA;
    for (int i = 0; i < 32; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
