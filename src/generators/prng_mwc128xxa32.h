/**
 * prng_mwc128xxa32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MWC128XXA32.
 * Multiply-with-carry PRNG.
 *
 * \f[
 * x_{n} = ax_{n - 3} + c \mod 2^32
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

#define PRNG_NAME "mwc128xxa32"

/**
 * MWC256 state. Cannot be initialized to (0, 0, 0, 0) or to
 * (2^64 - 1, 2^32 - 1, 2^32 - 1, 2^64 - 1). Default initialization
 * is (seed, seed, seed, 1) as suggested by S. Vigna.
 */
typedef struct {
    uint32_t x[3];
    uint32_t c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint32_t MWC_A1 = 3487286589;
    
    uint64_t t = MWC_A1 * (uint64_t) obj->x[2];
    uint32_t ans = (uint32_t) ((obj->x[2] ^ obj->x[1]) + (obj->x[0] ^ (t >> 32)));
    t += obj->c;
    obj->x[2] = obj->x[1];
    obj->x[1] = obj->x[0];
    obj->x[0] = (uint32_t) t;
    obj->c = (uint32_t) (t >> 32);
    return ans;
}

static void prng_state_t_init(prng_state_t *obj, uint32_t s0, uint32_t s1)
{
    obj->x[0] = s0; obj->x[1] = s1;
    obj->x[2] = 0xcafef00d; obj->c = 0xd15ea5e5;
    for (int i = 0; i < 6; i++) {
        (void) prng_next(obj);
    }
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t s = 0x123456789ABCDEFull;
    prng_state_t_init(obj, (uint32_t) s, (uint32_t) (s >> 32));
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
