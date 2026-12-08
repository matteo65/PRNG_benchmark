/**
 * prng_tychei.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Tyche-i nonlinear chaotic PRNG.
 *
 * WARNING! It has no guaranteed minimal period, bad seeds are theoretically
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged!
 * References:
 *
 * 1. Samuel Neves & Filipe Araujo. Fast and Small Nonlinear Pseudorandom
 *    Number Generators for Computer Simulation // Parallel Processing and
 *    Applied Mathematics (PPAM 2011) P.92-101.
 *    https://doi.org/10.1007/978-3-642-31464-3_10
 *
 * Tyche-i PRNG was designed by Samuel Neves & Filipe Araujo.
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

#define PRNG_NAME "tychei"
#include <stdint.h>

typedef struct {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
} prng_state_t;

static uint64_t prng_next(prng_state_t *obj)
{
    obj->b = rotl32(obj->b, 25) ^ obj->c; obj->c -= obj->d;
    obj->d = rotl32(obj->d, 24) ^ obj->a; obj->a -= obj->b;
    obj->b = rotl32(obj->b, 20) ^ obj->c; obj->c -= obj->d;
    obj->d = rotl32(obj->d, 16) ^ obj->a; obj->a -= obj->b;
    return obj->a;
}

static inline void prng_seed(prng_state_t *obj)
{
    const uint64_t s = 0x123456789ABCDEFull;
    obj->a = (uint32_t) s;
    obj->b = (uint32_t) (s >> 32);
    obj->c = 0x9B3779B9;
    obj->d = 0x517CC1B7;
    for (int i = 0; i < 20; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
