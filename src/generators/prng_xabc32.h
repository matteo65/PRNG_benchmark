/**
 * prng_xabc32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A 32-bit modification of nonlinear XABC generator by Daniel Dunn.
 * The next modifications were made:
 *
 * 1. Variables were replaced to 32-bit ones.
 * 2. The right shift was replaced to the right rotation.
 * 3. Increment was replaced to the discrete Weyl sequence.
 * 4. An output function was added.
 * 
 * The generator does passes `full` battery, it is slower than SFC32.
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

#define PRNG_NAME "xabc32"

typedef struct {
    uint32_t x;
    uint32_t a;
    uint32_t b;
    uint32_t c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->a ^= obj->c ^ (obj->x += 0x9E3779B9);
    obj->b += obj->a;
    obj->c = (obj->c + rotr32(obj->b, 9)) ^ obj->a;
    return obj->c ^ obj->b;

}

static inline void prng_seed(prng_state_t *obj)
{
    seed64_to_2x32(&obj->a, &obj->b);
    seed64_to_2x32(&obj->c, &obj->x);
    for (int i = 0; i < 32; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
