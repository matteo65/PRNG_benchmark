/**
 * prng_arxfw8.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * ARX-FW8 is a combined generator that consists of
 * chaotic part and 8-bit counter. Designed for 8-bit processors.
 * 8-bit coiunter ("discrete Weyl sequence") has a period of
 * \f$2^{8}\f$, chaotic part (designed by A.L.Voskov) is based on an invertible
 * mapping.
 *
 * WARNING! The minimal guaranteed period is only \f$2^{8}\f$, the average
 * period is small and is only about \f$2^{23}\f$, bad seeds are theoretically
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged!
 *
 * References:
 *
 * 1. Edward Rosten. https://github.com/edrosten/8bit_rng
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

#define PRNG_NAME "arxfw8"

/**
 * arxfw8 PRNG state.
 */
typedef struct {
    uint8_t a;
    uint8_t b;
    uint8_t w;
} prng_state_t;

static inline uint8_t get_bits8(prng_state_t *obj)
{
    static const uint8_t inc = 0x9D;
    uint8_t a = obj->a, b = obj->b;
    b = (uint8_t) (b + obj->w);
    a = (uint8_t) (a + (rotl8(b, 1) ^ rotl8(b, 4) ^ b));
    b = (uint8_t) (b ^ (rotl8(a, 7) + rotl8(a, 4) + a));
    obj->a = b;
    obj->b = a;
    obj->w = (uint8_t) (obj->w + inc);
    return obj->a ^ obj->b;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t a = get_bits8(obj);
    const uint32_t b = get_bits8(obj);
    const uint32_t c = get_bits8(obj);
    const uint32_t d = get_bits8(obj);
    return a | (b << 8) | (c << 16) | (d << 24);
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    obj->a = (uint8_t) seed;
    obj->b = (uint8_t) (seed >> 16);
    obj->w = (uint8_t) (seed >> 32);
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
