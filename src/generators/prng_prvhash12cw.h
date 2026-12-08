/**
 * prng_prvhash12cw.h
 *
 * PRNG_berchmark - Copyright(C) 2026 Matteo Zapparoli - zapparoli.matteo@gmail.com
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * It is a modification of the prvhash64-core chaotic PRNG developed
 * by Aleksey Vaneev.
 * It is designed for testing the algorithm quality, not for practical
 * applications.
 *
 * WARNING! It has small average period like 2^47, usage of this generator for
 * statistical, scientific and engineering computations is strongly discouraged!
 *
 * References:
 *
 * 1. https://github.com/avaneev/prvhash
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

#define PRNG_NAME "prvhash12cw"

typedef struct {
    uint16_t seed;
    uint16_t lcg;
    uint16_t hash;
    uint16_t w;
} prng_state_t;

static inline uint16_t trunc12(int32_t x)
{
    return (uint16_t) (x & 0xFFF);
}

static inline uint16_t trunc12u(uint32_t x)
{
    return (uint16_t) (x & 0xFFF);
}

static inline uint16_t prng_state_t_get_bits(prng_state_t *obj)
{
    obj->w = trunc12(obj->w + 0x9E3);
    obj->seed = trunc12u( obj->seed * (obj->lcg * 2U + 1U) );
    const uint16_t rs = trunc12((obj->seed << 6) | (obj->seed >> 6));
    obj->hash  = trunc12(obj->hash + rs + 0xAAA);
    obj->lcg   = trunc12(obj->lcg + obj->seed + obj->w);
    obj->seed ^= obj->hash;
    return obj->lcg ^ rs;
}

static inline uint64_t prng_next(prng_state_t *obj)
{
    uint32_t a = prng_state_t_get_bits(obj);
    uint32_t b = prng_state_t_get_bits(obj);
    uint32_t c = prng_state_t_get_bits(obj);
    return (a << 24) | (b << 12) | c;
}

static inline void prng_seed(prng_state_t *obj)
{
    obj->seed = trunc12u(0x12345678);
    obj->lcg  = trunc12u(0x87654321);
    obj->hash = trunc12u(0xABCDEF98);
    obj->w    = trunc12u(0x98FEDCBA);
    // Warmup
    for (int i = 0; i < 8; i++) {
        (void) prng_next(obj);
    }
}

#ifdef __cplusplus
}
#endif

#endif /* PRNG_DEF_H */
