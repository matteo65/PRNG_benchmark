/**
 * prng_arata.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * arata pseudorandom number generator, 64-bit version.
 *
 * https://github.com/eternal-io/arata/tree/master
 *
 * Reentrant modification partially based on the original public
 * domain K--Aethiax code:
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

#define PRNG_NAME "arata"

/**
 * arata
 */
typedef struct {
    uint64_t w;
    uint64_t a;
    uint64_t x;
    uint64_t domain_id;
} prng_state_t;

static inline uint64_t moremur(uint64_t x)
{
    x ^= x >> 27;
    x *= 0x3c79ac492ba7b653ULL;
    x ^= x >> 33;
    x *= 0x1c69b3f74ac4ae35ULL;
    x ^= x >> 27;
    return x;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t out = obj->x + obj->a;
    const uint64_t tmp = obj->w ^ obj->x ^ obj->domain_id;
    obj->x  = obj->a ^ rotl64(obj->a, 17) ^ rotl64(obj->a, 42);
    obj->a += tmp;
    obj->w += 0x9e3779b97f4a7c15ULL;
    return out;
}

static void prng_state_t_mix(prng_state_t *obj)
{
    (void) prng_next(obj);
    const uint64_t w = moremur(obj->w ^ (~obj->a & obj->x));
    const uint64_t a = moremur(obj->a ^ (~obj->x & obj->w));
    const uint64_t x = moremur(obj->x ^ (~obj->w & obj->a));
    obj->w = w, obj->a = a, obj->x = x;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->w = 0x123456789ABCDEFull;
    obj->a = 0x987654321FEDCBAull;
    obj->x = 0xABCDEF123456789ull;
    prng_state_t_mix(obj);
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
