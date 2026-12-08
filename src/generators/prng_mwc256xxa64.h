/**
 * prng_mwc256xxa64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MWC256XXA64.
 * Multiply-with-carry PRNG.
 *
 * \f[
 * x_{n} = ax_{n - 3} + c \mod 2^64
 * \f]
 * 
 *
 * References:
 * 1. Tom Kaitchuck. Designing a new PRNG.
 *    https://tom-kaitchuck.medium.com/designing-a-new-prng-1c4ffd27124d
 * 2. https://github.com/tkaitchuck/Mwc256XXA64
 * 3. G. Marsaglia "Multiply-With-Carry (MWC) generators" (from DIEHARD
 *    CD-ROM) https://www.grc.com/otg/Marsaglia_MWC_Generators.pdf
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

#define PRNG_NAME "mwc256xxa64"

/**
 * MWC256 state. Cannot be initialized to (0, 0, 0, 0) or to
 * (2^64 - 1, 2^64 - 1, 2^64 - 1, 2^64 - 1). Default initialization
 * is (seed, seed, seed, 1) as suggested by S. Vigna.
 */
typedef struct {
    uint64_t x[3];
    uint64_t c;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t MWC_A1 = 0xfeb344657c0af413;
    

    uint64_t t_hi, t_lo, ans;
    t_lo = unsigned_mul128(MWC_A1, obj->x[2], &t_hi);
    ans = (obj->x[2] ^ obj->x[1]) + (obj->x[0] ^ t_hi);
    unsigned_add128(&t_hi, &t_lo, obj->c);
    obj->x[2] = obj->x[1];
    obj->x[1] = obj->x[0];
    obj->x[0] = t_lo;
    obj->c = t_hi;
    return ans;
}

static void prng_state_t_init(prng_state_t *obj, uint64_t s0, uint64_t s1)
{
    obj->x[0] = s0; obj->x[1] = s1;
    obj->x[2] = 0xcafef00dd15ea5e5;
    obj->c = 0x14057B7EF767814F;
    for (int i = 0; i < 6; i++) {
        (void) prng_next(obj);
    }
}

static inline void prng_seed(prng_state_t *obj)
{
    prng_state_t_init(obj, 0x123456789ABCDEFull, 0x123456789ABCDEFull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
