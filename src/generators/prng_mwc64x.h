/**
 * prng_mwc64x.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * MWC64X - 64-bit PRNG based on MWC method.
 * Multiply-with-carry PRNG with a simple output function x ^ c.
 * Has a period about 2^63. Passes SmallCrush, Crush and BigCrush tests.
 *
 * This PRNG is was proposed by David B. Thomas. MWC itself is invented
 * by G. Marsaglia. The A0 multiplier was changed by A.L. Voskov using
 * spectral test from TAOCP and SmallCrush for the version without XORing.
 *
 * Without XORing this PRNG fails "birthdayspacing t=3 (N12)" test from
 * Crush battery. The similar problem was noticed by S.Vigna in MWC128,
 * and he proposed a similar (but not the same) solution with XORing.
 *
 * Mnemonic >= 16 TiB in PractRand 0.96
 *
 * References:
 * 1. David B. Thomas. The MWC64X Random Number Generator.
 *    https://cas.ee.ic.ac.uk/people/dt10/research/rngs-gpu-mwc64x.html
 * 2. G. Marsaglia "Multiply-With-Carry (MWC) generators" (from DIEHARD
 *    CD-ROM) https://www.grc.com/otg/Marsaglia_MWC_Generators.pdf
 * 3. https://github.com/lpareja99/spectral-test-knuth
 * 4. Sebastiano Vigna. Scrambled Multiply-with-Carry Pseudorandom Number
 *    Generators https://arxiv.org/abs/2610.27313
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

#define PRNG_NAME "mwc64x"

/**
 * MWC64X state.
 */
typedef struct {
    uint64_t data;
} prng_state_t;

static inline uint32_t prng_state_t_next(prng_state_t *obj, uint32_t a)
{
    const uint32_t c = (uint32_t) (obj->data >> 32);
    const uint32_t x = (uint32_t) (obj->data & 0xFFFFFFFF);
    obj->data = (uint64_t)a * (uint64_t)x + c;
    return x ^ c;    
}

//////////////////////////

static inline uint64_t get_bits_v1_raw(prng_state_t *obj)
{
    return prng_state_t_next(obj, 0xff676488); // 2^32 - 10001272
}

//////////////////////////

// mnem version

static inline uint64_t prng_next(prng_state_t *obj)
{
    return prng_state_t_next(obj, 4027340273); // 40273_40273
}

static inline void prng_seed(prng_state_t *obj)
{
    // Seeding: prevent (0,0) and (?,0xFFFF)
    do {
        obj->data = 0x123456789ABCDEFull << 1;
    } while (obj->data == 0);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
