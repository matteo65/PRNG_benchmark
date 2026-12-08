/**
 * prng_mwc3232x.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * A modified version of MWC1616 generator suggested by G.Marsaglia.
 * It has period about 2^{126} and designed for 32-bit CPUs. Returns 64-bit
 * unsigned integers.
 *
 * MWC3232X passes BigCrush from TestU01 and all four batteries
 * to the next modifications:
 *
 * 1. Improved output function: `((x1 ^ c2) << 32) | (x2 ^ c1)` that hides
 *    problems with 3-dimensional birthday spacings tests in MWC generators.
 *    This modification is partially inspired by MWC64X.
 * 2. New multipliers that are much closer to 2^{16} than in the original
 *    MWC1616. Improves equidistribution of bits and allows to pass BCFN
 *    test from PractRand (based on Hamming weights).
 *
 * References:
 *
 * 1. G. Marsaglia "Multiply-With-Carry (MWC) generators" (from DIEHARD
 *    CD-ROM) https://www.grc.com/otg/Marsaglia_MWC_Generators.pdf
 * 2. https://groups.google.com/g/sci.stat.math/c/1kNyF8ixyqc/m/RHeuadKl0ocJ
 * 3. David B. Thomas. The MWC64X Random Number Generator.
 *    https://cas.ee.ic.ac.uk/people/dt10/research/rngs-gpu-mwc64x.html
 * 4. https://github.com/lpareja99/spectral-test-knuth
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

#define PRNG_NAME "mwc3232x"

/**
 * MWC3232X state.
 */
typedef struct {
    uint64_t z;
    uint64_t w;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint32_t z_lo = (uint32_t) (obj->z & 0xFFFFFFFF);
    const uint32_t z_hi = (uint32_t) (obj->z >> 32);
    const uint32_t w_lo = (uint32_t) (obj->w & 0xFFFFFFFF);
    const uint32_t w_hi = (uint32_t) (obj->w >> 32);
    obj->z = 4294441395ull * z_lo + z_hi; // 2^32 - 525901
    obj->w = 4294440669ull * w_lo + w_hi; // 2^32 - 526627    
    return ((obj->z << 32) | (obj->z >> 32)) ^ obj->w;
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t seed0 = 0x123456789ABCDEFull;
    obj->z = (seed0 >> 32) | (1ull << 32ull);
    obj->w = (seed0 & 0xFFFFFFFF) | (1ull << 32ull);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
