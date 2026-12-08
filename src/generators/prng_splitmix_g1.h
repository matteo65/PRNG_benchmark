/**
 * prng_splitmix_g1.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * SplitMix generator based on scrambling of "discrete Weyl sequence"
 * by a modified MurMur3 hash output function: a version with bad gamma.
 *
 * It fails the `hamming_distr` and `matrixrank_8192` tests
 * from the `full` battery (but not linear complexity tests!). In PractRand 0.94
 * it fails the BRank test at 16 GiB sample.
 *
 * References:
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

#define PRNG_NAME "splitmix_g1"

/**
 * SplitMix PRNG state.
 */
typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    const uint64_t gamma = 0x1;
    uint64_t z = (obj->x += gamma);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EB;
    return z ^ (z >> 31);
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
