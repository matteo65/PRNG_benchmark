/**
 * prng_zibri192ex.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Zibri192ex is a modification of Zibri128 chaotic generator
 * made by A.L. Voskov.
 * 
 *
 * References:
 *
 * 1. https://github.com/lemire/testingRNG/issues/17
 * 2. https://github.com/Zibri
 * 3. http://www.zibri.org/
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

#define PRNG_NAME "zibri192ex"

typedef struct {
    uint64_t s[3];
    uint64_t ctr;
} prng_state_t;

static uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t s0 = obj->s[0], s1 = obj->s[1], s2 = obj->s[2];
    const uint64_t result = rotl64(s0 + s1 + s2, 51);
    obj->s[0] = result;
    obj->s[1] = rotl64(s0, 17) + (obj->ctr += 0x9E3779B97F4A7C15);
    obj->s[2] = s1;
    return s0 ^ s1;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->s[0] = 0x123456789ABCDEFull;
    obj->s[1] = 0x987654321FEDCBAull;
    obj->s[2] = 0xABCDEF123456789ull;
    obj->ctr  = 0xFEDCBA987654321ull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
