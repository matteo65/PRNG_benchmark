/**
 * prng_xoroshiro1024stst.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xoroshiro1024** pseurorandom number generator.
 * The implementation is based on public domain code by D.Blackman
 * and S.Vigna. This PRNG is better than xoroshiro1024* and doesn't fail
 * linear complexity test.
 *
 * References:
 * 1. D. Blackman, S. Vigna. Scrambled Linear Pseudorandom Number Generators
 *    // ACM Transactions on Mathematical Software (TOMS). 2021. V. 47. N 4.
 *    Article No.: 36, P.1-32. https://doi.org/10.1145/3460772
 * 2. D. Lemire, M. E. O'Neill. Xorshift1024*, xorshift1024+, xorshift128+
 *    and xoroshiro128+ fail statistical tests for linearity // Journal of
 *    Computational and Applied Mathematics. 2019. V.350. P.139-142.
 *    https://doi.org/10.1016/j.cam.2018.10.019.
 * 3. xoshiro / xoroshiro generators and the PRNG shootout
 *    https://prng.di.unimi.it/
 * and S. Vigna.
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

#define PRNG_NAME "xoroshiro1024**"

/**
 * xoroshiro1024** PRNG state.
 */
typedef struct {
    int p;
    uint64_t s[16];
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const int q = obj->p;
    const uint64_t s0 = obj->s[obj->p = (obj->p + 1) & 15];
    uint64_t s15 = obj->s[q];
    const uint64_t result = rotl64(s0 * 5, 7) * 9;

    s15 ^= s0;
    obj->s[q] = rotl64(s0, 25) ^ s15 ^ (s15 << 27);
    obj->s[obj->p] = rotl64(s15, 36);

    return result;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->p = 0;
    for (size_t i = 0; i < 16; i++) {
        obj->s[i] = 0x123456789ABCDEFull | 0x1;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
