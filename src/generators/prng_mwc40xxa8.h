/**
 * prng_mwc40xxa8.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MWC40XXA8.
 * Multiply-with-carry PRNG.
 *
 * \f[
 * x_{n} = ax_{n - 4} + c \mod 2^32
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

#define PRNG_NAME "mwc40xxa8"

/**
 * MWC40XXA8 state. Cannot be initialized to (0, 0, 0, 0) or to
 * (2^8 - 1, 2^8 - 1, 2^8 - 1, carry_max). Default initialization
 * is (seed, seed, seed, 1) as suggested by S. Vigna.
 */
typedef struct {
    uint8_t x[4];
    uint8_t c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint16_t MWC_A1 = 227U;
    uint32_t ans = 0;
    for (int i = 0; i < 4; i++) {
        uint16_t t = (uint16_t) (MWC_A1 * (uint16_t) obj->x[3]);
        uint8_t ans8 = (uint8_t) ((obj->x[2] ^ obj->x[1]) + (obj->x[0] ^ (t >> 8)));
        t = (uint16_t) (t + obj->c);
        obj->x[3] = obj->x[2];
        obj->x[2] = obj->x[1];
        obj->x[1] = obj->x[0];
        obj->x[0] = (uint8_t) t;
        obj->c = (uint8_t) (t >> 8);
        ans = (ans << 8) | ans8;
    }
    return ans;
}

static void prng_state_t_init(prng_state_t *obj, uint32_t seed)
{
    obj->x[0] = (uint8_t) (seed & 0xFF);
    obj->x[1] = (uint8_t) ((seed >> 8) & 0xFF);
    obj->x[2] = (uint8_t) ((seed >> 16) & 0xFF);
    obj->x[3] = (uint8_t) ((seed >> 24) & 0xFF);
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
