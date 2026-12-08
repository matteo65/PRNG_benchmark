/**
 * prng_xoroshiro64aox.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xoroshiro64aox is a LFSR generator with a simple output scrambler.
 * The algorithm is developed by David Blackman and Sebastiano Vigna
 * (vigna@acm.org) in 2016. An output AOX (addition-or-xor) scrambler
 * is developed by J. Hanlon and S. Felix to be friendly to hardware
 * implementation. It removes low linear complexity even from the lowest bit
 * but is weaker than ++ or ** scramblers in Hamming weights dependencies
 * removal.
 *
 * Only xoroshiro128aox with the 64-bit output was suggested in [1]. The
 * xoroshiro64aox modification with the 32-bit output was developed
 * by A. L. Voskov.
 *
 * References:
 *
 * 1. Hanlon J., Felix S. A Fast Hardware Pseudorandom Number Generator Based on
 *    xoroshiro128 // IEEE Transactions on Computers. 2023. V. 72. N 5.
 *    P.1518-1528. https://doi.org/10.1109/TC.2022.3204226
 * 2. https://prng.di.unimi.it/xoroshiro64star.c
 * 3. https://prng.di.unimi.it/xoroshiro64starstar.c
 *
 * and S. Vigna, the AOX output scrambler was developed by J. Hanlon
 * and S. Felix. Adaptation of the scrambler to the 32-bit output and
 * 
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

#define PRNG_NAME "xoroshiro64aox"

/**
 * xoroshiro64aox generator state.
 */
typedef struct {
    uint32_t s[2];    
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t s0 = obj->s[0];
    uint32_t s1 = obj->s[1];
    const uint32_t sx = s0 ^ s1, sa = s0 & s1;
    const uint32_t result = sx ^ (rotl32(sa, 1) | rotl32(sa, 2));
    s1 ^= s0;
    obj->s[0] = rotl32(s0, 26) ^ s1 ^ (s1 << 9); // a, b
    obj->s[1] = rotl32(s1, 13); // c
    return result;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed = 0x123456789ABCDEFull;
    obj->s[0] = (uint32_t) (seed >> 32);
    obj->s[1] = (uint32_t) (seed & 0xFFFFFFFF);
    if (obj->s[0] == 0 && obj->s[1] == 0) {
        obj->s[0] = 0x12345678;
        obj->s[1] = 0xDEADBEEF;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
