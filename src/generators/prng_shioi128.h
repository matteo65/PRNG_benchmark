/**
 * prng_shioi128.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Shioi128 v1 - pseudorandom number generator
 * Seiran128 is small and fast LFSR with the output scrambler.
 * It has jump functions that can be found at:
 * 
 * - https://github.com/andanteyk/prng-seiran/blob/master/seiran128.c
 * To the extent possible under law, the author has waived all copyright 
 * and related or neighboring rights to this software.
 * See: https://creativecommons.org/publicdomain/zero/1.0/
 *
 * The reentrant C99 version of shioi128 was made by A.L. Voskov.
 */

#ifndef PRNG_DEF_H
#define PRNG_DEF_H

#include <stddef.h> // size_t
#include <stdint.h> // uint64_t

#include "prng_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PRNG_NAME "shioi128"

typedef struct {
    uint64_t s[2];
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    const uint64_t s0 = obj->s[0], s1 = obj->s[1];
    const uint64_t result = rotl64(s0 * 0xD2B74407B1CE6E93, 29) + s1;
    // Note: MUST use arithmetic right shift
    obj->s[0] = s1;
    obj->s[1] = (s0 << 2) ^ (uint64_t)((int64_t)s0 >> 19) ^ s1;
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
