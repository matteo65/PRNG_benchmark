/**
 * prng_seiran128.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Seiran128 v1 - pseudorandom number generator
 * Seiran128 is small and fast LFSR with output scrambler.
 * It has jump functions that can be found at:
 * 
 * - https://github.com/andanteyk/prng-seiran/blob/master/seiran128.c
 * To the extent possible under law, the author has waived all copyright 
 * and related or neighboring rights to this software.
 * See: https://creativecommons.org/publicdomain/zero/1.0/
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "seiran128"

typedef struct {
    uint64_t s[2];
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t s0 = obj->s[0], s1 = obj->s[1];
    uint64_t result = rotl64((s0 + s1) * 9, 29) + s0;
    obj->s[0] = s0 ^ rotl64(s1, 29);
    obj->s[1] = s0 ^ (s1 << 9);
    return result;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->s[0] = 0x123456789ABCDEFull;
    obj->s[1] = 0x987654321FEDCBAull;
    if (obj->s[0] == 0 && obj->s[1] == 0) {
        obj->s[0] = 0x12345678;
        obj->s[1] = 0x87654321;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
