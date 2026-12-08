/**
 * prng_mwc32x.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MWC32X - 32-bit PRNG based on MWC method.
 * Multiply-with-carry PRNG with a simple output function x ^ c.
 * Has a period about 2^30. Generates 16-bit numbers that are concatenated
 * to 32-bit numbers. Passes SmallCrush but not Crush or BigCrush.
 * Passes PractRand on 64MiB of data.
 *
 * This PRNG is a truncated version of MWC64X proposed by David B. Thomas.
 * MWC itself is invented by G. Marsaglia.
 *
 * References:
 * 1. David B. Thomas. The MWC64X Random Number Generator.
 *    https://cas.ee.ic.ac.uk/people/dt10/research/rngs-gpu-mwc64x.html
 * 2. G. Marsaglia "Multiply-With-Carry (MWC) generators" (from DIEHARD
 *    CD-ROM) https://www.grc.com/otg/Marsaglia_MWC_Generators.pdf
 * 3. https://github.com/lpareja99/spectral-test-knuth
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

#define PRNG_NAME "mwc32x"

/**
 * MWC32X state. Cannot be initialized to (
 */
typedef struct {
    uint32_t data; ///< (c,x)
} prng_state_t;

/**
 * MWC32X algorithm implementation.
 * The multiplier were selected by using spectral tests
 * from TAOCP and SmallCrush test.
 */
static inline uint32_t get_bits16(prng_state_t *obj)
{
    const uint32_t A0 = 63885; // Selected from Knuth spectral test
    const uint16_t c = (uint16_t) (obj->data >> 16);
    const uint16_t x = (uint16_t) (obj->data & 0xFFFF);
    obj->data = A0 * x + c;
    return x ^ c;
//    return x ^ (x >> 8);
}

/**
 * Concatenates two 16-bit numbers to the 32-bit value.
 */
static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t hi = get_bits16(obj);
    uint32_t lo = get_bits16(obj);    
    return (hi << 16) | lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    // Seeding: prevent (0,0) and (?,0xFFFF)
    do {
        obj->data = 0x12345678 << 1;
    } while (obj->data == 0);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
