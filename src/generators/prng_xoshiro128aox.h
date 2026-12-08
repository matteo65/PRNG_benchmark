/**
 * prng_xoshiro128aox.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xoshiro128aoox pseurorandom number generator.
 * The implementation is based on public domain code by D.Blackman
 * and S.Vigna (vigna@acm.org). An output AOX (addition-or-xor) scrambler
 * is developed by J. Hanlon and S. Felix to be friendly to hardware
 * implementation. It removes low linear complexity even from the lowest bit
 * but is weaker than ++ or ** scramblers in Hamming weights dependencies
 * removal.
 *
 * Only xoroshiro128aox with the 64-bit output was suggested in [1]. The
 * xoshiro128aox modification with the 32-bit output was developed
 * by A. L. Voskov.
 *
 * References:
 * 1. Hanlon J., Felix S. A Fast Hardware Pseudorandom Number Generator Based on
 *    xoroshiro128 // IEEE Transactions on Computers. 2023. V. 72. N 5.
 *    P.1518-1528. https://doi.org/10.1109/TC.2022.3204226
 * 2. D. Blackman, S. Vigna. Scrambled Linear Pseudorandom Number Generators
 *    // ACM Transactions on Mathematical Software (TOMS). 2021. V. 47. N 4.
 *    Article No.: 36, P.1-32. https://doi.org/10.1145/3460772
 * 3. D. Lemire, M. E. O'Neill. Xorshift1024*, xorshift1024+, xorshift128+
 *    and xoroshiro128+ fail statistical tests for linearity // Journal of
 *    Computational and Applied Mathematics. 2019. V.350. P.139-142.
 *    https://doi.org/10.1016/j.cam.2018.10.019.
 * 4. xoshiro / xoroshiro generators and the PRNG shootout
 *    https://prng.di.unimi.it/
 *
 * and S. Vigna, the AOX output scrambler was developed by J. Hanlon
 * and S. Felix. Adaptation of the scrambler to the 32-bit output and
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

#define PRNG_NAME "xoshiro128aox"

typedef struct {
    uint32_t s[4];
} prng_state_t;

uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t sx = obj->s[0] ^ obj->s[1], sa = obj->s[0] & obj->s[1];
    const uint32_t result = sx ^ (rotl32(sa, 1) | rotl32(sa, 2));
    const uint32_t t = obj->s[1] << 9;
    obj->s[2] ^= obj->s[0];
    obj->s[3] ^= obj->s[1];
    obj->s[1] ^= obj->s[2];
    obj->s[0] ^= obj->s[3];
    obj->s[2] ^= t;
    obj->s[3] = rotl32(obj->s[3], 11);
    return result;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed0 = 0x123456789ABCDEFull;
    uint64_t seed1 = 0x987654321FEDCBAull;

    obj->s[0] = (uint32_t) seed0;
    obj->s[1] = (uint32_t) (seed0 >> 32);
    obj->s[2] = (uint32_t) seed1;
    obj->s[3] = (uint32_t) (seed0 >> 32);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
