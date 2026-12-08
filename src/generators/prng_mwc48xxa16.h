/**
 * prng_mwc48xxa16.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MWC48XXA16.
 * Multiply-with-carry PRNG.
 *
 * \f[
 * x_{n} = ax_{n - 2} + c \mod 2^16
 * \f]
 * 
 *
 * References:
 * 1. https://tom-kaitchuck.medium.com/designing-a-new-prng-1c4ffd27124d
 * 2. G. Marsaglia "Multiply-With-Carry (MWC) generators" (from DIEHARD
 *    CD-ROM) https://www.grc.com/otg/Marsaglia_MWC_Generators.pdf
 * 3. Sebastiano Vigna. MWC128. https://prng.di.unimi.it/MWC128.c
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

#define PRNG_NAME "mwc48xxa16"

/**
 * MWC48XXA16 state. Cannot be initialized to (0, 0, 0) or to
 * (2^64 - 1, 2^16 - 1, carry_max). Default initialization is (seed, seed, 1)
 * as suggested by S. Vigna.
 */
typedef struct {
    uint16_t x[2];
    uint16_t c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint32_t MWC_A1 = 52563U;
    uint32_t ans = 0;
    for (int i = 0; i < 2; i++) {
        uint32_t t = MWC_A1 * (uint32_t) obj->x[1];
        uint16_t ans16 = (uint16_t) ( (obj->x[1] ^ obj->x[0]) + (obj->c ^ (t >> 16)) );
        t += obj->c;
        obj->x[1] = obj->x[0];
        obj->x[0] = (uint16_t) t;
        obj->c = (uint16_t) (t >> 16);
        ans = (ans << 16) | ans16;
    }
    return ans;
}

static void prng_state_t_init(prng_state_t *obj, uint32_t seed)
{
    obj->x[0] = (uint16_t) seed;
    obj->x[1] = (uint16_t) (seed >> 16);
    obj->c = 1;
    for (int i = 0; i < 6; i++) {
        (void) prng_next(obj);
    }
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x12345678);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
