/**
 * prng_smwc96.h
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

#define PRNG_NAME "smwc96"

/**
 * MWC128 state. Cannot be initialized to (0, 0) or to
 * (2^64 - 1, 2^64 - 1). Default initialization is (seed, 1) as suggested
 * by S. Vigna.
 */
typedef struct {
    uint32_t x;
    uint32_t x2;
    uint32_t c;
} prng_state_t;

/**
 * MWC128 PRNG implementation.
 * Optimization of the output function (made for the very small bad
 * multiplier 0x621):
 *
 * 1. Optimize the shift in the x_new ^ (x_2 <<< sh1) output.
 * 2. Test if for the (Q x_new) ^ (x_2 <<< sh1) output.
 */
static inline uint64_t prng_next(prng_state_t *obj)
{
// 0xffef3a8d
    static const uint64_t MWC_A1 = 0x549; // Bad
    static const uint32_t LCG_A1 = 1566083941u;
    
    uint32_t out = (LCG_A1 * obj->x) ^ rotl32(obj->x2, 14); // >= 128 GiB
    uint64_t mul = MWC_A1 * obj->x + obj->c;
    obj->c = (uint32_t) (mul >> 32);
    obj->x2 = obj->x;
    obj->x = (uint32_t) (mul & 0xFFFFFFFF);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x12345678;
    obj->x2 = 0x87654321;
    obj->c = 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
