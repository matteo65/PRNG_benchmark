/**
 * prng_chip64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Chip64 is a 64-bit modification of Chip32 chaotic PRNG.
 * The original Chip32 was suggested by Tommy Ettinger, it is a very
 * fast chaotic generator. Chip64 is its 64-bit version made by A.L. Voskov
 * strategy:
 *
 * - 37 - by `a` output and hamming_distr from the full battery
 * - 7 - by `rotl64(b, 7) + c` output and hamming distr from the default battery
 *   using the `++` increment instead of golden ratio.
 * - 28 - same as 7 but for the fully assembled output function.
 *
 * Chip64 period is not less than \f$ 2^{63} \f$, the average period is likely
 * PractRand 0.96 at least up to 32 TiB.
 *
 * References:
 *
 * - https://github.com/tommyettinger/juniper/blob/main/src/main/java/com/github/tommyettinger/random/Chip32Random.java
 *
 * 
 * Chip64 modification:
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

#define PRNG_NAME "chip64"

typedef struct {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t a = obj->a, b = obj->b, c = obj->c, d = obj->d;
    obj->a = b + c;
    obj->b = d ^ a;
    obj->c = rotl64(b, 37);
    obj->d += 0x9E3779B97F4A7C15U;
    return rotl64(a, 28) ^ (rotl64(b, 7) + c);
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x123456789ABCDEFull;
    obj->b = 0x987654321FEDCBAull;
    obj->c = 0xABCDEF123456789ull;
    obj->d = 0xFEDCBA987654321ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
