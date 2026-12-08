/**
 * prng_komirandw.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Komirand-Weyl is a modification of Komirand generator that has an
 * additional linear component - discrete Weyl sequence, this modification
 * provides a period at least 2^64 and makes the PRNG suitable for practical
 * applications. This modification was made by A.L. Voskov.
 * 
 * The original Komirand generator was suggested by Aleksey Vaneev. The
 * algorithm description and official test vectors can be found at
 * https://github.com/avaneev/komihash
 *
 * 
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

#define PRNG_NAME "komirandw"

/**
 * Komirand-Weyl PRNG state.
 */
typedef struct {
    uint64_t st1; ///< Nonlinear part
    uint64_t st2; ///< Nonlinear part
    uint64_t w;   ///< Linear part (discrete Weyl sequence)
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t inc = 0x9E3779B97F4A7C15;
    uint64_t s1 = obj->st1, s2 = obj->st2, mul_hi;
    const uint64_t mul_lo = unsigned_mul128(s1, s2, &mul_hi);
    s2 += mul_hi + (obj->w += inc);
    s1 = mul_lo ^ s2;
    obj->st1 = s1;
    obj->st2 = s2;
    return s1;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->st1 = 0x123456789ABCDEFull;
    obj->st2 = 0x987654321FEDCBAull;
    obj->w   = 0xABCDEF123456789ull;
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
