/**
 * prng_smwc192.h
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

#define PRNG_NAME "smwc192"

/**
 * MWC128 state. Cannot be initialized to (0, 0) or to
 * (2^64 - 1, 2^64 - 1). Default initialization is (seed, 1) as suggested
 * by S. Vigna.
 */
typedef struct {
    uint64_t x;
    uint64_t x2;
    uint64_t c;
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
//    static const uint64_t MWC_A1 = 0xf21f494c589bf715;
//    static const uint64_t MWC_A1 = 0x8F1;
    static const uint64_t MWC_A1 = 0x621;

    static const uint64_t LCG_A1 = 18000690696906969069ULL;
    
    uint64_t out = (LCG_A1 * obj->x) ^ rotl64(obj->x2, 11); // >= 2 TiB
    //uint64_t out = (obj->x) ^ rotl64(obj->x2, 11); // 32 GiB (without scramblers - 16 MiB)
    uint64_t x_new = unsigned_muladd128(MWC_A1, obj->x2, obj->c, &obj->c);
    obj->x2 = obj->x;
    obj->x = x_new;
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
    obj->c = 1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
