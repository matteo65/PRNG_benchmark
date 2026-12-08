/**
 * prng_a5rand32w.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * a5rand generator is a nonlinear chaotic pseudorandom number
 * generator suggested by Aleksey Vaneev. The algorithm description and
 * official test vectors can be found at https://github.com/avaneev/komihash
 *
 * WARNING! It has no guaranteed minimal period, bad seeds are theoretically
 * possible. Don't use this generator for statistical, scientific and
 * engineering computations!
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

#define PRNG_NAME "a5rand32w"

/**
 * a5rand PRNG state.
 */
typedef struct {
    uint32_t st1;
    uint32_t st2;
    uint32_t w;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint32_t inc1 = 0x55555555;
    obj->w += 0x9E3779B9;
    const uint64_t mul = (uint64_t)(obj->st1 + inc1) * (uint64_t) (obj->st2 + obj->w);
    obj->st1 = (uint32_t) (mul & 0xFFFFFFFF); // lower
    obj->st2 = (uint32_t) (mul >> 32); // higher
    return obj->st1 ^ obj->st2;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->st1 = 0x12345678;
    obj->st2 = 0x87654321;
    obj->w   = 0xABCDEF98;
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
