/**
 * prng_rrmxmx.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modified version of SplitMix that is resistant to bad gammas,
 * i.e. increments in the "discrete Weyl sequence".
 * It is the counter-based pseudorandom number generator suggested
 * by P.Evensen. Its mixing function is inspired by 
 *
 * References:
 *
 * 1. Pelle Evensen. On the mixing functions in "Fast Splittable Pseudorandom
 *    Number Generators", MurmurHash3 and David Stafford's improved variants
 *    on the MurmurHash3 finalizer.
 *    https://mostlymangling.blogspot.com/2018/07/on-mixing-functions-in-fast-splittable.html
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

#define PRNG_NAME "rrmxmx"

/**
 * RRMXMX PRNG state.
 */
typedef struct {
    uint64_t x;
} prng_state_t;

#define GAMMA_GOLDEN 0x9E3779B97F4A7C15U

/**
 * The RRMXMX implementation that uses the default gamma (fractional
 * part of golden ratio) from SplitMix.
 */
static inline uint64_t prng_next(prng_state_t *obj)
{
    
    static uint64_t const M = 0x9fb21c651e98df25;
    uint64_t v = obj->x += GAMMA_GOLDEN; // even obj->x++ is enough for BigCrush
    v ^= rotr64(v, 49) ^ rotr64(v, 24);
    v *= M;
    v ^= v >> 28;
    v *= M;
    return v ^ v >> 28;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
