/**
 * prng_smwc48lux.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MWC128 - 128-bit PRNG based on MWC method.
 * Multiply-with-carry PRNG with a period about 2^127.
 * Passes SmallCrush, Crush and BigCrush tests.
 * The MWC_A1 multiplier was found by S. Vigna.
 *
 * References:
 * 1. G. Marsaglia "Multiply-With-Carry (MWC) generators" (from DIEHARD
 *    CD-ROM) https://www.grc.com/otg/Marsaglia_MWC_Generators.pdf
 * 2. Sebastiano Vigna. MWC128. https://prng.di.unimi.it/MWC128.c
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

#define PRNG_NAME "smwc48lux"

/**
 * MWC128 state. Cannot be initialized to (0, 0) or to
 * (2^64 - 1, 2^64 - 1). Default initialization is (seed, 1) as suggested
 * by S. Vigna.
 */
typedef struct {
    uint16_t x;
    uint16_t x2;
    uint16_t c;
} prng_state_t;

/**
 * MWC128 PRNG implementation.
 * Optimization of the output function (made for the very small bad
 * multiplier 0x621):
 *
 * 1. Optimize the shift in the x_new ^ (x_2 <<< sh1) output.
 * 2. Test if for the (Q x_new) ^ (x_2 <<< sh1) output.
 */
static inline uint16_t get_bits16(prng_state_t *obj)
{
    static const uint32_t MWC_A1 = 0xfefa;//0xe8c5;
    static const uint16_t LCG_A1 = 62317u;
    uint16_t out = (uint16_t) ((LCG_A1 * obj->x) ^ rotl16(obj->x2, 5));
    for (int i = 0; i < 3; i++) {
        uint32_t mul = MWC_A1 * obj->x + obj->c;
        obj->c = (uint16_t) (mul >> 16);
        obj->x2 = obj->x;
        obj->x = (uint16_t) (mul & 0xFFFF);
    }
    return out;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t hi = get_bits16(obj);
    uint32_t lo = get_bits16(obj);
    return (hi << 16) | lo;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = (uint16_t) 0x12345678;
    obj->x2 = (uint16_t) 0x87654321;
    obj->c = 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
