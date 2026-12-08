/**
 * prng_coveyou64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Coveyou64 PRNG.
 * Passes SmallCrush but fails the next two tests
 * from Crush:
 *
 * - 17  BirthdaySpacings, t = 8
 * - 26  SimpPoker, d = 64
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

#define PRNG_NAME "coveyou64"

typedef struct {
    uint64_t x;
} prng_state_t;

static inline uint64_t prng_next(prng_state_t *obj)
{
    obj->x = (obj->x + 1) * obj->x;
    return obj->x >> 32;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->x = ((0x123456789ABCDEFull << 2) + 2); // x0 mod 4 = 2
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
