/**
 * prng_thurst.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Thurst generator based on scrambling of "discrete Weyl sequence".
 * It resembles SplitMix64 but uses an even increment in the discrete
 * weyl sequence and non-bijective output function. It does fail the
 * `hamming_distr` test (its part with pairwise XORs)
 *
 * References:
 *
 * - https://gist.github.com/tommyettinger/e6d3e8816da79b45bfe582384c2fe14a
 *
 * `v2` modification was made by A.L. Voskov to make it pass the `hamming_distr`
 * test. But `v2` fails the BRank test in PractRand 0.96 at 2 TiB.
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

#define PRNG_NAME "thurst"

typedef struct {
    uint64_t x;
} prng_state_t;

////////////////////////////////////////////////////////
///// The original version v1 (fails `hamming_distr`) /////
////////////////////////////////////////////////////////
/*
static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t s = obj->x;
    const uint64_t z = (s ^ (s >> 25)) * (obj->x += 0x6A5D39EAE12657AAU);
    return z ^ (z >> 22);
}
*/

///////////////////////////////////////////////////////////////
///// The modified version v2 (doesn't fail `hamming_distr`) /////
///////////////////////////////////////////////////////////////
static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t s = obj->x;
    const uint64_t z = (s ^ (s >> 25)) * (obj->x += 0x6A5D39EAE12657AAU);
    return z ^ rotl64(z, 13) ^ rotl64(z, 47); // from xorrot64
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull | 0x1U; // Seed must be odd!
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
