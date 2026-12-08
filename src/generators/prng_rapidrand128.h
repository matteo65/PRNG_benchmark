/**
 * prng_rapidrand128.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * rapidrand128 resembles wyrand and is also based on a scrambled
 * "discrete Weyl sequence" but its period is 2^128. It is a modification
 * of wyrand128.
 * wyrand128 was designed by Reiner Pope (https://github.com/reinerp)
 * as an extension of wyrand. rapidrand128 was designed by Liam Gray
 * (https://github.com/hoxxep)
 *
 * References:
 *
 * - https://github.com/wangyi-fudan/wyhash/issues/156
 * - https://github.com/hoxxep/rapidrand/blob/reinerp-experiments/rapidrand/src/lib.rs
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

#define PRNG_NAME "rapidrand128"

/**
 * rapidrand128 state
 */
typedef struct {
    uint64_t lo; ///< Lower part
    uint64_t hi; ///< Higher part
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t inc = 0x2d358dccaa6c78a5; // Also w_hi
    const uint64_t xor = 0x8bb84b93962eacc9; // Also w_lo
    const uint64_t lo = obj->lo, hi = obj->hi;
    // Discrete Weyl sequence (counter) increment
    unsigned_add128(&obj->hi, &obj->lo, xor);
    obj->hi += inc;
    // First round (product)
    uint64_t p_hi, p_lo;
    p_lo = unsigned_mul128(hi, lo, &p_hi);
    // Second round (product); XOR `lo`
    p_lo = unsigned_mul128(p_lo ^ xor, p_hi ^ lo, &p_hi);
    // Output function
    return p_hi ^ (p_lo + hi);
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->lo = 0x123456789ABCDEFull;
    obj->hi = 0x987654321FEDCBAull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
