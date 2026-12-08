/**
 * prng_rge256lite.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * RGE256 is a nonlinear generator based on ARX nonlinear transformation.
 * The RGE256-lite generator was suggested by by Steven Reid; there are
 * several versions of RGE256 algorithm (with the same name!), this
 * implementation is based on the JavaScript code of the "lite" version with
 * 3 rounds.
 *
 * SmallCrush, Crush and BigCrush batteries, PractRand 0.94 >= 1 TiB.
 *
 * WARNING! It has no guaranteed minimal period, bad seeds are theoretically
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged!
 *
 * References:
 *
 * 1. Reid, S. (2025). RGE-256: A New ARX-Based Pseudorandom Number Generator
 *    With Structured Entropy and Empirical Validation. Zenodo.
 *    https://doi.org/10.5281/zenodo.17713219
 * 2. https://rrg314.github.io/RGE-256-Lite/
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

#define PRNG_NAME "rge256lite"

/**
 * RGE256lite chaotic PRNG state.
 */
typedef struct {
    uint32_t s[8];
    int nrounds;
} prng_state_t;

static inline uint32_t prng_state_t_next(prng_state_t *obj)
{
    uint32_t *s = obj->s;    
    for (int i = 0; i < obj->nrounds; i++) {
        // Quad updates
        s[0] += s[1]; s[1] = rotl32(s[1] ^ s[0], 7);
        s[2] += s[3]; s[3] = rotl32(s[3] ^ s[2], 9);
        s[4] += s[5]; s[5] = rotl32(s[5] ^ s[4], 13);
        s[6] += s[7]; s[7] = rotl32(s[7] ^ s[6], 18);
        // Cross coupling
        s[0] ^= s[4];
        s[1] ^= s[5];
        s[2] ^= s[6];
        s[3] ^= s[7];
    }
    return s[0] ^ s[4];
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    return prng_state_t_next(obj);
}

static inline void prng_seed(prng_state_t *obj)
{
    // Seeding
    seeds_to_array_u32(obj->s, 7);
    obj->s[7] = 0x243F6A88; // To prevent bad states
    obj->nrounds = 3;
    // Warmup
    for (int i = 0; i < 10; i++) {
        (void) prng_state_t_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
