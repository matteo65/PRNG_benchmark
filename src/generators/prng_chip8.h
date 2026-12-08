/**
 * prng_chip8.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Chip8 is a 8-bit modification of Chip32 chaotic PRNG.
 * The original Chip32 was suggested by Tommy Ettinger, it is a very
 * fast chaotic generator. Chip8 is its 8-bit version made by A.L. Voskov
 * optimization technique is described in Chip64 documentation).
 *
 * WARNING! The minimial guaranteed period is only 2^{8}! It is not enough for
 * reliable practical usage, bad seeds are possible. The average period is
 * likely close to \f$ 2^{31} \f$. Consider `chip8` as a toy generator that was
 * made mainly to check robustness of the `chip` family design.
 *
 * References:
 *
 * - https://github.com/tommyettinger/juniper/blob/main/src/main/java/com/github/tommyettinger/random/Chip32Random.java
 *
 * 
 * Chip8 modification:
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

#define PRNG_NAME "chip8"

typedef struct {
    uint8_t a;
    uint8_t b;
    uint8_t c;
    uint8_t d;
} prng_state_t;

static inline uint8_t chip8_get_bits(prng_state_t *obj)
{
    const uint8_t a = obj->a, b = obj->b, c = obj->c, d = obj->d;
    obj->a = (uint8_t) (b + c);
    obj->b = (uint8_t) (d ^ a);
    obj->c = rotl8(b, 2);
    obj->d = (uint8_t) (obj->d + 0x9DU);
    return rotl8(a, 2) ^ (rotl8(b, 7) + c);
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t x = 0;
    for (int i = 0; i < 4; i++) {
        x <<= 8;
        x |= chip8_get_bits(obj);
    }
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t seed = 0x123456789ABCDEFull;
    obj->a = (uint8_t) (seed >> 24);
    obj->b = (uint8_t) (seed >> 16);
    obj->c = (uint8_t) (seed >> 8);
    obj->d = (uint8_t) seed;
    for (int i = 0; i < 32; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
