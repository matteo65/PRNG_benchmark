/**
 * prng_arxfw16ex2.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * ARX-FW-16-EX2 experimental chaotic generator designed for 16-bit
 * processors and retrocomputing.
 * It was made as a toy generator to make a scaled down version of
 * arxfw64 PRNG suitable for 16-bit processors such as Intel 8086.
 * The "FW" means "Feystel-Weyl"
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

#define PRNG_NAME "arxfw16ex2"

/**
 * arxfw16 PRNG state.
 */
typedef struct {
    uint16_t a; ///< Chaotic part
    uint16_t b; ///< Chaotic part
    uint16_t xs[2]; ///< LFSR (xorshift) part
    uint16_t w; ///< Discrete Weyl sequence part
} prng_state_t;

static inline uint16_t get_bits16(prng_state_t *obj)
{
    // LFSR part
    uint16_t *xs = obj->xs;
    const uint16_t t = (uint16_t) (xs[0] ^ (xs[0] << 1));
    xs[0] = xs[1];
    xs[1] = (uint16_t) ( (xs[1] ^ (xs[1] >> 7)) ^ (t ^ (t >> 1)) );
    // Weyl part
    obj->w = (uint16_t) (obj->w + 0x9E39);
    // ARX mixer part
    uint16_t a = obj->a, b = obj->b;
    b = (uint16_t) (b + xs[1] + obj->w);
    a = (uint16_t) (a + (rotl16(b, 3)  ^ rotl16(b, 8) ^ b));
    obj->a = b; obj->b = a;
    // Return value from ARX mixer
    return obj->a ^ obj->b;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t a = get_bits16(obj);
    const uint32_t b = get_bits16(obj);
    return a | (b << 16);
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    obj->a = (uint16_t) seed;
    obj->b = (uint16_t) (seed >> 16);
    obj->xs[0] = (uint16_t) (seed >> 32);
    obj->xs[1] = (uint16_t) (seed >> 48) | 0x1;
    obj->w = 0;
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
