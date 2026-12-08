/**
 * prng_arxfw8ex3.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * ARX-FW8-EX3 is a combined generator that consists of
 * chaotic part and linear LFSR and discrete Weyl sequence parts. Designed
 * for 8-bit processors.
 * LFSR part has a period of \f$2^{32} - 1\f$ (suggested by Edward
 * Rosten), chaotic part (designed by A.L.Voskov) is based on an invertible
 * mapping. Dicrete Weyl sequence has a period of 256. The main design goal
 * was to implement a PRNG with decent quality that is friendly to 8-bit
 * processors.
 *
 * WARNING! The minimal guaranteed period is only about \f$2^{40}\f$, the average
 * period is small and is only about 2^47, bad seeds are theoretically possible.
 * Usage of this generator for statistical, scientific and engineering
 * computations is strongly discouraged!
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

#define PRNG_NAME "arxfw8ex3"

/**
 * arxfw8ex3 PRNG state.
 */
typedef struct {
    uint8_t a; ///< Chaotic part
    uint8_t b; ///< Chaotic part
    uint8_t xs[4]; ///< LFSR part
    uint8_t w; ///< Discrete Weyl sequence part
} prng_state_t;

static inline uint8_t get_bits8(prng_state_t *obj)
{
    // LFSR part
    uint8_t *xs = obj->xs;    
    const uint8_t t = (uint8_t) (xs[0] ^ (xs[0] >> 1));
    xs[0] = xs[1];
    xs[1] = xs[2];
    xs[2] = xs[3];
    xs[3] = (uint8_t) (xs[2] ^ t ^ (xs[2] >> 3) ^ (t << 1));
    // Discrete Weyl sequence part
    obj->w = (uint8_t) (obj->w + 151U);
    // ARX-FW mixer part: it is simplified because it is driven
    // by LFSR
    uint8_t a = obj->a, b = obj->b;
    b = (uint8_t) (b + xs[3] + obj->w); // LFSR/Weyl injector
    a = (uint8_t) (a + (rotl8(b, 1) ^ rotl8(b, 4) ^ b));
    obj->a = b; obj->b = a;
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
    obj->b = (uint8_t) (seed >> 8);
    obj->xs[0] = (uint8_t) (seed >> 16);
    obj->xs[1] = (uint8_t) (seed >> 24);
    obj->xs[2] = (uint8_t) (seed >> 32);
    obj->xs[3] = (uint8_t) (seed >> 40) | 0x1;
    obj->w     = (uint8_t) (seed >> 48);
        
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
