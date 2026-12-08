/**
 * prng_xabc8.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modification of nonlinear XABC generator by Daniel Dunn.
 * The next modifications were made:
 *
 * 1. The right shift was replaced to the right rotation.
 * 2. Increment was replaced to the discrete Weyl sequence.
 * 3. An output function was added.
 * 
 * The generator does passes `express` battery but fails a lot of tests
 * in other batteries. It is worse than e.g. SFC8.
 *
 * References:
 *
 * 1. Daniel Dunn (aka EternityForest) The XABC Random Number Generator
 *    https://eternityforest.com/doku/doku.php?id=tech:the_xabc_random_number_generator
 * 2. https://codebase64.org/doku.php?id=base:x_abc_random_number_generator_8_16_bit
 * 3. https://www.electro-tech-online.com/threads/ultra-fast-pseudorandom-number-generator-for-8-bit.124249/
 * 4. https://www.stix.id.au/wiki/Fast_8-bit_pseudorandom_number_generator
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

#define PRNG_NAME "xabc8"

typedef struct {
    uint8_t x;
    uint8_t a;
    uint8_t b;
    uint8_t c;
} prng_state_t;

static inline uint8_t get_bits8(prng_state_t *obj)
{
    obj->x = (uint8_t) (obj->x + 151U);
    obj->a = (uint8_t) (obj->a ^ obj->c ^ obj->x);
    obj->b = (uint8_t) (obj->b + obj->a);
    obj->c = (uint8_t) ( (obj->c + rotl8(obj->b, 7)) ^ obj->a );
    return obj->c ^ obj->b;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    union {
        uint8_t  u8[4];
        uint32_t u32;
    } out;
    for (int i = 0; i < 4; i++) {
        out.u8[i] = get_bits8(obj);
    }
    return out.u32;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t s = 0x123456789ABCDEFull;
    obj->a = s & 0xFF;
    obj->b = (s >> 8) & 0xFF;
    obj->c = (s >> 16) & 0xFF;
    obj->x = (s >> 24) & 0xFF;
    for (int i = 0; i < 32; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
