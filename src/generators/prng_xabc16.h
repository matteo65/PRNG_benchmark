/**
 * prng_xabc16.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A 16-bit modification of nonlinear XABC generator by Daniel Dunn.
 * The next modifications were made:
 *
 * 1. Variables were replaced to 16-bit ones.
 * 2. The right shift was replaced to the right rotation.
 * 3. Increment was replaced to the discrete Weyl sequence.
 * 4. An output function was added.
 * 
 * The generator does passes `express` and `brief` batteries battery but fails
 * some tests in the `default` and `full` batteries. It is worse than e.g. SFC16.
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

#define PRNG_NAME "xabc16"

typedef struct {
    uint16_t x;
    uint16_t a;
    uint16_t b;
    uint16_t c;
} prng_state_t;

static inline uint16_t get_bits16(prng_state_t *obj)
{
    obj->x = (uint16_t) (obj->x + 0x9E37U);
    obj->a = (uint16_t) (obj->a ^ obj->c ^ obj->x);
    obj->b = (uint16_t) (obj->b + obj->a);
    obj->c = (uint16_t) ((obj->c + ((obj->b << 11) | (obj->b >> 5))) ^ obj->a);
    return obj->c ^ obj->b;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t hi = get_bits16(obj);
    const uint32_t lo = get_bits16(obj);
    return (hi << 16) | lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t s = 0x123456789ABCDEFull;
    obj->a = s & 0xFFFF;
    obj->b = (s >> 16) & 0xFFFF;
    obj->c = (s >> 32) & 0xFFFF;
    obj->x = (uint16_t) (s >> 48);
    for (int i = 0; i < 32; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
