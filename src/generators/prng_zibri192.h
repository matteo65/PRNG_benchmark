/**
 * prng_zibri192.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Zibri192 is a chaotic generator.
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

#define PRNG_NAME "zibri192"

typedef struct {
    uint64_t s[3];
} prng_state_t;

static uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t s0 = obj->s[0], s1 = obj->s[1], s2 = obj->s[2];
    obj->s[0] = rotl64(s0 + s1 + s2, 48);
    obj->s[1] = s0;
    obj->s[2] = s1;
    return obj->s[0];
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->s[0] = 0x9E3779B97F4A7C15;
    obj->s[1] = 0x123456789ABCDEFull;
    obj->s[2] = 0x987654321FEDCBAull;
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
