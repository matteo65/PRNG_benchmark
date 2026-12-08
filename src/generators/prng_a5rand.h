/**
 * prng_a5rand.h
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
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged!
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

#define PRNG_NAME "a5rand"

/**
 * a5rand PRNG state.
 */
typedef struct {
    uint64_t st1;
    uint64_t st2;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    static const uint64_t inc1 = 0x5555555555555555;
    static const uint64_t inc2 = 0xaaaaaaaaaaaaaaaa;
    obj->st1 = unsigned_mul128(obj->st1 + inc1, obj->st2 + inc2, &obj->st2);
    return obj->st1 ^ obj->st2;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->st1 = 0x123456789ABCDEFull;
    obj->st2 = obj->st1; // Recommended by the author
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
