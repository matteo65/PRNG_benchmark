/**
 * prng_konadare192.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Konadare192 is a chaotic generator based on an invertible
 * nonlinear mapping and a discrete Weyl sequence.
 * The original algorithm was developed by Pelle Evensen
 * and translated into C++ by Ulf Benjaminsson. Refernces:
 *
 * 1. https://github.com/pellevensen/PReenactiNG (not active)
 * 2. https://github.com/ulfben/cpp_prngs
 *
 * archived and translated to C++ by Ulf Benjaminsson.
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

#define PRNG_NAME "konadare192"

typedef struct {
    uint64_t a; ///< Counter
    uint64_t b; ///< Nonlinear mixer part 1
    uint64_t c; ///< Nonlinear mixer part 2
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t out = obj->b ^ obj->c;
    const uint64_t a0 = obj->a ^ (obj->a >> 32);
    obj->a += 0xBB67AE8584CAA73BU;
    obj->b = rotl64(obj->b + a0, 53); // 53 = 64 - 11
    obj->c = rotl64(obj->c + obj->b, 8);
    return out;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x123456789ABCDEFull;
    obj->b = 0x987654321FEDCBAull;
    obj->c = 0xABCDEF123456789ull;
    // Warmup
    for (int i = 0; i < 32; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
