/**
 * prng_xoroshiro128p.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * xoroshiro128+ pseurorandom number generator.
 * The implementation is based on public domain code by D.Blackman
 * and S.Vigna (vigna@acm.org). This PRNG fails matrixrank and linearcomp tests.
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

#define PRNG_NAME "xoroshiro128+"

/**
 * xoroshiro128+ PRNG state. Mustn't be initialized as (0, 0).
 */
typedef struct {
    uint64_t s[2];
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t s0 = obj->s[0];
    uint64_t s1 = obj->s[1];
    const uint64_t result = s0 + s1;
    s1 ^= s0;
    obj->s[0] = rotl64(s0, 24) ^ s1 ^ (s1 << 16); // a, b
    obj->s[1] = rotl64(s1, 37); // c
    return result;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->s[0] = 0x123456789ABCDEFull;
    obj->s[1] = 0x987654321FEDCBAull | 0x1;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
