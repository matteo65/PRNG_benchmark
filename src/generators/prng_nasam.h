/**
 * prng_nasam.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * NASAM generator based on scrambling of "discrete Weyl sequence".
 * It resembles SplitMix64 and a modified MurMur3 hash output function.
 * NASAM (Not Another Strange Acronym Mixer) was developed
 * by Pelle Evensen.
 *
 * References:
 *
 * - https://mostlymangling.blogspot.com/
 * - https://github.com/pellevensen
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

#define PRNG_NAME "nasam"

/**
 * NASAM PRNG state.
 */
typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint64_t x = obj->x++;
    x ^= rotr64(x, 25) ^ rotr64(x, 47);
    x *= 0x9E6C63D0676A9A99U;
    x ^= (x >> 23) ^ (x >> 51);
    x *= 0x9E6D62D06F6A9A9BU;
    x ^= (x >> 23) ^ (x >> 51);
    return x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = 0x123456789ABCDEFull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
