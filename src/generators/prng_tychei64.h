/**
 * prng_tychei64.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * 64-bit modification of Tyche-i nonlinear chaotic PRNG that
 * uses rotation constants from BlaBla experimental stream cipher.
 *
 * WARNING! It has no guaranteed minimal period, bad seeds are theoretically
 * possible. Usage of this generator for statistical, scientific and
 * engineering computations is strongly discouraged!
 *
 * References:
 *
 * 1. Samuel Neves & Filipe Araujo. Fast and Small Nonlinear Pseudorandom
 *    Number Generators for Computer Simulation // Parallel Processing and
 *    Applied Mathematics (PPAM 2011) P.92-101.
 *    https://doi.org/10.1007/978-3-642-31464-3_10
 * 2. https://github.com/veorq/blabla/blob/master/BlaBla.swift
 *
 * Tyche-i PRNG was designed by Samuel Neves & Filipe Araujo.
 *
 * 64-bit modification based on BlaBla rotation constants:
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

#define PRNG_NAME "tychei64"
#include <stdint.h>

typedef struct {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
} prng_state_t;

static uint64_t prng_next(prng_state_t *obj)
{
    obj->b = rotl64(obj->b, 63) ^ obj->c; obj->c -= obj->d;
    obj->d = rotl64(obj->d, 16) ^ obj->a; obj->a -= obj->b;
    obj->b = rotl64(obj->b, 24) ^ obj->c; obj->c -= obj->d;
    obj->d = rotl64(obj->d, 32) ^ obj->a; obj->a -= obj->b;
    return obj->a;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->a = 0x123456789ABCDEFull;
    obj->b = 0x987654321FEDCBAull;
    obj->c = 0x517CC1B727220A95;
    obj->d = 0x9E3779B97F4A7C15;
    for (int i = 0; i < 20; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
