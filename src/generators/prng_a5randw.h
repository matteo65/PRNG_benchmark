/**
 * prng_a5randw.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * a5rand-Weyl is a modification of a5rand generator that has an
 * additional linear component - discrete Weyl sequence, this modification
 * provides a period at least 2^64 and makes the PRNG suitable for practical
 * applications. This modification was made by A.L. Voskov.
 * 
 * The original a5rand generator was suggested by Aleksey Vaneev. The
 * algorithm description and official test vectors can be found at
 * https://github.com/avaneev/komihash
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

#define PRNG_NAME "a5randw"

/**
 * a5rand-weyl PRNG state.
 */
typedef struct {
    uint64_t st1;
    uint64_t st2;
    uint64_t w;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t inc1 = 0x5555555555555555;
    obj->w += 0x9E3779B97F4A7C15;
    obj->st1 = unsigned_mul128(obj->st1 + inc1, obj->st2 + obj->w, &obj->st2);
    return obj->st1 ^ obj->st2;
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
