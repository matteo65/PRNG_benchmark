/**
 * prng_komirand32.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Komirand32 is a 32-bit modification of nonlinear chaotic pseudorandom number
 * generator suggested by Aleksey Vaneev. The algorithm description and
 * official test vectors can be found at https://github.com/avaneev/komihash
 *
 * This modification is a "toy generator" made only for demonstration and
 * general purpose PRNG!
 *
 * The 32-bit version for testing:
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

#define PRNG_NAME "komirand32"

/**
 * Komirand32 PRNG state.
 */
typedef struct {
    uint32_t st1;
    uint32_t st2;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint32_t inc = 0xaaaaaaaa;
    uint32_t s1 = obj->st1, s2 = obj->st2;
    const uint64_t mul = (uint64_t) s1 * (uint64_t) s2;
    const uint32_t mul_lo = (uint32_t) (mul & 0xFFFFFFFF);
    const uint32_t mul_hi = (uint32_t) (mul >> 32);
    s2 += mul_hi + inc;
    s1 = mul_lo ^ s2;
    obj->st1 = s1;
    obj->st2 = s2;
    return s1;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->st1 = 0x12345678;
    obj->st2 = obj->st1;
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
