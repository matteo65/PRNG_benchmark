/**
 * prng_rge512ex.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * RGE512ex is an improved modification of RGE256 nonlinear generator.
 * It is a modification of RGE256 generator suggested by Steven Reid.
 * The author of the modification is Alexey L. Voskov:
 *
 * - 32-bit words were replaced into 64-bit words. New rotations were selected
 *   empirically but without a real opitimization (just intuitive selection and
 * - A linear part with 64-bit counter was added (so the minimal period
 *   is at least 2^64).
 * - Extra rotations were added to the ARX nonlinear transformation that allowed
 *   to reduce the number of rounds and get rid of the output function.
 *
 * S. Reid suggested several different version of RGE256 algorithm, this variant
 * is based on its simplified version.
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

#define PRNG_NAME "rge512ex"

/**
 * RGE512ex PRNG state.
 */
typedef struct {
    uint64_t s[8]; ///< Chaotic (nonlinear) part.
    uint64_t ctr;  ///< Linear (discrete Weyl sequence) part.
    int pos;
} prng_state_t;

static void prng_state_t_next(prng_state_t *obj)
{
    uint64_t *s = obj->s;    
    const uint64_t ctr = obj->ctr;
    obj->s[0] += ctr;
    obj->ctr += 0x9E3779B97F4A7C15;
    for (int i = 0; i < 2; i++) {
        s[0] += s[1]; s[1] ^= rotl64(s[0], 3);
        s[2] += s[3]; s[3] ^= rotl64(s[2], 12);
        s[4] += s[5]; s[5] ^= rotl64(s[4], 24);    
        s[6] += s[7]; s[7] ^= rotl64(s[6], 48);

        s[5] ^= s[0]; s[0] += rotl64(s[5], 7);
        s[6] ^= s[1]; s[1] += rotl64(s[6], 17);
        s[7] ^= s[2]; s[2] += rotl64(s[7], 23);
        s[4] ^= s[3]; s[3] += rotl64(s[4], 51);
    }
}

static void prng_state_t_init(prng_state_t *obj, const uint64_t *seed)
{
    for (size_t i = 0; i < 8; i++) {
        obj->s[i] = seed[i];
    }
    obj->ctr = obj->s[7];
    obj->pos = 0;
    // Warmup
    for (int i = 0; i < 10; i++) {
        prng_state_t_next(obj);
    }
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    
    if (obj->pos >= 8) {
        prng_state_t_next(obj);
        obj->pos = 0;
    }
    uint64_t out = obj->s[obj->pos++];
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    uint64_t seed[8];
    seeds_to_array_u64(seed, 8);
    prng_state_t_init(obj, seed);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
